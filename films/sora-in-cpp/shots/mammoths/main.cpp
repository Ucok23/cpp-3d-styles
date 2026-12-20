#include "compose.h"
void write(const Image& im,int size) {
  vector<RGB> row(W/size);
  for(int y=0;y<H;y+=size){
    for(int x=0;x<W;x+=size) {
      V sum=0;
      for(int j=0;j<size;j++)for(int i=0;i<size;i++)sum+=im(x+i,y+j);
      row[x/size]=RGB(sum/(size*size));
    }
    if(fwrite(row.data(),sizeof(RGB),row.size(),stdout)!=row.size())std::exit(1);
  }
}
int main(int argc,char **argv){
 const int first=argc>1?atoi(argv[1]):150,count=argc>2?atoi(argv[2]):150;
 const int aa=argc>3?atoi(argv[3]):2,stride=argc>4?atoi(argv[4]):1;
 const int size=argc>5?atoi(argv[5]):1;
 const int temporal=argc>6?atoi(argv[6]):1;
 if(first<150||first>299||count<1||count>150||stride<1||stride>150||first+(count-1)*stride>299||
    aa<1||aa>3||size<1||W%size||H%size||(temporal!=1&&temporal!=3)){
   fprintf(stderr,"Expected a range inside source frames 150 through 299, one to three spatial samples per axis, a size divisor and one or three moments.\n");
   return 2;
 }
 Timer all;
 Renderer renderer(aa);
 for(int n=0;n<count;n++){
   int f=first+n*stride;Timer lap;
   renderer.filmFrame(f,temporal);write(renderer.canvas,size);
   if(n%10==0||n+1==count)fprintf(stderr,"Frame %3d (%d/%d), %.3fs, %.1fs cumulative\n",f,n+1,count,lap.elapsed(),all.elapsed());
 }
 return 0;
}
