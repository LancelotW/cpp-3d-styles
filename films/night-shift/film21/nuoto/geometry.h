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
}
#include "photography.h"
namespace stage {
V cameraPosition(){return cam.o;}
float projectedHeight(V c,float size){return size*cam.lens/max(.01f,dot(c-cam.o,cam.d))/cam.scale;}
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
