#pragma once
// Daylight and a black flag, as seen in the moving liquid. Coordinates
// are in basin units. The rear sash sits on Z=-600, the rim of the second
// lamp runs from the left wall to the ceiling. Integrate the apparent area
// of these sources over a covariance ellipse in the reflected ray's plane.
 struct LightRay {V color;float exposure;};
 LightRay mirrorView(float x,float v,WaterLine water,V n,V r,float rough,float small,
                     float fire,float caustic,float far,const Waves& profile)const{
  // Short crossing wave packets. A capillary sheet rolls up the
  // larger ridges on the tail of the wake and scatters the contour
  // reflected by the smooth gravity wave. Only the mirror layer sees
  // these small (sub-millimetre) ripples.
  float sweep=step(4,8.7f,t);
  float right=step(269+66*sweep,442+28*sweep,x);
  float depth=v-.49f*water.h;
  struct Packet {float eddy,banks,tail,spray;};
  auto current=[&](float direction){
   float origin=x+direction*t;
   if(direction<0)origin+=10.f*(t-7.37f)*step(5.9f,6.69f,t)*step(9.6f,8.5f,t);
   float along=depth+(.14f+.07f*sweep)*origin+fire*3.76f+rough*.91f;
   float wake=.19f*origin-.012f*depth+fire*.85f+caustic*.65f;
   float train=.32f*along-.77f*t+caustic*1.41f;
   float swirl=waveNoise(.043f*origin+.014f*depth,.058f*depth-.013f*origin+.43f*t);
   float drift=waveNoise(.0051f*origin+.0021f*depth,.018f*along-.22f*t);
   float tail=waveNoise(.013f*origin+caustic*.52f,.067f*along+fire*.34f-.25f*t);
   float spray=.43f*sinf(train+.72f*swirl)+.28f*sinf(wake-1.93f*train+rough)+.16f*small;
   return Packet{swirl,drift,tail,spray};
  };
  Packet a=right<1?current(35.5f):Packet{};
  Packet b=right>0?current(-16.f):Packet{};
  float eddy=mix(a.eddy,b.eddy,right);
  float banks=mix(a.banks,b.banks,right);
  float tail=mix(a.tail,b.tail,right);
  float spray=mix(a.spray,b.spray,right);
  float crestTilt=.84f*banks+.21f*fire+.33f*caustic;
  float slip=step(.43f,.87f,n.y)*(.77f+.19f*step(68,128,v));
  float choppy=clamp(1.f-.91f*sweep+.43f*rough+.32f*caustic);
  V fine={.156f*eddy+.071f*rough+.055f*spray+.121f*tail,0,
          .083f*spray+.201f*tail+.11f*crestTilt+.023f*rough};
  float keep=.59f+.14f*choppy;
  n=unit(n+slip*(fine+V(0,(1.f-keep),0)));
  r=reflected(n);
  const float z=v/se, y=water.h, ndv=clamp(dot(n,eye));
  const float blocked=box.eclipse(x,v,r,caustic,rough,fire);
  const float roll=trackBand(x,v,far,profile,fire,caustic);
  const float contact=step(.01f,.77f,water.contact);
  const float front=step(163,303,v), left=step(263,82,x);
  const float churn=clamp(.55f+.26f*rough+.35f*fire+.29f*caustic+.19f*water.foam);
  // Dielectric reflection. Solve the two linear polarisations separately.
  const float eta=1.343f;
  float transmitted=sqrt(1.f-(1.f-sq(ndv))/sq(eta));
  float rs=sq((ndv-eta*transmitted)/(ndv+eta*transmitted));
  float rp=sq((transmitted-eta*ndv)/(transmitted+eta*ndv));
  float f=.5f*(rs+rp);
  // The sheet is much rougher along the swell than along the little folds
  // trailing off either side. Project its slope ellipse onto a pair of
  // tangent vectors. Reflection doubles the rotation about the cross crest.
  V tangent=unit(cross(n,V(.29f*caustic+.37f*rough-.15f*fire,0,1)));
  V bitangent=cross(n,tangent);
  float sigma=.015f+.023f*churn+.014f*step(153,30,v)+.023f*max(0.f,eddy);
  V da=(tangent*ndv+n*dot(eye,tangent))*(1.53f*sigma);
  V db=(bitangent*ndv+n*dot(eye,bitangent))*(2.27f*sigma);
  // Half-space tests through the water point and each luminous edge.
  // Evaluate widths in direction space to avoid poles near the horizon.
  auto edge=[&](V plane,float diffuser){
   float h=dot(r,plane);
   float w=sq(dot(da,plane))+sq(dot(db,plane))+sq(diffuser);
   float q=clamp(h/sqrt(2.51f*w+1e-7f),-1.f,1.f);
   return .5f+q*(.75f-.25f*q*q);
  };
  const float rz=1/(600+z);
  float lift=step(9.42f,10.76f,t);
  float pan=step(6.31f,7.67f,t)*step(10.03f,9.36f,t);
  float behind=step(176.f,81.f,v);
  float westWave=step(295,126,x)*step(.86f,2.7f,t)*step(6.8f,5.73f,t);
  float fading=step(13.55f,15.f,t);
  float lower=241+91*late+82*front+42*pan-31*left+428*blocked;
  lower+=55*caustic+23*rough+34*fire+41*westWave;
  lower+=71*pan*left+31.f*pan*behind-86*lift*behind;
  lower+=104*fading*behind+50*lift*step(305,430,x)-69*lift*left;
  float upper=821.f+98*fire-123*front+19*left-24*pan+37*lift;
  // The reflected opening follows a slow roll of the camera. A long
  // swell modulates it over a much greater scale than the small ripples.
  float lateral=step(6.15f,9.2f,t)*step(14.9f,12.35f,t);
  float sheared=waveNoise(.0061f*(x+phase)+.0043f*v,.0111f*v-.0023f*x-.28f*t);
  float slope=(.14f*pan+.18f*lift-.11f*left)*.72f;
  // Continuous shear of the amber wake. A single change in level can
  // roll together several small crests into one long silver reflection.
  float glide=slope*(x-241)-84*sheared-141*banks+54*eddy;
  lower-=51*fire+14*rough;
  float door=step(343,476,x)*step(92,41,v-.23f*(x-400));
  lower+=glide+(87*door+63*step(361,479,x))*lateral;
  upper+=glide-21*door;
  // An intervening long roller eclipses the lower part of the reflected sash.
  float horizon=(lower-y)*rz;
  auto crest=[&](const Ridge& w){
   float d=(v-w.v)/se;
   if(w.h>y+2 && d>6)horizon=max(horizon,min(1.12f,(w.h-y)/(d+9))*step(0,19,d));
  };
  crest(profile.wave); crest(profile.bank); crest(profile.surge); crest(profile.splash); crest(profile.counter);
  float bottom=edge({0,1,horizon},.018f),top=edge({0,-1,(y-upper)*rz},.043f);
  float west=edge({1,0,(-282-x)*rz},.047f),east=edge({-1,0,(x-765)*rz},.037f);
  float aperture=bottom*top*west*east;
  float mullion=r.x+(495-x)*rz*r.z;
  float seam=bell(mullion/.022f)*.55f+bell((mullion-.485f*r.z)/.033f)*.37f;
  float pane=aperture*(1-seam);
  // A narrow ribbon of satin along the sill provides a second, soft
  // lobe seen in cross-waves. The frame casts narrow moving shadows.
  float clean=step(.22f,.93f,banks+.29f*caustic+.21f*fire-.19f*eddy);
  float split=step(-.19f,.67f,rough+.27f*eddy+.56f*fire+.36f*sheared);
  float satin=edge({0,1,horizon-.16f},.095f)*edge({0,-1,horizon+.41f},.078f);
  satin*=west*east*clamp(.59f*clean+.77f*split);
  float crease=(.022f+.057f*clean)*bell((r.y+r.z*(horizon+.097f))/.17f);
  float scattered=(.4f+.6f*split)*crease+.063f*clean;
  float outside=step(.48f,-.31f,r.z);
  float frameShadow=step(.3f,.87f,-eddy+.31f*small)*step(.1f,.59f,-banks+.3f*caustic);
  pane*=1-frameShadow*.91f;
  // Soft gradation along the sky. A high narrow return illuminates only
  // the windward facet of a breaking wave and the backs of the crests.
  float roof=edge({0,.73f,1},.037f)*edge({0,1,-1.5f},.041f)
            *edge({1,.75f,0},.064f)*edge({-1,.54f,0},.047f);
  float flag=edge({-.41f,0,1},.058f)*edge({-.79f,-1,0},.067f)
            *edge({0,1,.14f},.042f)*edge({-.76f,0,-1},.038f);
  float grad=clamp(.66f+.66f*(r.y+.32f*r.x-.4f)+.24f*caustic+.17f*fire);
  float visibility=(.0009f+.9991f*roll*roll*roll)*(1-.73f*blocked)*(.004f+.996f*contact*contact);
  float day=pane*(12.f+24.f*grad)+roof*23.f+flag*26.f;
  // The shaded side of the room remains visible in the edge of the sash.
  // Its lower reflection is strongest in tangents behind the far rig.
  float linen=step(-.31f,.45f,eddy+.21f*tail+.33f*fire)*step(.07f,.53f,-r.z);
  float returnCard=step(-.71f,-.11f,r.x)*step(.76f,.11f,r.x)*step(.07f,.34f,r.y)*step(.93f,.58f,r.y);
  day+=(.065f+.41f*linen)*returnCard*(.46f+.54f*behind);
  day+=outside*(satin*(.17f+1.3f*clean)+scattered)*(1.-pane);
  float mask=2.f*ndv/(ndv+sqrt(sq(ndv)+sq(sigma)*(1.f-sq(ndv)))+.0001f);
  // Lost skylight in the lee of a crest and the reflected source
  // through short, moving ripples in front of the occluding silhouette.
  float wind=step(.27f,.93f,-sheared+.21f*rough+.33f*fire);
  float curl=step(.13f,.74f,-caustic+rough*.19f+small*.15f);
  float eclipse=wind*curl*(.55f+.49f*pan+.55f*lift);
  visibility*=1-clamp(eclipse);
  float spec=day*f*visibility*mask;
  float wall=step(.15f,.83f,crestTilt-.4f*tail)*step(.18f,.54f,-banks-eddy*.28f);
  spec*=1.f-.91f*wall;
  // Warm light travelling through the liquid falls off with path length.
  // The espresso body scatters at a much lower level than the sky.
  float path=(.87f+.44f*front+.41f*blocked+.19f*caustic)/transmitted;
  V absorb(expf(-.57f*path),expf(-1.27f*path),expf(-2.31f*path));
  V ground=box.ground(x,v,blocked,ndv,fire);
  V through=absorb*ground*ground*((1-f)*.000014f*(.33f+.46f*front+1.27f*(1-roll)));
  float bounce=(.00021f+.00074f*churn+.00024f*small)*(.66f+.34f*contact);
  V c=through+V(1,.86f,.74f)*bounce+V(.945f,.993f,1.027f)*spec;
  auto filmic=[](float u){
   return 290.f*sqrt(clamp((u*(2.23f*u+.14f))/(u*(1.98f*u+1.15f)+.15f),0.f,1.065f));
  };
  return {V(filmic(c.x),filmic(c.y),filmic(c.z)),clamp(spec*.57f)};
 }
