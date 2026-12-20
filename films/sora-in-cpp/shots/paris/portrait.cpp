#include "eyes.h"
#include "nasal.h"
#include "cartilage.h"
#include "beret.h"
#include "coiffure.h"
#include "fringe.h"
#include "nape.h"
#include "groom.h"
#include "whisker.h"
#include "guard.h"
#include "overlap.h"
#include "sideburn.h"
#include "jacket.h"
#include "spectacles.h"
#include "street.h"
#include "camera.h"
#include "studio.h"
struct Production {
 Model head,body,frames,muzzle;
 Canvas image;
 camera::Finish film;
 int shutter;
 studio::LivePortrait actor;
 Production(int width,int quality=2,float light=1):image(width*(quality>=2?2:1)),film(width,width*9/16),shutter(quality>=3?3:1),actor(light){
  face::head(head);
  face::nasal(head);face::ear(head);
  face::brows(head);groom::beard(head);groom::silver(head);groom::chinLocks(head);groom::jawWires(head);groom::chinSpray(head);groom::sideburn(head);
  groom::moustache(muzzle);groom::lipSilver(muzzle);groom::overhang(muzzle);groom::lipLocks(muzzle);groom::lipWires(muzzle);groom::lipEdge(muzzle);groom::lipReturn(muzzle);
  size_t first=head.hairs.size();
  bonnet::hair(head);bonnet::guard(head);bonnet::recut(head,first);
  bonnet::feltCap(head);
  suit::build(body);
  actor.bind(head,muzzle);
 }
 void instant(const Action&a,bool centerLit=false){
  image.reset();
  frames.sheets.clear();
  spectacles::build(frames,a);
  Model eyes;
  face::Eye(false,a).build(eyes);face::Eye(true,a).build(eyes);
  Model lip;
  face::oral(lip,a);
  actor.animate(a,head,muzzle,frames,eyes,lip,centerLit);
  cafe::paint(image,a);
  suit::paint(image,body,a);
  image.paint(actor.actor,a,true);
  face::finishLip(lip,image,a);
  image.paint(lip,a,true);
  image.paint(actor.upper,a,true);
  image.paint(eyes,a,true);
  spectacles::lenses(image,a);
  spectacles::coating(image,frames,a);
 }
 void expose(int f,float rehearsal,bool reuseLight=true){
  Action middle(f,rehearsal);
  instant(middle);
  if(shutter==1)film.expose(image,1,true);
  else {
   film.expose(image,.46f,true);
   for(float offset:{-.123f,.123f}){
    instant(Action(std::clamp(f+offset,0.f,599.f),rehearsal),reuseLight);
    film.expose(image,.27f,false);
   }
  }
  film.finish(middle);
 }
};
int main(int argc,char**argv){
 int first=argc>1?std::atoi(argv[1]):315;
 int count=argc>2?std::atoi(argv[2]):150;
 int width=argc>3?std::atoi(argv[3]):1920;
 float offset=argc>4?std::atof(argv[4]):0;
 int quality=argc>5?std::atoi(argv[5]):2;
 if(quality<1||quality>3||first<0||first>=600||count<1||count>150||count>600-first||width<160||width>1920||width%32){
  fprintf(stderr,"usage: portrait [first 0..599] [count 1..150] [width 160..1920 in steps of 32] [extra yaw, degrees] [quality 1..3]\n");return 2;
 }
 using clock=std::chrono::steady_clock;
 auto start=clock::now();
 Production shot(width,quality);
 auto loaded=clock::now();
 fprintf(stderr,"Model build %.3f s. Output %dx%d RGB24, frames %d..%d.\n",std::chrono::duration<double>(loaded-start).count(),width,shot.film.h,first,first+count-1);
 for(int k=0;k<count;k++){
  shot.expose(first+k,offset);
  auto&pixels=shot.film.bytes;
  if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())return 3;
  if(!((k+1)%15)||k==count-1){
   double sec=std::chrono::duration<double>(clock::now()-loaded).count();
   fprintf(stderr,"Frame %d, %d of %d, %.3f s per frame\n",first+k,k+1,count,sec/(k+1));
  }
 }
 return fflush(stdout)?4:0;
}
