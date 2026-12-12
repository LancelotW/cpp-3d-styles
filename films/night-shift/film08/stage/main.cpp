#include "puppet.h"
#include <string>
#include <cstdio>
#include <cstdlib>
#include <chrono>
#include <array>
#include <algorithm>
#include <cstring>
namespace stage {
using std::vector;
using std::max;
using std::min;
using std::abs;
constexpr float pi=3.14159265359f,tau=pi*2;
float sat(float q){return std::clamp(q,0.f,1.f);}
float sq(float q){return q*q;}
float fade(float q){q=sat(q);return q*q*(3.f-2.f*q);}
float step(float lo,float hi,float q){return fade((q-lo)/(hi-lo));}
float blend(float a,float b,float u){return a+(b-a)*u;}
float fract(float a){return a-floorf(a);}
V rad(float a){return {cosf(a),0,sinf(a)};}
V polar(float a){return {cosf(a),sinf(a),0};}
uint32_t hsh(uint32_t q){q=(q^(q>>16))*0x7feb352du;q=(q^(q>>15))*0x846ca68bu;return q^(q>>16);}
float random(int i,int j=0){return (hsh(uint32_t(i)*87461751u+uint32_t(j)*55367981u+31173u)>>8)*0x1p-24f;}
struct Dice{uint32_t seed;Dice(uint32_t s=197):seed(s){}float f(float a=0,float b=1){seed+=0x9e3779b9;return blend(a,b,(hsh(seed)>>8)*0x1p-24f);}bool p(float probability){return f()<probability;}int i(int a,int b){return int(f(0,b+1-a))+a;}};
float noise[512*512];
float cell(int i,int j){return noise[(i&511)+((j&511)<<9)];}
float grain(float x,float y){
 int i=int(floorf(x)),j=int(floorf(y));x-=i;y-=j;x*=x*(3-2*x);y*=y*(3-2*y);
 return blend(blend(cell(i,j),cell(i+1,j),x),blend(cell(i,j+1),cell(i+1,j+1),x),y);
}
enum Shot{OVERTURE,EAR,VOLTE,DECISION,UPBEAT,BRIO,CURTAIN,DEFEAT};
struct Camera{
 V o,d,u,r,target;
 int w,h,W,H,ss,f,n;Shot key;
 float t,live,q,elapsed,lens,focus,aperture,exposure,roll,tiltX;
 bool house=false,tight=false,wide=false;
 void set(Shot shot,int width,int height,int total,int frame){
   static float offsets[]={0,10,18,26,36,46,55,65};
   key=shot;W=width;H=height;ss=width<=1960?2:1;
   if(getenv("STAGE_SS"))ss=std::clamp(atoi(getenv("STAGE_SS")),1,3);
   w=W*ss;h=H*ss;f=frame;n=total;q=f/float(max(n-1,1));elapsed=f/24.f;
   live=elapsed+offsets[key];t=offsets[key]+(key==BRIO?f:f-f%2)/24.f;
   exposure=1;tiltX=0;house=false;tight=false;wide=false;roll=0;float angle=36;
   float a=fade(q),b=.48f*q+.52f*a;
   switch(key){
     case OVERTURE:{
        float k=.33f*q+.67f*(1-sq(1-q));
        o=mix(V{-3.85f,3.23f,-8.72f},V{-.46f,1.74f,-3.63f},k)+V{-.45f,.16f,.07f}*sinf(pi*q);
        target=mix(V{.06f,1.18f,1.19f},V{.025f,1.21f,.07f},k);angle=blend(58.f,44.6f,k);
        focus=len(o-V{0,1.36f,.12f})+.44f*(1-k);aperture=blend(58,49,k);wide=true;break;
     }
     case EAR:{
        o=mix({1.235f,1.684f,-1.447f},{1.094f,1.655f,-1.325f},b);
        float up=step(13.17f,13.76f,live)*(1.f-step(13.81f,14.10f,live));
        target={.132f+.052f*a,1.541f+.050f*b+.121f*up,.0f};
        angle=blend(44.1f,41.2f,b)+3.4f*up;focus=len(o-V{.126f,1.603f,-.029f})+.017f;aperture=85;tight=true;break;
     }
     case VOLTE:{
        if(live<19.0f){
           o=mix({2.68f,1.06f,-.12f},{2.42f,1.12f,-.34f},elapsed);
           target={1.42f,.88f,1.43f};angle=37;focus=len(o-target);aperture=86;
        }else if(live<20.75f){
           float q=step(19,20.72f,live);
           o=mix({1.76f,1.61f,-2.48f},{1.59f,1.67f,-2.17f},q);target={.14f,1.519f+.017f*q,0};angle=33.6f;
           focus=len(o-V{.081f,1.585f,-.038f})-.037f;aperture=82;tiltX=-.055f;tight=true;
        }else{
           float travel=step(20.75f,21.96f,live);
           o={-2.20f+.118f*travel,1.393f,1.11f-.046f*travel};
           target={1.79f-.168f*travel,2.302f+.072f*travel,-2.30f};angle=40.7f-travel*5.08f;house=true;
           focus=blend(2.40f,12.92f,step(20.73f,21.11f,live));aperture=34;exposure=1.15f;
        }
        break;
     }
     case DECISION:{
        float s=step(27.45f,31.1f,live),yaw=blend(.78f,.04f,s);
        o={sinf(yaw)*3.01f,1.694f+.113f*s,-cosf(yaw)*3.01f};
        target={.10f+.08f*step(30.25f,31.31f,live),1.26f+.076f*s+.205f*(1-step(26.295f,27.29f,live)),.026f};
        angle=blend(43.76f,40.06f,b);focus=len(o-V{.045f,1.48f,-.058f})+.052f*(1-s)-.078f*s;
        focus-=.069f*step(28.5f,29.17f,live)*(1-step(29.37f,30.25f,live));
        aperture=blend(73,53,s);break;
     }
     case UPBEAT:{
        o=mix({1.22f,1.82f,-2.23f},{1.13f,1.64f,-2.91f},b);
        float lift=step(36.59f,37.41f,live)*(1-step(37.94f,38.72f,live));
        target={.09f,1.43f-.081f*b+.188f*lift+.121f*step(38.54f,39.83f,live),-.07f};
        angle=blend(36.58f,46.31f,b);focus=len(o-V{.08f,1.584f,-.124f})-.018f+.036f*step(.604f,1.45f,elapsed)*(1-step(1.84f,2.98f,elapsed));
        aperture=65;tiltX=blend(-.047f,-.1f,b);tight=true;break;
     }
     case BRIO:{
        o=mix({1.81f,1.70f,-3.71f},{-1.25f,1.21f,-3.56f},b)+Z*(.25f*sinf(pi*q));
        float action=step(.05f,.44f,q);
        target={.089f,1.307f+.112f*action+.039f*sinf(tau*(q+.38f)),.24f};angle=48.47f-.62f*b;
        focus=len(o-V{.033f,1.47f,-.079f});aperture=42;roll=.026f*sinf(tau*q);break;
     }
     case CURTAIN:{
        if(live<59.0833f){
           float q=step(55,59.1f,live);o=mix({1.31f,1.85f,-3.26f},{1.55f,2.16f,-4.83f},q);
           float bow=step(57.06f,57.69f,live)*(1-step(58.24f,59.12f,live));
           target={.055f+bow*.115f,1.171f-.18f*bow-.19f*q+.148f*(1-step(55.34f,56.52f,live)),-.067f};angle=43.6f;
           focus=len(o-V{.12f,1.41f-.33f*bow,-.064f-.21f*bow});aperture=66;
        }else{
           float q=(live-59.08333f)/1.91667f;
           o=mix({-4.18f,5.52f,-8.71f},{-4.97f,6.48f,-10.26f},q);
           target={.28f,.72f-.25f*q,1.33f-.609f*q};angle=59.f;focus=len(o-V{0,1.39f,.11f});aperture=79;wide=true;
        }break;
     }
     case DEFEAT:{
        o=mix({1.29f,1.689f,-2.11f},{1.273f,1.672f,-2.064f},b);
        target={.047f,1.522f-.027f*step(66.2f,67.6f,live),-.055f};
        // A short pull as he sinks into his collar keeps both glass pupils sharp.
        angle=31.6f;focus=len(o-V{.048f,1.583f,-.12f})+.014f-.083f*step(66.03f,66.87f,live);
        aperture=92;tiltX=blend(-.017f,-.049f,step(65.36f,65.71f,live));tight=true;break;
     }
   }
   d=unit(target-o);r=unit(cross(Y,d));u=cross(d,r);V R=r*cosf(roll)+u*sinf(roll);u=u*cosf(roll)-r*sinf(roll);r=R;
   lens=.5f*w/tanf(angle*pi/360.f);aperture*=W/1800.f;
 }
 V ray(float x,float y)const{return d+r*((x-w*.5f)/lens)+u*((h*.5f-y)/lens);}
} cam;
V cameraPosition(){return cam.o;}
float projectedHeight(V c,float size){return size*cam.lens/max(.01f,dot(c-cam.o,cam.d))/cam.ss;}
struct Face{V a,b,c,na,nb,nc,base;float factor;M mat;uint8_t layer;};
enum Layer:uint8_t{HALL=0,PLAYERS=1,STAR=2,FACES=3,STAND=4,SOLOIST=5,LUSTRE=6};
uint8_t layer=HALL;
vector<Face> mesh;
void tri(V a,V b,V c,M mat){
   V n=cross(b-a,c-a);float k=dot(n,n);if(k<1e-21f)return;
   n=n*(1/sqrtf(k));if(dot(cam.o-a,n)<0)n=-n;
   mesh.push_back({a,b,c,n,V{},V{},V{},0,mat,layer});
}
void smooth(V a,V b,V c,V na,V nb,V nc,M mat){
  V n=cross(b-a,c-a);float k=dot(n,n);if(k<1e-22f)return;
  mesh.push_back({a,b,c,na,nb-na,nc-na,n,1/k,mat,layer});
}
void quad(V a,V b,V c,V d,M mat){tri(a,b,c,mat);tri(a,c,d,mat);}
void rect(V p,V r,V u,M m){quad(p-r-u,p+r-u,p+r+u,p-r+u,m);}
void box(V p,V r,V u,V f,M m){
   rect(p+f,r,u,m);rect(p-f,r,u,m);rect(p+u,r,f,m);rect(p-u,r,f,m);
   rect(p+r,f,u,m);rect(p-r,f,u,m);
}
void rod(V a,V b,float ra,float rb,M m,int n,bool cap){
  V d=b-a;float h=len(d);if(h<1e-7f)return;d=d/h;
  V r=unit(cross(d,abs(d.y)<.84f?Y:Z)),u=cross(d,r);
  V prev=r,N=unit(r+d*((ra-rb)/h));
  for(int i=1;i<=n;i++){
     float t=tau*i/n;V next=r*cosf(t)+u*sinf(t),K=unit(next+d*((ra-rb)/h));
     V p=a+prev*ra,q=a+next*ra,w=b+next*rb,z=b+prev*rb;
     smooth(p,q,w,N,K,K,m);smooth(p,w,z,N,K,N,m);
     if(cap){tri(a,p,q,m);tri(b,w,z,m);}
     prev=next;N=K;
  }
}
void rod(V a,V b,float r,M m,int n,bool cap){rod(a,b,r,r,m,n,cap);}
void line(V a,V b,float r,M m){V v=unit(cross(b-a,cam.o-a))*r;quad(a-v,b-v,b+v,a+v,m);}
void egg(V p,V sc,M m,V r,V u,int n,int rows){
  r=unit(r);V f=unit(cross(r,u));u=unit(cross(f,r));if(rows<1)rows=max(4,n*2/3);
  float ir=1/max(1e-6f,sc.x),iv=1/max(1e-6f,sc.y),iz=1/max(1e-6f,sc.z);
  for(int j=0;j<rows;j++){
    float a=pi*(float(j)/rows-.5f),b=pi*(float(j+1)/rows-.5f);
    float k=cosf(a),l=sinf(a),K=cosf(b),L=sinf(b);
    V prevA=p+r*(sc.x*k)+u*(sc.y*l),prevB=p+r*(sc.x*K)+u*(sc.y*L);
    V nA=unit(r*(ir*k)+u*(iv*l)),nB=unit(r*(ir*K)+u*(iv*L));
    for(int i=1;i<=n;i++){
       float t=tau*i/n,ct=cosf(t),st=sinf(t);V off=r*(sc.x*ct)+f*(sc.z*st),norm=r*(ir*ct)+f*(iz*st);
       V A=p+off*k+u*(sc.y*l),B=p+off*K+u*(sc.y*L);
       V na=unit(norm*k+u*(iv*l)),nb=unit(norm*K+u*(iv*L));
       smooth(prevA,A,B,nA,na,nb,m);smooth(prevA,B,prevB,nA,nb,nB,m);prevA=A;prevB=B;nA=na;nB=nb;
    }
  }
}
}
#ifndef HOLD_MAESTRO
#include "maestro/maestro.h"
#else
namespace maestro {inline void draw(float){}}
#endif
#ifndef HOLD_ORCHESTRA
#include "orchestra/orchestra.h"
#else
namespace orchestra {inline void draw(float){}}
#endif
namespace stage {
#include "theatre.h"
#include "render.h"
}
int main(int argc,char**argv){
 if(argc!=7)return 2;using namespace stage;int W=atoi(argv[2]),H=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 const char*keys[]={"overture","ear","volte","decision","upbeat","brio","curtain","defeat"};int idx=0;while(idx<8&&strcmp(argv[1],keys[idx]))idx++;
 if(idx==8||W<2||H<2||n<1||first<0||count<0||first>n||count>n-first)return 2;
 for(int i=0;i<512*512;i++)noise[i]=random(i,17);
 mesh.reserve(1250000);
 for(int f=first;f<first+count;f++){
    auto s=std::chrono::steady_clock::now();auto time=[&](){return (float)std::chrono::duration<double>(std::chrono::steady_clock::now()-s).count();};
    cam.set(Shot(idx),W,H,n,f);mesh.clear();
    layer=HALL;setBuild();layer=PLAYERS;orchestra::draw(cam.t);layer=STAR;maestro::draw(cam.t);
    float a=time();auto pixels=render();float b=time();
    if(getenv("STAGE_TIME"))fprintf(stderr,"%s %d  %zu triangles  build %.3f image %.3f total %.3f\n",keys[idx],f,mesh.size(),a,b-a,b);
    if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())return 3;
 }
 return 0;
}
