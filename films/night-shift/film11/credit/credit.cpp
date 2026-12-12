// Bread. Keep the contemporary name and the ancient stamp in the same shot.
#include "../../common/type.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
using namespace std;
float smooth(float a,float b,float t){float v=clamp((t-a)/(b-a),0.f,1.f);return v*v*(3-2*v);}
struct Type{
 Letterpress glyph;
 float x,y,w,h,on,off;
 Type(const char*s,const char*face,float ker,float size,float x0,float y0,float start,float end,bool centre=false):
   glyph(s,face,220,ker),w(glyph.w*size/220),h(glyph.h*size/220),on(start),off(end){
   x=x0+(centre?0.f:w*.5f);y=y0-(h*.41f);
 }
 void draw(unsigned char*pix,int W,int H,float time,bool copper=false)const{
  float f=smooth(on,on+.68f,time)*smooth(off,off-.66f,time);
  if(f<.0001f)return;
  float scale=W/1998.f;
  int lo=max(0,int((y-h*.51f-10)*scale)),hi=min(H,int((y+h*.51f+15)*scale));
  int a=max(0,int((x-w*.51f-16)*scale)),b=min(W,int((x+w*.51f+16)*scale));
  for(int iy=lo;iy<hi;iy++)for(int ix=a;ix<b;ix++){
   float u=(ix+.5f)/scale-x,v=(iy+.5f)/scale-y;
   float m=0;
   for(int l=0;l<4;l++)m+=.25f*glyph.mask(u+(l%2-.5f)*.49f/scale,v+(l/2-.5f)*.49f/scale,w);
   float inner=.5f*glyph.mask(u-1,v-1.45f,w)+.245f*glyph.mask(u-1.5f,v-3.12f,w);
   float soft=.25f*(glyph.mask(u+2,v+2,w)+glyph.mask(u-2,v-2,w)+glyph.mask(u+1.9f,v-2,w)+glyph.mask(u-2.2f,v+1.9f,w));
   auto p=pix+(iy*W+ix)*3;
   for(int c=0;c<3;c++){
    float a=p[c]*(1-.57f*f*inner)*(1-.48f*f*soft), target=c==0?247.f:(c==1?(copper?218.f:234.f):(copper?168.f:208.f));
    p[c]=clamp(int(.5f+a+(target-a)*f*m),0,255);
   }
  }
 }
};
int main(int argc,char**argv){
 if(argc!=7)return 2;
 string name=argv[1];int W=atoi(argv[2]),H=atoi(argv[3]),N=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 vector<unsigned char>p(W*H*3);vector<Type> lines;
 const char*roman="IowanOldStyle-Roman";
 if(name=="coast"){
  lines.emplace_back("Herculaneum, AD 79",roman,.025,46,129,915,2.21,7.47);
 }else if(name=="relic"){
  lines.emplace_back("A loaf of bread survived",roman,.011,49,138,470,2.5,13.55);
  lines.emplace_back("the eruption of Vesuvius.",roman,.011,49,138,535,2.5,13.55);
  lines.emplace_back("Its stamp bears the name",roman,.011,49,138,652,7.21,13.55);
  lines.emplace_back("of an enslaved man.",roman,.011,49,138,717,7.21,13.55);
 }else if(name=="name"){
  lines.emplace_back("Celer",roman,.075f,71,999,903,5.45,14.83,true);
 }else return 1;
 for(auto&r:lines)fprintf(stderr,"Type %.1f to %.1f, baseline %.1f\n",r.x-r.w*.5f,r.x+r.w*.5f,r.y+r.h*.41f);
 for(int j=0;j<count;j++){
  if(fread(p.data(),1,p.size(),stdin)!=p.size())return 3;
  float t=(first+j+.5f)/24.f;
  if(name!="relic"){
   float z=name=="name"?smooth(4.97f,6.29f,t):smooth(1.93f,2.82f,t)*smooth(7.54f,6.95f,t);
   if(z>.001f)for(int y=int(.53f*H);y<H;y++)for(int x=0;x<W;x++){
    float u=float(x)/W,v=float(y)/H;
    float q=name=="name"?smooth(.415f,.13f,fabsf(u-.5f)):smooth(.485f,.185f,u);
    float a=q*smooth(.544f,.79f,v)*smooth(1.21f,.888f,v)*z;
    int v0=(x+y*W)*3;
    float f=1.-a*(.34f+.19f*smooth(84,205,p[v0+1]));
    for(int c=0;c<3;c++)p[v0+c]=p[v0+c]*f+.5f;
   }
  }
  for(auto &r:lines)r.draw(p.data(),W,H,t,false);
  if(fwrite(p.data(),1,p.size(),stdout)!=p.size())return 4;
 }
}
