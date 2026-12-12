#pragma once
#include "track.hpp"
namespace tide {
// Wet cherry wood, kozo and the irregular bite of a sharpened key block.
// The fibres lie still in the sheet. Broad variations in the wash move
// slowly across them in the direction of the camera's travel.
struct Dust{
 static constexpr int W=384;
 std::array<float,(W+1)*(W+1)> n;
 Dust(){
  Rand r(8491);
  for(int y=0;y<W;y++){
   for(int x=0;x<W;x++)n[y*(W+1)+x]=float(r(-1,1));
   n[y*(W+1)+W]=n[y*(W+1)];
  }
  for(int x=0;x<=W;x++)n[W*(W+1)+x]=n[x];
 }
 float operator()(float x,float y)const{
  int ix=(int)std::floor(x),iy=(int)std::floor(y);
  float a=x-ix,b=y-iy;
  const float *block=n.data()+((iy+12288)%W)*(W+1)+((ix+12288)%W);
  float p=block[0]+a*(block[1]-block[0]),q=block[W+1]+a*(block[W+2]-block[W+1]);
  return p+b*(q-p);
 }
};
inline const Dust& dust(){static const Dust field;return field;}
inline void hairs(){
 Rand r(1934531);
 for(int j=0;j<3;j++){
  for(int i=0;i<1933;i++){
   P a={r(-20,1940),r(-20,1100)};
   double slope=r(-.611,.619)+(j==2?1.238:.137);
   P b=a+polar(slope,r(1.12,17.85));
   slash(a,b,r(.27,1.4),r(-1.65,1.65));
   if(i%89==88)fill(j?0xfff1cb:0x65422f,j?.131:.073);
  }
  fill(j?paper:0x65422f,j?.121:.073);
 }
}
using Byte=uint8_t;
inline Byte byte(float n){return (Byte)std::clamp((int)(n+.5f),0,255);}
inline float cap01(float z){return std::clamp(z,0.f,1.f);}
inline Mat impress(Sheet& image,const Lens&v){
 if(image.w<3||image.h<3)return image.plain();
 int w=image.w,h=image.h;
 Mat out(w*h*3);
 const Dust& n=dust();
 auto start=image.px.data();
 float scale=w/1920.f,crisp=std::min(1.f,scale);
 float offset=v.shore?(float(1984.+v.follow.x*16.-v.x*.137)):float(v.follow.x*9.84);
 if(v.shore&&v.t<13.986){
  float look=float(diver(min(13.,v.t)).x*9.84);
  offset=float(mix(look,offset,smooth(exchange,13.986,v.t)));
 }
 float o1=sin(2.12*v.t)*.031,o2=cos(2.12*v.t)*.04;
 for(int j=0;j<h;j++){
  float y=(j+.5f)/scale;
  Byte* dst=out.data()+3*j*w;
  for(int i=0;i<w;i++){
   float x=(i+.5f)/scale;
   float grain=n(.179f*x+.04f*y,.69f*y-.023f*x);
   float tooth=n(x*.51f+3.7f,y*.61f+18.47f);
   float pulp=n(x*.172f+153.f,y*.19f+113.f);
   float warm=n(x*.058f,y*.04f+28.3f);
   float tide=n((x+offset)*.0083f,y*.0141f+41);
   float large=n(x*.011f+124.9f,y*.007f+38.f);
   float wood=y+11.72f*n(.0045f*x+94,.0056f*y+9.01f)+3.53f*n(.0111f*x,.009f*y)+.318f*pulp;
   float sawn=n(.0041f*x+4.f,wood*.148f);
   float fine=n(.009f*x+14.43f,wood*.394f+sawn*2.54f);
   float rough=n(.061f*x+1.15f,wood*.697f+fine*.374f);
   float ring=.464f*sawn+.608f*fine+.493f*rough;
   float grainy=avalanche((j*w+i)*293u+1131u)*4.6566128731e-10f-1.f;
   float dx=scale*(.79f*pulp+.34f*warm+.52f*tooth+.7f*large+.28f*grainy)+o1;
   float dy=scale*(.38f*rough+.45f*grain+1.5f*n(x*.127f+131.3f,y*.12f+24.37f)+.83f*n(.023f*x+21,.068f*y)+.14f*grainy)+o2;
   float u=std::clamp(i+dx,.001f,w-1.001f),k=std::clamp(j+dy,.001f,h-1.001f);
   int ix=int(u),iy=int(k);
   float a=u-ix,b=k-iy;
   const Byte* q=start+4*(iy*w+ix);
   auto sample=[&](int ch){
    float h1=q[ch]+a*(q[4+ch]-int(q[ch])),h2=q[w*4+ch]+a*(q[w*4+4+ch]-int(q[w*4+ch]));
    return h1+(h2-h1)*b;
   };
   float R=sample(0),G=sample(1),B=sample(2);
   float density=cap01((246-G)*.0071f+std::abs(B-R)*.0024f);
   float dry=cap01((grain+.52f*pulp+.87f*tooth+.28f*grainy+.55f*rough-1.186f)*1.36f)*crisp*(.388f+.12f*warm);
   float pinholes=.02f*cap01((warm-.53f)*2.24f);
   float skip=(dry+pinholes)*(.26f+.79f*density);
   float dip=4.7f*warm+2.89f*tide+4.1f*large+6.31f*pulp+crisp*(6.7f*grain+6.52f*tooth)+5.15f*grainy;
   float edge=0.f;
   if(ix>2&&iy>2&&ix<w-3&&iy<h-3){
    float veil=(q[-7]+q[9]+q[1-8*w]+q[1+8*w])*.25f;
    edge=cap01((veil-G-4)*.0103f);
    // The saffron ground, a fraction of a millimetre out of register.
    R+=.101f*(q[4]-R)+.034f*(q[8+4*w]-R);B+=.092f*(q[-2]-B);
   }
   float pressure=.997f-.22f*edge-.03f*n(.0048f*x+131,.0061f*y+37)*density;
   float toothiness=(dip*(.62f+.54f*density)+ring*(2.75f+12.94f*density))*(1.f-.294f*cap01((75-G)*.024f));
   R=R*pressure+skip*(245-R)+toothiness*1.087f+1.f;
   G=G*pressure+skip*(232-G)+toothiness*.98f-.41f;
   B=B*pressure+skip*(207-B)+toothiness*.88f-1.03f;
   dst[3*i]=byte(R);dst[3*i+1]=byte(G);dst[3*i+2]=byte(B);
  }
 }
 return out;
}
} // tide
