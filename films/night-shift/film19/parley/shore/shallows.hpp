#pragma once
#include "lotus.hpp"
#include "riverside.hpp"
namespace shore::lotus {
using namespace ford;
// Each mat has a submerged set of branching runners. An old pad farther
// from the centre has a more ragged lip and lower colour. New leaves stand
// upright beside the buds before turning their faces towards the light.
inline void tapeGrass(P p,double scale,int id,double yaw,double moist){
   if(!visible(p,1.81*scale))return;
   Place water(p,scale,yaw);
   double px=screen(1.);
   if(px<3.71)return;
   Dice d(uint32_t(id)*211u+19u);
   double caustic=cos(.824*timeL+1.31*id);
   int n=7+d.pick(8);
   for(int i=0;i<n;i++){
      int seed=id+13*i;
      double lean=d.f(-1.16,1.216);
      double width=d.f(.024,.089);
      double length=d.f(.33,1.112);
      double sway=woods::breath(timeL*.671,seed*.14);
      double fork=.113+.119*abs(lean);
      double phase=d.f(.026,tau);
      auto point=[&](double u){
         double f=u*length;
         double move=.037*sin(phase+6.75*u+1.3*timeL)+.046*sin(.92*timeL+id);
         double x=(.137+f*.717)*lean+f*(sway*.071+move)-.057*sin(pi*u+id);
         double y=.46-f*(.45-.077*lean)-.081*sin(u*pi)+move*fork;
         return P{x,y};
      };
      P a=point(0.);
      double r=0.;
      C tone=d.p(.44)?0x275843:0x466e35;
      C lit=d.p(.36)?0xc4c755:0x769b5b;
      bool vein=d.p(.71);
      for(int j=1;j<=11;j++){
         double u=j/11.;
         P b=point(u);
         P n=(b-a).unit().perp();
         double w=width*(1.-u*.43)*sin(pi*pow(u,1.46))*(.63+.46*cos(7.1*u+id));
         double alpha=(.067+.173*u)*moist;
         C c=tint(tone,lit,.321+.23*cos(1.643*i+u*5.11));
         {Opacity wash(alpha);paint({a-n*r,a+n*r,b+n*w,b-n*w},c);}
         if(vein&&px>12.){
           Opacity light(alpha*.519);line(a+n*.72*r,b+n*.72*w,lit,.009);
         }
         a=b;r=w;
      }
   }
   if(px<13.9)return;
   for(int j=0;j<6;j++){
      P v={d.f(-.623,.714),d.f(.071,.397)};
      double r=d.f(.067,.29);
      double glimmer=.5+.49*sin(1.17*timeL+j*8.72+id);
      Opacity light(glimmer*.27*moist);
      blade(v-P{.772*r,.0},v+P{.076*r,.023*caustic},v+P{r,.009},.031,0x98cea9);
   }
}
inline void spindleLeaf(P p,double h,double lean,int id,const Skin&g){
   Place reed(p,h,lean);
   double damp=.081*woods::breath(timeL,id);
   P tip={damp,-1.};
   Stroke sheath({-.019,.0});sheath.Q({.048,-.483},tip,9);
   taper(sheath,g.ink,.057,.013);taper(offset(sheath,{-.007,.0}),g.tone,.04,.018);
   P split=quad({-.019,.0},{.048,-.483},tip,.564);
   Stroke folded(split);
   folded.B({-.096,-.77},tip-P{.188,-.074},tip,8)
        .B(tip+P{.139,.13},{.115,-.686},split,9);
   paint(folded,g.shade,g.ink,.012);
   Stroke lip(tip);
   lip.Q({.039,-.924},{.081,-.812},5).Q({.064,-.77},split,5);
   taper(lip,g.frost,.044,.015);
   taper(Stroke(split).Q({-.037,-.838},tip,8),g.tone,.076,.014);
   taper(Stroke(split).Q({-.019,-.901},tip,8),g.edge,.014,.004);
}
inline void cupLeaf(P p,double h,double r,int id,const Skin&skin){
   if(!visible(p,h+r))return;
   Place leaf(p,r);
   double wind=woods::breath(timeL*.714,id*1.07);
   P q={.11*wind+.141*cos(id),-h/r};
   stem({},q,.041,skin.shade,skin.ink,skin.frost);
   double turn=.073*wind+.147*sin(id*.439);
   Place crest(q,1.,turn);
   auto rim=[&](double f){
       double a=f*tau,t=(1.+.041*sin(9.*a+id*.114)+.026*sin(17.*a+.521*id));
       double y=.222*sin(a)-.42+.129*sin(3.*a+.33*id)+.073*cos(5.*a+.13*id);
       return P{t*cos(a),y*t};
   };
   Stroke outline;
   for(int i=0;i<=45;i++)outline.L(rim(i/45.));
   Stroke lower;
   for(int i=0;i<=20;i++)lower.L(rim(i*.025));
   lower.Q({.011,.447},rim(0.),13);
   paint(lower,skin.shade,skin.ink,.031);
   for(int i=0;i<10;i++){
       P n=rim(.019+.051*i);taper(Stroke({.0,.071}).Q(mix({0.,.04},n,.672)+P{.016,.021},n,5),skin.tone,.027,.009);
   }
   paint(outline,skin.tone,skin.ink,.024);
   P c={.041,-.351};
   for(int i=0;i<10;i++){
       double a=.036+.10*i;
       P tip=rim(a);
       taper(Stroke(c).Q(mix(c,tip,.58)-P{0.,.018},tip,6),skin.frost,.026,.009);
       line(rim(a),rim(a+.023),skin.edge,.017);
   }
   ellipse(c,.071,.037,skin.frost,skin.ink,.013);
}
struct Item{
   double x,z,r;
   int id;
   int kind=0;
   double angle=0.,height=0.,open=0.;
};
struct Garden {
   double x,z,spread;
   int seed,n;
   int variety=0;
   // Flower colour and abundance are attributes of a patch, not of a
   // size in the viewfinder. An individual bud is fixed to its own stem.
   void paintBed(const View&v)const{
       double k=v.scale(z);
       P center=v.project(x,0.,z);
       if(!v.sees(center,2.46*spread*k))return;
       double size=screen(k*spread);
       if(size<1.694)return;
       double width=std::clamp(spread*.191,7.7,21.4);
       double fog=step(1820.,5320.,z)*.31;
       double t=v.t;
       auto gem=[&](double u){return .271*sin(u*.972+t*.71)+.123*sin(u*.914+t*1.927);};
       double phase=seed*.113+t*.711;
       double sway=gem(phase)+.27*cos(.57*t+.007*x);
       double rolling=0.;
       for(double s:{121.75,126.4,131.89,134.73,137.29}){
           double d=t-s-abs(x)*.00136-abs(z)*.00027;
           if(d>0.&&d<4.19)rolling+=exp(-.811*d)*sin(d*6.71)*step(4.19,3.31,d);
       }
       Dice d(21u*uint32_t(seed)+4517u);
       int count=0;
       std::array<Item,49> mat{};
       auto add=[&](Item p){if(count<int(mat.size()))mat[count++]=p;};
       if(size>12.&&v.calf){
          for(int i=0;i<3;i++){
              double x0=x+spread*(i*.71-.63+.189*rnd(seed,i,5));
              double z0=z+spread*(.21-.65*rnd(seed,i,7));
              P p=v.project(x0,.0,z0);
              double w=v.scale(z0)*spread*(.411+.29*rnd(seed,i,1));
              if(!v.sees(p,1.55*w))continue;
              tapeGrass(p,w,seed+i*317,.211*sin(i*1.331+seed),.637+.27*rnd(seed,i,17));
          }
       }
       if(size>7.)wake(center,spread*k*(.817+.13*sway),.053+v.pitch*.55,phase,.61);
       for(int j=0;j<n;j++){
          int id=seed+j*97;
          double distance=sqrt((j+.43)/n);
          double angle=2.3999632*j+.81*seed+d.f(-.23,.067);
          double widthScale=d.f(.714,1.121)*(1.23-.437*distance);
          double w=width*widthScale;
          double dx=cos(angle)*distance*spread*d.f(.873,1.235);
          double dz=sin(angle)*distance*spread*d.f(.781,1.13);
          add({x+dx,z+dz,w,id});
       }
       int flowers=variety<0?0:variety==0?1:variety==1?2:3;
       for(int j=0;j<flowers;j++){
           int id=seed+2301+j*119;
           double dx=(j==0?.16-.43*rnd(id):j==1?-.591-.079*rnd(id):.391+.24*rnd(id))*spread;
           if(seed==4421&&j==1)dx+=17.;
           double dz=(j==0?.133:j==1?.226:-.326)*spread;
           double angle=(j==1?-.19:.087)+d.f(-.112,.091);
           double r=width*d.f(.591,.937)*(j==1?.816:1.);
           double height=j==1?d.f(.94,1.54):d.f(.197,.861);
           double open=j==1?d.f(.11,.31):j==2?d.f(.86,1.):d.f(.543,.911);
           add({x+dx,z+dz,r,id,1,angle,height,open});
       }
       if(variety>0&&v.calf){
           int id=seed+9341;
           add({x+.49*spread,z+spread*.28,.61*width,id,2,-.311,-.18,.48});
           if(variety>1)add({x+spread*.661,z+spread*.721,.791*width,id+17,3,.0,.0,.0});
       }
       std::sort(mat.begin(),mat.begin()+count,[](const Item&a,const Item&b){return a.z>b.z;});
       for(int i=0;i<count;i++){
           const Item&item=mat[i];
           double stem=item.kind==1?.173:.516;
           double drift=woods::breath(t*.864,item.id*1.784);
           P seat=v.project(item.x+stem*(1.69*sway+.673*drift+.671*rolling),stem*(.431*drift+.631*rolling),item.z+drift*stem*1.17);
           double r=item.r*v.scale(item.z);
           if(!v.sees(seat,(item.kind?4.73:1.41)*r))continue;
           double flow=.61+.363*sin(t*.436+item.id);
           auto skin=choice(item.id).fog(fog);
           if(item.kind==1){
              const Rose&g=variety==3?milk:variety==4?redRose:variety==2?(i%3?milk:paleRose):paleRose;
              double turn=item.angle+.061*drift+.036*sway+.103*rolling;
              lily(seat,r,turn,item.height*(1.+.047*drift+.043*rolling),item.open,v.pitch,item.id,g);
           }else if(item.kind==2)spindleLeaf(seat,r*2.61,item.angle+.078*drift,item.id,skin);
           else if(item.kind==3)cupLeaf(seat,r*.97,r,item.id,skin);
           else {
               double a=.137*sin(1.617*item.id)+.034*drift+.076*rolling;
               double flat=std::clamp(.081+.686*v.pitch*v.scale(item.z)+.117*rnd(item.id,13)+.016*drift+.039*rolling,.111,.76);
               double slit=rnd(item.id,37)*tau;
               double gape=.183+.434*rnd(item.id,19);
               bowl(seat,r,flat,a,slit,gape,item.id,skin,flow);
           }
       }
   }
};
inline void nursery(const View&v,bool foreground){
   if(!v.calf)return;
   if(foreground){
      // The dark leaves are tethered to the two corners. A trio of upright
      // buds sways together on the nearer edge of the frame.
      constexpr Garden beds[]={{-431.,-1334.,119.,1742,23,2},{-335.,-2156.,83.,2581,14,0},
          {-466.,-2381.,121.,1415,21,0},{-278.,-2781.,97.,4619,19,3},
          {465.,-937.,66.,4484,11,-1},{413.,-1367.,111.,1136,22,1},
          {305.,-1970.,89.,4421,14,3},{499.,-2125.,107.,1641,24,4},
          {374.,-2837.,79.,7727,13,-1}};
      for(auto&bed:beds)bed.paintBed(v);
   }else{
      constexpr Garden beds[]={{-517.,3222.,97.,1572,19,3},{-377.,3311.,66.,1874,12,0},
          {-784.,2656.,123.,6631,19,1},{-602.,1549.,94.,7688,18,0},
          {401.,4984.,93.,1294,15,1},{490.,3907.,77.,5198,11,0},
          {733.,3393.,143.,3374,23,1},{548.,2376.,86.,8712,21,-1},
          {589.,1554.,131.,9906,17,1}};
      for(auto&bed:beds)bed.paintBed(v);
   }
}
inline void waterGarden(const View&v){
   if(v.calf||v.shot==Shot::tremor||v.shot==Shot::regalia||v.shot==Shot::old)return;
   // Long islands of pads follow pockets of shelter along both banks.
   // Leave the soldiers their bare stone steps and the field of play clear.
   for(int side:{RED,BLUE})for(int dir:{1,-1}){
      if(side==BLUE&&v.right()<1061.)continue;
      if(dir>0&&v.top()>v.waterY(2390.)+61.)continue;
      if(dir<0&&v.bottom()<v.waterY(-2390.)-61.)continue;
      for(int i=0;i<14;i++){
         int seed=8641+i*147+727*side+dir*571;
         Dice d(73u*uint32_t(seed)+139u);
         double z=(2482.+i*241.+d.f(-71.,121.))*dir;
         double spread=d.f(47.,154.);
         double dx=spread+d.f(26.,87.)+(i%3==1?63.:0.);
         double x=shoreX(side,z)+side*dx;
         if(d.p(.287))continue;
         // Leave a substantial break at the ledge beneath the old garden.
         // The two mahouts and their hand signals read against that water.
         if(dir>0&&side==RED&&(i==5||i==6||i==7||i==10||i>11))continue;
         double k=v.scale(z);
         if(!v.sees(v.project(x,0,z),2.57*k*spread))continue;
         int kind=d.p(.33)?2:d.p(.57)?-1:1;
         if(dir>0&&side==RED&&i>7){
            spread*=i==8?1.16:.813;
            kind=i==9?-1:0;
         }
         Garden{x,z,spread,seed,10+d.pick(14),kind}.paintBed(v);
      }
   }
}
}
