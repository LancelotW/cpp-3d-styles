#pragma once
#include "mesh.hpp"

namespace Airstrip {
using S=Surface;
// Co-ordinates start at the left-hand elevated edge lamp.  The inside edge
// of the strip and the next light stations line up with the field camera.
constexpr float edge=1083.f, middle=12640.f, interval=26800.f;
inline float height(float x,float z){
 float mass=fractal(x*.00081f-32,z*.000571f,3);
 float bank=ss(649.f,-460.f,x+mass*292.f+noise(x*.0041f,z*.0017f)*75);
 if(bank==0)return 0.f;
 float lump=fractal(x*.0036f+2.94f,z*.00231f+.19f);
 float grit=noise(x*.021f,z*.018f);
 float ridge=ss(70.f,-520.f,x+129.f*mass+54.f*grit)*ss(-1580.f,-290.f,x);
 float clump=ss(461.f,-141.f,x+441.f*mass+86.f*lump);
 float drift=ss(2800,1210,abs(z))*ss(250,-180,x);
 float wind=ss(-20,-2700,x);
 float close=ss(5600,1150,abs(z));
 float peak=bank*(33.f+56.f*clump+77.f*ridge+58.f*mass+36.f*lump+8.5f*grit+57.f*drift);
 // The lee side of the frangible coupling has a little melt hollow.
 float pocket=expf(-sq((x-28.f)/152.f)-sq((z-16.f)/136.f));
 float bankEdge=ss(-13600,-4520,x)*wind*(170.f+320.f*mass+117.f*lump);
 float eddy=hill((x+117.f)/177.f)*spot((z+99.f-.23f*x)/187.f);
 float ridgelet=eddy*(81.f+37.f*lump+12.f*grit+21.f*mass);
 return max(0.f,peak*(.81f+close*.25f)-pocket*28.f+bankEdge+ridgelet);
}
inline void landscape(Mesh&m){
 m.triangles.reserve(350000);
 constexpr int W=248;
 vector<Vertex> prev(W+1),ring(W+1);
 float last=0;
 for(float z=-1470;z<760000;){
  float halfw=(z+2450.f)*.279f+241.f,center=173.f-.037f*z;
  float dx=2.f*halfw/W,dz=5.41f+.011f*max(z-448.f,0.f);
  if(z>24000)dz+=(z-24000.f)*.021f;
  for(int i=0;i<=W;i++){
   float x=center+halfw*(i*(2.f/W)-1.f);
   float f=height(x,z);
   V n=Y;
   if(x<1130){
    float a=height(x+dx,z),b=height(x-dx,z),c=height(x,z+dz),d=height(x,z-dz);
    n=unit({(b-a)/(2*dx),1,(d-c)/(2*dz)});
   }
   ring[i]={{x,f,z},n};
   if(last!=0&&i>0)m.quad(prev[i-1],prev[i],ring[i],ring[i-1],S::runway);
  }
  last=z;z+=dz;ring.swap(prev);
 }
}
inline void chip(Mesh&m,V p,float r,float h,float state,Surface material,Dice&dice){
 float yaw=dice(-pi,pi);
 float warp=dice(.51f,1.f);
 V a=p+V{dice(-.4f,.4f)*r,h,dice(-.28f,.28f)*r};
 float cut=dice(.21f,.89f);
 int count=4+(state>.19f)+(state>.57f);
 V crown[6],root[6];
 for(int i=0;i<count;i++){
  V delta=turn(tau*float(i)/count+dice(-.29f,.29f));
  delta.z*=warp;
  delta=roundY(delta,yaw)*r*dice(.71f,1.15f);
  crown[i]=p+delta*cut+Y*h*dice(.5f,.97f);
  root[i]=p+delta-Y*(r*.24f);
 }
 for(int i=0;i<count;i++){
  int j=(i+1)%count;
  m.flat(a,crown[i],crown[j],material,state);
  m.face(crown[i],root[i],root[j],crown[j],material,state);
 }
}
inline void drift(Mesh&m){
 Dice dice{962};
 for(int j=0;j<312;j++){
  float x=dice(-510,1030);
  float z=dice(-1080,2660);
  float spread=dice(11,134);
  float r=dice(1.4f,7.42f);
  if(x<226.f&&dice()<.57f)r*=1.5f;
  bool dirty=dice()<(.28f+.19f*ss(-300.f,671.f,x));
  int ct=2+int(15*dice());
  for(int i=0;i<ct;i++){
   float v=x+dice(-spread,spread),u=z+dice(-spread,spread);
   if(sq(v)+sq(u)<sq(61.f))continue;
   float h=height(v,u);
   float size=r*dice(.29f,1.31f);
   if(x<87.f&&z<181.f)size*=.64f;
   if(h<3.1f&&size>6)size*=.52f;
   float mass=dice(.37f,1.15f)*size;
   Surface k=dirty?(dice()<.81f?S::granite:S::salt):(dice()<.37f?S::salt:S::snow);
   chip(m,{v,h-size*.29f,u},size,mass,dice(),k,dice);
  }
 }
 // Broken pieces from the blade of the plough follow its wavering course.
 for(int j=0;j<1910;j++){
  float z=dice(-850,25800);
  float x=246.f+dice(-414,399)+213.f*noise(z*.00034f,7);
  float r=dice(3.5f,49.f)*dice(.21f,1.07f);
  float h=height(x,z);
  if(z<600.f)r*=.43f;
  if(h>8)chip(m,{x,h-r*.56f,z},r*1.25f,r*dice(.51f,1.2f),dice(),dice()<.045f?S::granite:S::snow,dice);
 }
}
inline void station(Mesh&m,float x,float z){
 V base{x,0,z};
 m.lathe({{60,10},{60,63},{42,78},{42,170},{58,193},{93,230},{116,238},
          {117,261},{89,274},{82,282},{0,282}},S::roadMetal,24,base);
 m.lathe({{81,278},{86,295},{80,301},{85,309},{83,329},{86,345},
          {85,363},{82,375},{75,395},{58,409},{25,419},{0,421}},S::roadGlass,24,base);
 for(float side:{-1.f,1.f}){
  m.rod(base+X*side*103+Y*258,base+X*side*103+Y*272,9,S::roadMetal,7);
 }
}
inline void populate(Mesh&m){
 landscape(m);drift(m);
 for(int j=1;j<27;j++)for(float side:{0.f,1.f})station(m,side*(2.f*middle),j*interval);
 for(int i=0;i<19;i++)for(int side:{-1,1}){
  V p{middle+side*19160.f,0.f,30400.f+i*34000.f};
  m.rod(p,p+Y*1130,31.f,S::marker,8);
  m.rod(p+Y*898,p+Y*1099,34.f,S::stripe,8);
 }
}
inline V farSky(V dir,float time){
 // Looking down the valley with a long lens. Wind tears sheets out of a
 // low inversion. The closer walls have diagonal snow gullies, the distant
 // faces almost disappear into the blue-grey air above the pavement.
 float x=dir.x, y=dir.y;
 float bank=fractal(x*14.92f+.008f*time+3.69f,y*88.26f-5.91f+4.2f*x,4);
 float veil=fractal(x*46.61f+.016f*time,y*191.f-7.41f*x+4.61f+.38f*bank,4);
 float slash=fractal(31.8f*x+7.134f,218.f*y+7.16f*x-2.89f+.27f*bank,3);
 float depth=ss(.016f,.064f,y+.012f*bank+.006f*veil);
 float skyGap=ss(.14f,.73f,.46f*bank+.47f*slash+.4f*veil+.17f);
 V sky=mix(rgb(34,41,53),rgb(11,17,29),depth);
 sky*=.76f+.34f*bank+.19f*veil+.082f*slash;
 sky+=rgb(21,32,38)*((.27f+.73f*skyGap)*hill((y-.031f+.016f*bank)/.023f));
 float farTop=fractal(49.13f*x-3.12f,7.169f,7);
 float shear=fractal(29.57f*x+8.28f,75.13f,6);
 float ridge=.009f+.046f*abs(x-.001f)+.0096f*farTop+.0017f*noise(531.f*x,3.773f)+.00142f*noise(864.1f*x,2.61f);
 float wall=max(.49f*(-.032f-x),.61f*(x-.034f))-.005f;
 float crag=wall+.013f*shear+.005f*farTop+.0017f*noise(x*422.f,7.14f);
 float turn=(x<0?-1.f:1.f);
 float ledge=x+.21f*turn*y+.0047f*bank+.0011f*slash;
 float rake=fractal(ledge*126.f-67.f*y,18.f+97.f*y+22.4f*x,4);
 float grit=fractal(ledge*401.f-171.f*y,54.f*y+111.f*x+.43f*rake,4);
 float seam=fractal(ledge*91.f+44.f*y,-11.43f+221.f*y+99.f*x,4);
 float white=ss(.07f,.58f,.57f*rake+.33f*grit+.44f*seam+.21f*bank+.12f*shear);
 float powder=ss(-.17f,.63f,.42f*rake+.28f*seam+.31f*grit+.15f*farTop);
 V far=mix(rgb(14,20,31),rgb(27,35,46),powder)*(.91f+.14f*bank+.15f*seam);
 V close=mix(rgb(7,11,17),rgb(20,30,46),white)*(.91f+.19f*seam+.16f*shear+.18f*grit);
 sky=mix(sky,far,ss(-.00019f,.00027f,ridge-y));
 sky=mix(sky,close,ss(-.00022f,.00017f,crag-y));
 float ground=ss(.015f,-.0017f,y+.0031f*veil+.0034f*bank);
 float sheet=ss(.34f,.92f,.61f*veil+.37f*bank+.42f*slash+.31f)*ss(.036f,.008f,y);
 V haze=mix(rgb(20,27,38),rgb(34,41,51),ss(.091f,.021f,abs(x)));
 float ribbons=hill((y-.012f+.005f*veil-.038f*x)/.0037f)*ss(-.31f,.49f,.72f*bank+.48f*slash);
 float streamer=hill((y-.0053f+.0017f*bank-.0023f*slash)/.0035f);
 float gust=ss(-.46f,.49f,veil+.33f*slash);
 V air=mix(sky,haze,sat(.73f*ground+.21f*sheet+.29f*ribbons));
 return air+rgb(17,22,29)*(gust*streamer*ss(.113f,.023f,abs(x)));
}
inline V atmosphere(V c,V p,V dir,float distance,float time){
 if(distance<6400)return c;
 float alpha=1.f-expf(-max(0.f,distance-6400.f)*.0000087f);
 float wind=fractal(.0017f*p.x-.144f*time,.00084f*p.z+.63f,3);
 float wash=ss(-.12f,.65f,wind)*ss(9000,65100,distance);
 alpha=sat(alpha+.16f*wash);
 V fog=mix(rgb(24,30,41),rgb(32,39,50),ss(-.004f,.007f,dir.y));
 float vapour=ss(.094f,.016f,abs(dir.x))*ss(36000,122000,distance);
 fog+=rgb(15,18,23)*(vapour*(.87f+.21f*wind));
 return mix(c,fog,alpha);
}
inline V ground(V p,V n,V d,const Camera&cam,float depth){
 float x=p.x,z=p.z,foot=depth/cam.f;
 float micro=ss(8.6f,.71f,foot),medium=ss(62.f,6.f,foot);
 float crest=fractal(.00093f*x-17.f,z*.00036f,3);
 float wind=noise(.00483f*x+4.f,z*.001412f);
 float gran=noise(x*.0191f+2.71f,z*.0203f-.91f);
 float fine=micro>0.f?noise(x*.1127f,z*.1284f)*micro:0.f;
 float fine2=micro>0.f?noise(x*.53f+61.05f,z*.45f+8.61f)*micro:0.f;
 float powder=ss(-1.2f,17.4f+8.f*medium,p.y+crest*6.7f+gran*4.92f+wind*2.58f+fine*2.39f)
               *ss(785.f,260.f,x+127.f*crest+42*gran);
 V c{};
 if(powder<1){
  float skate=fractal((x-3.69f)*.00291f,(z-45.11f)*.000147f,3);
  float melt=ss(-.1f,.7f,.55f*wind+.39f*crest+.28f*gran+.67f*skate+.21f*fine);
  float patches=ss(-.64f,.8f,.43f*crest+.73f*skate+.32f*wind);
  float longGrain=noise(x*.0245f-10.71f,z*.00281f)*medium;
  float chalk=line(95.f,max(1.8f,foot),x-edge+13.f*gran+6.7f*fine+3.78f*fine2+6.3f*wind);
  float centre=line(198.f,max(11.f,1.24f*foot),x-middle+8.14f*wind)
               *ss(15600.f,14400.f,frac((z-6600.f)/30210.f)*30210.f);
  float marks=max(chalk,centre);
  float old=ss(-.39f,.21f,.73f*crest+.26f*wind+.32f*gran+.48f*fine+.41f*fine2+.43f*longGrain+.28f);
  float edgeIce=ss(870.f,11.f,x+213.f*crest+46.f*fine)*ss(-.06f,.72f,.53f*wind+.33f*gran+.61f*skate);
  float rubber=spot((abs(x-middle)-2418.f-skate*151.f)/530.f);
  float seam=line(8.6f,max(2.f,foot),abs(frac((x-2630.f+32.f*wind+11.f*gran)/3722.f)-.5f)*3722.f);
  float tooth=sat(.17f+.134f*melt+.31f*patches+.082f*wind+.28f*longGrain+.16f*gran+.13f*fine+.235f*fine2);
  float horizon=ss(.131f,.003f,-d.y+.011f*longGrain+.007f*gran);
  c=mix(rgb(6,9,14),rgb(15,21,30),tooth);
  c+=rgb(20,25,34)*((.18f+1.05f*patches)*melt*(.44f+.69f*horizon));
  float pool=ss(.011f,.75f,wind*.46f+skate*.41f+crest*.62f+.21f*longGrain);
  float rake=ss(-.021f,.71f,.42f*gran+.38f*longGrain+.4f*fine+.43f*wind);
  float flash=ss(.003f,.071f,abs(d.x))*ss(.18f,.004f,-d.y);
  c+=rgb(32,40,51)*(pool*(.11f+.81f*rake)*(.49f+.43f*flash));
  c+=rgb(15,22,32)*(.24f+.87f*edgeIce)*edgeIce;
  c*=1-.41f*rubber-.32f*seam;
  V mark=mix(rgb(23,31,39),rgb(51,62,73),(.31f+.66f*tooth)*(.76f+.34f*melt));
  c=mix(c,mark,marks*(.33f+.67f*old));
  c*=max(.11f,.92f+.19f*gran*medium+.35f*fine+.3f*fine2+.17f*longGrain);
 }
 if(powder>0){
  float furrow=noise(x*.052f+8.531f,z*.019f-25.45f);
  float patch=fractal(x*.0083f-14.68f,z*.0083f,3);
  float dirty=ss(-.09f,.73f,.48f*crest+.46f*patch+.32f*wind+.29f*gran+.21f*furrow+.22f*fine);
  float salt=.18f*gran+.19f*fine+.27f*furrow+.49f*fine2;
  float rim=ss(-.37f,.82f,dot(n,V{.76f,.39f,.52f})+.51f*salt+.12f*wind);
  float light=.51f*rim+.49f*ss(.08f,.99f,n.y+.37f*salt);
  float glaze=ss(.46f,.76f,patch+.47f*fine+.21f*gran);
  V ice=mix(rgb(11,17,28),rgb(36,47,63),light);
  ice*=max(.16f,.91f+.51f*salt+.22f*patch+.18f*crest+.21f*furrow);
  ice=mix(ice,ice*V{.46f,.4f,.37f},dirty);
  float flash=sq4(ss(.67f,.98f,.62f*fine2+.49f*fine+.48f*gran+.17f*furrow));
  ice+=rgb(73,91,103)*(glaze*(.066f+.095f*rim)+flash*.62f);
  float shadow=.38f*hill(x/129.f)*hill((z+115.f)/209.f)+.29f*spot(radial(p)/95.f);
  ice*=1.f+(.41f+.31f*gran)*spot((x+137.f)/171.f)*spot((z+98.f)/140.f);
  ice*=max(.14f,1.f-shadow);
  c=mix(c,ice,powder);
 }
 return c;
}
inline V shade(Hit h,V p,V d,const Camera&cam,float dist){
 V normal=h.normal;if(dot(normal,d)>0)normal=-normal;
 V c{};
 switch(h.kind){
  case S::runway:c=ground(p,normal,d,cam,dist);break;
  case S::snow:case S::salt:case S::granite:{
   bool rock=h.kind==S::granite,ice=h.kind==S::salt;
   float grain=noise(p.x*.59f+p.z*.52f,p.y*.47f+p.z*.31f);
   float shading=sat(.49f+.47f*dot(normal,unit({.75f,.57f,.42f}))+.16f*grain);
   V dark=rock?rgb(5,7,10):ice?rgb(16,25,36):rgb(13,19,28);
   V lit=rock?rgb(27,30,35):ice?rgb(55,68,80):rgb(38,48,66);
   c=mix(dark,lit,sq(shading))*(.74f+.32f*h.state+.24f*grain);
   c*=.46f+.54f*ss(31.f,251.f,radial(p));
   break;
  }
  case S::roadMetal:{
   float around=ss(-.48f,.73f,normal.x*.68f+normal.y*.74f+.19f*normal.z);
   c=mix(rgb(3,5,7),rgb(25,21,15),around)*(.39f+.64f*ss(24.f,290.f,p.y));
   break;
  }
  case S::roadGlass:{
   float v=sat(-dot(d,normal));
   V r=reflect(d,normal);
   float a=ss(.05f,.33f,r.y)+.76f*sq4(1.f-v);
   float groove=ss(-.63f,.52f,cosf(.72f*p.y));
   c=rgb(5,9,14)+rgb(43,55,66)*(a*(.24f+groove*.76f));
   break;
  }
  case S::stripe:c=rgb(17,13,17);break;
  case S::marker:c=rgb(22,28,35)*(.39f+.57f*ss(-.5f,.45f,normal.x));break;
  default:break;
 }
 return atmosphere(c,p,d,dist,cam.elapsed);
}
}
