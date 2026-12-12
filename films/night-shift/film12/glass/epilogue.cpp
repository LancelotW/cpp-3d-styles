// Engraved plate with an escaping drop of seawater. All lengths in mm.
#include "../../common/type.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include <array>
using namespace std;
using B=unsigned char;
using U=uint32_t;
struct C{
 float r,g,b;
 C operator*(float q)const{return {q*r,q*g,q*b};}
 C operator*(C v)const{return {r*v.r,g*v.g,b*v.b};}
 C operator+(C v)const{return {r+v.r,g+v.g,b+v.b};}
 C operator-(C v)const{return {r-v.r,g-v.g,b-v.b};}
};
float sat(float x){return clamp(x,0.f,1.f);}
float ss(float l,float r,float x){float t=sat((x-l)/(r-l));return t*t*(3.f-2.f*t);}
float hump(float a,float w){a/=w;return expf(-a*a);}
float bell(float x,float a,float w){return hump(x-a,w);}
float sq(float x){return x*x;}
template<class T> T ler(T a,T b,float t){return a+(b-a)*t;}
U mixHash(U x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);}
float r(U x){return (mixHash(x)>>8)*(1.f/16777216.f);}
float noise(float x,float y){
 float a=floorf(x),b=floorf(y);U l=U(int(a))*92837111u+U(int(b))*34343123u;
 float s=x-a,t=y-b;s*=s*(3-2*s);t*=t*(3-2*t);
 return ler(ler(r(l),r(l+92837111u),s),ler(r(l+34343123u),r(l+92837111u+34343123u),s),t);
}
float length(float a,float b){return sqrtf(a*a+b*b);}
float wall(float a,float b,float w,float h,float corner){
 a=abs(a)-w+corner;b=abs(b)-h+corner;
 return min(max(a,b),0.f)+length(max(a,0.f),max(b,0.f))-corner;
}
struct Negative{
 // Main type punched into the face by a shaped burin.
 static constexpr int W=2880,H=800;
 vector<B> ink;
 Negative():ink(W*H,0){
  auto cs=CGColorSpaceCreateDeviceGray();auto cg=CGBitmapContextCreate(ink.data(),W,H,8,W,cs,kCGImageAlphaNone);CGColorSpaceRelease(cs);
  auto font=CTFontCreateWithName(CFSTR("Baskerville-Italic"),44,nullptr);
  const void *k[]={kCTFontAttributeName,kCTForegroundColorFromContextAttributeName};const void *v[]={font,kCFBooleanTrue};
  auto attr=CFDictionaryCreate(nullptr,k,v,2,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
  auto str=CFAttributedStringCreate(nullptr,CFSTR("Fetch"),attr);auto line=CTLineCreateWithAttributedString(str);
  double span=CTLineGetTypographicBounds(line,nullptr,nullptr,nullptr);
  CGContextTranslateCTM(cg,W*.5,H*.5);CGContextScaleCTM(cg,16.,16.);
  CGContextSetShouldSmoothFonts(cg,false);CGContextSetGrayFillColor(cg,1,1);
  CGContextSetTextPosition(cg,-span/2.,-14.75);CTLineDraw(line,cg);
  CFRelease(line);CFRelease(str);CFRelease(attr);CFRelease(font);CGContextRelease(cg);
 }
 float cut(float x,float y)const{
  float u=x*16+W*.5f,v=y*16+H*.5f;if(u<0.f||v<0.f||u>=W-1||v>=H-1)return 0.f;
  int i=int(u),j=int(v);u-=i;v-=j;
  auto *p=&ink[j*W+i];
  return ((1-u)*((1-v)*p[0]+v*p[W])+u*((1-v)*p[1]+v*p[W+1]))*(1.f/255.f);
 }
 float stamp(float x,float y)const{
  if(abs(x)>80||abs(y)>24)return 0;
  return cut(x,y)*.58f+.105f*(cut(x+.084,y+.049)+cut(x-.084,y-.049)+cut(x-.047,y+.094)+cut(x+.047,y-.094));
 }
};
struct Plate{
 const Negative &fn;float t,cam,day;
 C wallPaint(float x,float y,float d){
  float relief=2*noise(.27*x,.34*y)+noise(x*1.73,y*1.7)+noise(5.8*x,5.9*y);
  float groundShadow=ss(20,2,d), prattle=ss(32.f,6.f,wall(x-3.7f,y-8.7f,159,41,2.6));
  float sun=ss(-21,13,x-y*.37f+34+day*92);
  C c={29,58,46};
  c=c+C{21,32,23}*sun;
  c=c*((.92f+.064f*relief)*(1-.41f*prattle-.25f*groundShadow));
  // The fall of the shadow under the gallery's carved moulding.
  float scallop=12.f*cosf(x*.045f)+5*cosf(x*.124f)+2*cosf(x*.183f);
  float upper=ss(-33,-89,y+scallop);
  return c*(1-.78f*upper);
 }
 C alloy(float x,float y,float nx,float ny,float nz,float fog,float brush,float oxidation){
  // Reflections in long streaks. Warm museum, doorway, glazing and
  // windows at right angles to the brushing. The key passes across them.
  float u=(x+cam)*.0049f+2*nx*nz+brush*.028f;
  float v=y*.0074f+.3f*u+2*ny*nz+brush*.042f;
  float line=u*.84f+v*.415f;
  float side=ss(-1,-.22,u)*ss(1.4,.22,u);
  float low=ss(-.14,.12,v-.14f*u);
  float base=(.79f+.246f*side-.11f*low+.115f*v)*(.96f-.12f*oxidation)+fog*.084f;
  float win=bell(line,-.525f,.235f)+.73f*bell(line,.47f,.39f);
  float door=ss(.19,.08,abs(line-.79f));
  float top=bell(v+.102f*u,-.42f,.135f);
  C c=C{152,97,42}*base +C{43,31,14}*win +C{19,23,19}*top -C{41,29,17}*door;
  float e=line+.94f-day*1.91f;
  float mirror=ss(.32f,.052f,abs(e))*.38f+.44f*hump(e,.498f);
  mirror+=.23f*hump(e-.12f,.047f)+.31f*hump(e+.31f,.121f);
  mirror*=.52f+.56f*ss(-.47f,.4f,v);
  float env=21*hump(e-.113f,.023f)*ss(.35f,.63f,abs(ny)) + 1.18f*hump(ny+.4f,.18f)*hump(nx+.32f,.73f);
  c=c+C{99,94,81}*(mirror+.8f*env)+C{31,31,25}*brush;
  return c;
 }
 C metal(float a,float b){
  float d=wall(a,b,159,41,2.60f);
  C bg=wallPaint(a,b,d);if(d>.12)return bg;
  auto z=ss(-3.42f,-.12f,d);float fold=abs(a)-159.f-abs(b)+41.f;
  float tx=ss(-.6,.6,fold),nx=copysignf(z*.735f*tx,a),ny=copysignf(z*.738f*(1.f-tx),b);
  float pitch=noise(.18f*a,.18f*b);
  float scuff=noise(.056f*a,.117f*b+8.f);
  float fine=noise(a*1.5,b*1.5);
  float grain=noise(a*6.3f,b*6.5f)-.5f;
  float y=b+.022f*(pitch-.5f)+.06f*sin(a*.012f)+a*.00181f;
  float stripes=(noise(a*.055f,y*6.57f)-.5f)+.62f*(noise(.0054f*a,1.93f*y)-.5f)+.84f*grain;
  float scrape=noise(a*.094f,b*11.71f)-.50f;
  float tarnish=ss(.46f,.93f,.40f*scuff+.32f*pitch+.20f*fine+.12f*noise(.026f*a,.033f*b));
  float pit=ss(.78f,.94f,(.46f*noise(a*3.27,b*3.21)+.54f*noise(a*.4,b*.4)));
  float wear=ss(-5.4f,-2.f,d);
  nx+=.028f*grain+.019f*(fine-.5f)+.008f*stripes;
  ny+=.08f*stripes+.014f*scrape+.013f*(scuff-.5f);
  float screwX=a-copysignf(146.f,a),screwY=b-copysignf(28.f,b);
  float screw=length(screwX,screwY);
  float groove=0.;
  if(screw<4.65f){
   float sign=a*b<0?1.f:-1.f;
   float angle=(a<0?.48f:.96f)*sign;
   float w=screwX*sinf(angle)+screwY*cosf(angle);
   groove=ss(.535f,.27f,abs(w))*ss(4.32f,3.3f,screw);
   nx=nx*.22f+screwX*.181f;
   ny=ny*.22f+screwY*.181f-.65f*ss(.7f,.35f,abs(w-.425f))*ss(4.1f,3.8f,screw);
  }
  float nz=sqrtf(1-sat(nx*nx+ny*ny));
  C c=alloy(a,b,nx,ny,nz,scuff, .39f*stripes+scrape*.09f,tarnish);
  c=c*(1-.087f*tarnish-.33f*pit-.13f*wear+.085f*grain-.3f*ss(.94f,.99f,z));
  // Glazed patina pooled in scratches in the lower edge.
  float scratch=ss(.913f,.961f,noise(.016f*a+17.f,19.35f*y+.3f*sinf(a*.05f)))*ss(-.25,.25,scuff);
  c=c+C{39,33,22}*scratch-C{19,13,7}*tarnish;
  float rim=hump(d+2.76f,.086f)+.56f*hump(d+1.81f,.12f);
  c=c*(1-.49f*hump(d+3.24f,.173f)-.79f*groove-.80f*hump(screw-4.4f,.29f)-.36f*hump(screw-4.89f,.18f));
  c=c+C{106,89,54}*(rim+ .58f*hump(screw-3.735f,.337f));
  if(abs(a)<74&&abs(b)<23){
   float mask=fn.stamp(a,b);
   float body=max(mask,.78f*fn.cut(a-.051f,b-.067f));
   float edge=fn.stamp(a-.138f,b-.188f)-fn.stamp(a+.138f,b+.188f);
   float sheen=ss(0,1,edge)*(.60f+.33f*pitch+.13f*grain);
   c=ler(c,C{21,16,14}*(.85f+.19f*scuff+.37f*grain+.29f*tarnish),body);
   c=c*(1-.64f*ss(.1f,1,-edge))+C{163,143,103}*sheen;
  }
  return ler(c,bg,ss(-.077f,.1f,d));
 }
 C drop(float x,float y,C c){
  // A drop caught by the bottom chamfer, then released. Leaving a line of
  // darkened brass and tiny beads rather than a polished animated symbol.
  float travel=ss(.33,2.04,t),a=83.51f+travel*.98f,b=32.6f+travel*9.45f;
  float dt=max(0.f,t-2.87f);
  float v=ss(1.72,2.87,t);
  a+=.43f*v;b+=1.43f*v+dt*dt*4860;
  float u=x-a,w=y-b;
  if(abs(u)>8)return c;
  float film=ss(2.8f,.2f,abs(x-83.56f-.105f*(y-32.6f)))*ss(30,33,y)*ss(min(b,42.f)+.67f,min(b,42.f)-1.5f,y);
  c=c*(1-.174f*film);
  if(abs(w)>14)return c;
  float R=2.77f+.61f*travel;
  float ry=R*(1+.54f*v-.44f*ss(0,.083,dt));
  float r=length(u/R,w/ry);
  c=c*(1-.51f*hump(length((u-1.1f)/R,(w-2.04f)/ry),.83f));
  if(r>1.09)return c;
  float zu=sqrt(1-sat(r*r)),nx=u/R,ny=w/ry;
  C light=metal(a-1.65f*u,b-w*1.72f-1.35f);
  C water=ler(light,C{37,65,54},.19f);
  if(r>.69)water=ler(water,C{223,197,127},.44f*hump(r-.82f,.107f)*ss(-.32,.64,ny));
  water=water*(.435f+.58f*zu);
  water=water+C{244,236,211}*( 1.2f*hump((nx+.41f),.19f)*hump(ny+.52f,.12f)+ .56f*hump(nx-.39f,.23f)*hump(ny-.58f,.151f) );
  return ler(c,water,ss(1.05f,.96f,r));
 }
};
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[5]),count=atoi(argv[6]);
 vector<B>pix(3*W*H);Negative fn;
 for(int f=first;f<first+count;f++){
  float t=f/24.f,e=1-powf(1-f/96.f,2.35f);
  float span=355.f-85.f*e, off=4.5f-3.9f*e,inc=.031f-.026f*e;
  Plate plate{fn,t,10.0f-19.f*e,ss(-.8f,4.72f,t)};
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float x=(i+.5f-.5f*W)*span/W, y=(j+.5f-.5f*H)*span/W;
   float a=(x+y*inc)/(1.f+x*.00022f*(1.-e))+off,b=(y-x*inc)/(1.f+x*.00022f*(1.-e))-1.f-3.5f*(1.-e);
   C c=plate.drop(a,b,plate.metal(a,b));
   int k=(j*W+i)*3;
   pix[k]=clamp(int(c.r+.5f),0,255);pix[k+1]=clamp(int(c.g+.5f),0,255);pix[k+2]=clamp(int(c.b+.5f),0,255);
  }
  if(fwrite(pix.data(),1,pix.size(),stdout)!=pix.size())return 5;
 }
}
