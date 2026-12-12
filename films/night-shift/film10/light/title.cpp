// The last six seconds of RIGHT OF WAY. A camera just off the road crown.
// Fine binder, coarse aggregate, old glass beads, standing water, tail lamps, rain.
// All spatial frequencies measured along the inclined paint plane.
#include "../../common/type.h"
#include <cstdio>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
using namespace std;
using B=unsigned char;
float sat(float t){return clamp(t,0.f,1.f);}
float ramp(float a,float b,float u){float t=sat((u-a)/(b-a));return t*t*(3-2*t);}
float H(uint32_t s){s^=s>>16;s*=0x45d9f3bu;s^=s>>16;s*=0x45d9f3bu;s^=s>>16;return s/4294967296.f;}
float n(float X,float Y,unsigned z){
 int x=floorf(X),y=floorf(Y);X-=x;Y-=y;X=X*X*(3-2*X);Y=Y*Y*(3-2*Y);z+=31u*x+y*168413u;
 return ((1-Y)*((1-X)*H(z)+X*H(z+31u))+Y*((1-X)*H(z+168413u)+X*H(z+168444u)))*2-1;
}
struct C{
 float r,g,b;
 C operator+(C c)const{return {r+c.r,g+c.g,b+c.b};}
 C operator-(C c)const{return {r-c.r,g-c.g,b-c.b};}
 C operator*(float s)const{return {r*s,g*s,b*s};}
};
C mix(C a,C b,float t){return a+(b-a)*t;}
float square(float a){return a*a;}
struct Rubber{float u,v,level,rough,mark,ash,water,fx,fy;};
struct Reflect{float x,y;};
struct Plate{
 int w,h;float sf;
 vector<Rubber>s;
 vector<Reflect> r;
 Plate(int w,int h):w(w),h(h),sf(w/2112.f),s(w*h),r(w*h){
  Letterpress p("RIGHT OF WAY","HelveticaNeue-CondensedBlack",254,.026);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   int k=i+j*w;float x=i/sf-1056,y=j/sf-440;
   float a=1/(1+y*.000245f);
   float u=x*a+5.f,v=(y-.006f*x)*a*1.49f;
   float soft=n(u*.0037f,v*.0032f,739)+.53f*n(u*.0098f,v*.012f,1538);
   float stone=n(u*.153f,v*.147f,78),dust=n(u*.42f,v*.419f,529);
   float pock=n(u*.057f,v*.069f,715)+.72f*n(u*.31f,v*.279f,139);
   float q=stone*.99f+pock*.51f+dust*.54f;
   float mark=p.mask(u+dust*1.21f+stone*1.49f+soft*.86f,v+stone*1.47f+pock*1.88f,1682.f,1.78f);
   float aggregate=10,rec=1e6,bx=0,by=0;
   float du=(u+.72f*pock)*.196f,dv=(v+stone*.82f)*.196f;
   int mi=floorf(du),mj=floorf(dv);
   for(int l=-1;l<=1;l++)for(int m=-1;m<=1;m++){
    unsigned id=(mi+m)*457u+(mj+l)*511723u;
    float dx=du-(mi+m+H(id)),dy=dv-(mj+l+H(id+2007)),z=dx*dx+dy*dy;
    if(z<rec){rec=z;bx=dx;by=dy;aggregate=H(id^15743u);}
   }
   float stoneH=(1-rec*2.36f)*(.5f+.77f*aggregate);
   float dry=stoneH+.68f*stone+.38f*pock+.22f*dust;
   float scratch=n(u*.17f+v*.022f,v*.0011f,231);
   float wear=ramp(-.89f,-.59f,dry+.22f*soft-.2f*scratch);
   mark*=wear*(1-.77*ramp(1.3f,1.87f,-q-.38f*scratch+soft*.31f));
   float pit=ramp(-.46f,.65f,-soft+.64f*n(u*.00219f,v*.0068f,615)-.34f*n(u*.017f,v*.017f,37)+.49f);
   float level=pit-.44f*dry-.22f*mark+.24f;
   float pool=ramp(.1f,.69f,level);
   float height=dry*(1-.83f*pool)+.41f*soft+mark*.5f;
   float gra=.6f*stone+.46f*dust+.67f*(aggregate-.5f);
   float ripple=.51f*n(u*.016f,v*.069f,187)+.38f*n(u*.051f,v*.064f,41);
   s[k]={u,v,height,gra,mark,soft,pool,(bx+stone*.2f)*(1-pool)+ripple*.082f,(by+.43f*pock)*(1-pool)+ripple*.21f};
  }
 }
 void drops(float t){
  fill(r.begin(),r.end(),Reflect{0,0});
  int stem=int(t*48.5f);
  for(int j=stem-60;j<=stem;j++){
   unsigned b=15613u+j*1337639u;
   float X=(H(b)-.5f)*2380,Y=(H(b+137)-.5f)*1640;
   float a=t-(j+H(b+3214))/48.5f;
   float sz=.55f+H(b+127)*.69f;
   if(a<=0||a>1.11f)continue;
   float d=147.f*a*sz,spread=7.f+20*a;float M=d+spread*1.6f;
   float A=1/(1-Y*.000165f),tt=.285f*sz*ramp(0,.043f,a)*ramp(1.08f,.1f,a)/(1+2*a);
   float xx=(X-5)*A+1056,yy=Y*A*.671f+440;
   for(int y=max(0,int(sf*(yy-M*1.2f-17)));y<min(h,int(sf*(yy+M*1.2f+17)));y++)
   for(int x=max(0,int(sf*(xx-M*1.55f-7)));x<min(w,int(sf*(xx+M*1.55f+7)));x++){
    int k=y*w+x;auto&p=s[k];float u=p.u-X,v=p.v-Y;
    float q=sqrtf(u*u+v*v+.021f),e=q-d;
    if(e>spread||e<-spread*1.6f)continue;
    float sw=sinf(e*(.83f-.22f*a))*ramp(spread,0,e)*ramp(-spread*1.6f,0,e);
    float impact=square(ramp(7,0,q))*ramp(.18f,.034f,a);
    float f=tt*(sw+2*impact)/q;
    r[k].x+=u*f;r[k].y+=v*f;
   }
  }
 }
 void frame(vector<B>&out,float t,int fi){
  drops(t);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int k=x+y*w;
   auto [u,ordinate,h0,rough,paint,base,pool,dx,dy]=s[k];
   auto [rx,ry]=r[k];
   float dx1=s[max(0,k-1)].level-s[min(w*h-1,k+1)].level;
   float dy1=s[max(0,k-w)].level-s[min(w*h-1,k+w)].level;
   float raised=dx1*.23f+dy1*.52f;
   float wt=.16f+.84f*pool;
   float nx=dx*1.03f+dx1*.19f+rx*wt,ny=dy+dy1*.34f+ry*wt;
   float X=x/sf-1056,Y=y/sf-440;
   float dist=(X*X+Y*Y*.96f)*.00000069f;
   float l=1-.43f*sat(dist)+.04f*base+.12f*raised;
   float fine=.938f+rough*.124f+raised*.093f;
   C asphalt={9,12,17};
   asphalt=asphalt*(l*max(.22f,.74f+.43f*rough+.34f*h0+.44f*raised));
   float cover=paint*(.91f+.08f*base);
   C pigment=mix(asphalt,C{217,211,184}*(1.07f*fine*l),cover);
   float gray=1.f/(1+square((ny-.08f)*4)+square((nx-.03f)*2));
   float rayX=X+nx*1002,rayY=Y+ny*568;
   C world=C{19,36,54}*(.28f+.47f*gray+.12f*base+(.6f-Y*.0012f)*(.45f+.55f*pool));
   float glow=1.f/(1+square((rayX+1140)*.0034f)+square((rayY-273)*.005f));
   for(float p:{-942.f,-772.f}){
    float a=rayX-p-.18f*rayY,b=rayY+214;
    float band=1/(1+square(a/35.f)+square(b/162.f));
    float glowRed=1/(1+square(a/104.f)+square(b/367.f));
    float strip=band+.42f*glowRed;
    world=world+C{294,22,4}*(strip*(.85f+.11f*rough))+C{125,30,11}*(band*band);
   }
   float gold=1/(1+square((rayX-881.f+rayY*.23f)/45.f)+square((rayY+381.f)/169.f));
   float blue=1/(1+square((rayX-448+rayY*.11f)/169.f)+square((rayY-579)/192.f));
   float pin=1/(1+square((rayX-927+rayY*.23f)/8.f)+square((rayY+297)/17.f));
   float ripple=sqrtf(rx*rx+ry*ry)*wt;
   world=world+C{310,189,53}*gold+C{212,222,240}*(blue*.81f+3.05f*pin*pin)+C{48,22,12}*glow;
   C v=pigment+world*((.224f+wt*.59f)*(1.f-.64f*paint)+.38f*ripple);
   v=v+C{67,96,119}*(ripple*(.39f+.88f*gray)*2.73f);
   auto record=[](float a){if(a>195.f)a=195.f+60.f*(1.f-1/(1.f+(a-195.f)/60.f));return B(min(255.f,max(0.f,a))+.42f);};
   auto p=out.data()+3*k;p[0]=record(v.r);p[1]=record(v.g);p[2]=record(v.b);
  }
 }
};
int main(int argc,char**argv){
 if(argc!=7)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[5]),n=atoi(argv[6]);
 Plate pg(w,h);vector<B> out(3*w*h);
 for(int i=a;i<a+n;i++){
  pg.frame(out,(i+.5f)/24.f,i);
  if(fwrite(out.data(),1,out.size(),stdout)!=out.size())return 2;
 }
}
