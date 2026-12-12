// A six-screen poster photographed under a rostrum. A still piece of paper,
 // a moving weather of particles, and very small registration errors in the inks.
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;
using Byte=unsigned char;
float h(uint32_t i){
 i^=i>>16;i*=0x7feb352du;i^=i>>15;i*=0x846ca68bu;i^=i>>16;
 return i*(1.f/2147483648.f)-1;
}
float lerp1(float a,float b,float s){return a+(b-a)*s;}
float noise(float x,float y,uint32_t z){
 int xx=(int)floorf(x), yy=(int)floorf(y);
 float u=x-xx,v=y-yy;u=u*u*(3-2*u);v=v*v*(3-2*v);
 uint32_t i=z+xx*179u+yy*17803u;
 return lerp1(lerp1(h(i),h(i+179),u),lerp1(h(i+17803),h(i+17982),u),v);
}
float tri(float t){return fabsf(t-floorf(t)-.5f)*2;}
struct Tooth{
 float dx,dy,shade,spots,rub,warp,mottle;
};
int main(int argc,char**argv){
 if(argc!=7)return 1;
 int W=atoi(argv[2]),H=atoi(argv[3]),total=atoi(argv[4]),a=atoi(argv[5]),n=atoi(argv[6]),N=W*H;
 string name=argv[1];
 bool type=(name=="event"||name=="hour"||name=="order");
 vector<Byte>in(3*N),out(3*N);
 vector<Tooth>paper(N);
 float scale=float(W)/2000;
 uint32_t seed=217;
 for(unsigned char q:name)seed=31u*seed+q;
 // Crossed webs, fibres and small variations in the absorption of the paper.
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int i=x+y*W;float X=x/scale,Y=y/scale;
  float base=h(i+seed);
  float u=noise(.005f*X,.009f*Y,50987)+.61f*noise(.028f*X,.043f*Y,73187)+.27f*noise(.136f*X,.116f*Y,10171);
  float v=noise(X*.13f,Y*.42f,39)+.71f*noise(X*.087f-Y*.056f,Y*.358f+X*.28f,2729);
  float fibres=noise(.054f*X+Y*.051f,.37f*Y-X*.01f,117);
  float blem=noise(.357f*X+Y*.168f,.328f*Y-X*.214f,7535);
  float roller=noise(X*.021f,Y*.002f,990);
  float shade=u*3.09f+v*2.87f+base*3.58f+fibres*1.64f+roller*2.43f;
  float micro=noise(.48f*X,.349f*Y,63870);
  float dots=tri(X*.1661f+Y*.055f)+tri(X*.055f-Y*.1661f);
  float speckle=(dots>1.645f?1.f:(dots-1.f)*.33f);
  float dx=v*.39f+micro*.31f+base*.22f+u*.33f;
  float dy=blem*.58f+micro*.284f+fibres*.28f+u*.32f;
  float rub=std::max(0.f,base*.63f+v*.38f+.23f*blem+.15f*fibres-.859f);
  paper[i]={dx,dy,shade,speckle,rub,roller,v};
 }
 for(int j=a;j<a+n;++j){
  if(fread(in.data(),1,in.size(),stdin)!=in.size())return 3;
  float slip=.067f*h(seed+j/3+937u),pad=.056f*h(seed+j/3+14u);
  auto fetch=[&](float X,float Y,int c){
    X=std::min(W-1.002f,std::max(0.f,X));Y=std::min(H-1.002f,std::max(0.f,Y));
    int x=int(X),y=int(Y);const Byte*z=&in[3*(x+W*y)+c];
    return lerp1(lerp1(z[0],z[3],X-x),lerp1(z[3*W],z[3*W+3],X-x),Y-y);
  };
  for(int y=0;y<H;y++){
   for(int x=0;x<W;x++){
    int i=x+y*W;
    Tooth&q=paper[i];
    float dr=(type?.73f:1.06f)*scale;
    float X=x+dr*(q.dx+slip),Y=y+dr*(q.dy+pad);
    float chrom=dr*(.73f+.36f*q.warp);
    float toned[3]={fetch(X+chrom,Y+.22f*chrom,0),fetch(X,Y,1),fetch(X-.34f*chrom,Y+.674f*chrom,2)};
    float grain=1.89f*h(i+seed+j*1999993u);
    float lum=toned[0]*.23f+toned[1]*.67f+toned[2]*.10f;
    float rosette=(q.spots-.064f)*(type?6.1f:8.2f)*(1.f-fabsf(lum-124.f)*.0064f);
    float base=(q.shade+grain+rosette)*(.59f+.43f*lum/255);
    float dirty=std::min(.78f,q.rub*1.59f);
    float C[3]={248.f,229.f,205.f};
    for(int k=0;k<3;k++){
       float c=toned[k],v=c+(C[k]-c)*dirty+base;
       v=std::max(1.f,std::min(253.f,v));out[3*i+k]=(Byte)(v+.5f);
    }
   }
  }
  if(fwrite(out.data(),1,out.size(),stdout)!=out.size())return 4;
 }
 return 0;
}
