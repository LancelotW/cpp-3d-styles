#pragma once
#include "raster.hpp"
namespace photography {
inline V lampFront(const Car& c,int side){
 V p=c.red?V(side*.586f,.674f,1.895f):V(side*.582f,.681f,1.882f);
 return c.point(p.x,p.y+c.pitch*p.z+c.roll*p.x,p.z-.014f);
}
inline V lampRear(const Car& c,int side,int ix){
 V p=c.red?V(side*(ix?.667f:.454f),.643f,-2.132f):V(side*(ix?.664f:.453f),.632f,-2.109f);
 return c.point(p.x,p.y+c.pitch*p.z+c.roll*p.x,p.z);
}
inline V lightColor(int i){return i?V(1,.942f,.806f):V(1.f,.89f,.69f);}
struct Locator {
 // A coarse accelerator for station-dependent reflections on the roadside.
 static constexpr int W=240,H=252;
 std::array<float,W*H> value{};
 Locator(){
  std::vector<float> best(W*H,1.e15f);
  for(int i=-1940;i<=610;i+=4){
   V p=track(i);int mx=int(p.x*.125f)+110,mz=int(p.z*.125f)+169;
   for(int z=std::max(0,mz-14);z<=std::min(H-1,mz+14);z++)for(int x=std::max(0,mx-14);x<=std::min(W-1,mx+14);x++){
    float d=sq(p.x-(x-110)*8)+sq(p.z-(z-169)*8);int k=z*W+x;if(d<best[k]){best[k]=d;value[k]=i;}
   }
  }
 }
 float station(V p)const{
  int x=clampIx(int(p.x*.125f+110.5f),W),z=clampIx(int(p.z*.125f+169.5f),H);
  float s=value[z*W+x];Road r=road(s);V a=r.local(p);
  return s+a.z/std::max(.55f,1-a.x*r.curve);
 }
};
inline float locate(V p){static const Locator grid;return grid.station(p);}
struct Practical {
 struct Unit {V p,power;float r2;const Shadow* shadow=nullptr;};
 const Shadow* cast[2][2]={{nullptr,nullptr},{nullptr,nullptr}};
 std::vector<Unit> units;
 static constexpr int range=44;
 struct Bin {const Unit* list[20];int n=0;};
 std::vector<Bin> bins;
 V origin;
 const Bin& nearby(V p)const{
  int a=clampIx(int((p.x-origin.x)/13.f),range),b=clampIx(int((p.z-origin.z)/13.f),range);
  return bins[range*b+a];
 }
 V head[2][2];V rear[2][2];
 static constexpr int CX=64,CZ=176;
 std::vector<std::vector<int>> contacts;
 Practical(const Scene& s){
  for(auto& a:s.lamps)units.push_back({a.p,a.power,sq(a.radius)});
  const auto& stage=*(Stage*)s.renderData;
  for(auto& sh:stage.shadows.spots){
   if(sh.lamp>=0)units[sh.lamp].shadow=&sh;
   else cast[sh.car][sh.eye]=&sh;
  }
  bins.resize(range*range);origin=s.car[0].p-V(6.5f*range);
  for(const auto& l:units){
   V q=l.p-origin;float r=sqrtf(l.r2);
   int x0=clampIx(int((q.x-r)/13.f),range),x1=clampIx(int((q.x+r)/13.f),range);
   int z0=clampIx(int((q.z-r)/13.f),range),z1=clampIx(int((q.z+r)/13.f),range);
   for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++){
    Bin& a=bins[range*z+x];if(a.n<20)a.list[a.n++]=&l;
   }
  }
  for(int i=0;i<2;i++)for(int e=0;e<2;e++){
   const Car& c=s.car[i];head[i][e]=lampFront(c,e*2-1);
   rear[i][e]=(lampRear(c,e*2-1,0)+lampRear(c,e*2-1,1))*.5f;
  }
  if(!s.contacts.empty()){
   contacts.resize(CX*CZ);int n=0;
   for(auto& q:s.contacts){
    int x0=int((q.p.x-q.rx*2.6f)*5+32),x1=int((q.p.x+q.rx*2.6f)*5+32);
    int z0=int((q.p.z-q.rz*2.6f)*5),z1=int((q.p.z+q.rz*3.4f)*5);
    for(int z=std::max(0,z0);z<=std::min(CZ-1,z1);z++)for(int x=std::max(0,x0);x<=std::min(CX-1,x1);x++)contacts[z*CX+x].push_back(n);
    n++;
   }
  }
 }
 float contact(const Scene& s,V p)const{
  if(contacts.empty())return 1;
  int x=int(p.x*5+32),z=int(p.z*5);if(x<0||z<0||x>=CX||z>=CZ)return 1;
  float o=1;
  for(int k:contacts[z*CX+x]){const auto& c=s.contacts[k];float dz=p.z-c.p.z;
   float d=sq((p.x-c.p.x)/c.rx)+sq((dz-.19f*c.rz)/(1.12f*c.rz));
   o*=1-c.darkness*smooth(3.41f,.37f,d);}
  return std::max(.013f,o);
 }
};
inline float vehicleShadow(const Car& c,V point,V light){
 // Intersect the light ray with the wrap of the rocker panels and cabin.
 V p=c.local(point);if(std::abs(p.x)>5.5f||std::abs(p.z)>8.5f||p.y>1.32f)return 1;
 V l=c.local(light)-p;
 if(l.y<.06f)return 1;
 float t=std::clamp((.48f-p.y)/l.y,0.f,.94f);
 float x=fabsf(p.x+l.x*t),z=fabsf(p.z+l.z*t);
 float r=std::max(x-.877f,z-2.081f);
 float shade=smooth(.27f,-.14f,r);
 if(shade>.96f)return .039f;
 t=std::clamp((.993f-p.y)/l.y,0.f,.94f);
 x=fabsf(p.x+t*l.x);z=fabsf(p.z+t*l.z+.05f);
 shade=std::max(shade,smooth(.31f,-.17f,std::max(x-.73f,z-1.13f)));
 return 1-.963f*shade;
}
inline float vehicleContact(const Car& c,V p){
 V a=c.local(p);float x=fabsf(a.x),z=fabsf(a.z);if(z>3.75f||x>2.33f)return 1;
 float sk=std::max(x-.765f,z-1.89f);
 float body=.84f*smooth(.63f,-.19f,sk)+.104f*smooth(1.2f,-.36f,sk);
 float wheel=smooth(.264f,.047f,std::max(fabsf(x-(c.red?.758f:.747f))-.071f,fabsf(z-(c.red?1.22f:1.2f))-.037f));
 return (1-body)*(1-.90f*wheel);
}
inline float localOcclusion(const Film& film,const Hit& h){
 // Small-radius depth differences at two scales. Reconstruct samples in eye space.
 float reach=h.object==3?.039f:(h.object==1||h.object==2?.141f:.37f);
 float radius=std::min(28.f,reach/std::max(.00001f,h.pixel));
 if(radius<1.7f)return 1;
 const auto& c=film.cam;
 V n=c.localDir(h.n);
 float xz=(h.px+.5f-film.w*.5f)/c.focal,yz=-(h.py+.5f-film.h*.5f)/c.focal;
 float contrib=0;int k=h.py*film.w+h.px;
 constexpr float points[][2]={{.23f,.15f},{-.2f,.23f},{-.26f,-.18f},{.16f,-.27f},{.86f,.32f},{-.38f,.92f},{-.97f,-.36f},{.36f,-.9f}};
 for(auto& q:points){
  int xx=int(radius*q[0]),yy=int(radius*q[1]);if(unsigned(h.px+xx)>=film.w||unsigned(h.py+yy)>=film.h)continue;
  float d=film.inv[k+yy*film.w+xx];if(!d)continue;
  float z=1/d,dz=z-h.depth;
  if(fabsf(dz)>1.85f*reach)continue;
  V diff{xz*dz+z*xx/c.focal,yz*dz-z*yy/c.focal,dz};
  float dist=sqrtf(dot(diff,diff)+1.e-10f);
  contrib+=std::max(0.f,dot(diff,n)/dist-.11f)*sat(1-dist/(1.95f*reach));
 }
 return std::max(.22f,1-.198f*contrib);
}
inline V roadImage(const Car& keeper,V origin,V ray){
 // Opposing bodywork reflected in the wet flanks. Rounded-rectangle slab in car space.
 V p=keeper.local(origin),d=keeper.localDir(ray);float aa=dot(p,d);
 if(aa>0||dot(p,p)>200)return V(-1);
 V inv{1/(fabsf(d.x)<1e-6f?1e-6f:d.x),1/(fabsf(d.y)<1e-6f?1e-6f:d.y),1/(fabsf(d.z)<1e-6f?1e-6f:d.z)};
 V v=(V(-.874f,.12f,-2.08f)-p)*inv,u=(V(.874f,1.18f,2.07f)-p)*inv;
 V near=minV(u,v),far=maxV(u,v);
 float a=std::max({near.x,near.y,near.z}),b=std::min({far.x,far.y,far.z});if(a>b||b<0)return V(-1);
 V q=p+d*a;float z=fabsf(q.z);
 if(q.y>.704f&&z>1.27f)return V(-1);
 V col=keeper.red?V(.29f,.0075f,.011f):V(.29f,.312f,.327f);
 if(z>1.91f&&q.z>0&&fabsf(fabsf(q.x)-.57f)<.145f&&fabsf(q.y-.65f)<.092f)return V(5.4f,4.5f,3.25f)*keeper.lights;
 if(z>1.91f&&q.z<0&&fabsf(fabsf(q.x)-.57f)<.22f&&fabsf(q.y-.63f)<.089f)return V(2.65f,.036f,.013f);
 if(q.y>.75f&&q.y<1.14f)return V(.021f,.034f,.046f);
 float tyre=sq(z-1.215f)+sq(q.y-.31f);
 if(tyre<.107f)return tyre<.041f?V(.067f,.081f,.094f):V(.0025f,.003f,.004f);
 return col*(.45f+.94f*smooth(.25f,.68f,q.y));
}
inline V studio(const Scene& s,const Hit& h,V ray,V local,float height,const Mat& m){
 float rough=m.rough;
 V env=forest::reflection(h.station,h.x,height,local);
 float wet=sat(1-rough*.92f);
 float skyline=local.y+.024f;
 float crosscut=fabsf(local.x), mx=std::max(.05f,crosscut);
 float top=(height+local.y*(4.5f-(local.x>=0?h.x:-h.x))/mx);
 float u=h.station+local.z*(4.5f-(local.x>=0?h.x:-h.x))/mx;
 float break1=.57f+.25f*sinf(u*.48f+.74f)+.13f*sinf(u*1.83f+.34f)+.05f*sinf(u*6.42f);
 float gap=smooth(.09f,.81f,break1);
 V strip=V(.46f,.82f,1.23f);
 float silver=bell((top-.69f)/(.09f+.60f*rough))*.56f+bell((top-.92f)/(.035f+.31f*rough))*.51f;
 env+=strip*(silver*(.28f+.67f*gap)*wet*smooth(0,.28f,crosscut));
 float light=bell((skyline-.66f-local.x*.31f)/(.094f+rough*.31f));
 float dark=bell((skyline-.22f-local.x*.14f)/(.056f+rough*.15f));
 env+=V(.375f,.686f,1.05f)*(.24f+1.31f*gap)*(light*.76f+dark*.33f)*wet;
 if(local.y<-.015f){
  float f=std::min(85.f,-height/local.y),xx=h.x+local.x*f;
  float width=.087f+.21f*f*rough;
  env=mix(env,V(.011f,.021f,.031f)+V(.27f,.13f,.016f)*bell(xx/width)+V(.163f,.209f,.24f)*bell((fabsf(xx)-3.8f)/width),smooth(-.01f,-.18f,local.y));
 }
 if(h.object==1||h.object==2){
  const auto& stage=*(const Stage*)s.renderData;
  if(stage.probes){
   V captured=stage.probe[h.object-1].reflected(s,h,ray,local,height,m);
   env=env*(m.kind==K_GLASS?.29f:.51f)+captured*(m.kind==K_GLASS?.79f:.86f);
  }else{
   V other=roadImage(s.car[2-h.object],h.p,ray);
   if(other.x>=0)env=mix(env,other*1.72f,.86f*wet);
  }
 }
 return env;
}
struct Brdf {
 float nv,alpha,metal,coat;V specular,base;
 Brdf(const Hit& h,const Mat& m){
  nv=std::max(.021f,dot(h.n,h.view));metal=sat(m.metal);coat=sat(m.coat);base=m.base;
  alpha=std::clamp(sq(m.rough),.019f,.84f);
  specular=mix(V(.029f+.018f*coat),m.base,metal);
 }
 inline void direct(Hit& h,V light,V power,float width)const{
  float nl=dot(h.n,light);if(nl<=0)return;
  h.diffuse+=power*nl;
  float vl=dot(h.view,light),den=std::max(.00011f,2+2*vl);
  float nh2=sat(sq(nv+nl)/den);
  float alpha2=alpha*alpha+width*width;
  float d=alpha2/sq(1-nh2+alpha2*nh2);
  float k=.5f*alpha;
  float geom=nl/(4*(nl*(1-k)+k)*(nv*(1-k)+k));
  float f=fifth(sat(1-.5f*sqrtf(den)));
  V fr=specular+(V(1)-specular)*f;
  h.spec+=power*fr*std::min(440.f,d*geom*.69f);
 }
};
inline void illumination(const Scene& s,const Practical& rig,Hit& h,Mat m,const Road& q){
 Brdf brdf(h,m);
 bool ground=m.kind==K_ROAD,frog=h.object==3;
 float ambient=.45f+.55f*h.n.y;
 h.ambient=V(.015f,.024f,.035f)+V(.067f,.120f,.187f)*(ambient*ambient);
 float ridge=.56f+.29f*sinf(.187f*h.station)+.15f*sinf(.64f*h.station+.31f);
 float opening=.67f+.22f*ridge+.22f*std::max(0.f,dot(h.n,q.r));
 h.ambient*=opening;
 if(frog)h.ambient+=V(.088f,.114f,.134f)*(.6f+.4f*h.n.y);
 V rim=norm(q.r*.76f+q.u*.74f-q.f*.31f);
 brdf.direct(h,rim,V(.078f,.156f,.255f)*(.51f+.54f*ridge),.24f);
 if(frog){
  brdf.direct(h,norm(V(.84f,.56f,.21f)),V(.43f,.47f,.52f),.19f);
  brdf.direct(h,norm(V(-.72f,.64f,-.28f)),V(.53f,.31f,.142f),.16f);
 }
 const auto& bin=rig.nearby(h.p);
 for(int j=0;j<bin.n;j++){
  auto& l=*bin.list[j];
  V lv=l.p-h.p;float d2=dot(lv,lv);
  if(d2>=l.r2||dot(lv,h.n)<=0)continue;
  float inv=1/sqrtf(std::max(.001f,d2));
  float fall=sq(1-d2/l.r2)*.95f/(d2+.35f);
  if(l.shadow)fall*=l.shadow->visibility(h.p,dot(h.n,lv)*inv);
  else if(ground){for(auto& c:s.car)fall*=vehicleShadow(c,h.p,l.p);}
  brdf.direct(h,lv*inv,l.power*fall,.132f*inv+.021f);
 }
 for(int i=0;i<2;i++){
  const auto& c=s.car[i];
  if(h.object==i+1)continue;
  V local=c.local(h.p);
  if(local.z>1.72f&&local.z<98&&c.lights>.001f){
   float z=std::max(0.f,local.z-1.88f),y=local.y-(.674f+c.pitch*1.89f)+(.054f-c.pitch)*z;
   float lobeY=sq(y/(.246f+.114f*z)),pencilY=sq((y-.018f*z)/(.135f+.061f*z));
   float fall=sq(1-z*.0101f)*c.lights*smooth(1.72f,1.94f,local.z);
   if(ground&&!rig.cast[i][0]&&z>2.6f&&z<22.f){
    const Car& rival=s.car[1-i];
    V a=rival.local(h.p),b=rival.local(c.p);
    if(a.z>-.17f&&b.z<-1.4f){
     float x=mix(a.x,b.x,sat(-a.z/(b.z-a.z)));
     fall*=.061f+.939f*smooth(.59f,1.16f,fabsf(x));
    }
   }
   for(int k=0;k<2;k++){
    V v=rig.head[i][k]-h.p;float r2=dot(v,v);
    if(dot(v,h.n)<0)continue;
    float x=local.x-(k?1:-1)*(.583f+.027f*z);
    float lobe=1/(1+sq(x/(.304f+.345f*z))+lobeY);
    float pencil=1/(1+sq(x/(.241f+.172f*z))+pencilY);
    float power=(67.f*lobe*lobe+116.f*pencil*pencil+1.03f/(1+.47f*lobeY))*fall/(r2+1.05f);
    if(frog)power=std::min(power,.86f);
    if(rig.cast[i][k])power*=rig.cast[i][k]->visibility(h.p,dot(h.n,v)/sqrtf(.00001f+r2));
    if(h.object==1||h.object==2){
     float lensshine=m.kind==K_TAIL?.24f:m.kind==K_PLATE?.59f:1.f;
     power=lensshine*(.63f*power/(1+1.47f*power));
    }
    brdf.direct(h,v*(1/sqrtf(r2+.00001f)),lightColor(i)*power,.022f+.058f/sqrtf(r2+.03f));
   }
  }
  if(local.z< -1.95f&&local.z> -15.f){
   float power=(1.1f+c.brake*5.36f)*smooth(-1.95f,-2.29f,local.z)*smooth(-15.f,-11.5f,local.z);
   for(int k=0;k<2;k++){
    V v=rig.rear[i][k]-h.p;float d2=dot(v,v);if(dot(v,h.n)<0)continue;
    float inv=1/sqrtf(d2+.00001f);float beam=sat((-local.z-2.f)*inv);
    brdf.direct(h,v*inv,V(1,.014f,.005f)*((.08f+.92f*beam)*power/(.52f+d2)),.03f+.081f*inv);
   }
  }
 }
}
inline V atmosphere(V rgb,float depth,float ry,bool near=false){
 float trans=1.f/(1+(.0039f+.0041f*sat(ry+.05f))*depth+.0000076f*sq(depth));
 V fog=mix(V(.008f,.018f,.029f),V(.023f,.047f,.070f),sat(ry*2.14f+.56f));
 return mix(fog,rgb,trans);
}
inline V renderHit(const Scene& s,const Practical& rig,Film& film,Hit& h,const Fragment& a){
 if(a.object==4)return a.m.emit;
 Mat m=a.m;const bool ground=m.kind==K_ROAD;
 h.n=norm(a.n);if(dot(h.view,h.n)<0)h.n=-h.n;h.object=a.object;
 h.station=ground?a.station:(h.object==1||h.object==2?s.car[h.object-1].station:locate(h.p));
 Road q=road(h.station);
 if(h.object==1||h.object==2){h.station+=dot(h.p-s.car[h.object-1].p,q.f);}
 h.r=q.r;h.f=q.f;h.x=ground?a.x:dot(h.p-q.p,q.r);
 if(h.object==1||h.object==2){
  if(!film.mirror||h.pixel<.005f)garage::surface(s,h,m,h.n);
 }else if(h.object==3){
  if(m.kind==K_SKIN||m.kind==K_EYE||m.kind==K_LEAF||m.kind==K_TOAD)pond::surface(s,h,m,h.n);
 }else if(m.kind==K_RAIL||m.kind==K_TERRAIN||m.kind==K_WALL)forest::surface(s,h,m,h.n);
 h.n=norm(h.n);
 if(ground){
  h.ao=rig.contact(s,h.p);
  for(auto& c:s.car)h.ao*=vehicleContact(c,h.p);
 }else if(!film.mirror&&h.depth<60&&m.kind!=K_FOLIAGE)h.ao=localOcclusion(film,h);
 illumination(s,rig,h,m,q);
 if(ground){
  V roadColor=water::shade(s,h);return atmosphere(roadColor,h.depth,-h.view.y);
 }
 float metal=sat(m.metal),nv=sat(dot(h.n,h.view));
 V env;
 if(m.rough<.68f||m.coat>.06f||metal>.1f){
  V ray=refl(-h.view,h.n);
  V local=q.localDir(ray);
  float height=dot(h.p-q.p,q.u);
  if(h.object==1||h.object==2||h.object==3)env=studio(s,h,ray,local,height,m);
  else env=forest::reflection(h.station,h.x,height,local);
 }
 float spec=.028f+.028f*m.coat;
 if(m.kind==K_GLASS)spec=.107f;
 if(m.kind==K_EYE)spec=.035f;
 V fr=mix(V(spec),m.base,metal);
 fr=fr+(V(1)-fr)*(fifth(1-nv)*(1-.76f*m.rough));
 float ao=h.ao;
 V base=m.base;
 if(h.object==2&&m.kind==K_PAINT&&m.tag==garage::BODY){
  base.x*=1.273f;h.ambient+=V(.038f,.008f,.006f)*(.8f+.2f*h.n.y);
 }
 V body=base*(1-.94f*metal)*(h.ambient+h.diffuse)*ao;
 if(m.kind==K_GLASS)body=base*(V(.24f,.29f,.32f)+h.ambient+h.diffuse*.09f)*ao;
 if(m.kind==K_FOLIAGE)body+=base*V(.011f,.023f,.024f);
 if(m.kind==K_TAIL){body*=.58f;h.spec*=.31f;}
 if(h.object==3&&m.kind!=K_EYE)h.spec=h.spec/(V(1)+h.spec*.61f);
 if((h.object==1||h.object==2)&&(m.kind==K_PAINT||m.kind==K_GLASS)){
  // Keep the hue of a very bright moving catch through the shoulder.
  h.spec*=1.f/(1.f+.119f*std::max(0.f,peak(h.spec)-.54f));
 }
 float gloss=1-.72f*m.rough;
 V final=body+(env*fr*gloss+h.spec)*(.32f+.68f*ao)+m.emit;
 return atmosphere(atLeast(final),h.depth,-h.view.y);
}
}
