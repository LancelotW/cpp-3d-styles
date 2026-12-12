#pragma once
#include "drapery.hpp"
namespace oils::bronze {
// Rings of cast brass on the lapis bowl. The far arc is glimpsed
// through the handles, then the closer half catches the window.
inline void bead(const Pen& p,double y,double radius,double h,double rise,double key,double shine){
    auto c=[shine](unsigned value){return C(value)*shine;};
    Arc arc{{-radius,y},{-radius*.57,y+rise*1.31},{radius*.57,y+rise*1.31},{radius,y}};
    p.stroke(arc+V(0,h*.27),c(0x170e0c),h*1.17);
    p.stroke(arc,c(0x623316),h);
    p.stroke(arc+V(0,-.13*h),c(0xa2662d),h*.60);
    p.stroke(arc+V(0,-.21*h),c(0xeeb968),h*.22);
    p.stroke(arc+V(0,.23*h),c(0x855323),h*.16);
    double t=.34+key*.18;
    p.slash(arc.section(t-.115,t+.105)+V(0,-.28*h),h*.35,c(0xffe4a0));
    p.slash(arc.section(.66,.88)+V(0,-.23*h),h*.40,C(0x724022,.66));
}
inline void forged(const Pen& p,const Path& q,V a,V b,double e=1.){
    auto c=[e](unsigned value){return C(value)*e;};
    p.wash(q,a,b,{{0,c(0x542b13)},{.051,c(0xc5843c)},{.216,c(0xf2be70)},
      {.282,c(0xffdf9f)},{.332,c(0xab6a30)},{.525,c(0x58341e)},{.767,c(0x311e11)},
      {.896,c(0x915027)},{.953,c(0xb78142)},{1,c(0x4f2a17)}});
}
inline void knot(const Pen& p,V centre,double w,double h,double e){
    forged(p,oval(centre,w,h),centre-V(w,0),centre+V(w,0),e);
    p.glow(centre+V(-.37*w,-.48*h),w*.56,h*.68,C(0xffdfa0,.6)*e);
    p.slash({centre-V(.7*w,-.41*h),centre+V(.14*w,.81*h),centre+V(.8*w,.62*h),centre+V(w,.21*h)},h*.44,C(0x39180c,.78));
}
inline void foot(const Pen& p,double phase,double energy,bool broad=false){
    p.push();
    if(broad)p.scale(1.17,.79);
    forged(p,Path("M -80 -6 C -78 -25 -35 -23 -33 -62 Q -19 -70 -27 -83 L -61 -128 64 -128 29 -79 Q 23 -67 37 -58 Q 47 -31 77 -21 L 83 -6 Q 14 17 -80 -6 Z"),{-68,-81},{64,-81},energy);
    p.glow({5,-31},62,21,C(0x422314,.57));
    bead(p,-14,77,16,13,phase,energy);
    bead(p,-24,69,4.5,12,phase,energy);
    bead(p,-43,48,6.4,9.,phase,energy);
    bead(p,-55,36,9,6.3,phase,energy);
    knot(p,{0,-80},38,22,energy);
    bead(p,-88,34,10,7,phase,energy);
    p.pop();
}
inline void metalLoop(const Pen& p,Arc a,double w,double energy,bool shade=false){
    double e=energy*(shade?.54:1.);
    p.stroke(a,C(0x130e0c),w*1.21);
    p.stroke(a,C(0x70411e)*e,w);
    p.stroke(a+V(-.10*w,-.08*w),C(0x935725)*e,w*.68);
    p.stroke(a+V(-.15*w,-.16*w),C(0xfad795)*e,w*.25);
    p.slash(a.section(.18,.78)+V(.3*w,0),w*.24,C(0x341907,.76));
}
inline void handles(const Pen& p,int side,double yaw,bool behind){
    double angle=side*pi/2+yaw;
    double extent=sin(angle),front=cos(angle);
    if((front<0)!=behind)return;
    double light=(side<0?.76:.51)*(.86+.37*front);
    p.push();p.scale(extent,1.);
    double lift=front*10.;
    // The upper curve of each handle is a swan's neck. Beneath the bill
    // the metal runs into a little ruff and three long chased feathers.
    metalLoop(p,{{137,-250+lift},{204,-289},{209,-465},{121,-469}},21,light);
    metalLoop(p,{{129,-462},{165,-458},{194,-376},{163,-331}},8,light*.93);
    metalLoop(p,{{129,-451},{139,-429},{129,-397},{92,-399}},11,light*.91);
    knot(p,{117,-469},27,17,light);
    p.glow({108,-474},26,14,C(0xf5b567,.42));
    p.dot({104,-470},4.57,0x261812);p.dot({102,-472},1.55,C(0xfcd687)*light);
    forged(p,Path("M 102 -466 Q 87 -462 78 -443 Q 93 -450 109 -454 Z"),{82,-461},{103,-444},light);
    gildedLeaf(p,{{112,-481},{122,-498},{165,-482},{167,-476}},13,light);
    for(int j=0;j<5;j++){
        double t=j/4.;
        gildedLeaf(p,{{169.-19*t,-331.+37*t},{195.+12*t,-314.+24*t},
            {208.-4*t,-275.+22*t},{171.-28*t,-250.+41*t}},18.,light*(1.-.084*j));
    }
    knot(p,{153,-265+lift},20,27,light*.96);
    rosette(p,{153,-265+lift},16.,yaw,light*1.13);
    p.pop();
}
inline void jar(const Pen& p,double yaw){
    for(int i:{-1,1})handles(p,i,yaw,true);
    foot(p,yaw,.69);
    p.dab({1,-432},111,14,0,0x221910);
    p.dab({0,-431},100,9,0,0x100d09);
    Path body("M -108 -434 C -63 -395 -55 -376 -100 -343 C -139 -316 -157 -293 -156 -235 C -149 -163 -94 -122 -58 -111 Q -9 -90 52 -109 C 93 -120 153 -165 158 -230 Q 170 -318 100 -344 C 56 -365 72 -406 107 -434 Q 0 -416 -108 -434 Z");
    p.wash(body,{-158,-246},{162,-246},{{0,0x211811},{.033,0x333f3e},{.15,0x213230},{.285,0x324e4c},{.345,0x293d41},
             {.48,0x192427},{.67,0x0b161a},{.83,0x071015},{.95,0x152022},{1,0x32261e}});
    p.push();p.cut(body);
    p.glow({-76+yaw*56,-318},96,81,C(0x456568,.56),-.62);
    p.glow({-81+yaw*47,-286},64,21,C(0x97afa0,.32),-.66);
    p.glow({-57+yaw*48,-271},34,57,C(0x6e9697,.21),-.37);
    p.glow({-38,-394},28,48,C(0x73968b,.24),.22);
    p.glow({-62,-187},126,47,C(0x131417,.55),-.07);
    p.glow({92,-242},83,107,C(0x080d10,.68),.12);
    p.glow({28,-137},158,52,C(0x1f1412,.84),.09);
    for(int i=-4;i<=4;i++){
        double x=-72+i*7.+yaw*53;
        p.load({{x+22,-347},{x-32,-313},{x-19,-288},{x-28,-272}},3.9,C(0x7b9f99,.13+.08*sin(i*.6)),7,210+i);
    }
    for(int i=-12;i<=12;i++){
        double a=i*.212+yaw,co=cos(a),si=sin(a);
        if(co<0||abs(a)>pi*.5)continue;
        auto q=[&](double r,double y){return V(si*r,y+co*15);};
        double l=(.22+.45*co)*(.73-.29*sin(a));
        Arc rib{q(47,-95),q(115,-136),q(157,-157),q(157,-232)};
        p.slash(rib,18*co,C(0x101112,.84));
        p.slash(rib+V(-7*co,-2),10*co,C(0x41534d,.55));
        p.slash(rib+V(-7*co,-2),3.7*co,C(0x868465,.63));
        gildedLeaf(p,{q(44,-110),q(108,-126),q(128,-158),q(155,-187)},13*co,l);
    }
    p.pop();
    bead(p,-426,108,13,12,yaw,.82);
    bead(p,-411,89,7,10,yaw,.60);
    bead(p,-373,78,8,14,yaw,.65);
    bead(p,-358,86,5,13,yaw,.62);
    bead(p,-347,98,13,15,yaw,.66);
    bead(p,-314,133,6,20,yaw,.56);
    bead(p,-224,154,12,22,yaw,.59);
    bead(p,-217,155,4.4,21,yaw,.64);
    bead(p,-119,76,9,14,yaw,.67);
    bead(p,-102,52,14,8,yaw,.63);
    for(int j=-10;j<=10;j++){
        double a=j*.269+yaw,co=cos(a),si=sin(a);
        if(co<=.049||abs(a)>pi*.5)continue;
        p.push();p.move({116*si,-335+co*15});
        p.scale(co*.69,.84);
        palmette(p,{0,13},.88,.05*si,(.35+.33*co)*(.74-.28*si));
        p.pop();
    }
    for(int i=-4;i<=4;i++) {
        double a=.65*i+yaw,co=cos(a),si=sin(a);
        if(co<0||abs(a)>=pi*.51)continue;
        double e=.55*(1-.42*si);
        V centre{156*si,-278+co*19};
        p.push();p.move(centre);p.scale(co*.85,1.);
        rosette(p,{},17,.12,e);
        p.pop();
        if(cos(a+.65)<-.12)continue;
        double b=min(pi*.5,a+.65);
        V to{154*sin(b),-278+cos(b)*19};
        Arc chain{centre,centre+V(26*co,34),to-V(19*cos(b),-28),to};
        goldCord(p,chain,5,.72*e,13);
        for(int j=0;j<7;j++){
            double t=(j+.5)/7.;
            V leaf=chain.at(t);
            V d=chain.dir(t);
            gildedLeaf(p,{leaf,leaf+V(4,2),leaf+V(5,9),leaf+V(5,9)+d*9},5,e*.8);
        }
    }
    p.dab({-78+yaw*48,-301},14,4.1,-.31,C(0x9bbcb0,.34));
    p.dash({-94+yaw*48,-292},{-82+yaw*48,-297},4.7,C(0xfdedb4,.52));
    for(int i:{-1,1})handles(p,i,yaw,false);
}
inline void marble(const Pen& p,double phase,double depth,double energy){
    auto m=[energy](int c){return C(c)*energy;};
    double front=phase*34;
    p.wash(rect(-125,29,251,depth),{-123,49},{129,49},
       {{0,m(0x4b3b2c)},{.10,m(0x292221)},{.18,m(0x392d22)},{.27,m(0x4b3d2d)},
        {.66,m(0x1c201e)},{.78,m(0x222120)},{1,m(0x161413)}});
    p.fill(Path{{-115.+front,65},{95.+front,65},{95.+front,depth},{-115.+front,depth}},m(0x291d18));
    p.wash(Path{{-99.+front,72},{85.+front,72},{85.+front,depth},{-99.+front,depth}},
         {-110,81},{81,405},{{0,m(0x464336)},{.27,m(0x252322)},{1,m(0x181311)}});
    for(double end:{-105.,89.}){
        p.line({end+front,71},{end+front,depth},m(0x644b33),8);
        p.line({end-2+front,71},{end-2+front,depth},m(0xa67a3d),2.3);
    }
    p.push();p.move({front-8.,143});
    p.scale(1.21,1.31);
    for(int i=0;i<16;i++){
        double a=(i-7.5)*tau/16.;
        V n=polar(a),u=perp(n);
        gildedLeaf(p,{n*21,n*21+u*4,n*52+u*12,n*62},17,(.51-.31*n.y)*energy);
    }
    rosette(p,{},31,.13,energy*.81);
    p.pop();
    Rand r(493);
    p.push();p.cut(rect(-123,31,247,depth));
    for(int j=0;j<102;j++){
        V s=r.scatter(185,443)+V(0,255);
        p.slash({s,s+r.scatter(34,6),s+V(58,r(-51,3)),s+V(107,-69)},r(.29,2.5),
            j%7?C(0x886540,r(.25,.49))*energy:C(0x181313,r(.32,.67)));
    }
    p.pop();
    for(int j=0;j<4;j++){
        double y=10+j*12.,w=154-j*8.;
        p.wash(rect(-w,y,w*2,17.),{-w,y},{w,y+13},{{0,m(0x4c3820)},{.16,m(0x685137)},
          {.52,m(0x41311e)},{.86,m(0x241a13)},{1,m(0x1a1513)}});
        p.fillBox({-w,y+10,w*2,6.5},C(0x100e0b,.68));
        p.dash({-w,y},{w*.9,y+1.6},4.8,m(0xbd8d54));
    }
    p.wash(Path{{-159,12},{-117,-13},{112,-13},{160,12}},
           {-127,-12},{153,8},{{0,m(0x967554)},{.33,m(0x63472d)},{1,m(0x27221d)}});
    p.dab({16.,4},112,10,0,C(0x190e08,.76));
    p.dash({-160,12},{99,11},3.1,m(0xdec081));
}
} // namespace oils::bronze
