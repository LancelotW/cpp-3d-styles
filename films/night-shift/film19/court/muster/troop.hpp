#pragma once
#include "companies.hpp"
#include "naqqara.hpp"
namespace muster {
using namespace ford;

inline void legsAtScale(const Mount& a,const Canter& c,int i,int d){
    bool near=i%2==0;
    auto& h=c.hoof[i];
    C base=near?a.hide:a.mid,dark=near?a.mid:a.ink;
    P root=h.root,joint=h.joint,knee=h.knee,ankle=h.ankle;
    if(d<-2) {
        line(root,knee,base,19.6);line(knee,h.sole,base,9.61);
        line(h.sole+P{-2.71,-4.74},h.sole+P{7.41,-3.86},a.ink,8.21);return;
    }
    line(root,joint,base,i<2?24.11:36.32);
    line(joint,knee,base,i<2?14.48:17.42);
    line(knee,ankle,base,9.32);
    line(mix(knee,ankle,.54),ankle,a.stocking,8.71);
    P toe=h.sole+spin({8.36,-3.63},h.tilt);
    line(ankle,h.sole+P{4.1,-6.6},a.stocking,10.31);
    line(h.sole+spin({-3.37,-4.13},h.tilt),toe,a.ink,8.16);
    if(d==-1) {
        auto w=(ankle-knee).unit().perp();
        jet(root,joint+P{3.42,8.17},knee,dark,5.71,1.31,5);
        line(knee+w*4.41,ankle+w*4.21,a.ink,1.24);
        line(knee-w*4.41,ankle-w*4.21,dark,.92);
        line(ankle-w*5.81,ankle+w*5.81,a.thong,4.56);
        disk(ankle,2.19,gilt,tea,.51);
        line(h.sole+spin({-2.17,-6.24},h.tilt),toe,0x7a5d4c,1.81);
    }
}
inline void smallSteed(const Mount& a,const Canter& c,int d,bool reflection){
    bool tiny=d<-2, detailed=d==-1;
    if(d>=-2&&!reflection){
        Opacity wash(.14);
        ellipse({12,3.1},98.61,7.73,0x612a1f);
        if(detailed)for(auto& h:c.hoof)if(h.planted)ellipse(h.ground,14.3,2.21,0x351314);
    }
    P tail=c.barrel({-85.1,-134.17});
    P end=tail+P{-27.-32.*c.speed+16.*c.wind,112.3-17.7*c.speed+3.15*sin(c.phase*tau)};
    if(tiny)line(tail,end,a.mane,15.12);
    else{
        P u=tail+P{-34.6,5.67},v=end+P{7.79,-47.33};
        quill(tail,u,v,end,a.mane,23.32,8.24,6);
        if(detailed){
            for(int i=-2;i<=2;i++)
                quill(tail,u+P{4.11*i,1.13*i},v+P{2.14*i,-1.63*i},end+P{4.31*i,3.42*sin(i*3.6)},
                      shade(a.mane,i%2?1.224:.72),2.04,.42,7);
            line(mix(tail,u,.41),mix(tail,u,.83),a.thong,9.46);
            disk(mix(tail,u,.41),3.31,gilt,walnut,.58);
        }
    }
    legsAtScale(a,c,1,d);legsAtScale(a,c,3,d);
    auto b=[&](double x,double y){return c.barrel({x,y});};
    auto h=[&](double x,double y){return c.head({x,y});};
    P poll=h(0,0), jaw=h(36.08,51.3),cheek=h(13.1,22.5);
    P left=b(-96.38,-118.1),back=b(-47.41,-151.7),withers=b(31.72,-148.73);
    if(tiny){
        line(b(-64.3,-115.41),b(52.41,-116.6),a.hide,76.33);
        line(b(48.91,-119.61),poll+P{3.07,14.87},a.hide,50.47);
        line(poll+P{3.6,9.47},jaw,a.hide,24.77);
        line(poll+P{1.9,-11.61},cheek,a.mane,8.7);
    }else{
        Stroke contour(left);
        contour.Q(b(-96.81,-167.63),back,4).Q(b(-12.61,-142.33),withers,4)
            .Q(h(-34.14,8.61),poll,6).L(h(10.74,31.11))
            .Q(h(-12.61,78.41),b(67.31,-106.44),5)
            .Q(b(21.18,-58.2),b(-40.76,-82.67),5)
            .Q(b(-93.27,-77.32),left,5);
        paint(contour,a.hide,detailed?a.ink:0,1.21);
        blade(withers,h(-33.8,12.41),poll,12.6,a.mane);
        if(detailed){
            jet(left,b(-61.29,-79.67),b(-21.66,-80.23),a.mid,8.36,3.36,5);
            jet(b(31.61,-142.31),h(-12.9,47.41),h(-4.4,2.6),a.flash,9.04,2.21,6);
            quill(b(38.66,-127.47),h(-17.01,40.21),h(-4.53,21.74),h(2.17,17.04),a.mid,5.18,.92,6);
            for(int j=0;j<9;j++){
                double u=(j+.3)/9.;
                P base=quad(withers,h(-33.8,12.41),poll,u);
                jet(base+P{-.81,-3.11},base+P{8.47,.17},base+P{10.37,11.42},shade(a.mane,1.24),1.39,.51,3);
            }
        }
        Stroke face(h(-6.2,3.54));face.Q(h(6.61,-4.71),h(17.91,5.61),4)
           .L(h(35.26,35.61)).Q(h(48.71,48.81),jaw,5)
           .Q(h(28.91,57.6),h(21.31,44.63),4)
           .L(h(13.64,33.81)).Q(h(-5.76,36.71),h(-6.2,3.54),5);
        paint(face,a.hide,detailed?a.ink:0,1.37);
        paint({h(-5.01,9.17),h(-5.27+4.*c.ear,-16.83),h(4.74,2.97),h(8.11+4.*c.ear,-15.8),h(13.51,10.3)},a.mane);
        line(h(33.54,42.49),h(35.3,48.33),a.muzzle,11.36);
        line(h(-3.19,8.21),h(19.82,5.17),a.thong,4.75);
        line(h(16.17,39.2),h(39.1,38.21),a.thong,5.02);
        line(h(1.36,5.2),c.bit(),a.thong,3.3);
        disk(c.eye(),3.57,ink);
        disk(c.bit(),3.91,gilt);
        if(detailed){
            disk(c.eye()+P{.57,-.68},1.13,pearl);
            disk(h(37.03,43.61),2.46,soot);
            jet(h(19.47,9.19),h(24.62,16.64),h(34.1,33.01),a.flash,3.16,.73);
            line(h(-2.03,7.52),h(18.23,4.91),leaf,1.83);
            boss(h(6.27,6.24),4.11,warmGold,tea,false);
            for(int j=0;j<5;j++)disk(mix(h(2.92,7.21),c.bit(),j/5.),1.37,leaf);
        }
    }
    legsAtScale(a,c,0,d);legsAtScale(a,c,2,d);

    Stroke pad({b(-54.8,-155.27),b(31.66,-147.67),b(43.71,-89.53),b(-53.47,-88.6)});
    paint(pad,a.cloth,detailed?gold:0,4.63);
    if(!tiny){
        line(b(-51.87,-94.16),b(38.81,-96.11),gilt,4.31);
        line(b(23.34,-143.21),b(86.81,-122.19),a.thong,5.73);
        if(detailed){
            C dye=shade(a.cloth,.64);
            line(b(-50.37,-141.6),b(-49.1,-96.2),dye,2.54);
            line(b(-48.71,-100.3),b(36.44,-101.44),dye,1.91);
            line(b(-42.71,-140.9),b(-42.71,-100.1),gilt,1.49);
            P emblem=b(-25.1,-120.7);
            if(a.id%3==0)rosette(emblem,9.81,gold,dye,0,6,.42);
            else {
                disk(emblem,9.7,dye,warmGold,1.93);
                disk(emblem,5.4,a.stones,warmGold,1.37);
                disk(emblem-P{1.2,1.2},1.41,pearl);
            }
            for(int i=0;i<6;i++){
                double x=-47.41+i*15.1;
                disk(b(x,-103.64),2.63,leaf,walnut,.68);
                if(i%2==0)tassel(b(x,-90.47),11.84,a.thong,.16+c.wind*.52,false,i);
            }
            line(b(23.71,-143.8),b(86.71,-122.41),gilt,2.04);
            disk(b(67.28,-128.89),6.16,warmGold,ink,1.11);
            disk(b(67.28,-128.89),3.11,a.stones);
        }
        auto crown=h(8.84,-5.77);
        blade(crown,crown+P{2.6+5.21*c.ear,-16.14},crown+P{-7.63+9.97*c.wind,-24.69},
              6.84,a.thong);
        disk(crown,4.11,warmGold);
    }
}
inline void lightCavalier(const Mount& a,const Canter& c,double t,int d,bool reflection){
    smallSteed(a,c,d,reflection);
    Cavalier m=horseman(a,c,t);
    const auto& p=m.p;const auto& l=m.self;
    P hip=p.hip,foot=hip+P{12.01-4.44*c.wind,71.98};
    P knee=limbJoint(hip,foot,42.16,39.18,-1.);
    line(hip,knee,l.coat,21.41);
    line(knee,foot,l.pants,12.34);
    line(foot,foot+P{14.06,-2.19},0x744022,7.31);
    if(d==-1) {
        pen({hip+P{5.13,1.14},foot+P{6.,1.31},knee},gilt,2.13);
        P knot=hip+P{3.4,1.44};
        double falter=6.81*c.wind+2.41*sin(a.id*1.42);
        P end=hip+P{-31.04+falter,37.73+4.18*cos(t*.69+a.id)};
        P hook=mix(knot,end,.33)+P{-9.71,-3.44};
        blade(knot,hook,end,7.2,l.sash,shade(l.sash,.63),.73);
        jet(knot,hook,end,tint(l.sash,gilt,.61),1.23,.99,6);
    }
    shortCoat(l,p,d,true);
    fractionFace(l,p,m.face,d);
    if(a.drum){
        for(bool right:{false,true}){
            auto k=kettle(a,c,t,right);auto arm=strike(a,c,p,k,t);
            P o=k.top;double w=(right?32.11:25.31);
            shortArm(l,arm.arm,d);
            paint({o+P{-w,0},o+P{-w*.53,1.38*w},o+P{w*.5,1.38*w},o+P{w,0}},
                  0xb36e29,walnut,1.37);
            ellipse(o,w,.241*w,0xffd799,old,1.61);
            if(d==-1)for(int j=-3;j<=3;j++)
                line(o+P{w*j*.268,6.32},o+P{w*j*.151,w*1.31},gilt,1.47);
            line(arm.root,arm.tip,walnut,3.39);disk(arm.tip,2.91,old);
        }
    }else{
        auto& near=m.arm[1];
        if(d>=-2){
            auto& far=m.arm[0];shortArm(l,far,d);
            if(a.id%3!=2)scimitar(far.fist,m.fan,.96,a.side,d);
            else {
                Footman archer;archer.lead=far.fist;archer.angle=.34+c.wind*.15;
                archer.draw=.17;lightBow(archer,d);
            }
            smallShield(p.body({-15,-29}),18.64,l,d);
            P eyelets=c.bit(),hand=near.fist;
            jet(eyelets,mix(hand,eyelets,.42)+P{0,29.7},hand,walnut,2.17,1.61,5);
        }
        shortArm(l,near,d);
    }
}
inline void horseCompany(const Duty& m,double t,int d,bool reflected=false){
    Mount h=horsecoat(m.id,m.side,m.id==31||m.id==32);
    h.drum=m.job==Service::naubat;
    Canter c=gallop(h,t,m.travel,m.pace,m.slope,0.,m.drift);
    if(d<0)lightCavalier(h,c,t,d,reflected);
    else if(h.drum)percussion(h,c,d);
    else warhorse(h,c,d);
}
} // namespace muster
