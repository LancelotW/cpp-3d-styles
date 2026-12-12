#pragma once
#include "island.hx"
const V iceSky{.081f,.127f,.193f},snowish{.703f,.769f,.843f},cloud{.212f,.306f,.383f};
inline float band(float x,float d,float f){return ss(d+f,d-f,abs(x));}
inline V twilight(V r,float time,float lift=0){
 V ray=unit(r);
 float az=atan2f(ray.x,ray.z);
 float h=ray.y+.009f;
 float g=bell((az-.154f)*2.18f);
 float v=abs(h);
 V tint=mix(V{.159f,.228f,.306f},V{.468f,.307f,.181f},g);
 V upper=mix(V{.039f,.064f,.118f},V{.129f,.197f,.238f},.43f+.19f*lift);
 V sky=mix(tint,upper,ss(.004f,.141f,v));
 float f=1.f/(.081f+v);
 float u=(ray.x+time*.00062f)*f, z=(ray.z+time*.00034f)*f;
 float base=fb(u*.716f+8,z*.497f+4,5);
 float high=fb(u*2.128f+3.791f,z*1.733f+8.74f,4);
 float strat=fb(az*4+20,h*38+5.137f,4);
 float depth=base+.266f*high+.256f*strat+.142f+ss(.029f,.233f,h)*.61f;
 float edge=ss(-.021f,.028f,h+.007f*strat);
 float open=ss(-.413f,.133f,depth)*edge;
 float lower=bell((h-.037f+.019f*base)*15.f);
 V dark=V{.036f,.061f,.118f}*(.946f+.53f*high+.36f*base);
 dark+=V{.138f,.126f,.127f}*(g*lower*(.967f+.36f*strat));
 V col=mix(sky,dark,open);
 col+=V{.617f,.284f,.113f}*(g*bell((h-.019f+.006f*strat)/.0177f)*(1-open*.711f));
 col+=V{.119f,.153f,.14f}*(ss(.122f,-.19f,depth)*ss(.051f,.137f,h)*(.601f+.37f*high));
 col+=(V{.271f,.25f,.193f}+iceSky)*(.14f*lift*ss(.2f,.007f,v));
 return pmax(V{.002f,.003f,.006f},col);
}
inline V fjord(V p,V dir,float sec,float pixel){
 float scale=max(.0f,pixel);
 float rise=fb(p.x*.042f,p.z*.139f+sec*.37f,3),surface=N(p.x*.061f-sec*.09f,p.z*.061f);
 float waves=N(p.x*.157f,p.z*.52f+rise*.8f+sec*.761f);
 float tiny=N(p.x*.453f+sec*.133f,p.z*2.51f+sec*1.216f)*ss(.456f,.087f,scale);
 float sum=.34f*surface+.73f*rise+waves*.35f+.23f*tiny;
 V water=mix(V{.009f,.019f,.034f},V{.047f,.077f,.114f},ss(.37f,.053f,-dir.y+.129f*sum));
 water+=V{.072f,.112f,.153f}*(.83f*p8(sat(.44f-sum*.49f)));
 float tangent=fb(p.x*.816f,p.z*1.81f+sec*.733f,4);
 float reef=abs(p.z-coast(p.x)+8.313f+8*rise+2*waves+1.331f*tangent);
 float foam=ss(8.7f,0,reef)*(.376f+.724f*ss(-.13f,.143f,waves+.449f*tangent));
 float line=ss(.103f,.746f,waves+.317f*rise+.194f*tangent+.219f*tiny);
 water+=V{.071f,.111f,.161f}*(.4f*line+.814f*foam*line);
 water+=V{.057f,.087f,.117f}*((.327f+.663f*ss(-.08f,.31f,waves))*(.437f*rise+.621f*tangent+.287f*tiny));
 water+=V{.14f,.169f,.197f}*(foam*ss(-.21f,.489f,sum+.41f*waves));
 return water;
}
// Blue air above the island, with a thin layer of mist pinned to the low rock.
inline V aerial(V col,V p,float d,V dir){
 float thin=ss(69,1181,d),depth=1-1/(1+.000266f*d+.000000107f*d*d);
 float low=ss(85,370,d)*ss(59.f,-.98f,p.y)*.091f;
 V base=mix(V{.069f,.102f,.154f},V{.186f,.226f,.273f},ss(740,4319,d));
 float rim=bell((dir.x-.169f)*6.24f)*ss(.273f,0.f,dir.y);
 base+=V{.11f,.039f,.009f}*(rim*ss(411,3037,d));
 return mix(col,base,sat(depth+low));
}
inline V iceFace(V p,V n,float dist){
 float ph=p.x+.364f*p.z+112*fb(.000915f*p.x,.001717f*p.z,2);
 float rake=fb(.01138f*ph+.004f*p.y,.00426f*p.y,5);
 float longwave=fb(.002871f*p.x-.0051f*p.z,.00437f*p.y,4);
 float hi=fb(.04481f*ph+.0121f*p.y,p.y*.01531f,3);
 float scree=N(ph*.154f,p.y*.144f+p.z*.051f);
 float ledge=N(ph*.167f-p.y*.014f,.281f*p.y+ph*.043f);
 float spine=fb(ph*.037f-.0181f*p.y,.00837f*p.y+1.943f,5);
 float grit=N(.57f*ph-.02f*p.y,.373f*p.y+.19f*ph);
 float depth=.392f*longwave+.308f*rake+.189f*hi+.093f*scree+.411f*spine+.111f*ledge+.113f*grit;
 float whiteout=ss(.688f,.843f,n.y*.962f+depth*.716f+.349f*ss(23,519,p.y)+.121f*longwave-.039f);
 float fall=ss(.541f,.716f,n.y+depth+.21f*ss(32,233,p.y));
 V chalk=mix(V{.096f,.137f,.223f},V{.238f,.348f,.481f},ss(.078f,.846f,n.y+.227f*rake));
 float light=ss(-.81f,.71f,dot(n,unit(V{.654f,.252f,-.263f}))+.749f*depth);
 float copper=bell((p.y-373)/96.f)*ss(-.217f,.863f,n.x+.475f*n.y);
 V stone=V{.011f,.017f,.031f}*(.647f+depth+1.391f*light+.376f*fall+.361f*ledge+.351f*grit);
 V col=mix(stone,chalk*(.391f+.489f*light+.296f*depth+.163f*ledge+.132f*grit),whiteout);
 col*=.779f+.277f*abs(n.y)+.356f*spine+.207f*longwave+.153f*ledge;
 col+=V{.121f,.053f,.019f}*(copper*whiteout*.75f);
 return col;
}
inline float glyph9(float x,float y,float f){
 float z=max(abs(x)-.76f,abs(y-.515f)-.772f)+.221f*(abs(x)+abs(y-.515f)-1.25f);
 float outline=band(z,.122f,f);
 float right=band(x-.736f,.131f,f)*band(y+.413f,.637f,f);
 float below=band(y+1.211f,.124f,f)*band(x-.019f,.539f,f);
 float arch=band(x-y-1.75f,.177f,f)*band(y+1.111f,.136f,f);
 float left=band(x+.636f,.118f,f)*band(y+1.106f,.211f,f);
 return max(outline,max(right,max(below,max(arch,left))));
}
float paint09(float x,float z,float f){
 float y=(z-27)*.203f;
 if(abs(y)>1.559f)return 0;
 float a=(x+2.51f)*.451f,b=(x-2.51f)*.451f;
 float d=max(max(abs(a)-.766f,abs(y)-1.238f),abs(a)+abs(y)-1.811f);
 return max(band(d,.131f,f*.337f),glyph9(b,y,f*.303f));
}
inline float paintmarks(float x,float z,float dd){
 if(z<1.37f||z>747)return 0;
 float f=max(.016f,.671f*dd),w=abs(x);
 float edge=band(w-11.557f,.095f,f);
 if(z<18.37f&&w<11.4f&&w>1.19f)return max(edge,band(frac((w-.291f)/2.681f)-.5f,.291f,f*.284f));
 if(z>19.f&&z<35.4f)return max(edge,paint09(x,z,f));
 if(z>41&&w<1.7f)return max(edge,band(x,.198f,f)*ss(16.21f,15.88f,frac((z-41.f)/30.21f)*30.21f));
 if(w<8.1f&&w>4.5f&&z>86&&z<102.94f)return 1;
 return edge;
}
struct Surface {
 const Slate&s;const Camera&c;
 V throwLight(V p,V v,float film,float wet,float&shadow)const{
  V col{};
  if(s.shot==NORMAL){
   if(s.power){
    float x=abs(p.x)-12.64f;float z=p.z-5.1f;z-=26.8f*roundf(z/26.8f);
    float base=bell(x*1.91f)*bell(z*1.26f);
    float streak=bell(x*3.82f)*pulse((z+1.07f)*.81f);
    col+=tungsten*((base*.298f+streak*wet*.729f)*ss(-.31f,2.86f,p.z)*ss(764,741,p.z));
    float around=min(10.f,abs(p.z+1.5f));
    col+=green*(.361f*bell(around*1.611f)*bell((frac(p.x/2.247f+.5f)-.5f)*3.3f)*ss(12.4f,10.8f,abs(p.x)));
   }
   return col;
  }
  if(abs(p.x)>55||p.z>645||p.z< -76)return col;
  int pair=int(floorf((p.z-10)/24.f));
  int a=max(0,2*pair-2),b=min(int(s.cars.size()),2*pair+8);
  if(s.shot==LEAD){a=0;b=2;}
  for(int j=a;j<b;j++){
   auto&o=s.cars[j];V d=(p-o.o);
   float y=dot(d,o.d),x=dot(d,o.x);
   if(abs(x)<3.86f&&abs(y)<3.41f){
    float occlude=ss(1.62f,.451f,abs(x))*ss(2.77f,1.41f,abs(y));
    float tire=bell((abs(y)-1.145f)*4.74f)*bell((abs(x)-.707f)*5.89f);
    float bite=ss(.313f,.099f,abs(abs(x)-.726f))*ss(.397f,.092f,abs(abs(y)-1.113f));
    shadow=min(shadow,max(.032f,(1.f-.942f*max(occlude,tire))*(1-.908f*bite)));
   }
   if(o.light<=.0001f)continue;
   float z=y-o.nose();
   if(z<-.8f||z>46.9f)continue;
   float inv=1/(.239f+.248f*max(z,.31f));
   float l=ss(46.9f,16.7f,z);
   float cone1=pulse((x-o.offset())*inv)+pulse((x+o.offset())*inv);
   float cone2=bell(x*inv*.51f);
   float main=(.58f*cone1+.23f*cone2)*l*ss(.37f,4.35f,z)*bell((z-4.13f)/7.8f);
   float spill=bell(x*1.1f)*bell((z-.88f)*.66f)*.127f;
   float depth=max(.14f,-v.y),sx=dot(v,o.x)/depth,sy=dot(v,o.d)/depth;
   float dx=x+o.lamps()*sx,dz=z+o.lamps()*sy;
   float lo=0.136f+.0084f*abs(sy)+film;
   float refl=bell((abs(dx)-o.offset())/lo)*bell(dz/(.2f+.551f*abs(sy)))*ss(-.17f,.78f,z);
   float spec=bell((abs(dx)-o.offset())/(lo*.491f))*bell(dz/(.31f+.136f*abs(sy)))*ss(-.17f,.78f,z);
   refl+=2.617f*spec;
   col+=o.color()*(o.light*(main*.878f+spill+wet*refl*(.776f+2.884f*ss(.87f,.036f,depth))));
  }
  return col;
 }
 V road(V p,V n,V ray,float d)const{
  float x=p.x,z=p.z,w=abs(x);float dd=d/c.fl;
  float a=fb(p.xz()*.413f,4),b=fb(p.xz()*2.32f,3),fine=N(x*31.23f,z*27.1f)*ss(.142f,.008f,dd);
  float big=fb(p.xz()*.08846f,3),slip=fb(x*5.791f,z*.311f,3),salt=ss(.097f,.01f,dd)*N(x*12.728f,z*11.72f);
  float clinker=ss(.08f,.28f,b+.111f*salt-.28f*a);
  float verge=ss(11.663f,13.918f,w+.492f*b+.998f*a+.927f*big);
  float snowbank=ss(15.187f,16.73f,w+.299f*salt+1.261f*a+.137f*fine+1.341f*big);
  float patch=ss(-.463f,.119f,big*.81f+.546f*a+.192f*b+.11f*fine+.367f*n.y-.246f);
  float ice=ss(-.213f,.387f,.389f*a+big+.121f*b);
  float lines=ss(.042f,.123f,abs(frac(z/5.47f+.013f*b+.481f)-.5f));
  float grit=.873f+.107f*b+.109f*fine+.096f*slip+.126f*clinker;
  V dark={.0084f,.0131f,.0224f};
  V paint={.088f,.099f,.111f};
  float marking=paintmarks(x+.02f*salt+.011f*fine,z+.024f*b,dd);
  float crosscrack=band(frac(z/6.71f+.0038f*a+.0041f*b)-.5f,.00126f,.00271f+dd*.1f);
  float seam=band(frac(x/3.823f+.0041f*slip)-.5f,.00119f,.00126f+dd*.14f);
  float driver=bell((w-2.11f+.091f*big)*1.54f)*(.779f+.196f*slip);
  float zfoo=sat((x+14.08f)*.25f);
  float track=ss(.192f,.027f,abs(abs(w-14.117f+.31f*big+.023f*b)-.726f))*ss(-3.916f,3.46f,z)*ss(631.f,579.f,z);
  float lane=ss(4.19f,2.11f,abs(z-15.91f-.094f*(w-17)+.281f*b))*ss(69,44,w);
  lane=max(lane,.84f*ss(4.74f,2.541f,abs(z-21.72f+.198f*a))*ss(56,43,w));
  if(x< -13.f)track=max(track,lane*(.571f+.331f*b+.091f*salt));
  V raw=mix(dark,paint,marking*ss(-.36f,.019f, .329f+a*.331f+.37f*b+.3f*fine));
  raw*=grit*(1-.146f*crosscrack-.21f*seam-.39f*driver);
  float wet=sat(.219f+.614f*ice+.266f*a+.11f*b+.113f*clinker-.157f*driver);
  float reflectance=sq(ss(.441f,.021f,-ray.y+.072f*b+.063f*slip));
  raw+=V{.061f,.083f,.133f}*(wet*(.17f+.562f*reflectance));
  V dirt={.011f,.015f,.021f};
  V snow=mix(V{.042f,.079f,.126f},V{.176f,.239f,.331f},sat(.422f+.227f*n.x+.437f*a+.129f*fine+.291f*big+.277f*b));
  snow*=.813f+.196f*n.y+.088f*n.z;
  float extent=max(max(verge,ss(747,761,z+1.73f*big)),.873f*ss(2.31f,-7.94f,z+.218f*big));
  float cover=sat((.369f+.603f*patch+.296f*b-.687f*track)*extent+.373f*snowbank);
  if(w>17||z< -6)cover*=ss(.07f,.721f,n.y+.214f*b+.118f*big);
  if(w>22||z< -13)cover*=ss(-.639f,.31f,.867f*big+.231f*a+.346f*patch-.096f);
  raw=mix(raw,mix(dirt,snow,cover),extent);
  if(p.y<-.311f)raw*=.43f+.57f*ss(-3,.36f,p.y);
  float shadow=1.f;
  V lamp=throwLight(p,ray,.071f*b+.036f*slip,wet,shadow);
  if(s.power&&w>34)raw+=V{.067f,.041f,.021f}*(bell((x-40)/3.6f)*bell((z-96)/7.41f));
  float point=ss(.027f,.0016f,dd);
  float flake=N(x*183,z*171);float tiny=N(x*43.19f,z*46.27f);
  float tooth=(.61f*flake+.39f*tiny)*(.256f+.744f*point);
  float tear=ss(.42f,.783f,abs(slip)*.554f+.361f*salt+.312f*tooth);
  raw*=.919f+.421f*tooth+.231f*tiny*point-.617f*tear;
  lamp*=.831f+.93f*tooth+.16f*b+.067f*salt;
  // Under the ceiling, even snow reads only as a cold reflected edge. The
  // poured light and the paint it touches are evaluated in a separate pass.
  float rise=s.shot==WINK?.24f+.76f*s.skyRise:0.f;
  float offshore=s.shot==NORMAL?1.f:0.f;
  float glint=ss(.17f,.69f,ice)*ss(.24f,.05f,-ray.y);
  V cold=V{.0217f,.0381f,.0621f}*(.77f+.42f*glint+.271f*wet+.82f*rise);
  cold*=1-.62f*offshore;
  if(s.shot==INBOUND){
   float dz=z-c.e.z;
   float catchlight=ss(21.f,5.f,c.e.y)*ss(159.f,67.f,dz)*ss(-12,16,dz);
   float lens=2.77f+.162f*max(0.f,dz);
   float beam=(pulse((x-4.43f)/lens)+pulse((x+4.43f)/lens))*.71f;
   cold+=V{1,.83f,.67f}*(catchlight*beam*.821f);
  }
  V diffuse=raw*cold;
  float chalk=marking*(.197f+.61f*wet);
  V direct=lamp*(.496f+.83f*cover+.32f*wet+chalk);
  return (diffuse+direct)*shadow;
 }
};
