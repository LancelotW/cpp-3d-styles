#pragma once
#include "crane_motion.h"
namespace cranes { namespace relief {
// Soft knife marks, tapered at either end. Grain and registration are applied
// in edition.h to the whole block, after the actor and scenery meet.
inline void nick(Ctx c,Pt a,Pt b,Pt d,double w){
    auto n=(d-a).unit().perp()*(w*.5);
    M(c,a); Q(c,b+n,d); Q(c,b-n,a);
}
inline void slash(Ctx c,Pt a,Pt d,double w,double bend=0){nick(c,a,(a+d)*.5+(d-a).unit().perp()*bend,d,w);}
inline void brush(Ctx c,Pt a,Pt b,Pt d,double w,Ink pigment,double alpha=1){
    fill(c,pigment,alpha);nick(c,a,b,d,w);solid(c);
}
inline void stripe(Ctx c,Pt a,Pt b,Pt f,Pt d,double w){
    auto v=(b-a).unit().perp()*w, u=(d-f).unit().perp()*w;
    M(c,a);C(c,b+v,f+u,d);C(c,f-u*.5,b-v*.5,a);
}
inline void tone(Ctx c,Ink a, Ink b, double top,double bot){push(c);CGContextClip(c);wash(c,a,b,top,bot);pop(c);}
inline void oval(Ctx c,Pt a,double w,double h,double angle){
    push(c);shift(c,a.x,a.y);CGContextRotateCTM(c,angle);dot(c,0,0,w,h);pop(c);
}
inline void bone(Ctx c,Pt a,Pt b,double wa,double wb,bool rear){
    Pt u=(b-a).unit().perp(); double len=(a-b).length();
    fill(c,rear?0x293442:0x111e29);
    M(c,a+u*wa);Q(c,lerp(a,b,.54)+u*(.40*(wa+wb)),b+u*wb);L(c,b-u*wb);
    Q(c,lerp(a,b,.49)-u*(.42*(wa+wb)),a-u*wa);solid(c);
    brush(c,a+u*(.6*wa),lerp(a,b,.5)+u*(.25*(wa+wb)),b+u*(.63*wb),2.4,0x73919a,.67);
    Dice r(70);fill(c,0x89a3a3,.45);
    for(double w=4;w<len-2;w+=r(2,4)){
        double q=w/len;auto h=lerp(a,b,q),v=u*mix(wa,wb,q);
        nick(c,h+v*.81,h+u*.3+Pt{0,r(0,2)},h-v*r(.16,.76),r(.45,1.5));
    } solid(c);
}
inline void toes(Ctx c,int i,double theta,Pt z){
    push(c);shift(c,z.x,z.y);CGContextRotateCTM(c,theta);
    Ink k=i?0x172530:0x253341;
    fill(c,k);oval(c,{.4,-.9},5.49,3.67,.17);
    for(int n=0;n<4;n++){
        double x=n==0?-16.:(n==1?27.:(n==2?46.:36.));
        double y=n==0?1.6:(n==1?-1.78:(n==2?.14:3.1));
        y+=std::sin(std::abs(theta))*((n-2)*3.88);
        Pt a={.1,-.6},d={x,y},b={x*.43,y-1.4},g={x*.73,y-1.86};
        fill(c,n==1?0x304050:k);M(c,-2,-2.1);C(c,b+Pt{0,-3.3},g+Pt{0,-1.04},d);
        C(c,g+Pt{0,1.35},b+Pt{0,2.3},{-2,2.67});solid(c);
        brush(c,a,b+Pt{0,-2.5},d,1.31,0x98a199,.82);
        if(n!=0){fill(c,0x121a27);M(c,d+Pt{-4,-1.23});Q(c,d+Pt{1,-.5},d+Pt{3,1.8});Q(c,d+Pt{.2,.44},d+Pt{-4,.44});solid(c);}
    }
    pop(c);
}
inline void legs(Ctx c,const Pose&p){
    for(int i=0;i<2;++i){
        Pt a={i?11.:-17.,19}, z=p.local(p.foot(i));
        double d=(z-a).length();
        double swing=std::sqrt(std::max(0.,sq(144.)-.25*d*d));
        auto k=lerp(a,z,.437)+(z-a).unit().perp()*(swing*(i?.39:.69)*(1-.78*p.flight));
        auto u=(z-k).unit();
        bone(c,a,k,7.9,4.9,!i);bone(c,k,z,4.71,3.85,!i);
        fill(c,i?0x18232c:0x253240);oval(c,k,6.28,8.47,std::atan2(u.y,u.x)-pi/2);
        brush(c,k+Pt{-3.7,-6},k+Pt{-7,2},k+Pt{-1,7},2.5,0x829c9f,.73);
        toes(c,i,p.toes[i]-p.angle,z);
    }
}
} }
#include "crane_plumage.h"
namespace cranes { namespace relief {
struct Nape {
    Pt a,b,d,e,g,j,h;double bow=0;
    Nape(const Pose&p){
        bow=p.bow;a={86,-48};b=p.neckIn;d=p.neck;e=p.head;
        Pt tangent=(e-a).unit(); g=d-tangent*53;
        j=d+tangent*52;h=p.tipIn;
    }
    Pt spine(double t) const {
        Pt rest=t<.56?bez(a,b,g,d,t/.56):bez(d,j,h,e,(t-.56)/.44);
        if(bow<.001)return rest;
        Pt c1={62.+43*bow,-273.+90*bow},c2={e.x-63+76*sm(.13,.84,bow),e.y+24-246*sm(.09,.88,bow)};
        double arch=std::sin(pi*sm(.072,.68,bow)); c1.x-=69*arch;c1.y-=37*arch;c2.x-=17*arch;
        return lerp(rest,bez(a,c1,c2,e,t),sm(.012,.32,bow));
    }
    Pt at(double t,double u)const{
        auto z=spine(t);auto n=(spine(t+.001)-spine(t-.001)).unit().perp();
        double w=17.2+28*std::exp(-8*t)+5*sm(.89,1,t);
        return z+n*(w*u);
    }
    void down(Ctx c,double first,double last,double u)const{
        int steps=int(std::abs(last-first)*60)+2;
        for(int k=1;k<=steps;k++)L(c,at(mix(first,last,k/double(steps)),u));
    }
};
inline void throat(Ctx c,const Pose&p){
    Nape h(p);
    M(c,h.at(0,-1)); h.down(c,0,1,-1);L(c,h.at(1,1));h.down(c,1,0,1);
    C(c,{112,-8},{68,-9},h.at(0,-1));tone(c,0xffffed,0xfcf8e7,p.head.y,-57);
    auto reverse=[&](double t){return sm(.18,-.86,p.look)*sm(.48,.95,t);};
    auto line=[&](double t){return .80-1.18*sm(.32,.61,t)-.14*sm(.8,1,t);};
    auto inner=[&](double t){return mix(line(t),-1.,sm(0,.66,reverse(t)));};
    auto outer=[&](double t){return mix(1.,-line(t),sm(.25,1.,reverse(t)));};
    M(c,h.at(.35,.73));
    if(p.look>=.18)h.down(c,.35,1,1);
    else for(int i=0;i<=64;i++){double t=.35+.65*i/64.;L(c,h.at(t,outer(t)));}
    L(c,h.at(1,inner(1)));
    for(int i=64;i>=0;i--){double t=.35+.65*i/64.;L(c,h.at(t,inner(t)));}
    tone(c,0x111b26,0x243341,p.head.y,-110);
    Dice r(112);for(int i=0;i<205;++i){
        double t=r(.00,.98),u=r(-.97,.98),v=std::max(-.041,t-r(.031,.133));
        bool black=u>inner(t)&&u<outer(t);
        brush(c,h.at(t,u),h.at(.5*(t+v),u+r(-.08,.09)),h.at(v,u+r(-.13,.08)),
            r(.41,1.99),black?(i%2?0x557275:0x020e1b):0x6e878d,r(.13,.55));
    }
    for(int i=0;i<55;++i){double u=r(-.36,.96), t=.49-.143*u+r(-.046,.036);
        brush(c,h.at(t+.09,u),h.at(t,u+.02),h.at(t-.065,u+.05),r(1.65,4.18),0x1a2835,r(.72,.99));}
}
} } // cranes::relief
#include "crane_portrait.h"
