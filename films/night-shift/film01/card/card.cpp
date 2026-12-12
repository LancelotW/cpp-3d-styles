// A barely legible low ridge under wind-polished ice. The foil letters catch the nose light.
#include "../../common/type.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
using namespace std;
using U=uint32_t;
float h(U x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return (x>>8)*5.96046448e-8f;}
float sq(float x){return x*x;}
float curve(float x){x=clamp(x,0.f,1.f);return x*x*(3.f-2.f*x);}
float n(float x){int i=floorf(x);float t=curve(x-i);return h(i)*(1-t)+h(i+1)*t;}
int main(int argc,char**argv){
 if(argc!=7)return 64;
 int w=atoi(argv[2]),b=atoi(argv[3]),N=atoi(argv[4]),fr=atoi(argv[5]),cnt=atoi(argv[6]);
 Letterpress line("BORROWED LIGHT","AvenirNextCondensed-Medium",168,.24f);
 vector<unsigned char> out(w*b*3);vector<float> ridge(w),glow(w);
 for(int i=0;i<w;i++){float x=float(i)/w;ridge[i]=.694f-.049f*n(x*7+1)-.025f*n(x*16+2)-.012f*n(x*45+3)-.006f*n(x*140+4)-.0018f*n(x*400+5)+.065f*expf(-sq((x-.53f)*6.f));}
 for(int j=fr;j<fr+cnt;j++){
  float t=j/float(N-1),fade=curve((1-t)/.232f);
  for(int i=0;i<w;i++)glow[i]=expf(-sq(((i+.5f)/w-1.25f*t+.13f)*11));
  for(int y=0;y<b;y++){
   float v=(y+.5f)/b,az=expf(-sq((v-.655f)*11)),veil=expf(-sq((v-.674f)*4.f));
   for(int x=0;x<w;x++){
    int p=y*w+x;float u=(x+.5f)/w,px=u-.5f,py=(v-.477f)*b/w;
    float spot=expf(-sq(px*4));float z=curve(.5f+(ridge[x]-v)*b);
    float a=spot*(.33f+az*1.6f+veil*1.4f)*z;
    float l=line.mask(px,py,.365f+.003f*t);
    float m=l*(1-.075f*h(p*987761u))*(.94f+glow[x]*.22f);
    float grain=3.4f*(h(p+829707u*j)+h(573571u*p+54321u*j)-1);
    auto put=[&](float c){return (unsigned char)clamp(int(c*fade+.5f),0,255);};
    out[3*p]=put(4+2*z+3.2f*a+241*m+grain);
    out[3*p+1]=put(8+3*z+3.7f*a+222*m+grain);
    out[3*p+2]=put(11+6*z+4.4f*a+189*m+grain);
   }
  }
  if(fwrite(out.data(),1,out.size(),stdout)!=out.size())return 2;
 }
}
