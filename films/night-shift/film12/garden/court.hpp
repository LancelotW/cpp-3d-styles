#pragma once
#include "bitter_oranges.hpp"
#include "music.hpp"
namespace album {
enum class Office{Guest,Song,Music,Serve,Pour,Call,Wave,Perfume,Pray,Parasol,Fruit,Wine,Talk,Fan,Drum};
struct Silks {C field,reverse,tape,spots;};
constexpr Silks costumes[]={
    {0x215894,0x1c3552,leaf,0x85b7bc},{0xb25464,0x6c2d4f,glint,0xe99b87},
    {0x378776,0x185262,gold,0x9dc999},{0xd5a14e,0x863340,leaf,0x9a4e3e},
    {0x94b8b1,0x40497f,gold,0x285a64},{0x845586,0x40336a,glint,0xd4989c},
    {0xc96141,0x873953,leaf,0xf1bc7c},{0xebc994,0x9e6846,gold,0x785461},
    {0xd6d9c1,0xb4545e,gold,0x637b84},{0x386d98,0x224a81,leaf,0xe9ca97}};
constexpr C skinbank[]={0xf1c393,0xe3a673,0xf3ca96,0xcf865d,0xeec18a,0xe5b785};
inline void ewer(P bottom,double s,double angle,bool turn=false,C body=0x299194){
    Place a(bottom,s,angle,turn);
    Stroke handle({6,-26});
    handle.B({23,-31},{17,-11},{9,-8},12);
    pen(handle,ink,3.43);pen(handle,gold,2.37);
    Stroke beak({-6,-10});beak.B({-19,-11},{-12,-27},{-24,-32}).B({-14,-33},{-13,-24},{-8,-20}).L({-4,-18});
    paint(beak,gold,ink,.77);ellipse({-23.5,-32},2.39,1.02,night,gold,.6,.1);
    Stroke h({-4,0});h.L({-5,-3}).B({-18,-10},{-9,-20},{-3,-23}).Q({-2,-30},{-5,-36}).L({5,-36}).Q({2,-30},{3,-23}).B({9,-20},{18,-10},{5,-3}).L({4,0});
    paint(h,body,ink,.92);
    ellipse({0,-2},6.1,1.2,old,ink,.58);
    ellipse({0,-35},6.2,1.17,gold,ink,.56);
    ellipse({0,-23.5},4.35,1.37,leaf,ink,.56);
    ellipse({0,-36.3},4.76,.85,umber,leaf,.58);
    disk({0,-38.9},2.2,gold,ink,.58);
    roseWindow({-.2,-13.2},6.67,lapis,leaf,ivory,6);
    ribbon({-5,-18},{-10,-16},{-10,-10},{-6,-7},glint,.86);
    line({2,-25},{2,-33},gold,.86);
}
inline void goblet(P p,double a,double tilt,C hue=leaf){
   Place u(p,a,tilt);line({0,3},{0,-6},ink,2.21);line({0,3},{0,-6},gold,1.32);
   ellipse({0,4},4.73,1.15,gold,ink,.6);
   paint(Stroke({-8,-12}).Q({-7,-3},{0,-3}).Q({7,-3},{8,-12}),hue,ink,.73);
   ellipse({0,-12},7.8,1.93,claret,old,.76);
   line({-4.6,-8},{4.6,-8},goldink,.61);
   disk({-4.2,-9.4},.78,white);
}
inline void hand(P p,P u,C skin,int mode){
    Place b(p,1,atan2(u.y,u.x));
    C lineC=tint(skin,ink,.77);
    Stroke palm({-1.2,-2.3});palm.B({.35,-2.65},{.42,-3.31},{2.84,-3.09},5).Q({6.14,-2.35},{5.28,.12},4).Q({4.1,2.78},{-1.2,2.14},4);
    paint(palm,skin,lineC,.52);
    for(int j=0;j<4;j++){
       double y=j*1.17-2.21;
       double l=mode==0?4.6+.42*sin(j*1.7):mode==1?(j?1.:6.25):1.8;
       P a={3.15,y},b={3.07+l,y*(mode==0?1.53:.91)+.48*abs(sin(j))+(mode==2?+.71:0.)};
       Stroke finger(a);
       finger.Q({mix(a.x,b.x,.71),y-.36},b,4);pen(finger,lineC,1.59);pen(finger,skin,.91);
    }
    Stroke thumb({1.06,1.19});thumb.Q({2.31,3.88},{5.23,2.04},5);pen(thumb,lineC,2.34);pen(thumb,skin,1.68);
}
inline void feather(P start,P c,P end,double w,C color){
    blade(start,c,end,w,color,ink,.55);
    pen(Stroke(start).Q(c,end,12),old,.51);
    for(int i=1;i<8;i++){
       double t=i*.106;
       P p=mix(mix(start,c,t),mix(c,end,t),t);auto v=norm((end-c)*t+(c-start)*(1.-t));
       line(p,p+v.perp()*(-1.33*w*t*(1-t))+v*1.34,tint(color,ivory,.46),.39);
    }
}
inline void visage(P p,double size,double pitch,int kind,C skin,Silks s,int seed,double glance,double surprise){
    if(!visible(p,32*size))return;
    Place local(p,size,pitch);
    C out=0x4f2d2b,hair=0x2d2027,lowl=tint(skin,0xaa5036,.43);
    bool feminine=kind==1||kind==3;
    Dice g(seed);
    if(feminine){
       Stroke q({-9,-4});q.B({-13,2},{-15,17},{-10,27}).B({-9,16},{5,10},{7,-4});paint(q,hair,ink,.66);
       for(int i=0;i<3;i++)ribbon({-8.-i*1.1,-1},{-15.-i,5},{-14.-i,25},{-7.-i*2,28},i%2?goldink:hair,.71);
    }else ellipse({-2,-1},10.8,11,hair,ink,.84);
    Stroke cheek({-7,-8});
    cheek.B({-5,-11},{8,-12},{9.23,-5}).L({9.57,-1}).Q({10.6,1.53},{12.14,2.2},4)
      .Q({12.84,3.33},{10.32,3.53},4).L({10.55,5.08}).Q({10.64,5.83},{9.6,6.43},4)
      .Q({10.44,7.44},{9.33,8.78},5).Q({8.26,12.7},{4.98,12.14},5).Q({-4,10.53},{-5.21,6.14},6)
      .Q({-8.72,6.59},{-9.1,2.58},6).Q({-9.34,.3},{-6.33,.4},6).Q({-7.12,-5},{-7,-8});
    paint(cheek,skin,out,.79);
    // Warm cheek and a dry edge of raised white on the bridge of the nose.
    ellipse({1.3,4.9},3.2,1.76,tint(skin,0xe36353,.31));
    pen(Stroke({-6.13,1.43}).Q({-8.45,.9},{-7.41,3.94},6).Q({-6.1,3.27},{-6.12,4.83},5),lowl,.42);
    line({8.81,-.54},{9.47,1.55},tint(skin,ivory,.58),.44);
    line({9.2,-1.29},{10.53,1.9},shade(skin,1.61),.62);
    pen(Stroke({-7.7,2.29}).Q({-5.66,.91},{-6.02,4.99},5),out,.56);
    pen(Stroke({-.51,-2.56}).Q({3.68,-4.62-surprise*1.46},{6.89,-3.1-surprise*.85},6),hair,.93);
    double blink=step(.05,.012,abs(sin(timeL*1.87+seed*2.48)));
    double height=(.87+.54*surprise)*(1.-blink);
    Stroke lid({.63,-.81});lid.Q({3.64,-1.1-height*1.7},{6.65,-.6},6).Q({4.16,-1.18+height*2.04},{.63,-.81},6);
    paint(lid,ivory,hair,.46);
    line({.63,-.86},{-.25,-1.69},hair,.42);
    ellipse({4.1+glance*1.31,-.75},.91,max(.039,height*.93),hair);
    if(height>.72)disk({4.33+glance*1.24,-1.08},.20,ivory);
    line({8.44,3.1},{9.69,3.19},out,.42);
    if(surprise>.4)ellipse({9.09,6.04},1.04,1.03*surprise,claret,out,.43);
    else{
       pen(Stroke({6.67,5.98}).Q({8.34,5.14},{10.35,5.76},5),claret,.73);
       line({8.44,6.73},{9.77,6.34},tulip,.65);
    }
    if(!feminine&&kind!=4){
       bool longBeard=kind==2;
       Stroke beard({-5.98,-1.23});beard.B({-6.67,5.72},{3.21,12.3},{8.72,8.54}).L({10,8.63}).B({10.18,13.3},{7.97,13.21+(longBeard?5.:0.)},{3.04,longBeard?19.66:14.17})
       .Q({-6.36,10.13},{-5.98,-1.23});
       C hairs=longBeard?0x9e8b7b:hair;paint(beard,hairs,ink,.68);
       for(int i=-1;i<=1;i++)ribbon({-4.+i*2.1,6.1},{-3.+i*2.1,11.},{5.+i,11.91},{3.2+i*1.,longBeard?17.:13.},shade(hairs,1.29),.4,7);
       blade({8.9,4.7},{6.0,4.75},{2.21,8.69},2.81,hairs,ink,.34);
       ribbon({9.14,4.79},{11.73,4.09},{10.89,6.27},{12.39,6.3},hair,.65,6);
    }
    if(feminine){
       disk({-6.62,6.1},1.33,gold,umber,.49);
       line({-6.68,7.41},{-6.31,10.11},old,.41);ellipse({-6.22,10.1},1.01,1.39,ivory,umber,.51);
       // Fold in the transparent scarf at the ear, small crown of jewels.
       Stroke cap({-13,4});cap.B({-18,-10},{-6,-19},{3,-14}).Q({11,-11},{10,-6}).Q({-6,-6},{-13,4});
       paint(cap,s.field,ink,.67);
       Stroke v({-12.67,.18});v.Q({-5.54,-9.65},{10.81,-6.13},9);
       pen(v,ink,3.06);pen(v,gold,2.1);
       for(int i=0;i<8;i++){
          double t=i/7.;P a=mix(mix({-12.67,.18},{-5.54,-9.65},t),mix({-5.54,-9.65},{10.81,-6.13},t),t);
          disk(a,.666,i%2?turquoise:claret);
       }
       lotus({.91,-11.5},4.61,-.12,gold,s.reverse,ink,false);
       ribbon({-11.9,-1.}, {-19.,5.4}, {-13.,14.6},{-17.,21.},leaf,1.63);
       if(kind==3)feather({-5,-10},{-24,-24},{-26,-10},6.1,ivory);
    }else{
       // Turban rolled from broad ivory strips and knotted over a high cap.
       C linen=kind==4?tint(ivory,s.field,.38):ivory;
       paint(Stroke({-10,-8}).Q({-11,-25},{-4,-22}).Q({6,-21},{7,-10}),s.reverse,ink,.63);
       if(kind!=4)feather({-5,-15},{-6,-33},{-16,-27},5.57,kind==2?turquoise:leaf);
       ellipse({-2.33,-8.2},14.78,8.44,linen,ink,.76,-.23);
       Stroke u({-15.76,-5.13});u.B({-14.76,-12.7},{-5.27,-17.34},{9.43,-14.37}).Q({14.66,-11.04},{11.54,-7.52}).Q({2.37,-9.06},{-10.71,-.42}).Q({-14.68,.61},{-15.76,-5.13});
       paint(u,linen,out,.66);
       for(int j=0;j<3;j++){
         ribbon({-15.6+j*1.3,-6.1+j*2.42},{-11.24+j*.45,-15.2+j*1.87},{5.07+j,-14.+j*1.2},{10.62+j*.29,-13.36+j*2.01},tint(linen,umber,.64),.46,10);
       }
       Stroke x({-14.17,-13.16});x.Q({-4.91,-6.23},{4.8,-6.19}).Q({10.37,-6.19},{13.11,-10.35}).Q({13.47,-5.06},{9.03,-3.41}).Q({-5.5,-2.74},{-14.17,-13.16});
       paint(x,shade(linen,.91),out,.54);
       pen(Stroke({-9.81,-9.27}).Q({1.43,-3.02},{9.77,-5.67},7),white,.66);
       disk({-4.91,-6.85},2.24,gold,umber,.57);disk({-4.91,-6.85},1.13,kind%2?jade:claret);
    }
}
inline void sleeve(P a,P elbow,P end,Silks s,C skin,int mode,int side){
   auto upper=norm(elbow-a),lower=norm(end-elbow);P v=upper.perp(),w=lower.perp();
   P inner=elbow+v*9.2,outer=elbow-v*8.03;
   Stroke robe(a+v*9.3);
   robe.B(a+v*12.62+upper*5.5,inner-upper*7.9,inner,9);
   robe.Q(elbow+(v+w)*6.28,elbow+w*8.6,6).Q(end-lower*12+w*9.25,end+w*4.9,8).L(end-w*4.9)
     .Q(end-lower*14.54-w*8.59,elbow-w*8.1,8).Q(elbow-(w+v)*6.01,outer,6)
     .Q(a-v*12.1,a-v*7.7,8).Q(a-upper*16.21,a+v*9.3,10);
   paint(robe,side?shade(s.field,.82):s.field,ink,.88);
   ribbon(a+v*5.,a+v*8.+upper*4.,inner-upper*8.,elbow+v*5.,shade(s.field,1.33),.65);
   for(int i=0;i<2;i++){
      ribbon(elbow-w*(3.+i*1.9),elbow+lower*7.6,elbow+lower*11.-w*(2.2+i),end-w*2.5,shade(s.field,.67),.57);
   }
   for(int i=0;i<3;i++)floret(mix(a,elbow,.18+i*.26)+v*(i==1?-2.3:1.74),1.94,s.spots,s.tape,4);
   line(end+w*5.6-lower*2.3,end-w*5.6-lower*2.3,ink,6.);
   line(end+w*5.6-lower*2.3,end-w*5.6-lower*2.3,s.tape,4.43);
   line(end+w*5.-lower*2.,end-w*5.-lower*2.,s.reverse,.74);
   hand(end,lower,skin,mode);
}
inline void lute(P start,double angle,double beat,int seed,Silks s){
   Place bx(start,1,angle);
   Stroke a({26,-3});a.B({10,-3},{-1,-23},{-16,-14}).B({-36,-1},{-21,20},{-7,18}).B({7,16},{11,4},{26,3});
   paint(a,brown,ink,1.23);Place f({1,-1},.925,0);
   paint(a,peach,ink,.82);
   Stroke binding({-17.,-11.});binding.B({-22.7,-5.3},{-24.76,11.45},{-6.93,15.98},19).Q({.2,15.52},{5.74,10.31},11);
   pen(binding,s.reverse,1.22);pen(binding,leaf,.51);
   band({-9,-11},{-9,13},3.,old,leaf,ink,1);
   rect(20,-3.7,53,7.4,brown,ink,.75);rect(68,-5.1,12.3,10.2,old,ink,.67);
   for(int i=0;i<4;i++){
      line({-10.,i*1.49-2.11},{78.,i*1.31-1.91},ink,.35);
      line({70.+i*2.,-.6},{70.+i*2.,i%2?-8.:8.},ink,1.28);
      disk({70.+i*2.,i%2?-8.:8.},1.82,old,ink,.51);
   }
   for(int i=0;i<5;i++)line({37.+i*6.1,-3.2},{37.+i*6.1,3.4},shell,.68);
   roseWindow({3,-6.6},4.07,deep,gold,deep,6);roseWindow({3,6.3},4.07,deep,gold,deep,6);
   double fret=41.43+2.63*beat+1.34*sin(seed+timeL*6.2);
   C fingers=skinbank[(seed%6+6)%6];
   for(int i=0;i<4;i++){
      double x=fret+1.84*i;
      double y=-.22+1.51*cos(i*1.8+7.3*timeL);
      Stroke tip({x-.27,4.42});tip.Q({x-1.3,.71},{x,y},5);
      pen(tip,ink,2.);pen(tip,fingers,1.31);
   }
}
inline void foldedRobe(Silks s,bool woman,double gust){
    // The lower skirt lies in scallops over two folded, slightly uneven legs.
    Stroke border({-39.5,-2.});
    border.Q({-45.,-9.},{-36.,-18.}).Q({-25.3,-29.},{-13.,-23.}).Q({4.,-22.},{16.,-24.})
        .B({30.,-31.},{41.,-16.},{40.,-8.}).Q({42.,-1.7},{31.,-.6}).Q({8.,4.},{-17.,.8}).Q({-32.,3.},{-39.5,-2.});
    paint(border,s.field,ink,1.);
    {
       Clip crop(border);
       Stroke knee({-21.6,.71});knee.B({-28.33,-17.7},{-18.3,-14.},{2.7,-21.9},9)
          .Q({24.,-11.3},{32.,-16.4},8).Q({32.7,-2.3},{-3.,4.8});
       paint(knee,shade(s.field,.84),s.reverse,.9);
       Stroke hem({-38.,-1.2});hem.Q({-7.,1.4},{21.,-6.4},10).Q({37.,-12.2},{38.,-17.3},8);
       pen(hem,s.reverse,5.1);pen(hem,s.tape,2.8);pen(hem,s.reverse,.55);
       for(int j=-3;j<=3;j++){
          P p={j*6.73+2.,-20.2+2.*sin(j+gust*.02)};
          P end={j*12.1,-2.97-.17*abs(j)};
          P c={j*11.36-5.,-16.2};
          blade(p,c,end,1.8,shade(s.field,.67));
          pen(Stroke(p+P{1.7,-.5}).Q(c+P{1.,0},end+P{1.2,0},6),s.spots,.53);
       }
       for(int j=0;j<9;j++)floret({(j-4)*8.06,-12.88+2.5*cos(.87*j)},1.84,s.spots,leaf,5);
       for(int j:{-1,1}){Place ankle({9.*j,-2.7-j*.74},1,-.092*j,j<0);
          paint(Stroke({2,0}).Q({-2,-3.8},{1.,-7.}).L({9.6,-5.1}).Q({14.61,-2.1},{19.3,-5.8}).Q({18.1,-1.1},{7.4,.16}),s.reverse,ink,.62);
          line({7.2,-3.5},{12.6,-2.58},gold,.88);
       }
    }
    if(woman)ribbon({12.,-17.1},{23.7,-15.7},{18.27,-9.1},{39.14,-3.4},s.tape,.67);
}
inline void observer(P foot,double height,bool left,int clothes,int face,Office work,int seed,double cueTime,bool seated=false){
   double r=height/169.;
   if(!bounds(foot.x-height*.76,foot.y-height*1.35,foot.x+height*.76,foot.y+4.))return;
   Place h(foot,r,0,left);Dice g(seed);
   Silks s=costumes[clothes%10];C skin=skinbank[(seed%6+6)%6];
   double t=timeL+seed*5.02,beat=sin(15.7*t),breath=sin(3.21*t),dt=timeL-cueTime;
   double raised=step(-.28,.04,dt)*step(1.91,1.26,dt);
   double surprise=step(-.155,.10,dt)*step(1.1,.36,dt);
   double lean=.045*sin(t)+.031*breath+.10*raised+.102*surprise;
   bool pageboy=work==Office::Fruit;
   double bounce=step(-.143,-.074,dt)*step(.016,-.074,dt)*4.1-
       step(-.08,.014,dt)*step(.232,.014,dt)*2.7+step(.53,.76,dt)*step(.93,.76,dt)*6.12;
   if(pageboy)lean+=cue(dt,{{-.2,0},{-.061,-.09},{.086,.091},{.374,-.084},{.583,-.16},{.752,-.252},{.997,-.05},{1.34,0}});
   bool woman=face==1||face==3;
   double wave=1.66*sin(t*3.17)+.72*sin(2.13*t+1.57)+surprise*3.6;
   if(seated)foldedRobe(s,woman,wave);else{
   // Painted slippers, pantaloon seams and the weighted hem.
   for(int i:{-1,1}){
       Place shoe({i*11.8,0},1,0,i<0);
       rect(-5.,-27.,12.,23.,s.reverse,ink,.76);
       Stroke b({-6.9,-6.5});b.L({6.1,-6.5}).Q({11.1,-2.3},{16.2,-5.5}).Q({16.6,.45},{10.,0}).L({-6,0});
       paint(b,ink,night,.79);line({.8,-4.38},{7.49,-2.02},gold,.86);
   }
   Stroke cut({-17.4,-83.});cut.B({-18.32,-63},{-22.1+wave*1.31,-26},{-27.3+wave,-11.3})
     .Q({-2.5,-5.42},{27.32+wave*.39,-12.23}).B({21.2+wave,-50},{19.7,-47.4},{14.31,-84.8});
   paint(cut,s.field,ink,.98);
   {
      Clip bevel(cut);
      for(int i=-3;i<=3;i++){
          double a=i*4.6;
          P p={a*1.66+wave,-10};
          ribbon({a,-78.}, {a*.88,-48},{a*1.92+wave,-26},p,shade(s.field,.72),1.27);
          ribbon({a+1,-78.}, {a*.97,-48},{a*1.94+wave+2,-27},p+P{1.9,0},shade(s.field,1.22),.73);
      }
      for(int j=0;j<5;j++)for(int i=-2;i<=2;i++){
         P p={i*9.8+sin(j*3.3)*2.7+wave*j*.105,-65.+j*11.33+(i%2?4.23:.0)};
         if((seed&1)==0)floret(p,2.33,s.spots,s.tape,5,0,t);
         else diamond(p,1.91,3.26,s.spots,s.tape,.3);
      }
      Stroke hem({-25.+wave,-14.11});hem.Q({2,-9.7},{29.,-16.88});
      pen(hem,ink,3.55);pen(hem,s.tape,2.65);pen(hem,s.reverse,.59);
      Stroke slit({6,-82});slit.B({6.55,-43},{11+wave*.27,-23.21},{9.5+wave*.72,-7});
      pen(slit,s.reverse,4.1);pen(slit,s.tape,.79);
   }
   }
   P pivot={0,seated?-23.3:-76.+(pageboy?bounce:0.)};
   Place upper(pivot,1,-lean);P neck={1,-53.15+.57*breath+surprise*3.91};
   P facePos=neck+P{.3,-11.77};
   double nod=.037*breath+.04*sin(4.*t)+.20*raised-.32*surprise+.086*step(-.96,-.28,dt)+lean;
   if(work==Office::Music)nod+=.166+.072*sin(8.9*t);
   if(pageboy)nod=lean+cue(dt,{{-.36,.063},{-.121,.26},{.063,-.13},{.241,-.71},{.355,-.87},
      {.52,-.58},{.647,.213,4.1},{.734,.449},{.877,.21},{1.22,.07}});
   P lShoulder={9,-40.4},rShoulder={-12.38,-41.6};
   P lElbow={19,-18},rElbow={-16,-14},lWrist={31,-24.+2.8*breath},rWrist={3,-15.58+1.57*breath};
   int mode=1;
   if(work==Office::Wave||work==Office::Call){
      lElbow={22.27,-26.-19.*raised};lWrist={41.4+sin(14.*t)*raised*6.3,-37.-31.*raised};mode=0;
   }else if(work==Office::Fruit){
      auto tray=oranges::at(dt);
      auto reach=[&](P q){return spin(tray.origin+spin(q,tray.turn)-pivot,lean);};
      lWrist=reach({5.51,9.21});rWrist=reach({-15.2,8.0});mode=0;
      auto fold=[](P shoulder,P wrist,double upper,double lower){
          P d=wrist-shoulder;double l=length(d);
          double q=std::clamp((upper*upper+l*l-lower*lower)/(2*l),0.,upper);
          return shoulder+norm(d)*q+norm(d).perp()*sqrt(max(0.,upper*upper-q*q));
      };
      lElbow=fold(lShoulder,lWrist,24.7,25.3);
      rElbow=fold(rShoulder,rWrist,26.55,24.92);
   }else if(work==Office::Wine||work==Office::Pour){
      lElbow={23.,-23.12};lWrist={32.,-36.+1.71*breath};mode=2;rWrist={13.42,-29.14+1.4*sin(t*2.5)};
   }else if(work==Office::Music){
      lWrist={34.55,-35.16+.93*sin(t*5.7)};lElbow={11.12,-9.33};
      rWrist={1.73+1.43*beat,-16.72+2.19*beat};rElbow={-25.1,-15.};mode=2;
   }else if(work==Office::Perfume||work==Office::Pray){
      lElbow={16.23,-18.4};lWrist={18.22,-43.35+1.64*beat};rWrist={12.33,-26.+1.3*breath};mode=0;
   }else if(work==Office::Parasol){
      lElbow={18.08,-17.5};lWrist={26.5,-32.1};rWrist={16.11,-24.1};mode=2;
      Place shadeP({29.43,-30.},1,-.29+.044*breath);
      line({0,14},{0,-81},ink,2.91);line({0,14},{0,-81},gold,1.79);
      for(int i=0;i<8;i++){
         double x=-51.+12.75*i;
         P a={x,-57.-.15*(51.-abs(x))},b={x+12.75,-57.-.15*(51.-abs(x+12.75))};
         paint(Stroke({0,-81}).Q({x*.66,-78},a).Q(mix(a,b,.5)+P{0,7},b).Q({b.x*.66,-78},{0,-81}),i%2?s.reverse:s.field,leaf,.66);
         line(a,a+P{0,5.22},gold,1.);disk(a+P{0,6.},1.31,glint,ink,.36);
      }
      boss({0,-80},22,primrose);
   }else if(work==Office::Drum){
      lWrist={33.81,-21.26+2.54*beat-8.22*raised};lElbow={18.6,-14.2};
      rWrist=lWrist+P{-16.+5.28*beat,-11.64-3.23*beat};rElbow={-7.46,-13.6};mode=0;
   }else if(work==Office::Fan){
      lWrist={28.2+2.81*breath,-29.37-3.17*beat+3.47*raised};lElbow={17.24,-12.63};
      rElbow={-12.23,-15.3};rWrist={9.83,-22.1-23.*surprise};mode=1;
   }else if(work==Office::Talk){
      rWrist={9.23,-31.-3.5*beat};lWrist={38.4,-26.2-6.42*breath};mode=0;
   }
   sleeve(lShoulder,lElbow,lWrist,s,skin,mode,1);
   rect(-5.4,neck.y,12.,17.2,skin,ink,.67);
   Stroke jerkin({-15.14,2.55});jerkin.Q({-15.41,-14.8},{-19.61,-38.4}).Q({-19.88,-47.23},{-6.,neck.y+5.})
      .L({4.84,neck.y+5.42}).Q({17.,-45.88},{17.72,-36.43}).Q({19.83,-28.55},{13.63,-18.58}).L({16.23,3.93}).Q({.61,7.23},{-15.14,2.55});
   paint(jerkin,s.field,ink,.97);
   paint({{-6.,neck.y+5.},{6.1,neck.y+4.5},{9.32,-35.4},{3.06,-22.3}},s.reverse,ink,.58);
   pen(Stroke({-6.7,neck.y+3.3}).Q({1.93,-28.8},{14.2,-22.1}).L({13.3,1.24}),s.tape,2.19);
   for(int i=0;i<7;i++){
       disk({9.91-.21*i,-12.-i*3.87},.88,leaf,umber,.34);
       if(i<5)floret({-6.47+i*.77,-15.-i*5.12},2.04,s.spots,leaf,5);
   }
   if(woman)for(int k=0;k<3;k++)pen(Stroke({-11.6,-44.18+k*2.1}).Q({4.,-31.+k*2.},{10.3,-43.7+k*1.76}),k==1?gold:ivory,.98);
   Stroke sash({-15.7,-2.25});sash.Q({1.86,2.13},{16.24,-1.85});
   pen(sash,ink,11.05);pen(sash,s.reverse,9.94);pen(sash,s.tape,2.1);
   disk({10.33,-1.2},3.33,s.tape,ink,.68);disk({10.29,-1.14},1.81,s.reverse);
   if(pageboy){
      Place balance(spin(pivot*-1.,lean),1.,lean);
      oranges::basket(dt);
   }
   if(work==Office::Drum)timbrel(lWrist+P{-.14,-12.3},-.19+.089*beat-.29*raised,beat,raised,seed);
   if(work==Office::Fan){
      double angle=.26+.484*sin(8.4*timeL+seed)*(1.-raised)+.31*raised;
      breezeFan(lWrist+P{2.42,-2.13},angle,.364*breath+.29*surprise,seed);
   }
   if(work==Office::Wine)goblet(lWrist+P{3.,-4.},.87,.08*sin(t*6)-.32*surprise);
   if(work==Office::Music)lute({-3.4,-16.7},-.493+.021*breath,beat,seed,s);
   if(work==Office::Pour)ewer(lWrist+P{1.,-4.},.8,.1+.66*step(-.26,.05,dt),true,lapis);
   if(work==Office::Perfume){
      line(lWrist,lWrist+P{-2.2,-14.44},hunter,.97);
      roseBloom(lWrist+P{-1.,-16.1},5.11,seed);
   }
   sleeve(rShoulder,rElbow,rWrist,s,skin,mode,0);
   if(work==Office::Call||work==Office::Fan){
       double turn=step(-.05,.18,dt)*step(.71,.42,dt);
       nod+=.16*turn;
   }
   visage(facePos,1,nod,face,skin,s,seed,.09+.74*raised,surprise);
}
}
