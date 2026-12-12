// Last cue. Letterpress, gilding and a field of slightly crumpled sweet paper.
#include "../../common/type.h"
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <vector>
using namespace std;
namespace {
float k(float x){return clamp(x,0.f,1.f);}
float q(float a){return a*a;}
float step(float lo,float hi,float x){float a=k((x-lo)/(hi-lo));return a*a*(3-2*a);}
float sm(float a,float b,float t){return a+(b-a)*t;}
float hash1(unsigned h){h^=h>>16;h*=0x7feb352d;h^=h>>15;h*=0x846ca68b;h^=h>>16;return h/2147483648.f-1.f;}
float n(float x,float y,uint32_t s=53){
 int i=(int)floorf(x),j=(int)floorf(y);x-=i;y-=j;
 float u=x*x*(3-2*x),v=y*y*(3-2*y);uint32_t d=s+i*0x23f7u+j*0x4175u;
 return sm(sm(hash1(d),hash1(d+0x23f7u),u),sm(hash1(d+0x4175u),hash1(d+0x4175u+0x23f7u),u),v);
}
float glint(float x,float w){return expf(-q(x/w));}
float film(float x,float y){
 float a=x*.013f+.012f*y;
 float r=x*.0034f-.0051f*y;
 float rough=n(x*.026f,y*.035f);
 float b=abs(n(x*.0035f,y*.0026f,113)+.135f*n(a,y*.005f,988));
 float twist=.34f*n(x*.008f+r,y*.004f-r)+.018f*rough;
 float holes=.18f*abs(n(a*.8f,r*2.95f)-twist)+.04f*abs(n(a*2.07f,r*6.9f)-twist);
 return b+twist+holes+rough*.0085f+.02f*n(x*.057f,y*.03f,85)+.005f*n(.16f*x,.24f*y,413);
}
struct Pixel{float pink,slip,base,dx,dy,ink,press,ix,iy,ss;};
}
int main(int argc,char **argv){
 if(argc!=7)return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[5]),count=atoi(argv[6]);
 Letterpress above("Concerto","SnellRoundhand-Bold",370,.025f),label("CELLOPHANE","Didot-Bold",300,.025f),mid("for","Baskerville-Italic",190,.062f);
 float scale=float(W)/1800;
 vector<unsigned char> buf(W*H*3);vector<Pixel>p(W*H);
 auto stamp=[&](float X,float Y){
  // Five delicate staves collapse into a single, rather guilty rest.
  float x=abs(X);
  float zz=step(750,475,x);
  float f=above.mask(X-3.f,Y+165.f,821,1.08f);
  f=max(f,mid.mask(X+8,Y+2,95.f));
  float arch=.000056f*X*X;
  f=max(f,label.mask(X,Y-135+arch,1230,1.187f));
  if(x>=96&&x<637){
    float a=std::min(1.f,(x-96)/541.f);
    float vt=Y+6+42*sinf(a*.94f)+14.f*sinf(3.141593f*a);
    float phase=1.f+1.25f*a;
    float j=vt/(6.4f*phase);
    float line=abs(j-roundf(j))*6.4f*phase;
    f=max(f,(1-step(.32f,1.79f,line))*step(2.78f,2.05f,abs(j))*step(637,620,x));
    f=max(f,step(6,4,hypotf((x-110)*.71f,vt)));
  }
  // Engraved rococo frame around the words.
  float R=hypotf(X*.53f,(Y+18.f));
  float angle=atan2f(Y+18.f,X*.53f);
  float z=R-411+2.92f*cosf(angle*84.f);
  float border=max(step(2.1f,.44f,abs(z)),step(1.45f,.26f,abs(R-395.f)));
  border=max(border,step(3.35f,1.9f,abs(R-427)));
  border=max(border,step(-.73f,.26f,cosf(angle*162))*step(2.72f,.97f,abs(R-420)));
  f=max(f,border*.925f);
  if(Y>228&&Y<353&&x<310){
    float xx=x/310.f;
    float o=Y-286+13.f*sinf(xx*3.14159f*2);
    float line=abs(o)-24.f*sinf(xx*3.14159f)*sinf(xx*3.14159f);
    float l=1-step(1.f,3.5f,abs(line));
    f=max(f,l*(1-xx*.6f));
    f=max(f,step(12,9,fabsf(X)*.81f+fabsf(Y-286)*.48f));
  }
  if(x>540&&x<704&&Y<-65&&Y>-267){
    float a1=abs(x-597.f),b1=abs(Y+162);
    f=max(f,1-step(53.f,56.f,a1*1.91f+b1*.76f+a1*b1*.11f));
  }
  return f;
 };
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float X=(i+.5f)/scale-900.f,Y=(j+.5f)/scale-540.f;
   float fibre=hash1(i+W*j+8937);
   float a=film(X,Y),b=film(X+2,Y),d=film(X,Y+2);
   float radius=hypotf(X*.52f,Y);
   float wx=.057f*X+Y*.08f;
   float slip=step(237,517,radius);
   float g=.02f*fibre+abs(n(X*.0019f,Y*.0035f,564));
   float dx=(b-a)*(1.52f+4.3f*slip),dy=(d-a)*(2.32f+4.2f*slip)+.132f*Y/540;
   float u=X+a*(1.46f+.66f*slip)+.18f*fibre,v=Y+1.38f*g+.17f*fibre+.03f*X;
   float ink=stamp(u,v);
   float l=stamp(u-1.8f,v-2.76f),hi=stamp(u+1.53f,v+2.05f);
   float pos=stamp(u-3.7f,v-5.1f);
   float dye=.17f*g+.52f+.22f*a+.089f*dx+.011f*fibre;
   p[i+j*W]={fibre,slip,dye,dx,dy,ink,pos,ink-l,hi-ink,n(X*.0013f,Y*.0017f)};
 }
 for(int f=first;f<first+count;f++){
  float t=(f+.5f)/24.f;
  float whip=.79f*expf(-t*5)*sinf(t*24)+.42f*glint(t-3.453f,.132f)*sinf((t-3.41f)*39.f);
  float where=sm(-.89f,1.36f,step(-.337f,3.66f,t))+.24f*whip;
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    int u=i+W*j;
    auto v=p[u];float x=(i+.5f)/W*2-1.f,y=(j+.5f)/H*2-1.f;
    float roll=x+.334f*y+v.ss*.126f;
    float lit=v.dx*.78f+v.dy+v.ss*.12f+.137f*y-.132f*cosf(t*1.77f)-.056f*whip;
    float cut=glint(lit-.179f,.029f)+.88f*glint(lit+.244f,.027f);
    float mass=.21f*glint(lit+.026f,.135f)+.54f*glint(lit-.165f,.031f);
    float show=(.38f+.85f*v.slip)*(.48f+.5f*glint(roll-where,.26f));
    float flash=(.053f+.35f*v.slip)*cut*show, k1=(.6f+.74f*mass)*v.base;
    float center=1-.344f*(x*x+y*y);
    float G=(.181f+.548f*k1+.181f*mass)*center;
    float R=.008f+.019f*k1+.02f*G;
    float B=.055f+.265f*k1+.055f*mass;
    float zh=glint(roll-where,.134f)+.21f*glint(roll-where,.4f);
    float metal=.90f+.178f*v.ix+.052f*v.iy+.091f*mass+.16f*zh+.037f*v.pink;
    float ag=.76f+v.ix*.026f+.099f*glint(roll+.35f,.48f)+zh*.267f;
    float shade=1-v.press*.86f;
    float c[3]={R+flash*.827f,G+.886f*flash,B+.74f*flash};
    float Z[3]={metal*1.055f,metal*ag,metal*(.427f+.116f*mass+.414f*zh+.034f*v.ix)};
    for(int a=0;a<3;a++){
     float raw=c[a]*shade+v.pink*.006f;
     raw=sm(raw,Z[a],v.ink);
     buf[u*3+a]=(unsigned char)(255*k(raw)+.5f);
    }
  }
  if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())return 4;
 }
 return 0;
}
