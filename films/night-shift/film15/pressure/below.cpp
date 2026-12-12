// WHALE FALL. Camera hanging below the surface as the last bubbles rise.
// A changing sill of total internal reflection, small particulate silver,
// and time titles to lay over the lamps of the deepwater cameras.
#include "../../common/type.h"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <vector>
using std::vector;using std::max;using std::min;using std::clamp;
using S=unsigned char;using U=uint32_t;
constexpr float PI=3.14159265359;
float sq(float x){return x*x;}
float mix(float a,float b,float t){return a+(b-a)*t;}
float sat(float x){return clamp(x,0.f,1.f);}
float smooth(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*(3.f-2.f*x);}
U stir(U i){i^=i>>17;i*=0xED5AD4BBu;i^=i>>11;i*=0xAC4C1B51u;i^=i>>15;i*=0x31848BABu;return i^(i>>14);}
float rnd(U i){return stir(i)*(1.f/4294967296.f);}
float vf(float x,float y){
 int i=floorf(x),j=floorf(y);x-=i;y-=j;x*=x*(3.f-2.f*x);y*=y*(3.f-2.f*y);
 U a=i*0x239729u+j*0x13BDu;
 return mix(mix(rnd(a),rnd(a+0x239729),x),mix(rnd(a+0x13BD),rnd(a+0x13BD+0x239729),x),y);
}
struct V{
 float x=0,y=0,z=0;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 void operator+=(V b){*this=*this+b;}
 float d(V b)const{return x*b.x+y*b.y+z*b.z;}
 float d2()const{return d(*this);}
 V unit()const{return *this*(1/sqrtf(max(1.e-9f,d2())));}
 V tr(float d)const{return {expf(-x*d),expf(-y*d),expf(-z*d)};}
};
V ler(V a,V b,float t){return a+(b-a)*t;}
// Resample this screen-space height and derivative field at the ray/surface intersection.
struct Wave{
 float x,z,w,a,p;
 Wave(int i){
  U key=16453*i;float q=2.31f*powf(.772f,i)*(.84f+.32f*rnd(key+4638))+.00025f;
  float phi=rnd(key+71)*3.02+(.5f+.32f*rnd(key+989));
  float k=PI*2/q;x=cosf(phi)*k;z=sinf(phi)*k;
  a=(.0088f+.0061f*rnd(key+793))*q*powf(.956f,i);
  w=sqrtf((9.81f+.000075f*k*k)*k)*.52f;
  p=rnd(key+24)*6.2831853f;
 }
};
struct Cinema{
 int w,h;
 vector<V> pix;
 vector<Wave> waves;
 float time,pitch,roll,depth,zoom,flash;
 float cp,sp,cr,sr;
 V lum,sun;
 Cinema(int x,int y):w(x),h(y),pix(x*y){
  for(int i=-6;i<27;++i)waves.emplace_back(i);
  lum=V{.117,.391,.91}.unit();sun=V{lum.x/1.336f,sqrtf(1.f-(sq(lum.x)+sq(lum.z))/sq(1.336f)),lum.z/1.336f};
 }
 void aim(float t){
  time=t;float a=1-powf(1-t/8.f,2.3f);
  pitch=.588f-.174f*a+.009f*sinf(1.f*t);roll=-.050f+.052f*a+.0046f*cosf(t*1.5f);
  cp=cosf(pitch);sp=sinf(pitch);cr=cosf(roll);sr=sinf(roll);
  zoom=w*.702f;depth=6.62f+3.8f*a+.125f*sinf(.9f*t);flash=.98f+.022*cosf(.67f*t);
 }
 V sight(float u,float v)const{
  float x=(u-.5f*w)/zoom,y=(.5f*h-v)/zoom;
  float m=x*cr+y*sr,n=y*cr-x*sr;
  return V{m,sp+cp*n,cp-sp*n}.unit();
 }
 V slope(float x,float z,float bias)const{
  float w=x+.059f*z-.076f*time,v=z+.37f*x;
  float warp=.31f*sinf(.65f*w+.26f*v+time*.51f)+.11f*cosf(w*1.42f+.066f*v-time*.891f);
  x+=warp;z+=.2f*warp+.36f*sinf(.40f*w+.81f*v+.66f*time);
  V m{};
  for(auto&g:waves){
   float b=(fabsf(g.x)+fabsf(g.z))*bias;
   if(b>4.2f)continue;
   float r=(g.x*x+g.z*z)-g.w*time+g.p;
   float f=g.a*smooth(3.9f,.24f,b);
   float c=f*cosf(r);
   m.x-=g.x*c;m.z-=g.z*c;m.y+=f*sinf(r);
  }
  return m;
 }
 V window(V d,float footprint)const{
  if(d.y<.32f)return {0,0,0};
  float e=depth/d.y;
  V m=slope(d.x*e,d.z*e,e*footprint);
  // One inexpensive refinement for the moving crest silhouettes.
  float t=(depth+m.y*.85f)/d.y;
  m=slope(d.x*t+time*.082,d.z*t+t*.006f,t*footprint);
  V n=V{m.x,1,m.z}.unit();
  float a=n.d(d);
  float b=1-1.336f*1.336f*(1-a*a);
  V tr=V{.227f,.088f,.065f}.tr(t);
  V r=d-n*(2.f*a);
  V sea=V{.008f,.087f,.125f}*(.91f+r.z*r.z+.8f*r.y);
  if(b>0.f&&a>.3f){
   float c=sqrtf(b);
   V out=(d-n*a)*1.336f+n*c;
   float fres=.5f*(sq((1.336f*a-c)/(1.336f*a+c))+sq((a-1.336f*c)/(a+1.336f*c)));
   float ds=(lum-out).d2();
   V key=V{10.1f,8.6f,5.67f}*(.033f/(.016f+ds)+4.7f*expf(-155.f*ds)+113.f*expf(-4900.f*ds));
   V sky=ler({2.63,2.41,2.23},{.73,1.69,2.48},smooth(-.07,.56,out.y));
   sea=ler(sea,sky+key,1-fres);
  }
  return sea*tr*smooth(.32f,.55f,d.y);
 }
 V deep(V d,float u,float v)const{
  float a=d.x*sun.z-d.z*sun.x,b=d.y*sun.z-d.z*sun.y;
  float r=sqrtf(a*a+b*b)+.00001f;
  float th=atan2f(a,-b);
  // Two moving projected layers of swell. They dissolve in the scattering volume.
  float wide=vf(th*7.42f-.142f*time,.71f*time*.13f+1.24f*r+2);
  float fine=vf(30.3f*th+3.6f+wide+.32f*time,.93f*r+time*.25f+8);
  float hair=vf(th*72.f+.49f*time-3.1f,2.4f*r-.16f*time);
  float ray=.35f+.71f*wide+.43f*fine+.15f*hair;
  ray=mix(1.f,ray,smooth(.01f,.22f,r));
  float top=smooth(-.12f,.72f,d.y);
  float f=flash*(.34f+.63f*smooth(0.f,.79f,d.y))*(.107f+.125f*top+(.29f+.065f*top)/(.36f+7.1f*r*r));
  f*=ray*ray*mix(.76f,1.0f,top)*expf(-.065f*(depth-5));
  V base=V{.0024f,.0061f,.0117f}+V{.001f,.041f,.077f}*(top*top);
  float cloud=vf(3.1f*u+.68f*time*.28f+5.f,3.8f*v+.07f*time+11.f);
  return base+V{.008f,.246f,.363f}*(f*(.77f+.41f*cloud))+V{.127f,.275f,.245f}*(top*top*.044f/(.041f+11.4f*r*r));
 }

 void sea(){
  float fp=1.14f/zoom;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V d=sight(x+.5f,y+.5f);
    V wide=deep(d,x/float(w),y/float(h));
    V surf=window(d,fp);
    if(d.y>.365f){
     V d1=sight(x+.207f,y+.374f);
     V d2=sight(x+.791f,y+.658f);
     surf=surf*.38f+(window(d1,fp)+window(d2,fp))*.31f;
     // Diffused fall-off on the lower side of the bright glints.
     surf=surf*mix(1.f,smooth(.596f,.357f,(y+.5f)/h),smooth(.21f,1.33f,time)*.94f);
    }
    float f=1-.35f*(sq((x-.5f*w)/w)+sq((y-.5f*h)/h));
    pix[x+y*w]=(wide+surf)*f;
  }
 }
 void living(){
  // A volume of sea snow. Silver air beads rise more quickly than the
  // wandering fragments, and turn dark when the bubble reflects the abyss.
  vector<V> back=pix;
  for(int i=0;i<10240;++i){
   U k=i*589+7973u;
   bool air=(i<1870||i>=6700);
   float dist=1.4f+24.5f*rnd(k+12),size=.0022f+.0119f*sq(rnd(k+153));
   float palm=rnd(k+132);
   float z=dist+time*(.028f+.079f*rnd(k+435));
   float x=(rnd(k+151)-.5f)*1.78f*dist-.22f*time+.1f*sinf(.77f*time+palm*15.f);
   float y=(rnd(k+190)-.5f)*1.58f*dist+.5f*dist+.062f*sinf(time*.7f+4*palm);
   if(air){
    float age=2.f+time;
    x=x*(.23f+sq(palm)*.46f)+(.19f*cosf(.48f*dist)+.27f)*dist-1.1f;
    y+=(.135f+.09f*rnd(k*45)+.15f*size/.015f)*age;
    x+=.158f*sinf(1.8f*age+x+z)*cosf(2.7f*age+7*x)*expf(-.055f*age);
    size*=1.32f*expf(-.044f*age);
   }
   if(i>=6700){
    // The edge of the last eddy off the flukes. Aeolian lanes in depth.
    dist=3.3+4.22*rnd(k+47);float seed=rnd(k+887);
    float a=rnd(k+17)*6.28318f+.36f*time;
    float rr=(.24f+.67f*sq(seed))*rnd(k+62);
    float lane=rnd(k+84);
    x=-3.14f+3.6f*lane+1.8f*(.8f-lane)*(.55f-lane)+rr*cosf(a)+.36f*sinf(1.8f*lane+time*.78f);
    y=-.94f+9.38f*lane+rr*sinf(a)+.52f*time+.14f*cosf(a+time+.7f);
    z=dist-.78f*lane+.53f*sinf(a-.21f*time);
    size=(.0021f+.009f*sq(rnd(k+15)))*(1-.57f*smooth(.25f,4.5f,time))*smooth(6.71f,3.3f,time);
   }
   y+=depth-7.f;
   float xp=x,yp=y*cp-z*sp,zp=y*sp+z*cp;
   if(zp<.72f||y>depth+.11f)continue;
   float cx=(xp*cr-yp*sr)*zoom/zp+w*.5f;
   float cy=-(xp*sr+yp*cr)*zoom/zp+h*.5f;
   float r=zoom*size/zp;
   float coc=.51f+w*.00395f*fabsf(1/zp-1/7.f);
   float span=r+.98f*coc,vis=sat(r*r/(coc*coc))*.7f*expf(-.063f*zp);
   if(cx+span<0||cy+span<0||cx-span>w||cy-span>h||vis<.006f)continue;
   float flick=sinf(1.7f*time+23.f*palm)*.5f+.5f;
   float strength=vis*(.31f+.9f*rnd(k+271))*(.2f+powf(flick,3.f));
   float ph=6.28318f*palm+time*.54f;
   for(int b=max(0,(int)floorf(cy-span));b<min(h,int(cy+span+1));b++)
   for(int a=max(0,(int)floorf(cx-span));a<min(w,int(cx+span+1));a++){
    float u=(a+.5f-cx)/span,v=(b+.5f-cy)/span;
    float q=u*u+v*v;if(q>1)continue;
    V&p=pix[a+b*w];
    float alpha=strength*sq(1-q);
    if(air&&r>1){
     float g=sqrtf(q);
     float ring=expf(-sq((g-.735f)*8.83f));
     float gg=sq((u+.27f)*7.f)+sq((v+.41f)*7.f);
     float spec=3.9f*expf(-gg)+.49f*ring*sat(-2.f*v+.60f);
     int lx=clamp(int(cx-.46f*u*span),0,w-1),ly=clamp(int(cy-.46f*v*span),0,h-1);
     V bead=back[lx+w*ly]*(1.71f*expf(-3.73f*q)+.081f);
     bead+=V{.70f,.87f,1.f}*(ring*.088f+spec*.83f);
     float blend=smooth(.90f,1.96f,r);
     p=ler(p,bead,vis*smooth(.99f,.52f,g)*blend);
     alpha*=1.f-blend;
    }
    p+=V{.52f,.81f,.93f}*(alpha*(air?.72f:.24f*sat(.56f+u*cosf(ph)+v*sinf(ph))));
   }
  }
 }
 void print(S*a)const{
  auto grade=[](float l){
   float g=std::sqrt(max(0.f,l));
   float v=g*(1.f+.21f*l)/(1.f+.57f*l+.106f*l*g);
   return clamp((int)(6.8f+264.f*sat(v)),0,255);
  };
  for(auto c:pix){
   *a++=grade(.92f*c.x+.002f*c.z);*a++=grade(c.y*.97f);*a++=grade(c.z*1.09f);
  }
 }
};
// Titles use film-space density. Stay with the texture and light of the water.
struct Inscription{
 Letterpress ink;
 float y,x,w;
 Inscription(const char*txt,const char*face,float width,float at,float kern,float left=0):ink(txt,face,154,kern),y(at),x(left==0?.5f:left+.5f*width),w(width){}
 void expose(vector<S>&dst,int W,int H,float light,float alpha)const{
  if(alpha<.0001)return;
  float width=w*W,alt=width*ink.h/ink.w;
  int y0=std::max(0,int(y*H-alt*.53f)-5),y1=std::min(H,int(ceil(y*H+alt*.53f))+8);
  int x0=std::max(0,int(x*W-width*.51f)-6),x1=std::min(W,int(ceil(x*W+width*.51f))+6);
  for(int j=y0;j<y1;j++)for(int i=x0;i<x1;i++){
   float u=i+.5f-W*x,v=j+.5f-H*y;
   float sh=.23f*ink.mask(u-.8f,v-2.1f,width)+.29f*ink.mask(u-.22f,v-.65f,width);
   float a=0;
   for(int k=0;k<9;k++)a+=ink.mask(u+(k%3-1)*.324f,v+(k/3-1)*.324f,width)/9.f;
   S*p=&dst[(j*W+i)*3];
   for(int l=0;l<3;l++){
    float ch=light*(l==0?232.f:(l==1?241.f:240.f))+.1f*(p[l]-64);
    p[l]=std::clamp(int(mix(p[l]*(1-alpha*sh),ch,alpha*a)+.5f),0,255);
   }
  }
 }
};
int main(int argc,char**argv){
 if(argc!=7)return 2;
 std::string s=argv[1];int W=atoi(argv[2]),H=atoi(argv[3]);
 int start=atoi(argv[5]),count=atoi(argv[6]);
 vector<S>buf(W*H*3);
 bool finale=s=="last";
 if(finale){
  Cinema c(W,H);
  Inscription name("WHALE FALL","Baskerville",.526f,.609f,.233f);
  Inscription line("A whale’s bones can sustain life for decades.","Baskerville-Italic",.461f,.719f,.015f);
  for(int i=start;i<start+count;i++){
   float t=(i+.5f)/24;c.aim(t);c.sea();c.living();c.print(buf.data());
   name.expose(buf,W,H,1.01f,smooth(.39f,2.14f,t));line.expose(buf,W,H,.929f,smooth(2.11f,3.37f,t));
   if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())return 1;
  }
 }else{
  if(s!="scent"&&s!="winter"&&s!="vault")return 3;
  Inscription a(s=="scent"?"DAYS":s=="winter"?"MONTHS":"YEARS","Baskerville",s=="scent"?.098f:s=="winter"?.157f:.122f,.855f,.184f,.071f);
  for(int i=start;i<start+count;i++){
   if(fread(buf.data(),1,buf.size(),stdin)!=buf.size())return 3;
   float t=(i+.5f)/24,show=smooth(.72f,1.44f,t)*smooth(4.17f,3.47f,t);
   if(show>.001f){
    for(int b=H*.665f;b<H;b++)for(int q=0;q<W*.47f;q++){
     float v=1-show*.41f*smooth(.457f,.167f,float(q)/W)*smooth(.67f,.86f,float(b)/H);
     for(int k=0;k<3;++k)buf[(q+b*W)*3+k]=v*buf[(q+b*W)*3+k]+.5f;
    }
    a.expose(buf,W,H,.96f,show);
   }
   if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())return 4;
  }
 }
}
