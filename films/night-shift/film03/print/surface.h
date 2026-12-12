#pragma once
#include "motion.h"
namespace edition::wood {
// Two physical sources of texture. A cherry board supplies the bands of
// end grain. Kozo fibres catch the colour on a different, much smaller scale.
struct Field{
 static constexpr int S=256;
 float grid[(S+1)*(S+1)];
 Field(){Dice r(3863742);for(int y=0;y<S;y++)for(int x=0;x<S;x++)grid[y*(S+1)+x]=r(-1,1);
  for(int y=0;y<S;y++)grid[y*(S+1)+S]=grid[y*(S+1)];
  for(int x=0;x<=S;x++)grid[S*(S+1)+x]=grid[x];}
 inline float operator()(float x,float y)const{
  int ix=(int)std::floor(x),iy=(int)std::floor(y);
  float a=x-ix,b=y-iy;
  const float*p=grid+(iy&255)*(S+1)+(ix&255);
  float lo=p[0]+a*(p[1]-p[0]),hi=p[S+1]+a*(p[S+2]-p[S+1]);return lo+(hi-lo)*b;
 }
};
inline const Field& value(){static const Field fields;return fields;}
inline float sat(float z){return std::min(1.f,std::max(0.f,z));}
inline Byte byte(float n){return (Byte)std::clamp((int)(n+.5f),0,255);}
inline float sat2(float z){float p=sat(z);return p*p*(3-2*p);}
inline void sealmark(Ctx c,double x=1650,double y=1050,double size=84){
 push(c);shift(c,x,y);scale(c,size/84.,size/84.);CGContextRotateCTM(c,-.035);
 Ink red=0xb83223,white=0xf7e4c0;
 fill(c,red,.95);M(c,-42,-39);Q(c,-42,-43,-35,-42);L(c,39,-42);Q(c,42,-42,42,-38);L(c,41,40);Q(c,41,42,36,42);L(c,-40,41);Q(c,-43,41,-42,36);solid(c);
 pen(c,white,2.9,.95);M(c,-36,-35);L(c,36,-36);L(c,36,35);L(c,-36,36);close(c);line(c);
 // Two continuous cuts turn round the heads of a pair of birds.
 pen(c,white,4.4,.97);CGContextSetLineCap(c,kCGLineCapRound);
 for(int j=-1;j<=1;j+=2){
  push(c);scale(c,j,1);
  M(c,29,0);L(c,29,-28);L(c,11,-28);
  Q(c,4,-28,5,-21);Q(c,5,-16,11,-16);L(c,18,-16);Q(c,23,-16,22,-9);
  L(c,22,4);Q(c,22,12,14,12);L(c,5,12);L(c,5,4);L(c,12,4);L(c,12,-5);L(c,3,-5);line(c);
  M(c,29,8);L(c,29,29);L(c,3,29);L(c,3,21);L(c,21,21);line(c);
  pop(c);
 }
 Dice r(9184);
 for(int i=0;i<110;i++){
  double a=r(-42,42),b=r(-42,42);
  fill(c,i%3?red:white,r(.3,.7));dot(c,a,b,r(.09,.67),r(.19,1.75));
 }
 pop(c);
}
inline void strands(Ctx c,const View& v){
 push(c);v.project(c);Dice r(20820);
 for(int j=0;j<3;j++){
  fill(c,j?0xffebc9:0x64462d,j==0?.073:.12);
  for(int i=0;i<1870;i++){
   double x=r(-420,2250),y=r(-500,1590);
   Pt a={x,y};double slope=r(-.74,.74)+(j==1?1.34:.0);
   Pt b=a+polar(slope,r(2.5,24));
   cut(c,a,b,r(.2,.99),r(-1.65,1.65));
   if(i%83==82)solid(c);
  }
  solid(c);
 }
 pop(c);
}
inline Pixels surface(const Layer& plate,const View& v){
 const int w=plate.w,h=plate.h;const Byte* pixels=plate.px.data();
 Pixels out(w*h*3);
 const Field& n=value();
 // A stable world-space paper field lets the lens descend into the fibres.
 double zoom=v.z;
 Pt orig=v.inv({900./w,600./h}),vx=v.inv({2700./w,600./h})-orig,vy=v.inv({900./w,1800./h})-orig;
 float s=float(w/1800.*zoom),crisp=std::min(1.f,s*.92f);
 for(int j=0;j<h;++j){
  Byte* dst=out.data()+j*w*3;
  Pt p0=orig+vy*j;
  for(int i=0;i<w;++i){
   float x=float(p0.x+i*vx.x),y=float(p0.y+i*vx.y);
   float cloth=n(x*.134f,y*.167f);
   float hair=n(x*.59f+11,y*.667f+31);
   float wet=n(x*.034f+18,y*.042f);
   float bloom=n(x*.0119f,y*.0126f+75);
   float thread=n(.177f*x+.034f*y,.745f*y+.023f*x);
   float board=y+11.8f*n(x*.0041f+5,y*.0049f)+3.1f*n(.0125f*x,y*.008f+21)+.35f*cloth;
   float ring=n(x*.0038f,board*.125f);
   float rings=n(x*.012f+99,board*.43f+4.8f*ring);
   float grain=n(x*.057f+19,board*.698f+ring);
   float pigment=ring*.34f+rings*.65f+grain*.44f;
   float gr=stir((j*w+i)*131u+2973u)*4.65661287e-10f-1.f;
   float mottling=5.6f*wet+3.25f*bloom+6.2f*cloth+crisp*(4.9f*hair+3.9f*thread)+gr*4.7f;
   float deformation=s*std::min(1.f,.54f+.84f/s);
   float dx=deformation*(.77f*cloth+.55f*wet+.53f*bloom+.64f*hair)+.186f*gr;
   float dy=deformation*(.41f*grain+.38f*thread+1.11f*n(x*.125f+81,y*.16f+22)+.58f*n(x*.018f+47,y*.053f))+.18f*gr;
   float u=std::min(float(w)-1.0001f,std::max(.0001f,i+dx)),z=std::min(float(h)-1.0001f,std::max(.0001f,j+dy));
   int a=std::min(w-2,(int)u),b=std::min(h-2,(int)z);float fx=u-a,fy=z-b;
   const Byte* q=pixels+4*(b*w+a);
   auto sample=[&](int k){
    float top=q[k]+(q[4+k]-int(q[k]))*fx,bot=q[w*4+k]+(q[w*4+4+k]-int(q[w*4+k]))*fx;
    return top+(bot-top)*fy;
   };
   float R=sample(0),G=sample(1),B=sample(2);
   float density=sat((250-G)*.0079f+std::abs(B-R)*.0021f);
   float tooth=std::min(1.f,crisp+.19f);
   float skip=hair+.64f*thread+.45f*cloth+.23f*gr+.53f*grain;
   float dry=sat((skip-1.17f)*1.24f)*tooth*(.39f+.05f*wet);
   float edge=0;
   if(a>1&&b>1&&a<w-3&&b<h-3){
    float neighbor=.25f*(q[-8+1]+q[9]+q[-8*w+1]+q[8*w+1]);
    edge=sat((neighbor-G-2)*.009f);
    R+=.074f*(q[4]-R);B+=.054f*(q[-2]-B);
   }
   float lifted=dry*(.24f+density*.76f);
   float field=(mottling*(.53f+.59f*density)+pigment*(2.2f+12.f*density))*(.98f-.24f*sat((80-G)*.025f));
   float press=.994f-.18f*edge-.033f*n(x*.0051f,y*.0052f+144)*density;
   R=R*press+lifted*(245-R)+field*1.05f+2.1f;
   G=G*press+lifted*(232-G)+field*.98f+.16f;
   B=B*press+lifted*(207-B)+field*.88f-.4f;
   dst[i*3]=byte(R);dst[i*3+1]=byte(G);dst[i*3+2]=byte(B);
  }
 }
 return out;
}
}
