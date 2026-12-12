#pragma once
#include "surface.h"
#include "lens.h"
#include "susuki.h"
namespace edition::wood{
inline double wrap(double x,double lo,double hi){double q=(x-lo)/(hi-lo);return lo+(q-std::floor(q))*(hi-lo);}
inline void snowfall(Ctx c,const View& v,int plane){
 Dice r(44150+plane);
 double depth=plane==0?.72:plane==1?.929:1.29;
 push(c);v.project(c,depth);
 int count=plane==0?1070:plane==1?430:151;
 double worldtime=v.time,dx=plane==0?29:plane==1?51:79;
 if(v.flight)dx=-dx*5.1;
 for(int i=0;i<count;i++){
  double a=r(0,pi*2), y0=r(-590,1739),x0=r(-430,2260),z=r(.42,1.24),k=r(.46,1.18);
  double x=wrap(x0+(worldtime*dx*(.31+k*.63))+z*(13*sin(worldtime*1.48+a)+v.wind*9.1),-430,2260);
  double y=wrap(y0+worldtime*k*(plane*38+37)+8.7*sin(worldtime*.77+a),-590,1739);
  double rad=(plane==0?1.64:plane==1?2.49:4.03)*std::pow(z,1.93);
  double op=r(plane==2?.16:.33,plane==2?.72:.93);
  if(plane==2&&x>358&&x<1441&&y<502)op*=.47;
  double pitch=r(-1,1);

  fill(c,0xfffae9,op);
  if(plane==2&&i%4==1){
   M(c,x-rad,y-.24*rad);Q(c,x+.37*rad,y-1.62*rad,x+rad,y+rad*.14);Q(c,x,y+rad*1.38,x-rad,y-.24*rad);solid(c);
  }else if(v.flight&&i%3==0){
   cut(c,{x,y},{x+4*rad,y-rad*.7},rad*.76,.26);solid(c);
  }else dot(c,x,y,rad*(1+.18*pitch),rad*(1-.15*pitch));
 }
 pop(c);
}
inline void breath(Ctx c,const View&v,int id,double start,double duration,double scale=1){
 if(v.t<start||v.t>start+duration+1.53)return;
 push(c);v.project(c);
 Dice r(3271+id);
 for(int i=0;i<44;i++){
  double at=start+r(0,duration),age=(v.t-at)/r(.89,1.48);
  double spread=r(.32,1.36),lift=r(.16,1.30),side=r(-1.4,1.24);
  if(age<=0||age>=1)continue;
  Pt origin=cranes::bill(v.shot,at*24,id);
  Pt e=cranes::eye(v.shot,at*24,id);
  Pt dir=(origin-e).unit();
  Pt pos=origin+dir*((1-sq(1-age))*86.*scale)+dir.perp()*(side*age*34*scale)+Pt{age*13,-sq(age)*(22+16*lift)*scale};
  double f=scale*spread*(3+age*29),a=sm(0,.19,age)*sm(.94,.26,age);
  fill(c,0xf5efe2,a*(v.on("alone")?.094:.055));dot(c,pos.x,pos.y,f*1.47,f*.75);
  fill(c,0xfffbe8,a*.19);blade(c,pos+Pt{-f*1.8,0},pos+Pt{.14*f,side*f*.36},pos+Pt{f*1.1,-.33*f},f*.11,.135);solid(c);
 }
 pop(c);
}
inline void wicking(Layer& layer,const View&v){
 int w=v.w,h=v.h;
 Pt p0=v.inv({900./w,600./h}),step=v.inv({2700./w,600./h})-p0,row=v.inv({900./w,1800./h})-p0;
 double t=v.on("C")?0.:v.t;
 const Field& n=value();
 for(int y=0;y<h;y++){
  Pt p=p0+row*y;
  auto q=layer.px.data()+w*4*y;
  for(int x=0;x<w;x++,q+=4){
   if(q[3]==0)continue;
   double X=p.x+x*step.x,Y=p.y+x*step.y;
   double n0=n(X*.14,Y*.14),n1=n(X*.025+12,Y*.024),n2=n(X*.007,Y*.01+17);
   double wave=Y+26*n1+13*n0+39*n2+22*std::sin(X*.052+Y*.03)-mix(1060.,109.,lim((t-.19)/3.63));
   // The dark passage threads up the reed-thin neck, then spreads sideways
   // through the pulp of the head. Individual fibres run ahead of the pool.
   if(t>.41&&t<4.28){
    double pools=std::max((t-1.58)*262.-std::hypot(X-1140,Y-619),
                 std::max((t-2.71)*175.-std::hypot((X-1093)*1.27,Y-389),
                          (t-3.038)*196.-std::hypot((X-1054)*.85,Y-292)));
    pools+=11*n0+22*n1+24*n2-24.;
    wave=std::max(wave,pools)+8.7*n(X*.425+31,Y*.193+41)+5.8*n(X*.078+11,Y*.461)+4.7*n(X*1.25,Y*.86);
   }
   double dark=lim(1.-q[1]/(double)q[3]);
   double dry=lim(.706-.075*dark+.085*n1+.048*n0+.067*n2,.335,.827);
   double strength=mix(dry,1,sm(-67,22,wave)*sm(.37,.93,t));
   double bleed=sm(-47,-8,wave)*sm(49,0,wave)*sm(.22,.82,t)*sm(4.21,3.46,t);
   strength=mix(strength,1,sm(3.44,4.25,t));
   q[0]=byte(strength*(q[0]*(1-.54*bleed)+(.021*q[3])*bleed));
   q[1]=byte(strength*(q[1]*(1-.395*bleed)+(.093*q[3])*bleed));
   q[2]=byte(strength*(q[2]*(1-.268*bleed)+(.146*q[3])*bleed));
   q[3]=byte(strength*q[3]);
  }
 }
}
inline void over(Layer& bottom,const Layer& top){
 auto n=bottom.w*bottom.h;Byte*b=bottom.px.data();const Byte*f=top.px.data();
 for(int k=0;k<n;++k,f+=4,b+=4){if(!f[3])continue;int inv=255-f[3];for(int j=0;j<3;j++)b[j]=f[j]+(inv*b[j]+127)/255;}
}
inline void reflected(Layer& l,const View& v,int bird){
 if(v.flight||v.film({900.,920.}).y>1310.)return;
 int w=v.w,h=v.h;
 Layer mirror(w,h);Ctx c=mirror.cg;
 v.project(c);shift(c,0,919.3);scale(c,1,-.625);shift(c,0,-919.3);
 cranes::paint(c,v.shot,v.f,bird);
 bool ghost=bird==1&&(v.on("C")||v.on("stain"));
 double opacity=ghost?mix(.53,1,sm(.3,1.4,v.t)):1.,ratio=w*v.z/1800.;
 const Field& n=value();
 Pt first=v.inv({900./w,600./h}),step=v.inv({2700./w,600./h})-first,row=v.inv({900./w,1800./h})-first;
 for(int j=0;j<h;j++){
  Pt p=first+row*j;if(p.y<884)continue;
  Byte*back=l.px.data()+w*4*j;
  for(int i=0;i<w;i++,back+=4){
   float X=p.x+step.x*i,Y=p.y+step.y*i;
   float f=Y-918.5f,motion=v.time;if(f<0)continue;
   float val=sat(f*.005f),bump=n(.004f*X+.16f*motion,.093f*Y+.25f*motion);
   float teeth=n(.017f*X,.247f*Y-.36f*motion);
   float mask=n(.003f*X+.19f*motion,.327f*Y+.11f*motion);
   float shift=bump*(2.2f+21.f*val)+teeth*(1.8f+16.f*val)+mask*(.55f+5.f*val);
   float yy=j+(teeth*.45f+bump*1.35f)*(1.f+6.3f*val)*ratio;
   int uy=std::max(0,std::min(h-1,(int)yy));
   int ux=std::max(0,std::min(w-1,(int)(i+ratio*shift+.5f)));
   const Byte*fcol=mirror.px.data()+4*(uy*w+ux);
   if(fcol[3]==0)continue;
   float a=(.84f-.32f*val)*sat(.92f+.55f*mask+.21f*teeth)*sat(1.25f-f*.0024f)*opacity;
   float keep=1-a*fcol[3]*(1.f/255.f);
   back[0]=byte(back[0]*keep+a*fcol[0]*.73f);
   back[1]=byte(back[1]*keep+a*fcol[1]*.86f);
   back[2]=byte(back[2]*keep+a*(fcol[2]*.92f+fcol[3]*.072f));
  }
 }
}
inline void waterFeet(Ctx c,const View&v,int bird){
 push(c);v.project(c);
 double alpha=(bird&&(v.on("C")||v.on("stain")))?mix(.56,1,sm(.27,1.53,v.t)):1.;
 for(int j=0;j<2;j++){
  Pt a=cranes::foot(v.shot,v.f,bird,j);
  double touch=sm(895.,919.,a.y);a.y=920.8+.57*j;
  if(touch<.01)continue;
  fill(c,0x142b41,.75*alpha*touch);linecut(c,a.x-56,a.y+.8,111.,5.45,.3,.7);solid(c);
  fill(c,0xd2d9c4,.89*alpha*touch);linecut(c,a.x-24,a.y,44.,1.8,.2,.45);solid(c);
  for(int k=0;k<4;k++){
   double phase=2.35*j+k*.95+v.time*.34;
   double rx=27+25*k+7*j+3*sin(phase);
   double ry=rx*.111;
   fill(c,k%2?0x163750:0xa8bfc2,alpha*touch*(.91-k*.138));
   ripple(c,a,rx,ry,.03+.21*k,3.3+.1*sin(phase),1.25,phase);
   ripple(c,a,rx,ry,3.54+.15*cos(phase),6.36-.15*j,.72,phase);solid(c);
  }
 }
 pop(c);
}
struct Event{int bird;double when;double power;int leg;};
inline void ringburst(Ctx c,const View&v,Event j){
 double age=v.t-j.when;if(age<0||age>3.68)return;
 Pt origin=j.bird<0 ? (v.on("dance")?cranes::bill("invitation",7.43*24.,1)+Pt{28.,0.}:cranes::bill("invitation",2.15*24,0)):cranes::foot(v.shot,j.when*24.,j.bird,j.leg&1);
 if(j.leg>1)origin=lerp(origin,cranes::foot(v.shot,24.*j.when,j.bird,1-(j.leg&1)),.5);
 double z=j.power;origin.y=921.;Dice r(17328+int(j.when*193)+201*j.bird);
 double alpha=sm(3.37,.52,age)*sm(0,.076,age)*lim(.85+z*.15);
 for(int k=0;k<11;k++){
  double a=r(-pi,pi),b=a+r(.6,3.95)*(k%4==1?1.42:1.);
  double radius=(19+(1-std::exp(-age*.93))*(78+132*z))*(1.-.05*k);
  double depth=radius*r(.108,.141);
  fill(c,k%3==0?0x142a48:k%3==1?0xe9ead9:0x86b6c4,alpha*r(.42,.94));
  ripple(c,origin,radius,depth,a,b,r(1.,2.5)*(.83+.27*z),.72*k+age*3.1);solid(c);
 }
 // Crescent sheets of water roll over and break into separate droplets.
 if(z>1.18&&age<.81){
  Dice jolt(884+j.leg*615+j.bird*98);
  for(int i=0;i<16;i++){
   double side=(i%2?1.:-1.),speed=jolt(.54,1.36),e=jolt(.66,1.22);
   double k=lim((age-jolt(.0,.086))/.61);
   double fade=sm(.0,.12,k)*sm(.91,.22,k);

   double rise=4*k*(1-k)*e*z;
   Pt a=origin+Pt{side*(7+33*k*speed)*z,jolt(-3.2,2.4)},end=a+Pt{side*(29+23*k)*rise*speed,-rise*jolt(13,34)};
   Pt b=lerp(a,end,.43)+Pt{-side*rise*12.,-rise*jolt(3,12)};
   double w=jolt(1.9,7.7)*std::sqrt(z)*(1-k);
   fill(c,0x77a9bb,fade*.92);blade(c,a,b,end,w,.87,.22);solid(c);
   fill(c,0xfff3d6,fade*.96);blade(c,a+Pt{.4,-.3},b+Pt{side*w*.54,-1},end,w*.47,.68,.16);solid(c);
   dot(c,end.x,end.y,w*.35,w*.44);
  }
 }
 int count=(int)(39*std::pow(z,1.56));
 for(int i=0;i<count;i++){
  double spread=r(.55,1.4),speed=r(.33,1.12),hop=r(.42,1.27);
  double vx=r(-162,162)*spread*z,vy=-r(87,311)*speed*z;
  double accel=513.,dt=age-r(.01,.19),d=dt*(vy+accel*dt);
  double dx=vx*dt,dz=r(-12,14)*hop*z;
  double radius=r(.67,2.84)*std::pow(z,.51);
  if(dt<0||dt>1.7)continue;
  if(d<0){
   Pt p=origin+Pt{dx,d+dz*dt};Pt tangent={vx,vy+2*accel*dt+dz};
   double f=sm(.0,.045,dt)*sm(.0,-5.,d);
   fill(c,i%4==0?0x65a5b8:0xf1efe1,.85*f);
   blade(c,p-tangent*.013,p-tangent*.0065+Pt{.4,.8},p,radius*1.18,.16,.64);solid(c);
   dot(c,p.x,p.y,radius,radius*.85);
  }else if(dt+vy/accel<.38){
   double a=dt+vy/accel;fill(c,0xdbe6dc,.79*sm(.36,.01,a));
   ripple(c,origin+Pt{-vx*vy/accel,dz},2+39*a,1.+4*a,-.35,3.52,.96,1);solid(c);
  }
 }
}
inline void spray(Ctx c,const View&v){
 push(c);v.project(c);
 auto sequence=[&](std::initializer_list<Event> hits){for(auto j:hits)ringburst(c,v,j);};
 if(v.on("alone"))sequence({{0,-.05,.39,0},{0,1.05,.95,0},{0,1.37,.41,1},{0,2.44,.81,1},{0,2.73,.46,0},{0,3.92,.78,0}});
 if(v.on("stain"))sequence({{1,5.03,.31,0},{1,5.93,.59,0}});
 if(v.on("invitation"))sequence({{0,.78,.67,0},{0,1.36,.61,1},{-1,2.21,.41,0},{1,3.85,.67,0},{1,4.43,.63,1}});
 if(v.on("dance"))sequence({{-1,.49,.55,0},{0,2.30,1.84,2},{1,2.60,1.72,2},
    {0,4.50,2.14,1},{0,4.63,1.55,0},{1,4.88,2.23,1},{1,5.01,1.46,0},
    {0,7.40,1.78,2},{1,7.80,1.85,2},
    {0,9.85,2.14,1},{0,9.98,1.51,0},{1,10.15,2.23,1},{1,10.28,1.67,0},
    {0,11.20,2.22,2},{1,11.55,2.15,2}});
 if(v.on("settle"))sequence({{0,.55,2.29,1},{0,.68,1.48,0},{1,1.04,2.12,1},{1,1.17,1.53,0}});
 pop(c);
}
inline void actors(Layer& l,const View&v){
 if(v.on("A"))return;
 int n=v.only?1:2;
 for(int j=0;j<n;j++)reflected(l,v,j);
 Ctx c=l.cg;
 for(int j=0;j<n;j++){
  if(j==1&&(v.on("C")||v.on("stain"))){
   Layer ghost(v.w,v.h);v.project(ghost.cg);cranes::paint(ghost.cg,v.shot,v.f,1);
   wicking(ghost,v);over(l,ghost);
  }else{push(c);v.project(c);cranes::paint(c,v.shot,v.f,j);pop(c);}
 }
 if(!v.flight){for(int j=0;j<n;j++)waterFeet(c,v,j);spray(c,v);}
 if(v.on("alone")){breath(c,v,0,1.13,.58,.45);breath(c,v,0,5.06,1.12,.98);breath(c,v,0,6.92,.39,.59);}
 if(v.on("stain"))breath(c,v,1,3.39,.43,.53);
 if(v.on("answer")){breath(c,v,1,1.79,.77,.95);breath(c,v,0,3.27,.9,.75);}
}
}
