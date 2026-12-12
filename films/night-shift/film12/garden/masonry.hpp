#pragma once
#include "grove.hpp"
namespace album {
struct Enamel{C wall,shade,tile,trim,voids,glass;};
constexpr Enamel mint={0x9fcdbb,0x64998e,0x126478,0xb8dabb,0x132d45,0x2a6c82},
    lapislord={0x3576a0,0x284e78,0x162e7f,0x55c5b5,0x141f38,0x1e495e},
    almondwall={0xf1d6aa,0xd59f72,0x174691,0x32aaa6,0x211a2d,0x66424c},
    russet={0xd99778,0xaf6d61,0x64314d,0x72b5b0,0x39243d,0x8c4a58},
    primrose={0xe9bb6d,0xbb7e4d,0x0d6c70,0x3c9f8a,0x282238,0x5b4a5e},
    lilawall={0xc8aece,0x99789e,0x363275,0x64b7c2,0x1e1c47,0x5a4b80};
constexpr Enamel palettes[]={mint,lapislord,almondwall,russet,primrose,lilawall};
inline Stroke archShape(double x,double b,double r,double h,int kind=0){
    // High four-centre arch and narrow horse-shoe for the recessed lights.
    Stroke s({x-r,b});double v=b-h;
    if(kind==0){
       double z=v+min(r*1.54,h*.76);
       s.L({x-r,z}).B({x-r,mix(v,z,.48)},{x-r*.53,mix(v,z,.205)},{x,v},17)
        .B({x+r*.53,mix(v,z,.205)},{x+r,mix(v,z,.48)},{x+r,z},17);
    }else if(kind==1){
       double z=v+min(r*1.26,h*.86);
       s.L({x-r,z}).B({x-r*1.12,v+(z-v)*.47},{x-r*.45,v+(z-v)*.08},{x,v},16)
        .B({x+r*.45,v+(z-v)*.08},{x+r*1.12,v+(z-v)*.47},{x+r,z},16);
    }else if(kind==2){
       double z=v+min(r*.93,h*.88);s.L({x-r,z});
       s.B({x-r,z-(z-v)*.51},{x-r*.54,v},{x,v},14).B({x+r*.54,v},{x+r,z-(z-v)*.51},{x+r,z},14);
    }else{
       double z=v+min(r*1.8,h*.85),f=z-v;
       s.L({x-r,z}).Q({x-r*1.13,z-f*.26},{x-r*.71,z-f*.33}).Q({x-r*.87,z-f*.53},{x-r*.45,z-f*.63}).Q({x-r*.47,z-f*.79},{x,v})
       .Q({x+r*.47,z-f*.79},{x+r*.45,z-f*.63}).Q({x+r*.87,z-f*.53},{x+r*.71,z-f*.33}).Q({x+r*1.13,z-f*.26},{x+r,z});
    }
    return s.L({x+r,b});
}
inline void buttress(P foot,double w,double h,Enamel a,int kind=0){
   if(!bounds(foot.x-w,foot.y-h,foot.x+w,foot.y))return;
   Place k(foot);
   double end=min(h*.18,w*1.05);
   rect(-w*.34,-h,w*.68,h,a.trim,ink,1.);
   rect(-w*.31,-h,w*.18,h,shade(a.trim,1.26));
   rect(w*.112,-h,w*.209,h,shade(a.trim,.8));
   line({0,-h},{0,0},a.tile,.038*w);
   if(kind==1){
     int n=max(1,int((h-2*end)/(.49*w)));
     double s=(h-2*end)/n;
     for(int i=0;i<n;i++){
        auto y=-end-i*s;
        Stroke b({-w*.33,y-s*.31});b.B({0,y+s*.10},{w*.14,y-s*.47},{w*.328,y-s*.48},6);
        pen(b,a.tile,.225*w);pen(b,leaf,.034*w);
     }
   }else if(kind==2){
      arabesque({.03*w,-h+end},{.03*w,-end},w*.561,a.tile,leaf,shell,jade,3);
   }else for(int sign:{-1,1})line({sign*w*.065,-h},{sign*w*.065,0},leaf,max(.49,.031*w));
   for(int i:{0,1}){
      Place s({0,-h*i},{1,0},{0,i?1.:-1.});
      rect(-.59*w,0,1.18*w,end*.091,gold,ink,.66);
      rect(-.5*w,end*.097,w,end*.274,a.tile,ink,.71);
      band({-.5*w,end*.244},{.5*w,end*.244},end*.245,a.tile,leaf,ivory,3);
      paint({{-.475*w,end*.37},{.475*w,end*.37},{.30*w,end*.73},{-.30*w,end*.73}},gilt,ink,.66);
      for(int j=-1;j<2;j++)diamond({j*w*.197,end*.517},w*.079,end*.139,a.tile,old,.46);
      ellipse({0,end*.758},.436*w,end*.113,a.tile,ink,.73);
      line({-w*.38,end*.78},{w*.38,end*.78},leaf,.81);
      rect(-.38*w,end*.86,.76*w,end*.106,gold,ink,.64);
   }
}
inline void roofline(double x,double y,double w,double h,Enamel a,int kind=0){
    if(!bounds(x-13,y-h*1.71,x+w+13,y+h*.61))return;
    double d=h*.76;int n=max(2,int(w/(d*1.22)));double l=w/n;
    for(int j=0;j<n;j++){
        Place f({x+(j+.5)*l,y},{l,0},{0,h});
        if(!visible({0,-.45},1.5))continue;
        if(kind==1){
            Stroke h({-.38,0});h.L({-.38,-.47}).Q({-.29,-.66},{-.21,-.5}).L({0,-.89}).L({.21,-.5}).Q({.29,-.67},{.38,-.47}).L({.38,0});
            paint(h,a.wall,ink,.026);
            diamond({0,-.37},.139,.245,a.tile,gold,.029);
        }else if(kind==2){
            lotus({0,-.26},.486,0,gilt,a.tile,ink,false);
        }else{
            paint({{-.391,0},{-.391,-.46},{-.23,-.46},{-.23,-.65},{0,-.83},{.23,-.65},{.23,-.46},{.391,-.46},{.391,0}},a.trim,ink,.023);
            diamond({0,-.32},.247,.292,a.tile,leaf,.024);
        }
    }
    rect(x-3,y-h*.157,w+6,h*.24,a.tile,ink,.79);
    rect(x-4,y-h*.196,w+8,h*.092,gold,ink,.58);
    band({x-2,y+h*.16},{x+w+2,y+h*.16},h*.22,a.trim,night,leaf,3);
}
inline void boss(P p,double height,Enamel m,int arms=0){
   if(!visible(p,height*1.22))return;
   Place k(p,height/55.);
   line({0,-49},{0,-1},ink,2.38);line({-.15,-49},{-.15,-1},gold,1.23);
   for(int i=0;i<3;i++){
      double y=-6-i*13+i*i*.9;
      double r=(i==0?6.3:i==1?4.1:2.8);
      ellipse({0,y},r,r*1.16,i==1?m.trim:gold,ink,.8);
      ellipse({-.27*r,y-.33*r},.25*r,.43*r,glint);
   }
   paint(Stroke({0,-31}).Q({-6,-39},{0,-55}).Q({5,-40},{0,-31}),leaf,ink,.73);
   line({0,-37},{0,-50},goldink,.51);
   if(arms){
       for(int s:{-1,1}){
           P a={double(6*s),-14};
           pen(Stroke({0,-7}).B(a,{double(16*s),-8},{double(13*s),-19}),goldink,.77);
           disk({double(13*s),-19},1.94,gold,umber,.67);
       }
   }
}
inline void feathervane(P p,double height,double width,C silk,int seed){
   if(!bounds(p.x-width*1.22,p.y-height*1.07,p.x+45,p.y+4))return;
   double t=timeL*3.84+seed,wave=breeze(p,seed);
   Place f(p);line({0,0},{0,-height},ink,2.68);line({-.21,0},{-.21,-height},gold,1.5);
   boss({0,-height},height*.21,primrose);
   double h=height*.26;
   auto q=[&](double u,double v){
      double shift=sin(t-7.8*u+.6*v)+.53*sin(2*t-11*u-v);
      return P{-width*u*(.92+.047*wave+.029*shift),-height*(.955-.023*u)+h*(.49+(v-.5)*(1-.49*u)+(.22*shift+.46*wave)*u)};
   };
   auto strip=[&](double l,double r,C c,C e,double k,double cut){
      Stroke s;
      for(int j=0;j<=18;j++)s.L(q(j/18.,l));
      if(cut>0)s.L(q(1.-cut,.50));
      for(int j=18;j>=0;j--)s.L(q(j/18.,r));paint(s,c,e,k);
   };
   strip(0,1,silk,ink,.97,.27);
   for(int j:{0,1})strip(.092+j*.784,.125+j*.784,leaf,0,.28,0);
   for(int i=0;i<4;i++){
     P a=q(.145+i*.158,.51);
     auto f=q(.145+i*.158,.75)-a;
     Place d(a,{f.y,-f.x},f);
     if(i==0)lotus({0,0},1.31,pi*.5,gold,ivory,umber,false);
     else if(i==2)star({0,0},.78,8,.53,gold,umber,.045);
     else diamond({0,0},.37,.55,leaf);
   }
   for(int j:{0,1}){
      Stroke v;for(int i=0;i<15;i++){double u=i/14.;v.L({-width*.27*u,-height+height*(.066+j*.014+.044*u*sin(4*t-u*7))});}
      pen(v,old,1.01);
   }
}
inline void dome(P base,double r,double h,Enamel m,int seed,int kind=0){
    if(!bounds(base.x-r*1.24,base.y-h*1.31,base.x+r*1.24,base.y+h*.19))return;
    Place q(base);
    double aa=kind?.46:.63;
    auto point=[&](double v,double side){
       P p=bez({0,-h},{r*.37,-h*.81},{r*(kind?1.19:1.33),-h*aa},{.837*r,.00},v);
       return P{p.x*side,p.y};
    };
    Stroke edge;
    for(int i=31;i>=0;i--)edge.L(point(i/31.,-1));
    for(int i=0;i<=31;i++)edge.L(point(i/31.,1));
    paint(edge,m.tile,ink,1.41);
    {
       Clip cut(edge);int n=kind?19:15;
       for(int i=0;i<n;i++){
          double th=pi*i/n,th2=pi*(i+1)/n;
          double s=-cos(th),e=-cos(th2);
          Stroke v;
          for(int j=0;j<=24;j++)v.L(point(j/24.,s));for(int j=24;j>=0;j--)v.L(point(j/24.,e));
          C a=tint(m.trim,m.tile,(i%2?.20:.34)+.35*sq(i/double(n)));
          paint(v,a,m.tile,1.01);
          for(int j=0;j<3;j++){
             double t=.32+j*.207;
             P p=point(t,(s+e)*.5);
             double w=point(t,e).x-point(t,s).x;
             if(w<1.5)continue;
             Place unit(p,{w,0},{0,h*.200});
             Stroke shape({0,-.5});shape.B({.21,-.21},{.47,-.16},{.44,.074},6).Q({.39,.34},{0,.49},6).Q({-.39,.34},{-.44,.074},6).B({-.47,-.16},{-.21,-.21},{0,-.5},6);
             paint(shape,(i+j+seed)%2?m.tile:shade(a,1.19),gold,.022);
             if((i+j+seed)%2){
                 lotus({0,.04},.289,0,ivory,turquoise,leaf,false);
             }else{
                 star({0,0},.25,8,.58,m.tile,gilt,.025);
                 disk({0,0},.081,leaf);
             }
             disk({0,.487},.040,glint);
          }
       }
       Stroke v;
       for(int i=-23;i<=23;i++){
          double t=i/23.;double z=.158+.057*sin(int((i+23)%2)*pi*.5);
          v.L(point(z,t));
       }
       v.L(point(.0,1));paint(v,gold,umber,.81);
       arabesque({-r,-h*.116},{r,-h*.116},h*.104,m.tile,leaf,ivory,m.trim,seed);
    }
    paint(edge,0,ink,1.29);boss({0,-h*.95},h*.242,m,1);
    rect(-.9*r,-h*.038,1.8*r,h*.065,gold,ink,.91);
    band({-.86*r,.022*h},{.86*r,.022*h},h*.076,m.tile,ivory,turquoise,4);
}
inline void pendant(P p,double h,double seed,int kind=0){
    if(!visible(p,h*1.4))return;
    double swing=.051*sin(timeL*3.83+seed)+.043*sin(timeL*1.11+seed*3);
    Place a(p,h/100.,swing);
    line({0,0},{0,45},goldink,1.04);
    for(int i=0;i<4;i++)disk({0.,9.+i*10},1.52,gold,umber,.49);
    for(int j:{-1,1})line({0,32},{14.*j,54},goldink,1.06);
    paint({{-14,53},{-7,42},{7,42},{14,53},{9,77},{3,81},{-3,81},{-9,77}},gold,ink,.86);
    paint({{-14,55},{14,55},{8,75},{-8,75}},kind?turquoise:pink,ink,.86);
    paint({{-7,55},{7,55},{4,75},{-4,75}},kind?pale:glint,goldink,.73);
    diamond({0,65},4,7,gold,umber,.55);line({-14,53},{14,53},glint,1.27);
    disk({0,83},3.35,old,ink,.71);line({0,84},{0,92},gold,1.24);
    for(int j=-3;j<=3;j++)line({0,90},{j*1.14,99.+sin(j*3)},j&1?leaf:goldink,1.22);
}
#include "spandrels.hpp"
inline void archFlowers(double cx,double y,double w,double h,Enamel m,int seed){
    Place origin(P{cx,y});
    for(int j:{-1,1}){
        Place side({0,0},{w*.5*j,0},{0,h});
        int figure=int(rnd(seed,231)*11);
        if(figure==3||figure==7){pheasantSpandrel(m,seed);continue;}
        if(figure==1||figure==2||figure==9){starSpandrel(m,seed);continue;}
        Stroke a({.06,.05});
        a.B({.3,-.02},{.21,.465},{.7,.386},16).B({.98,.34},{.81,.011},{.57,.082},14).B({.33,.151},{.51,.305},{.59,.234},9);
        pen(a,leaf,.0157);
        Stroke b({.65,.39});b.B({.85,.39},{.98,.64},{.82,.79}).Q({.76,.83},{.76,.71});
        pen(b,leaf,.013);
        lotus({.62,.17},.122,pi,ivory,m.trim,old,screen(1)>70);
        lotus({.85,.57},.116,pi*.26,m.trim,rose,leaf,false);
        floret({.31,.26},.068,ivory,gold,6);
        floret({.872,.149},.067,m.trim,leaf,6);
        floret({.916,.82},.045,ivory,gold,5);
        for(int i=0;i<2;i++){
           Place f({.33+i*.08,.10+i*.18},.157,i?1.9:1.35);
           lancet({0,0},{-.54,-1},{.72,0},m.trim,glint,.049);
        }
    }
}
inline void muqarnas(double x,double y,double w,double h,Enamel a,int rows){
   if(!bounds(x,y,x+w,y+h))return;
   double d=h/rows;
   for(int j=rows-1;j>=0;j--){
      int n=std::max(3,int(round(w/d*.58+j*.8)));double step=w/n;
      C c=j&1?a.tile:shade(a.tile,.79);
      for(int i=0;i<n;i++){
           Place unit({x+i*step,y+j*d},{step,0},{0,d});
           if(!visible({.5,.5},1.3))continue;
           paint({{0,0},{1,0},{1,.61},{.5,1.28},{0,.61}},shade(c,1.07),night,.029);
           paint({{0,.61},{.5,1.28},{.5,.37},{0,0}},a.trim,night,.026);
           paint({{.5,.37},{1,0},{1,.61},{.5,1.28}},a.tile,night,.022);
           diamond({.5,.59},.19,.46,i%2?leaf:ivory,ink,.026);
           line({0,0},{.5,.37},glint,.036);line({1,0},{.5,.37},leaf,.031);
      }
   }
}
inline void silkUnderArch(double x,double y,double r,double h,int seed,C wool=claret){
    Dice g(seed);double t=timeL*1.53+seed,wind=.047*sin(t);
    for(int s:{1,-1}){
        Place l({x,y},{r*s,0},{0,h});
        auto curtain=[&](double v,double u){
           double sway=wind*v*v+.019*v*sin(timeL*3.9-v*7+seed);
           return P{u+(1-u)*(.08+.86*sin(v*2.69))+.077*u+sway,v-.022*sin(21*u+.15*t)*v};
        };
        for(int j=0;j<7;j++){
           Stroke v;for(int i=0;i<=18;i++)v.L(curtain(i/18.,j/7.));
           for(int i=18;i>=0;i--)v.L(curtain(i/18.,(j+1)/7.));
           paint(v,shade(wool,(j%2?.91:1.15)+g.f(-.09,.12)),j==0?leaf:shade(wool,.74),.0084);
        }
        for(int j:{0,1}){
            Stroke v;
            for(int i=0;i<=20;i++)v.L(curtain(i/20.,.085*j));
            pen(v,leaf,.0115);
        }
        line({.86,.598},{1.02,.585},gold,.021);
        line({.88,.59},{.86,.69},gold,.013);
        diamond({.86,.697},.046,.035,leaf,umber,.005);
    }
}
inline void niche(double x,double b,double r,double h,Enamel m,int seed,int kind=0,int content=0,bool bold=true){
    if(!bounds(x-r*1.26,b-h*1.09,x+r*1.26,b+3))return;
    auto q=[&](double factor){return archShape(x,b,r*factor,h-r*(1-factor)*1.26,kind);};
    if(bold){
       paint(q(1.0),m.trim,ink,.96);
       paint(q(.965),m.tile,leaf,1.08);
       paint(q(.886),gold,ink,.93);
       paint(q(.85),m.shade,night,.97);
    }else paint(q(.948),m.shade,ink,.96);
    auto hole=q(bold?.776:.862);
    paint(hole,m.voids,ink,1.04);
    if(content==1||content==4){
       Clip holeClip(hole);
       double d=max(9.,r*.236);
       lattice(x-r,b-h,2*r,h,d,m.voids,content==4?m.trim:old,m.glass,content==4?leaf:peach,2,seed);
    }else if(content==2||content==5){
       Clip crop(hole);
       C room=chamber(x,b,r,h,m,seed);
       lattice(x-r,b-h*.31,2*r,h*.31,r*.272,m.voids,room,shade(room,1.18),tint(room,gold,.28),3,seed);
       rect(x-r,b-h*.56,2*r,r*.046,gold);
       C silks[]={0x9c3352,0x782943,0x894866,0x9c493f,0x274e91,0x8c3048,0x8c386f,0x9b6740};
       C silk=content==2?silks[(seed*7+3)%8]:jade;
       silkUnderArch(x,b-h,r*.84,h*.994,seed,silk);
       if(seed%3==1||r>=91.)raisedSilk(x,b-h,r*.87,h*.91,seed,silk);
       pendant({x,b-h*.942},h*(.313+.087*rnd(seed,3)),seed,seed&1);
    }else if(content==3){
       Clip crop(hole);lattice(x-r,b-h,2*r,h,r*.36,m.glass,m.trim,m.tile,ivory,1,seed);
       paint(q(.533),m.voids,gilt,1.);
       pendant({x,b-h+r*.61},h*.52,seed);
    }else if(content==6){
       Clip crop(hole);
       rect(x-r,b-h,2*r,h,m.voids);
       lattice(x-r,b-h*.61,2*r,h*.60,r*.22,m.voids,shade(m.glass,.73),m.glass,shade(m.glass,1.31),4,seed);
       muqarnas(x-r,b-h*.94,2*r,h*.22,m,4);
       line({x,b},{x,b-h*.67},gold,1.15);
       for(int i:{-1,1}){
          P o={x+i*r*.107,b-h*.27};
          disk(o,r*.044,gold,umber,.57);
          arc({o.x,o.y+r*.058},{r*.046,0},{0,r*.063},0,tau,gold,1.27,22);
       }
    }
    pen(hole,ink,1.12);line({x-r,b},{x+r,b},old,.91);
    if(bold&&r>36){
       archFlowers(x,b-h-r*.024,2.31*r,min(r*1.38,h*.57),m,seed);
       auto inner=q(.923);
       double step=max(4.4,r*.126);
       P last={0,0};
       for(auto p:inner.p){
           if(length(p-last)<step*.77)continue;
           last=p;disk(p,.0191*r,gold);
       }
    }
}
inline void balcony(double x,double b,double w,double h,Enamel m,int seed,int kind=0){
   if(!bounds(x-h*.38,b-h*1.33,x+w+h*.39,b+h*.26))return;
   rect(x-1,b-h,w+2,h,m.tile,ink,1.03);
   lattice(x+2,b-h+.08*h,w-4,h*.76,.421*h,m.voids,m.shade,shade(m.trim,.75),kind?leaf:peach,2,seed);
   rect(x-2,b-h,w+4,h*.066,gold,ink,.71);
   int n=max(1,int(round(w/(h*1.58))));
   for(int i=0;i<=n;i++){
      double u=x+i*w/n;
      rect(u-.073*h,b-h*1.09,.146*h,h*.99,i%2?m.trim:gold,ink,.86);
      rect(u-.115*h,b-h*1.1,.23*h,h*.079,gold,ink,.94);
      if(i%2==0)boss({u,b-h*1.08},h*.283,m);
   }
   rect(x-3,b-h*.187,w+6,h*.223,m.trim,ink,.89);
   band({x-3,b-.076*h},{x+w+3,b-.076*h},h*.18,m.tile,leaf,m.trim,1);
   line({x-4,b+h*.06},{x+w+4,b+h*.06},gold,h*.055);
}
}
