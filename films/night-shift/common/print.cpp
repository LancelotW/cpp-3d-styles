// Small, optional optical finishing pass. All source plates arrive as full-range display RGB.
// Each film has its own parameters for exposure, paper black, grain and optics.
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <vector>
#include <cstdlib>
using namespace std;
using uchar=unsigned char;
using u32=uint32_t;
float sq(float x){return x*x;}
float sat(float x){return clamp(x,0.f,1.f);}
float ease(float x){x=sat(x);return x*x*(3-2*x);}
u32 hash32(u32 n){n^=n>>16;n*=0x7feb352dU;n^=n>>15;n*=0x846ca68bU;return n^(n>>16);}
float randomf(u32 n){return float(hash32(n)>>8)*(1.f/16777216.f)-.5f;}
struct C{
 float r=0,g=0,b=0;
 C operator+(C y)const{return {r+y.r,g+y.g,b+y.b};}
 C operator-(C y)const{return {r-y.r,g-y.g,b-y.b};}
 C operator*(float s)const{return {r*s,g*s,b*s};}
 C operator*(C s)const{return {r*s.r,g*s.g,b*s.b};}
 C& operator+=(C y){return *this=*this+y;}
 float lum()const{return .224f*r+.693f*g+.083f*b;}
};
C lerp(C a,C b,float t){return a+(b-a)*t;}
struct Print {
 int w,h,n,cols,rows;
 float exp,contrast,satn,grain,flare,fall,warm,black,soft;
 int fadein,fadeout;
 u32 seed;
 vector<uchar> rgb;
 vector<C> p,q,tight;
 Print(int W,int H,char **arg):w(W),h(H),n(w*h),cols((w+3)>>2),rows((h+3)>>2),
  exp(exp2f(atof(arg[0]))),contrast(atof(arg[1])),satn(atof(arg[2])),
  grain(atof(arg[3])),flare(atof(arg[4])),fall(atof(arg[5])),
  warm(atof(arg[6])),black(atof(arg[7])),soft(atof(arg[8])),
  fadein(atoi(arg[9])),fadeout(atoi(arg[10])),seed(atoi(arg[11])),
  rgb(3*n),p(cols*rows),q(cols*rows),tight(cols*rows){}
 void gaussian(int radius){
  for(int pass=0;pass<4;++pass){
   int step=pass&1?cols:1,count=pass&1?cols:rows,length=pass&1?rows:cols;
   for(int a=0;a<count;a++){
    int offset=pass&1?a:a*cols;C s;
    auto sample=[&](int x){return p[offset+step*clamp(x,0,length-1)];};
    for(int i=-radius;i<=radius;i++)s+=sample(i);
    for(int i=0;i<length;i++){
     q[offset+step*i]=s*(1.f/(2*radius+1));
     s+=sample(i+radius+1)-sample(i-radius);
    }
   }
   p.swap(q);
  }
 }
 C read(int k)const{return C{float(rgb[k]),float(rgb[k+1]),float(rgb[k+2])}*(1.f/255.f);}
 void light(){
  fill(p.begin(),p.end(),C{});
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   C v=read((x+w*y)*3);
   float z=ease((v.lum()*.7f+max({v.r,v.g,v.b})*.3f-.41f)*2.5f);
   p[(y>>2)*cols+(x>>2)]+=v*(z*(.5f+.5f*z)/16.f);
  }
  gaussian(max(1,int(w*.00113f+.5f)));tight=p;
  gaussian(max(2,int(w*.0045f+.5f)));
  for(int i=0;i<cols*rows;i++)p[i]=(p[i]*.34f+tight[i]*.66f)*flare;
 }
 C halo(int x,int y)const{
  float a=(x-1.5f)*.25f,b=(y-1.5f)*.25f;
  int i=int(floorf(a)),j=int(floorf(b));a-=i;b-=j;
  int x0=max(i,0),x1=min(i+1,cols-1),y0=max(j,0)*cols,y1=min(j+1,rows-1)*cols;
  return lerp(lerp(p[y0+x0],p[y0+x1],a),lerp(p[y1+x0],p[y1+x1],a),b);
 }
 bool process(int f,int total){
  if(fread(rgb.data(),1,rgb.size(),stdin)!=rgb.size())return false;
  const float envelope=(fadein?ease(float(f+1)/(fadein+1)):1.f)*
                     (fadeout?ease(float(total-1-f)/fadeout):1.f);
  if(flare>0)light();
  u32 phase=hash32(f*0x652c7343U+seed);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   const int i=y*w+x,k=3*i;
   C c=read(k);
   const float l=c.lum();const float b=ease((.44f-l)*2.5f);
   c=lerp({l,l,l},c,satn);
   const float d=2.27f*sq((x+.5f)/w-.5f)+1.35f*sq((y+.5f)/h-.5f);
   const float v=exp*(1-fall*d*(.54f+.46f*d));
   c=c*v+C{1,1,1}*((l-.365f)*(contrast-1)+black*b);
   c+=C{.026,.004,-.031}*(warm*(.12f+l*.7f));
   if(flare>0)c+=halo(x,y)*C{1.12f,1.005f,.955f}*(1.f-.79f*l);
   float g=(randomf(phase^i*0x41b642e5U)+randomf(phase+i*0xaddb6b71U))*
           (grain*(.49f+1.83f*l*(1.f-l)));
   auto put=[&](float a){
    if(soft>0&&a>1.f-soft)a=1-soft+soft*(1-expf(-(a-(1-soft))/soft));
    return static_cast<uchar>(clamp(int((a*255.f+g)*envelope+.5f),0,255));
   };
   rgb[k]=put(c.r);rgb[k+1]=put(c.g);rgb[k+2]=put(c.b);
  }
  return fwrite(rgb.data(),1,rgb.size(),stdout)==rgb.size();
 }
};
int main(int argc,char **argv){
 if(argc!=18)return 64;
 int w=atoi(argv[1]),h=atoi(argv[2]),n=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(first<0||w<64||h<48||first+count>n)return 65;
 Print p(w,h,argv+6);
 for(int j=first;j<first+count;j++)if(!p.process(j,n)){fprintf(stderr,"Short frame %d\n",j);return 3;}
 return 0;
}
