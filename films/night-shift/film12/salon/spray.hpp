#pragma once
#include "droplets.hpp"
// A spray has a place of origin, a relative velocity at release, and a
// birthday. Group the droplets on the crests of his own travelling wave.
struct Rain {
 struct Jet{
   float t,radius,drag;
   V p,v;
   V position(float a)const{
     float q=a*(1.f-.5f*drag*a);
     return p+v*q+V(0,1690.f*a*a,0);
   }
   V velocity(float a)const{return v*(1.f-drag*a)+V(0,3380.f*a,0);}
 };
 vector<Jet> roster;
 static dog::Pose moment(float t){
   Cues cu;cu.home=true;cu.t=t;cu.sec=t;cu.action();return cu.p;
 }
 void plan(){
   if(!roster.empty())return;
   Rng dice(1028);
   for(int pulse=0;pulse<23;pulse++){
     float v=(pulse+.51f)/24.f;
     // Actual phase of the anatomically rigged shake.
     float u=v;
     for(int k=0;k<5;k++)u=(12.f*v+.94f*sinf(pi*u)+.018f)/12.6f;
     float t=88.f+3.5f*u;
     float side=(pulse&1)?1.f:-1.f;
     for(int region=0;region<7;region++){
       float f0=t+region*.0174f;
       dog::Pose p=moment(f0),prev=moment(f0-.01f);
       auto origin=[&](const dog::Pose& q){
        if(region==0)return asPos(q.ear[pulse&1]);
        if(region==1)return asPos(q.eye);
        if(region==2)return asPos(q.collar);
        if(region==3)return asPos(q.shoulder)+V(22,-32);
        if(region==4)return mix(asPos(q.shoulder),asPos(q.hip),.48f)+V(0,-39);
        if(region==5)return asPos(q.hip)+V(18,-43);
        return asPos(q.tailTip);
       };
       V q0=origin(p),momentum=(q0-origin(prev))*100.f;
       float env=ss(.006f,.086f,u)*ss(1.f,.747f,u);
       float power=dice(.66f,1.23f)*env;
       float az=side*(region<=2?-.79f:.713f)+dice(-.44f,.44f);
       float speed=dice(884.f,1869.f)*power;
       V base(sinf(az)*speed,-cosf(az)*speed,0);
       base+=momentum*.19f;
       float lever=dice(.56f,1.01f);
       float f=region==6?.5f:1.f;
       int lanes=int((dice(12,22)/.71f)*f*ss(1.08f,.36f,u)*env);
       for(int k=0;k<lanes;k++){
        float a=k/float(lanes);
        float radius=.57f+4.74f*powf(dice(),2.8f)*(1.f-.38f*u);
        float bearing=(a-.5f)*.721f+.086f*dice(-1,1);
        V vel=base.rot(bearing)*(lever+.29f*a+.12f*dice(-1,1));
        vel.z=dice(113,726)*(.72f+.41f*a);
        if(k<2)vel.y*=.61f;
        V dir=(region==6?V(6,5,3):V(39,23,12))*V(dice(-1,1),dice(-1,1),dice(-1,1));
        float size=radius*f;
        float birth=f0+dice(-.031f,.05f);
        roster.push_back({birth,size,dice(.09f,.34f),q0+dir+V(0,0,16),vel});
        if(k%5==0){
          // The last threads after an oval has broken.
          int n=dice(3,9);
          for(int m=1;m<=n;m++){
             float rnd=grainHash(pulse*207+region*31+k,m)-.5f;
             float u=(m+.797f*rnd)/(n+1.f);
             V v=vel*(1.f-u*.286f);
             v.y+=21.f*sinf(pi*u)+(9.f*rnd)*u;
             v.x+=25.f*(grainHash(m,k)-.5f)*u;
             roster.push_back({birth+.029f*u,(.79f-.46f*u+.45f*rnd)*radius,.201f,q0+dir+V(0,0,21),v});
          }
        }
       }
     }
   }
 }
 struct Air{
   Picture& image;
   const Camera& cam;
   const vector<V> before;
   float dark=0;
   Air(Picture& p,const Camera& lens,float amount):image(p),cam(lens),before(p.rgb),dark(amount){}
   V get(float x,float y)const{return before[int(clamp(x,0.f,image.w-1.f))+image.w*int(clamp(y,0.f,image.h-1.f))];}
   #include "filament.hpp"
   void droplet(V pos,float r,V deriva=V(),float strength=1.f,float shutter=.006f){
     V q=cam.proj(pos);if(q.z<.001f)return;
     float s=cam.f/q.z;
     float rr=r*s;
     if(q.x< -61||q.y< -86||q.x>cam.w+61||q.y>cam.h+96||rr<.09f||strength<.001f)return;
     V end=cam.proj(pos+deriva*shutter);
     V delta=(end-q).xy();
     float extension=delta.len();
     V v=extension>.001?delta/extension:V(0,1,0),u(v.y,-v.x);
     float soft=abs(cam.focus-q.z)*.00191f*cam.scale;
     float a=max(.692f,rr+.46f*soft),b=a+.41f*extension;
     float alpha=clamp(rr*rr/(a*(a+extension*.17f)),.074f,1.f)*strength;
     float w=abs(u.x)*a+abs(v.x)*b+1.f,h=abs(u.y)*a+abs(v.y)*b+1.f;
     int il=max(0,int(q.x-w)),ih=min(image.w-1,int(q.x+w));
     int jl=max(0,int(q.y-h)),jh=min(image.h-1,int(q.y+h));
     float blur=sat((a-rr)*.4f);
     for(int j=jl;j<=jh;++j)for(int i=il;i<=ih;++i){
       V d(i-q.x,j-q.y);float x=d.dot(u)/a,y=d.dot(v)/b;
       x*=1.f-.16f*y;
       float t=1-sq(x)-sq(y);if(t<-.24f)continue;
       float cov=ss(-.26f,.06f+.7f/max(1.f,a),t)*alpha;
       int k=i+j*cam.W;
       // Refract the picture seen through the bead, then reflect two
       // high window panes, the white lamp and the honey-coloured rail.
       V N=u*x+v*y+V(0,0,sqrtf(sat(t)));
       V dBack=get(q.x-N.x*a*1.83f,q.y-N.y*a*1.92f+rr*.4f);
       float edge=ss(.58f,.09f,t);
       float sky=ss(.04f,.86f,-N.y)*(.21f+.58f*edge);
       float brilliance=gauss((N.x+.31f)*4.46f)*gauss((N.y+.44f)*5.2f);
       float lower=gauss((N.x-.33f)*2.1f)*gauss((N.y-.72f)*5.59f);
       V color=dBack*V(.78f,.89f,.94f)*(.93f-.41f*edge)
          +V(.48f,.7f,.89f)*(sky+.032f)+V(1.f,.96f,.84f)*(2.58f*brilliance)
          +V(.99f,.734f,.336f)*(.61f*lower+.018f*edge);
       if(a<2.2f)color+=V(.57f,.82f,1.04f)*(.32f+.41f*brilliance);
       color=mix(color,V(.43f,.68f,.796f)*(.51f+sky),blur*.49f);
       image.rgb[k]=mix(image.rgb[k],color,cov*(.99f-.34f*dark));
       if(rr>1.6f&&cov>.53f)image.z[k]=min(image.z[k],q.z);
     }
   }
 };
 #include "ribbons.hpp"
 void exposure(Gallery& gallery){
   const Cues& c=gallery.c;
   if(!c.home||c.t>=93.127f)return;
   Air air(gallery.screen,c.cam,c.morning?.06f:.39f);
   float t=c.t;
   if(t<88.53f){
     auto drops=spray::beads(c.p,c.sec);
     for(auto d:drops)air.droplet(asPos(d.centre)+V(0,0,6),d.radius,asPos(d.velocity),.92f,.004f);
   }
   if(t>=88.f&&t<93.13f){
    plan();
    castOff(air,t);
    for(auto& j:roster){
      float age=t-j.t;
      if(age<0.f||age>2.1f)continue;
      V q=j.position(age);
      if(q.y>floorY+10.f||q.x< -1361.f||q.x>3580.f)continue;
      float fade=ss(0.f,.056f,age)*ss(93.245f,92.61f,t);
      air.droplet(q,j.radius,j.velocity(age),fade,.0072f);
    }
   }
   // Water has escaped its medium. Scattered drops slide over the
   // canvas and collect separately on the raised lower moulding.
   if(t>89.f&&t<93.13f){
      Rng r(243);
      for(int i=0;i<236;i++){
        float x=r(47.f,1976.f),y=r(375.f,1469.f);
        float born=r(89.14f,91.99f),rate=r(46,292),size=r(.87f,3.46f);
        if(t<born)continue;
        float d=t-born,head=y+rate*d*(.56f+.71f*d);
        float run=min(141.f,(head-y)*.63f);
        if(head>1512.f+run)continue;
        auto path=[&](float a){
          return V(x+1.83f*sinf(a*.041f+.72f*i)+2.14f*noise(i*52,a*.075f),a,2.f);
        };
        float step=8.f;
        for(float v=max(0.f,head-1500.f);v<run;v+=step){
          float a=.265f*ss(run,.0f,v)*ss(0,21,run);
          float y0=head-v;
          air.filament(path(y0),path(y0-min(step,run-v)),size*.276f,a);
        }
        if(head<1502.f)air.droplet(path(head),size,{0,rate,0});
      }
      Rng e(932);
      for(int i=0;i<87;i++){
        float x=e(-143,2130),birth=e(90.17f,92.38f),r=e(1.68f,5.9f);
        float d=t-birth;
        if(d<0)continue;
        float fall=max(.0f,d-.339f),size=ss(.0f,.236f,d)*r;
        float y=1701.8f+size*.94f+fall*fall*2020.f;
        if(y>floorY)continue;
        air.droplet({x,y,59},size,V(0,4040*fall+164,0),.98f,.0075f);
      }
   }
 }
};
