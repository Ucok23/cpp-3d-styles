#pragma once
// Included inside wake after the triangle scan converter. The light on the
// table is a tall rectangular window to port. The height of each occluder
// is stored separately for different directions across that window. A
// shroud near a sail casts a tight shadow. The same line ten fathoms
// overhead casts no discernible edge on the deck.
struct Direction {
 static constexpr int n=896;
 static constexpr float density=2.12f;
 V U,VV,axis,center;
 // Local light-space coordinates fit comfortably in a signed 10.6 depth.
 vector<int16_t> z;
 Direction(V a,V origin,const HullMesh& mesh,vector<V>& projection):
  U(unit(cross(a,V(0,1,0)))*density),VV(cross(U,a)),axis(a),center(origin),z(n*n,-32768) {
  for(size_t i=0;i<mesh.vertices.size();i++)projection[i]=project(mesh.vertices[i].p);
  auto caster=[&](int i,float,float,float d){z[i]=max(z[i],static_cast<int16_t>(clamp(d*64,-32767,32767)));};
  for(const auto& f:mesh.panels){
   V A=projection[f.a],B=projection[f.b],C=projection[f.c],D=projection[f.d];
   raster(A,B,C,n,n,caster);
   raster(C,D,A,n,n,caster);
  }
 }
 V project(V p) const {
  p-=center;
  return {dot(p,U)+n*.5f,dot(p,VV)+n*.5f,dot(p,axis)};
 }
 struct Cover {float direct,ambient;};
 Cover cover(V p,V normal,bool thin=false) const {
  V q=project(p);
  int x=int(q.x),y=int(q.y);
  if(unsigned(x)>=n-1||unsigned(y)>=n-1)return {0,0};
  auto height=z.data()+n*y+x;
  float dx=q.x-x,dy=q.y-y;
  float slope=1-fabs(dot(axis,normal));
  float near=thin?.43f:.39f;
  float bias=near+.74f*slope*slope;
  V h{height[0]*(1.f/64)-q.z,height[1]*(1.f/64)-q.z,height[n]*(1.f/64)-q.z};
  float d=height[n+1]*(1.f/64)-q.z;
  if(max(max(h.x,h.y),max(h.z,d))<=bias*.51f)return {0,0};
  auto opacity=[&](float t){return step(bias*.51f,bias*1.83f,t);};
  float a=opacity(h.x),b=opacity(h.y),c=opacity(h.z),e=opacity(d);
  float full=mix(mix(a,b,dx),mix(c,e,dx),dy);
  auto contact=[](float dz){return 1.f/(1+.00182f*dz*dz);};
  float local=mix(mix(a*contact(h.x),b*contact(h.y),dx),mix(c*contact(h.z),e*contact(d),dx),dy);
  return {full,local};
 }
};
struct Illumination {
 float visibility,shade,bounce,edgelight;
};
struct Shadow {
 vector<Direction> maps;
 int primary;
 Shadow(const Pose& pose,const HullMesh& mesh,bool full,int shutter=-1) {
  V origin=pose.origin+V(0,64,0);
  V left=unit(cross(key,V(0,1,0))),up=cross(key,left);
  // Integrate the key over a stratified window with a slightly brighter core.
  constexpr float source[][2]={{0,0},{-.78f,-.6f},{.58f,-.79f},{.69f,.53f},{-.5f,.73f},
      {-.94f,.18f},{-.25f,-.86f},{.27f,.91f},{.88f,-.14f},{-.37f,.32f},{.34f,-.31f}};
  // Interleave the samples of the window and room over the aperture.
  // Each temporal pair integrates every sector. The center, rim and
  // underlight are retained at both ends for stable moving reflections.
  bool spread=full&&shutter>=0;
  primary=spread?6:full?11:5;
  int diffuse=spread?5:full?7:4;
  maps.reserve(primary+diffuse);
  vector<V> projection(mesh.vertices.size());
  for(int i=0;i<primary;i++){
   int index=spread&&i?2*i-1+shutter:i;
   maps.emplace_back(unit(key+left*(source[index][0]*.385f)+up*(.258f*source[index][1])),origin,mesh,projection);
  }
  // Samples of ceiling, far wall, low warm return from the coffee, and
  // a rim light to starboard. Shorter shadows occlude more of the sky.
  constexpr V room[]={{.81f,.46f,-.58f},{-.41f,.57f,.72f},{.43f,.82f,.42f},{-.3f,-.6f,.8f},
    {.92f,.22f,.32f},{-.94f,.27f,.11f},{.16f,.92f,-.39f}};
  constexpr int pick[][5]={{0,1,4,3,6},{0,2,5,3,1}};
  for(int i=0;i<diffuse;i++){
   int index=spread?pick[shutter][i]:i;
   maps.emplace_back(unit(room[index]),origin,mesh,projection);
  }
 }
 Illumination light(V p,V n,bool cloth)const {
  float keyshade=0,local=0,ambient=0,weight=0,returnLight=1,rim=1;
  for(int i=0;i<int(maps.size());i++){
   auto& l=maps[i];
   auto cc=l.cover(p,n,cloth);
   float cosine=dot(n,l.axis);
   float weightHere=.12f+.88f*(cloth?fabs(cosine):max(0.f,cosine));
   if(i<primary){
    keyshade+=cc.direct;
    local+=cc.ambient;
    weightHere*=.17f;
   }else{
    if(i==primary+3)returnLight=1-cc.ambient;
    if(i==primary)rim=1-cc.direct;
   }
   ambient+=weightHere*(cc.ambient*.87f+cc.direct*.13f);
   weight+=weightHere;
  }
  float keylight=1-(keyshade*(cloth?.63f:.72f)+local*.21f)/primary;
  return {keylight,clamp(1-ambient/weight),returnLight,rim};
 }
 float footprint(V p,V n) const {
  float shadow=0;
  for(int i=0;i<primary;i++){
   auto k=maps[i].cover(p,n);
   shadow+=.16f*k.direct+.84f*k.ambient;
  }
  return 1-.67f*shadow/primary;
 }
};
// Reflect the key off wet wood and pick up the brown indirect light under
// the sails. A pale card behind the right edge picks out each taut cable.
inline V lightReturn(V pigment,V n,V p,V base,Paint m,Illumination light,bool cloth) {
 V r=reflected(n);
 float height=p.y-base.y;
 float room=light.shade;
 float trim=clamp((height+30)*.018f);
 float back=step(.11f,.81f,-r.z)*step(.19f,.81f,r.x);
 float ardour=step(71,-47,height)*step(1,-.73f,n.y);
 float sky=step(-.44f,.68f,n.y);
 float sheen=clamp((1-dot(n,eye))*1.04f);
 float lip=sq(sheen)*(.24f+.76f*sky);
 float side=light.edgelight*step(.15f,.82f,n.x);
 float soft=light.visibility*step(-.27f,.55f,-n.x+.76f*n.y);
 V warm(22,12,6),cold(32,41,48);
 if(cloth){
  float trans=.47f+.53f*room;
  pigment*=.91f+.16f*room;
  pigment+=cold*((.028f+.21f*lip+.14f*back)*trans);
  pigment+=warm*(ardour*light.bounce*.19f);
  if(m.type==ensign||m.type==bunting)pigment*=1.18f;
 }else{
  float lacquer=m.type==brass||m.type==rail||m.type==filigree?.92f:
               m.type==cord?.49f:m.type==rope?.71f:m.type==decking?.24f:.46f;
  pigment*=.55f+.49f*room;
  pigment+=warm*((.27f+.14f*room)*ardour*light.bounce*.57f);
  pigment+=cold*((.14f+.23f*soft+.09f*side)*lip*lacquer*room);
  float softSpec=.72f*bell((r.y-.89f)*7.2f)*step(.21f,-.76f,r.x);
  softSpec+=.46f*bell((r.y-.52f)*6.2f)*step(-.21f,.66f,-r.z);
  softSpec+=.71f*bell((r.y-.54f)*8.8f)*back*light.edgelight;
  pigment+=V(90,92,91)*(softSpec*lacquer*(.31f+.69f*room)*(.61f+.48f*trim));
 }
 return capped(pigment,310);
}
