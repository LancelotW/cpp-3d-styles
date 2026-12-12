#include "satin.h"
// A brass followspot on the front of the gallery. Its shutter and iris are
// independent of the hand animation. The search runs at camera speed.
void World::lightPlot(float f){
 spot=FollowSpot();
 if(!(who||solo||release||encore))return;
 spot.source={-122.f,-137.f,1087.f};
 spot.aim=hero;
 if(who){
   float light=ss(8.72f,9.08f,f);
   float seek=ss(13.37f,31.f,f);
   float y=ss(16.31f,31.f,f);
   float up=ss(44,77,f);
   spot.level=light*(1.008f+.092f*ta(f,10,1.36f,2.6f)+.023f*jig(f,9.64f,3.57f,2.81f));
   spot.filament=ss(9.1f,18.6f,f);
   spot.aim=V(mix(-94.f,hero.x,seek),mix(-36.4f,hero.y,y)-3.51f*sinf(pi*y),hero.z);
   spot.radius=31.13f+13.6f*ss(20.7f,33.04f,f)-5.27f*up;
   spot.catchlight=ss(24,31,f);spot.rise=up;spot.tracking=seek;
 }else{
   spot.level=1.f;spot.catchlight=1.f;spot.tracking=1.f;spot.rise=1.f;
   spot.radius=solo?44.f:release?47.f-16.f*ss(64,90,f):31.f;
 }
 spot.altitude=(spot.source-spot.aim).len();
 spot.axis=(spot.source-spot.aim)/spot.altitude;
}
// The central barrel has two faces. The gold leaf catches the house,
// while the undercoat colours the light a second time as it comes back.
// The thin prism along a fold sees a succession of tiny footlights.
inline V jewel(const Fragment&f,V base,V eye,V n,V L,float power,float warm,float t){
 float u=f.rest.x,v=f.rest.y;
 float a=u*15.38f+2.74f*v,b=v*11.9f-u*2.137f;
 float d=foil::crushed(a,b);
 float i=(foil::crushed(a+.112f,b+.018f)-d)*1.12f;
 float j=(foil::crushed(a-.023f,b+.113f)-d)*1.28f;
 V w=(f.warp-n*n.dot(f.warp)).unit();
 V N=(n+w*i+n.cross(w)*j).unit();
 V R=N*(2.f*N.dot(eye))-eye;
 V K=V(.28f,-.66f,-.64f).unit();
 float ndv=sat(N.dot(eye)),flare=sq(1-ndv),nl=sat(N.dot(L));
 float broad=ss(.91f,.9985f,R.dot(L));
 float burn=ss(.976f,.9978f,R.dot(L));
 float edge=ss(.901f,.997f,R.dot(K));
 float band=gauss((R.y+.42f+.09f*R.x)*36.f)*ss(.22f,.85f,R.z);
 float strip=gauss((R.x-.45f+.14f*R.y)*35.13f)*ss(.14f,.82f,R.z);
 float rail=R.y+.21f+.12f*R.z-.062f*R.x*R.x;
 float brass=gauss(rail*34.f)+.41f*gauss((rail-.073f)*58.f);
 float sticks=gauss(3.14f*sinf(13.1f*atan2f(R.x,R.z)+.31f));
 float footlights=gauss((rail+.106f)*31.f)*sticks;
 float plate=foil::gilt(u,v);
 float green=sat(.42f-1.32f*d+.23f*(1-ndv)-.13f*R.y);
 float folded=ss(.22f,.397f,abs(u-.5f));
 float dark=ss(.4f,.88f,R.y+.022f*R.x);
 float stage=ss(.91f,.24f,abs(R.y+.27f));
 float arc=ss(.73f,.98f,-N.y+.06f*N.x);
 float drape=1.f-.36f*ss(.3f,.84f,f.rest.z);
 V jade=mix(V(.002f,.039f,.016f),V(.004f,.52f,.16f),green);
 V glass=jade*((.17f+.62f*nl+.21f*stage)*(.38f+.62f*f.ao)*(.94f-.32f*folded))*
                ((.97f-.53f*dark)*drape);
 V window=V(.60f,1.f,.78f)*(.14f*broad+.23f*band+.12f*strip);
 V blazing=V(1.79f,1.18f,.31f)*(1.12f*edge+.22f*flare+.15f*strip+.28f*brass+2.16f*footlights);
 V lamp=V(2.37f,1.88f,.99f)*(burn*.81f+edge*.36f)*(.82f+1.28f*flare);
 V trim=V(1.67f,.91f,.18f)*((.21f+arc+.41f*broad)+.39f*folded);
 V gold=V(1.35f,.74f,.074f)*(.43f+1.01f*nl+.72f*brass)+V(1.53f,1.25f,.57f)*(burn+edge);
 V material=glass+window+lamp+blazing*warm+trim*(.36f*arc);
 float baseLight=1.f-sat(power)*(.49f+.24f*dark);
 return base*baseLight+mix(material,gold,plate)*power;
}
V World::shade(const Fragment& f,int i,int j){
 V base=under(f,i,j);
 if(!(who||solo||release||encore))return eveningWear(f,base,cam.f/f.dep);
 if(f.mat==UNUSED||f.mat==LAMP||f.mat==FLOOR)return base;
 V p=f.p,view=(cam.eye-p).unit(),n=facingNormal(f,view);
 float rho=spot.radial(p);
 float light=spot.level;
 float catchlight=spot.catchlight;
 bool silk=f.mat==GLOVE||f.mat==SEAM;
 bool thin=f.mat==FOIL||f.mat==TOFFEE;
 bool metal=f.mat==BRASS||f.mat==BRAID||f.mat==PEARL;
 bool textile=f.mat==VELVET||f.mat==MOIRE;
 float flat=1.f-sat(n.dot(view));
 float glow=who?spot.edge(rho):ss(1.78f,.42f,rho);
 float direct=glow*light;
 float ambient=1;
 if(who){
    float change=ss(7.4f,12.f,framef);
    ambient=silk?.73f-.397f*change+.046f*spot.rise:
           thin?.81f-.398f*change:
           metal?.75f-.53f*change:.72f-.48f*change;
 }
 if(f.mat==CRISPS||f.mat==EBONY)return base;
 V L=(spot.source-p).unit();
 if(who&&direct>0.f){
   float e=thin?.115f:silk?.15f:.27f;
   float footprint=beamDepth.scale*(textile?1.63f:.58f);
   float occ=beamDepth.visible(p+n*e,e*1.5f,footprint,11);
   direct*=occ;
 }
 if(thin){
   float hit=direct;
   if(f.mat==FOIL){
     V out=jewel(f,base*ambient,view,n,L,hit*(who?1.32f:.86f),.93f,framef);
     V edgeLight=V(.48f,-.79f,-.46f).unit();
     float rim=sq(sat(n.dot(edgeLight)+.28f))*(.103f+.52f*flat);
     return out+V(1.3f,.72f,.19f)*(rim*spot.catchlight);
   }
   float rim=ss(.27f,.87f,flat)*(.73f-.34f*n.y);
   float bole=gauss((flat-.49f)*11.7f)*sat(.29f+.84f*n.y);
   float hot=powf(sat(n.dot(V(.19f,-.82f,-.54f).unit())+.24f),4);
   float shade=ss(-.37f,.76f,n.y+.23f*n.x);
   float fire=powf(sat(n.dot((L+view).unit())),114.f);
   V sugar=base*V(.95f,.837f,.714f)*(.99f-.26f*shade);
   return sugar+V(1.12f,.58f,.051f)*((.88f*rim+.23f*bole+1.37f*hot)*direct)+
          V(1.24f,1.08f,.64f)*(.93f*fire*direct);
 }
 if(silk){
   float nv=sat(n.dot(view));
   V wool=(f.warp-n*n.dot(f.warp)).unit();
   V H=(L+view).unit();
   float roll=sq(H.dot(wool))*17.f+sq(H.dot(n.cross(wool)))*4.4f;
   float sheen=expf(-roll);
   float nl=ss(-.11f,.98f,n.dot(L));
   float up=sat(n.dot(V(.49f,-.71f,-.49f).unit())+.38f);
   float edge=up*up*(.23f+.77f*flat);
   float back=sq(sat(n.dot(V(-.28f,-.85f,.06f).unit())+.3f));
   V amber=V(1.f,.638f,.27f);
   V satin=V(1.f,.857f,.67f);
   float near=ss(105.f,23.f,(p-hero).len());
   float off=who?1.f:.14f;
   float facing=ss(-.16f,1.06f,-n.y-.31f*n.x);
   float shoulder=ss(1.63f,.52f,rho)*light;
   V outer=who?V(.78f,.812f,1.052f):V(1.f);
   V bounce=V(.09f,.033f,.034f)*(.68f+.32f*n.y);
   V rimColour=V(.99f,.61f,.253f);
   float trim=powf(sat((n*2.f*nv-view).dot(V(.51f,-.7f,-.53f).unit())),13.f);
   float beam=expf(-2.3f*sq(H.dot(wool))-42.6f*sq(H.dot(n.cross(wool))-.061f));
   float fringe=expf(-4.6f*sq(H.dot(wool))-86.f*sq(H.dot(n.cross(wool))+.239f));
   float grain=.931f+.154f*noise(f.rest.x*2.21f,f.rest.y*2.79f);
   float ivory=.29f*nl+.163f*sheen+.043f+.29f*beam+.084f*fringe;
   V pool=satin*(direct*f.ao*grain*ivory*off);
   V side=amber*((.49f*edge+.091f*back)*catchlight*(.37f+.63f*near));
   float green=0.f;
   if(!encore&&(!release||framef<68.f)){
    float d0=(p-gripPoint[0]).len(),d1=(p-gripPoint[1]).len();
    float facing=sat(n.dot((hero-p).unit())+.21f);
    green=gauss(min(d0,d1)*.109f)*facing;
   }
   V inter=V(-.016f,.096f,.017f)*green*(.34f+.66f*catchlight);
   V warm=rimColour*((.089f*facing+.094f*trim)*shoulder);
   V shaded=base*mix(outer,V(1.f),.54f*direct);
   V bounceLight=bounce*((who?.31f:.09f)*f.ao*shoulder);
   V exposed=shaded*ambient+pool+side+inter+warm+bounceLight;
   if(sugar.amount>0.f){
     float occlusion=sugar.gapLight(p);
     exposed*=1.f-.43f*occlusion;
   }
   return eveningWear(f,exposed,cam.f/f.dep);
 }
 if(!who)return base;
 float nl=sat(n.dot(L));
 if(textile){
   float nap=ss(.17f,.93f,flat),high=powf(nl,3.3f);
   float side=ss(-.51f,.79f,-.29f*n.y-.87f*n.x);
   float plenitude=.82f+.44f*side;
   float axis=.53f+.93f*gauss(1.49f*rho);
   float pool=axis*(.78f+.24f*spot.filament)*plenitude;
   float striae=.09f*cosf(.75f*p.x+.23f*p.y+4.f*noise(p.x*.13f,p.y*.045f));
   float lustre=ss(.87f,.08f,rho);
   float texture=.89f+.41f*noise(p.x*.71f,p.y*.35f)+.24f*noise(p.x*2.47f,p.y*2.86f)+striae;
   V c=f.col*V(4.31f,2.69f,1.12f)*(.11f+1.17f*high)+
       V(.105f,.013f,.004f)*(.33f+nap+.64f*high)+
       V(.48f,.084f,.011f)*(lustre*(.11f+.61f*high+.31f*side));
   float lip=gauss((rho-1.001f)*36.f);
   V haze=V(.033f,.0068f,.0031f)*gauss(rho*.86f);
   return base*ambient+c*(direct*texture*pool)+V(.084f,.022f,.008f)*(lip*light)+haze*light;
 }
 if(metal){
   return base*ambient+(f.col*V(1.f,.72f,.37f)+V(.26f,.16f,.058f)*nl)*direct;
 }
 return base*(ambient+direct);
}
