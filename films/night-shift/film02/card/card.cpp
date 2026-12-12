// The missing dot. Two inks and warm, toothy stock.
#include "../../common/type.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <array>
using namespace std;
using U=uint32_t;
float hsh(U x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return (x>>8)*5.96046448e-8f;}
float sq(float x){return x*x;}
float clamp01(float x){return clamp(x,0.f,1.f);}
float ease(float x){x=clamp01(x);return x*x*(3.f-2.f*x);}
struct Pt {float x,y;};
Pt takeDot(Letterpress &f){
 vector<int> q;vector<unsigned char> visited(f.a.size());
 for(int y=1;y<f.h/3;y++)for(int x=2*f.w/3;x<f.w-2;x++){
  int p=y*f.w+x;
  if(f.a[p]==0||visited[p])continue;
  q.clear();q.push_back(p);visited[p]=1;int left=x,top=y,bottom=y,right=x;
  for(int k=0;k<q.size();k++){
   int p=q[k],u=p%f.w,v=p/f.w;
   left=min(left,u);right=max(right,u);bottom=max(bottom,v);
   for(auto next:{p+1,p-1,p+f.w,p-f.w})if(f.a[next]&&!visited[next]){q.push_back(next);visited[next]=1;}
  }
  if(q.size()>75&&bottom<f.h*.42f&&right-left<f.h*.4f){
   for(int z:q)f.a[z]=0;
   return {((left+right+1)*.5f-f.w*.5f)/f.w,((top+bottom+1)*.5f-f.h*.5f)/f.w};
  }
 }
 fprintf(stderr,"No freestanding dot in the installed font.\n");exit(2);
}
float line(float x,float y,float a,float b,float c,float d){
 float vx=c-a,vy=d-b,t=clamp01(((x-a)*vx+(y-b)*vy)/(vx*vx+vy*vy));
 return sqrtf(sq(x-a-t*vx)+sq(y-b-t*vy));
}
float leaf(float u,float v,float px){
 float Y=v;u+=.07f*v;float X=abs(u);
 if(X>1.3f||abs(Y)>1.3f)return 0;
 static const Pt pts[]={{0,-1.05f},{.18f,-.63f},{.34f,-.75f},{.29f,-.18f},{.44f,-.28f},{.66f,-.59f},{.69f,-.31f},{1.03f,-.4f},{.86f,-.07f},{1.13f,-.06f},{.55f,.32f},{.78f,.42f},{.38f,.48f},{.44f,.71f},{.08f,.61f},{0,.7f}};
 bool inside=false;
 for(int i=1;i<16;i++){
  auto a=pts[i-1],b=pts[i];
  if((a.y>Y)!=(b.y>Y)&&X<(b.x-a.x)*(Y-a.y)/(b.y-a.y)+a.x)inside=!inside;
 }
 float d=line(u,v,0,.58f,.15f,1.1f);
 if(inside){
  float z=min({line(u,v,0,.61f,.02f,-.75f),line(X,Y,0,.37f,.8f,-.23f),line(X,Y,0,.53f,.44f,.4f)});
  return .54f+.46f*clamp01((z-.006f)/px);
 }
 return clamp01(.5f+(.039f-d)/px);
}
int main(int argc,char**argv){
 if(argc!=7)return 64;int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),f0=atoi(argv[5]),count=atoi(argv[6]);
 Letterpress type("automatic","Futura-Bold",342,-.036f);Pt dot=takeDot(type);
 vector<unsigned char> pix(3*w*h);float textW=.58f;
 for(int k=f0;k<f0+count;k++){
  float t=k/24.f,a=clamp01((t-.11f)/1.59f),b=1-a,angle=.229f+b*(1.2f+2.95f*cosf(10.f*a));
  float c=cosf(angle),s=sinf(angle),r=.0185f*(1+1.95f*b);
  float lx=dot.x*textW+b*(.119f*sinf(9.f*a)-.08f),ly=dot.y*textW-.30f*b*(.87f+.13f*cosf(15*a));
  float flat=.18f+.82f*abs(cosf(7.8f*b));
  float xoff=(hsh(k*593)-.5f)*.00042f,yoff=(hsh(k*293+34)-.5f)*.00053f;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float u=(x+.5f)/w-.5f+xoff,v=(y+.5f-h*.515f)/w+yoff;
   float paper=hsh(i*2751301u)+hsh((x/2+y/2*w)*5931)-1;
   float grain=4.3f*(hsh(k*54391u+481u*i)+hsh(k*3891u+i)-1)+7.85f*paper;
   float vign=1-.031f*(u*u+v*v)*3.f;
   float ink=type.mask(u+.00028f*paper,v+.00021f*paper,textW);
   float l=0;
   if(abs(u-lx)<1.6f*r&&abs(v-ly)<1.6f*r){
    for(float dy:{-.25f,.25f})for(float dx:{-.25f,.25f}){
     float q=(u-lx+dx/w)/r,z=(v-ly+dy/w)/r;
     l+=.25f*leaf((q*c+z*s)/flat,z*c-q*s,1.f/(w*r));
    }
   }
   auto stock=[=](float bg,float fg,float red){float v=(bg+(fg-bg)*ink);v+=(red-v)*l;return (unsigned char)clamp(int(v*vign+grain+.5f),0,255);};
   pix[3*i]=stock(246,14,208);pix[3*i+1]=stock(225,74,48);pix[3*i+2]=stock(180,70,28);
  }
  if(fwrite(pix.data(),1,pix.size(),stdout)!=pix.size())return 3;
 }
}
