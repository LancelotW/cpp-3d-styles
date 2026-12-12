#pragma once
#include "troop.hpp"

namespace muster {
using namespace ford;
// Steel and hide. A blade in this company is never quite new. Its owner
// rings the hammered lip, reels it up out of the way and finds his king.
struct Ring {
    Stance p;
    Thought face;
    Reach arms[2];
    P centre,edge,hilt;
    double radius=28.43,aspect=.873,roll=0,angle=0,load=0,hit=0,heed=0,shiver=0;
    static constexpr double now=3417./24.; // 142 + 9 frames
    static constexpr double scale=.924;
    P local(P q)const{return centre+spin({q.x*radius*aspect,q.y*radius},roll);}
    P rim(double theta)const{return local(vec(theta));}
    P blade(P q)const{return hilt+spin(q*scale,angle);}
};
inline P honed(double u) {
    return bez({63.79,-8.16},{51.86,-3.21},{27.9,1.79},{7.83,2.13},u);
}
inline Ring musterSteel(double t){
    Ring h; Stance& p=h.p;
    p=walk(t,33,0,0,92.6);
    double lift=step(141.93,142.175,t);
    double fall=pow(sat((t-142.182)/(Ring::now-142.182)),2.18);
    double returnStroke=step(142.379,142.524,t);
    double rest=step(142.52,142.978,t);
    double eye=step(142.626,142.789,t);
    double pivot=step(142.693,143.146,t);
    double shoulder=step(142.827,143.291,t);
    double flick=kick(t,Ring::now,42.03,13.74);
    double ring=kick(t,Ring::now,65.91,13.09);
    h.hit=bell(t,142.333,Ring::now,142.43);
    h.heed=pivot;h.load=lift*(1.-fall);h.shiver=flick;
    double sink=step(Ring::now,142.492,t),brace=step(142.576,142.88,t);
    p.twist=.063-.094*h.load+.072*fall-.16*shoulder+.06*flick;
    p.hip+=P{-.72*h.load+1.14*fall-.77*shoulder,.47*flick};
    p.head=.104+.113*h.load+.116*fall-.067*returnStroke-.568*pivot+.047*flick
          -.031*kick(t,143.071,20.,7.6);
    p.dip=-1.33*h.load+.97*fall+.91*flick-1.83*pivot;
    h.centre=p.hip+P{33.37-3.48*h.load+2.77*fall-6.47*rest-2.73*shoulder+2.14*flick,
                     -13.77-2.67*lift-3.63*fall+5.87*sink+4.67*brace+2.44*flick};
    h.roll=-.103-.08*h.load+.043*flick-.111*shoulder;
    h.aspect=.904-.059*h.load-.118*shoulder+.027*ring;
    // Match the underside of the curved blade to the tangent on the rim.
    // Both the hand and the hinge are solved back from this contact.
    constexpr double u=.266,phi=-pi*.5+.148;
    P nib=honed(u),along=honed(u-.001)-honed(u+.001);
    P tangent=h.rim(phi+.001)-h.rim(phi-.001);
    double flat=atan2(tangent.y,tangent.x)-atan2(along.y,along.x);
    h.edge=h.rim(phi);
    P touch=h.edge-spin(nib*Ring::scale,flat);
    P high=mix(P{-18.16,-149.36},P{-17.84,-158.61},lift);
    P away=mix(P{-23.14,-151.31},P{-24.21,-136.63},rest);
    h.hilt=mix(mix(high,touch,fall),away,returnStroke);
    h.angle=mix(mix(-.524,-.873,lift),flat,fall);
    h.angle=mix(h.angle,mix(-.589,-1.478,rest),returnStroke);
    h.angle+=-.071*flick+.017*ring-.026*shoulder;
    h.arms[0]=reach(p,false,h.centre+P{-3.04,2.27},-.171,1.);
    h.arms[1]=reach(p,true,h.hilt,h.angle+.159,-1.);
    Thought& e=h.face;
    e.awake=(.76+.194*eye-.22*h.load)*(1.-.92*bell(t,142.321,142.406,142.486));
    e.brow=-.18-.37*h.load+.42*eye+.31*bell(t,142.83,143.10,143.28);
    e.gaze=.29+.45*eye-.24*h.load;
    e.glance=.83+.11*lift-1.414*eye;
    e.proud=.95-.31*shoulder;
    e.wag=.103*flick-.146*fall+.117*returnStroke+.12*kick(t,142.79,13.,6.);
    return h;
}
inline void oldHand(const Dress& a,const Thought& e,int d){
    portrait(a,e,d);
    // Lighter threads spreading to the chin. No second wash over the mouth.
    for(int j=0;j<73;j++){
        double f=(j+rnd(j,121))/74.;
        P root=bez({.83,3.12},{1.76,6.77},{7.47,8.99},{10.86,8.04},f);
        double n=1.36+3.51*sqrt(f)+1.22*rnd(j,141);
        double e=.31+.52*rnd(j,329);
        P tip=root+P{n*.27-.44,n*e};
        C ink=j%4?0xb8aa8c:0x6b5847;
        if(j%7==0)ink=0xe3d8b9;
        quill(root,root+P{.672,.37},tip+P{-.77,-.36},tip,ink,.113+.079*rnd(j,32),.041,5);
    }
    for(int i=0;i<13;i++){
        double f=(i+.4)/13.;
        P a={8.44+2.06*f,3.96+.36*f},b={2.24-.54*f,3.71-.66*f};
        quill(a,{6.45+.46*f,3.78+.57*f},{2.64,8.03-.71*f},b, i%2?0x9b8467:0xd1b690,.118,.047,7);
    }
    for(int i=0;i<4;i++){
        double x=4.47-.463*i,y=-1.21+i*.42;
        jet({x,y},{x-1.41,y+.27},{x-2.21,y-.08+.32*i},0x723823,.188,.048,5);
    }
    jet({8.74,.03},{8.12,1.34},{5.07,1.43},0x6b372c,.237,.061);
    jet({8.49,.22},{7.12,1.63},{4.86,1.49},0xe5ae72,.209,.049);
    jet({8.33,2.88},{7.21,2.89},{6.48,4.14},0x5c2d24,.177,.038);
    // The faded nick under the eye and a few exposed grey hairs at the temple.
    jet({3.06,.29},{3.63,1.29},{4.81,2.21},0x744531,.18,.041);
    jet({3.14,.22},{3.87,1.21},{4.91,2.11},0xebb586,.167,.053);
    for(int i=0;i<11;i++){
        P p={-.28-.27*i,-5.23+.261*sin(i)};
        jet(p,p+P{.63,1.36},p+P{1.21,-.16+2.11*rnd(i,14)},0xa29582,.146,.051);
    }
    for(int i=0;i<12;i++){
        P p={-6.63+1.86*cos(i*.65),1.04+.341*i};
        quill(p,p+P{-.74,1.38},p+P{.46,2.47},p+P{1.37,1.67},0xc6ad83,.142,.049,5);
    }
}
inline void veteranShield(const Ring& h,int){
    P r=vec(h.roll)*h.radius;
    Place frame(h.centre,r*(h.aspect/25.),r.perp()/25.);
    C black=0x171f2c, iron=0x616c78, rim=0xceaca156,brass=0xf0deb865;
    disk({0,0},25.,0x513628,soot,.495);
    disk({0,0},24.79,rim,tea,.329);
    disk({0,0},23.66,black,0x5b3d21,.517);
    disk({0,0},22.76,0xd8ab793b,0xf4b0734b,.221);
    disk({0,0},22.3,0x202b36,0x69492d,.367);
    disk({0,0},20.37,black,0xa880592d,.69);
    disk({0,0},19.39,0x333740,0xb5c8964c,.259);
    disk({0,0},16.77,0x23262e,0x514039,.411);
    disk({0,0},13.91,black,0x554334,.28);
    for(int i=0;i<4;i++){

        arc({0,0},{24.8,0},{0,24.8},-.66+1.46*i,.14+1.46*i,electrum,.37,13);
        arc({0,0},{23.11,0},{0,23.11},.02+1.46*i,.367+1.46*i,0x84562e,.28,9);
        arc({0,0},{18.69,0},{0,18.69},.29+1.46*i,.816+1.46*i,iron,.114,11);
    }
    // Punched edging and four little seams in the rolled brass.
    for(int j=0;j<112;j++){
        double phi=(j+.381)*tau/112;
        P u=vec(phi),v=u.perp();
        disk(u*21.31,j%4?.266:.427,j%4?old:electrum);
        if(j%4==0){
            jet(u*22.07,u*21.68+v*.88,u*21.32+v*1.06,warmGold,.17,.057,5);
            jet(u*21.4+v*1.03,u*20.96+v*1.37,u*20.66+v*1.48,electrum,.17,.051,4);
        }
        if(j%7==0)line(u*23.56,u*24.82,0x7a5529,.21);
        if(j%3==0)line(u*23.99,u*24.49,leaf,.13);
    }
    for(int j=0;j<235;j++){
        double a=tau*rnd(11,j),rad=3.1+18.93*sqrt(rnd(j,17));
        P u=vec(a),p=u*rad;
        C c=j%3?0x715e4e:0x918276;
        P d={.77+.76*rnd(j,9),-.57+.97*rnd(j,11)};
        jet(p,p+d*.74+P{.03,.046},p+d,c,.097,.026,3);
    }
    for(int j=0;j<30;j++){
        double angle=j*tau/30.,splash=17.72+j%2*.49;
        P u=vec(angle),v=u.perp();
        blade(u*16.87,u*splash+v*.83,u*19.31,.76,old);
        blade(u*16.91,u*17.7-v*.79,u*19.23,.67,warmGold);
        disk(u*18.4,.207,glint);
    }
    for(int j=0;j<4;++j){
        double a=j*pi*.5+.64;
        P g=vec(a)*10.03;
        disk(g+P{.31,.54},5.07,0x120f16);
        disk(g,4.81,gilt,tea,.37);
        disk(g,4.14,0x8e6738,tea,.22);
        for(int k=0;k<18;k++)disk(g+vec(k*tau/18)*4.51,.246,electrum,0x7e5426,.11);
        disk(g,3.62,0xabad7c36,tea,.292);
        disk(g+P{-.19,-.41},3.17,brass,0x875e2f,.226);
        disk(g+P{-.16,-.03},2.57,0xcea76325,tea,.14);
        disk(g+P{-.31,-.47},2.11,leaf);
        arc(g+P{-.17,-.21},{2.91,0},{0,2.97},3.11,5.03,glint,.34,11);
        ellipse(g+P{-.37,-1.09},.72,.368,0xffffedc2,0,0,-.26);
        boss(g,.77,0xd1a4532c,0x663820,true);
    }
    rosette({0,0},4.72,old,0x802c29,tea,8,.43);
    boss({0,0},2.31,warmGold,tea,true);
    disk({0,0},1.14,peacock,walnut,.21);
    // Dents where a sword has found this part of the edge many times.
    for(int j=0;j<15;j++){
        double x=-.056+.42*rnd(j,13);
        P u=vec(-pi*.5+x),v=u.perp();
        line(u*24.96,u*(23.74+.74*rnd(j,48))+v*.131,0x734627,.21);
        line(u*24.87+v*.23,u*24.46+v*.29,glint,.176);
    }
}
inline void keenEdge(const Ring& h,int d) {
    bladeAndHilt(h.hilt,h.angle,Ring::scale,BLUE,d);
    Place sword(h.hilt,Ring::scale,h.angle);
    Stroke steel({7.83,-2.07});
    steel.B({40.9,-3.67},{64.31,-8.09},{82.17,-20.34})
         .Q({75.11,-11.47},{63.79,-8.16})
         .B({51.86,-3.21},{27.9,1.79},{7.83,2.13});
    Clip clip(steel);
    for(int j=0;j<14;j++) {
        double y=-1.67+j*.24;
        quill({9.81,y},{35.22,y-.26},{64.61,y-6.74},{82.43,y-17.49},
              j%3?0x6576878a:0x93e5ebd7,.137,.081,19);
    }
    double mark=50.42+17.99*sin(timeL*12.4)+11.74*h.hit;
    paint({{mark-2.14,-11.48},{mark-.48,-11.61},{mark+6.61,1.31},{mark+4.77,2.11}},0xfffceccb);
    for(int j=0;j<77;j++){
        P p=honed((j+.47)/77.);
        jet(p,p+P{-.14,-.47},p+P{-.31,-.74-rnd(j,214)},j%3?0x909eaeac:0xc1ffffdb,.17,.045,4);
    }
}
inline void clang(const Ring& h,int d) {
    auto a=livery(33,BLUE);auto& p=h.p;
    oneLeg(a,p,0,d);oneLeg(a,p,1,d);jama(a,p,d);
    sleeve(a,h.arms[0],d);grip(a,h.arms[0],d,false);
    torso(a,p,d);
    {Place old(p.ear(),P{1.027,0},P{0,1.043});Place tilt(P{},1.,p.head);oldHand(a,h.face,d);}
    veteranShield(h,d);
    sleeve(a,h.arms[1],d);
    grip(a,h.arms[1],d,false);
    keenEdge(h,d);grip(a,h.arms[1],d,true);
    if(timeL>Ring::now-.006&&timeL<Ring::now+.181){
        double dt=timeL-Ring::now;
        for(int j=0;j<6;j++){
            P d={-41.+105.*rnd(j,34),-33.-40.*rnd(j,71)};
            P p=h.edge+d*dt+P{0,481.*dt*dt};
            if(p.y>h.edge.y+1.03)continue;
            disk(p,.121+.176*rnd(j,43),j%2?glint:0x946f3f);
        }
    }
}
} // namespace muster
