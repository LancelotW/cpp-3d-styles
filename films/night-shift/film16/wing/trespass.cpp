// The Trespasser. Lead type cut for a very high building.
// The tops of each slab are open to the light. The descender of the
// last R is the only line allowed to extend beyond the sky grid.
#include "../../common/type.h"
#include <array>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <cmath>
#include <cstdint>
#include <cstdlib>
using std::vector;using std::min;using std::max;using std::clamp;
using U=std::uint32_t;using B=unsigned char;
float h(U a){a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;return ((a>>16)^a)*(1.f/4294967296.f);}
float mix(float a,float b,float f){return a+f*(b-a);}
float fader(float a,float b,float x){x=clamp((x-a)/(b-a),0.f,1.f);return x*x*(3.f-2.f*x);}
float fiber(float x,float y,int s){
 int a=floorf(x),b=floorf(y);x-=a;y-=b;U id=a*5437u+b*480541u+s;
 return mix(mix(h(id),h(id+5437u),x),mix(h(id+480541),h(id+485978),x),y)-.5f;
}
struct Head{
 static constexpr float sample=4.0f;
 static constexpr int W=3968,H=544;
 float sz=0;
 vector<B> a;CGContextRef g;
 Head():a(W*H){
  CGColorSpaceRef grey=CGColorSpaceCreateDeviceGray();
  g=CGBitmapContextCreate(a.data(),W,H,8,W,grey,kCGImageAlphaNone);
  CGColorSpaceRelease(grey);CGContextTranslateCTM(g,16.f,H-48.f);
  CGContextScaleCTM(g,sample,-sample);CGContextSetGrayFillColor(g,1,1);
  CGContextSetGrayStrokeColor(g,1,1);CGContextSetLineJoin(g,kCGLineJoinRound);
  CGContextSetLineCap(g,kCGLineCapRound);
  int n=0;
  auto word=[&](const char*str,float r){
   for(const char*q=str;*q;q++){
    if(*q=='A' && q>str && q[-1]=='P')sz-=14.73f*r;
    CGContextSaveGState(g);
    float x=h(n*455+72)-.5f,y=h(n*1046+6)-.5f;
    CGContextTranslateCTM(g,sz,99-99*r+y*.515f);
    CGContextConcatCTM(g,CGAffineTransformMake(r,0,-.0022f+r*.0071f*x,r*(1.f+.007f*y),0,0));
    float w=letter(*q,*(q+1)==0);
    CGContextRestoreGState(g);sz+=(w+10.f+1.26f*x)*r;n++;
   }
  };
  word("THE",.60f);sz+=24.5f;word("TRESPASSER",1.f);sz-=10;
  CGContextRelease(g);
 }
 void start(float x,float y){CGContextMoveToPoint(g,x,y);}
 void line(float x,float y){CGContextAddLineToPoint(g,x,y);}
 void c(float a,float b,float x,float y,float u,float v){CGContextAddCurveToPoint(g,a,b,x,y,u,v);}
 void fill(){CGContextClosePath(g);CGContextFillPath(g);}
 void stroke(float k){CGContextSetLineWidth(g,k);CGContextStrokePath(g);}
 void rule(float a,float b,float x,float y,float k=2.1f){start(a,b);line(x,y);stroke(k);}
 void block(float a,float b,float x,float y){CGContextFillRect(g,CGRectMake(a,b,x-a,y-b));}
 void upright(float x){
  start(x,1);line(x+12.6f,1);line(x+12.2f,99);line(x+.55f,99);fill();
  rule(x-6,1,x+18.7f,1,2.07);
  rule(x-6,98,x+19.3f,98,2.11);
  rule(x+16.21f,.8f,x+16.05f,97.9f,1.24f);
 }
 void ball(float x,float y,float r){CGContextFillEllipseInRect(g,CGRectMake(x-r,y-r,2*r,2*r));}
 float letter(char q,bool last){
  switch(q){
   case 'T':
    upright(25);rule(1.5,1,62.75,1,2.6f);
    start(.8,24);line(1,.3);line(12.8,.3);c(6,4.9,4.7,10.92,2.8,24);fill();
    start(63,24);line(62.4,.3);line(50.5,.3);c(57.2,4.7,58.1,11.5,61,24);fill();
    return 63.f;
   case 'H':
    upright(7.01);upright(47.4);rule(20.,46.8,48,46.3,2.57);return 67.72f;
   case 'E':
    upright(6.2);rule(11,1,55.4,1);rule(14,98.2,55.4,98.2);
    start(55.4,23.8);line(55.4,-.02);line(39,-.02);c(51,5.36,51,9.2,53.6,23.8);fill();
    start(56.41,74.5);line(55,99);line(38,99);c(47,96,52.5,90.2,54.45,74.5);fill();
    rule(15,48,39.6,48,2.51);rule(40.24,34.9,40.24,61.55,2.08);
    start(31.6,48);c(38.42,45.1,38.3,40.6,39.5,36);line(40.24,36);line(40.24,60);c(38.1,53.56,37.26,49.79,31.6,48);fill();
    return 56.7f;
   case 'S':
    start(49,2);line(50.3,28.6);line(48.5,28.6);c(45.5,15,39.2,1.7,24.8,1.7);
    c(14.1,1.7,7.1,9.1,7.1,18.23);c(7.1,28.6,18.6,34.29,30.5,41.1);
    c(47.1,50.3,54,57.9,54.3,71.5);c(54.3,89.5,42,100.36,27.53,100.36);
    c(18.85,100.36,13.3,94.2,8.6,94.2);c(6.95,94.21,5.8,95.85,3.8,99.28);
    line(2.69,99.28);line(1.1,67.5);line(3.28,67.5);
    c(6.7,86.3,15,98.15,28.9,98.15);c(41.79,98.15,48.77,90.71,48.13,79.4);
    c(47.35,67.37,35.4,62.6,20.2,53.8);c(7.31,46.01,.43,38.4,.33,26.23);
    c(.1,10.32,10.97,-.78,25,-.78);c(33,-.78,38.45,3.67,42.28,4.08);line(47.37,.24);line(48.8,.24);fill();
    start(.68,39.36);c(6.41,56.47,38.8,60.31,42.8,76.56);stroke(1.37);
    ball(39.9,87.91,2.23);
    return 55.36f;
   case 'P':
   case 'R':
    upright(6.6);rule(10.1,1.,27.,1.);
    start(25.49,.07);c(48.2,.07,60.27,6.51,60.27,22.78);
    c(60.27,42.94,47.47,48.06,25.29,48.1);line(17.19,48.12);line(17.19,45.92);line(26.8,45.94);
    c(41.94,45.94,46.1,37,46.1,23.57);c(46.1,9.56,40.52,2.14,26.95,2.14);fill();
    if(q=='P')return 56.87f;
    start(21,45.95);c(52.5,46.4,51.3,62.1,55.91,82.7);
    if(last){c(59.5,97.2,62.39,103.2,77.7,99.05);line(78.03,100.72);c(57.1,110.7,46.6,98.4,43.51,84.74);}
    else{c(59,98.04,59.9,98.4,65.3,96.65);line(65.7,98.61);c(53.2,104,46.6,98.4,43.51,84.74);}
    c(38.81,66.4,41.45,50.3,21,48.1);fill();
    start(33.9,54.1);c(41.3,62.15,35.65,81.02,46,94.5);stroke(1.18f);
    return 65.5f;
   case 'A':
    rule(6.32,97.65,31.1,-.64,2.96);rule(.85,98,17.53,98);
    rule(16.06,61.24,43.1,61.12,2.24f);
    start(29.91,-.17);line(34.38,-.17);line(60.63,98);line(47.3,98);line(25.93,15.83);fill();
    rule(42.3,98.,66.2,98.);rule(25.15,28.87,42.94,97.49,1.29);
    return 66.4f;
   default:return 0;
  }
 }
 float at(float x,float y)const{
  float u=16+sample*x,v=48+sample*y;
  if(u<0||v<0||u>=W-1||v>=H-1)return 0;
  int l=(int)u,k=(int)v;u-=l;v-=k;
  const B*p=a.data()+k*W+l;return mix(mix(p[0],p[1],u),mix(p[W],p[W+1],u),v)/255.f;
 }
};
struct Type{
 Head mast;
 Letterpress legend{"On 7 August 1974, Philippe Petit crossed eight times.","Baskerville-Italic",132,.012f};
 void expose(vector<B>&buf,int w,int hgt,float t){
  const float sc=w*.448f/mast.sz;
  const float g=.4165f*w;
  float w0=.278f*w,y0=hgt*.095f;
  for(int j=(int)(y0-.013f*hgt);j<=int(.286f*hgt);j++)for(int i=(int)(.228f*w);i<=int(.79f*w);i++){
   float x=i+.5f,y=j+.5f,u=(x-w0)/sc,v=(y-y0)/sc;
   float e=fiber(3.44f*u,3.21f*v,834);
   float z=fiber(u*.23f,v*.24f,45);
   float wash=fiber(u*.032f,v*.05f,83);
   float gain=fader(.18f+wash*.32f,1.57f+wash*.42f,t);
   float b=fader(4.26f,5.47f,t);
   if(gain+b<.00001)continue;
   float m=0,n=0;
   float p=u+.43f*e+.21f*z,q=v+.47f*z+.07f*wash+.18f*e;
   for(int k=0;k<9;k++){
    float a=(k%3-1)*.338f,d=(k/3-1)*.338f;
    m+=mast.at(p+a/sc,q+d/sc);
    n+=legend.mask(x-w*.5f+a,y-.253f*hgt+d,g);
   }
   n/=9;m/=9;
   float c=mast.at(p-1.72f,q-.85f);
   float red=gain*.29f*c*(1-m);
   float l=clamp((gain*m+.954f*b*n)*(.945f+.093f*e+.087f*z+.011f*wash),0.f,1.f);
   if(l+red<.001f)continue;
   B*o=&buf[(i+j*w)*3];
   float silk=.9f+e*.14f+z*.075f;
   std::array<float,3> inks={13.f,24.f,38.f};
   for(int k=0;k<3;k++){
    float p=mix(o[k],k==0?163.f:53.f,red);
    float pigment=inks[k]*silk+o[k]*.024f;p=mix(p,pigment,l);
    o[k]=static_cast<B>(clamp(int(p+.5f),0,255));
   }
  }
 }
};
int main(int argc,char**argv){
 if(argc!=7||std::string(argv[1])!="air")return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[5]),n=atoi(argv[6]);
 std::vector<B>buf(w*h*3);
 Type type;
 for(int k=start;k<start+n;k++){
  if(fread(buf.data(),1,buf.size(),stdin)!=buf.size())return 3;
  type.expose(buf,w,h,(k+.5f)/24);
  if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())return 4;
 }
}
