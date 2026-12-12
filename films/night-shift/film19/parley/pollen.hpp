#pragma once
#include "splash.hpp"
namespace shower {
using namespace liquid;
// Saffron in the throat, almost white where the petal turns to the sun.
// The tips are the fullest part. For a second when the lift takes it a
// fallen floret can be seen whole, even the five little stamens.
constexpr C pollen=0xeffbd669,deepGold=0xd9741e,marigold=0xf4bd2b,brightGold=0xd8ffe477,lip=0xcc892e;
// A few quiet passages in the shower. Keep both dark pupils and the
// single whole flower visible through the out-of-focus grains.
struct Windows {
    P left,right,bloom;
    double weight(P p,double r=0.)const{
        P a=p-left,b=p-right;
        double eyes=std::sqrt(min(dot(a,a),dot(b,b)));
        double q=step(4.11+r,18.45+r,eyes);
        double d=step(8.02+r,24.04+r,length(p-bloom));
        return (.031+.969*q)*(.119+.881*d);
    }
};
inline void folded(double bend,double back,int palette){
    C root=palette==0?deepGold:palette==1?0xc48069:0x97252e;
    C body=palette==0?marigold:palette==1?ivory:0xcf3844;
    C light=palette==0?brightGold:palette==1?0xcafff3d4:0xec9784;
    double a=.21*bend;
    Stroke h({-.37,.018});
    h.B({-.139,-.213+a},{.092,-.496+.53*a},{.536,-.432},5)
     .Q({1.021,-.317},{.888,.141-.09*bend},4)
     .B({.692,.491},{.317,.401-.53*a},{-.374,.032},5);
    paint(h,tint(body,light,.52*back),palette?root:0x9d6033,.032);
    Stroke underside({-.32,.017});
    underside.B({-.053,.11+a},{.592,.273+.49*a},{.87,.081},6)
        .Q({.57,.691},{-.32,.017},7);
    paint(underside,tint(root,body,.483));
    blade({-.254,.043},{.064,a-.237},{.429,a-.211},.147,root);
    if(screen(1.)>4.2){
        for(int i=0;i<3;i++){
            double k=i-1.;
            ribbon({-.21,-.011},{.047,.119*k+a},{.429,.256*k+a},{.576+.199*sin(k),k*.198-.09},
                   i%2?root:light,.047,6);
        }
        blade({.036,-.283+a},{.457,-.594+.31*a},{.733,-.286},.11,0xe3fff3a8);
    }
}
inline void petal(P q,double size,double yaw,double turn,double weight,int palette,bool tuft,double settled){
    if(size<=.01||weight<=.005)return;
    double face=abs(cos(turn));
    double edge=.146+.867*face;
    edge*=1.-.47*settled;
    double back=.5+.5*cos(turn);
    double pixels=screen(size);
    if(pixels<.328)return;
    P axis=vec(yaw)*size;
    Place drift(q,axis,axis.perp()*edge);
    Opacity shade(weight);
    if(!tuft&&pixels<2.14){
        ellipse({.361,.01},.697,.389,palette==0?tint(lip,brightGold,.476+.492*back):palette==1?white:coral);
        return;
    }
    if(!tuft)folded(sin(turn+.421),back,palette);
    else{
        for(int j=0;j<5;j++){
            double angle=tau*(j+.026*sin(11.82*j))/5.;
            Place loop(vec(angle)*.286,.716+.179*sin(2.42*j),angle+.092*cos(j*3.12));
            folded(sin(turn+1.82*j),.26+.66*back,palette);
        }
        disk({.0,.0},.267,lip);
        for(int i=0;i<5;i++){
            P v=vec(tau*i/5.+.128);
            line({},v*.344,deepGold,.053);
            disk(v*.344,.073,sugar);
        }
        disk({0,0},.114,0xd0fff6ad);
        if(pixels>4.1&&palette==0){
            // The same three crooks hang from the throat of each flower
            // on the large branches over the young elephants.
            for(int j=-1;j<=1;j++){
                double x=.112*j;
                Stroke h({x*.18,.044});
                P anther={2.43*x-.086,.652-.071*j};
                h.B({x-.08,.247},{2.13*x-.21,.574},anther,8);
                taper(h,0xfef2ad,.046,.073);
                ellipse(anther,.106,.058,0xe5842b,0xdb5521,.017,.31*j);
            }
        }
    }
}
// One deterministic fall. The horizontal field is coherent over groups of
// particles. Their own sizes, folds, angular speeds and lee eddies differ.
struct Floret {
    int id;
    double place,z,rest,phase,speed,twist,scale,gust;
    bool flower,grain;
    int colour;
    Floret(int i,bool late):id(i){
        Dice d(84321u+unsigned(i)*17521u);
        grain=i>=802;flower=!grain&&(i%17==11||i%77==4);
        int patch=i%13;
        double seed=rnd(193,patch);
        double x0=mix(-1014.,644.,seed)+142.*sin(1.671*patch);
        place=x0+267.*(d.f()+d.f()-1.)+107.3*std::sin(.7331*i);
        z=d.f(-2111.,2460.);
        if(i%9==4)z=d.f(-4037.,-2531.);
        if(!late)z*=.628;
        phase=d.f(.0,tau);
        speed=grain?d.f(31.,93.):d.f(48.,95.);
        twist=d.f(2.243,6.831)*(d.p(.629)?1.:-1.);
        scale=grain?.131+.597*pow(d.f(),2.61):d.f(1.096,2.111)*(flower?1.46:1.);
        gust=d.f(-28.,31.);
        colour=i%31==1?1:(i%67==12?2:0);
        rest=late?d.f(131.01,148.73)+.88*cos(2.42*patch):d.f(109.3,131.77);
    }
    void draw(const View& v,double wake,const Windows* air)const{
        double t=v.t,age=t-rest,fall=max(.0,-age),after=max(0.,age);
        if(fall>16.33||after>4.11)return;
        double free=step(-.029,1.419,fall),q=step(3.853,.071,after);
        double strength=wake*q;
        if(grain)strength*=step(.014,1.314,fall);
        if(strength<.017)return;
        double spinX=.71*t+.0049*place;
        double swirl=sin(1.27*t+.0071*z+.00737*place);
        double arc=cos(.741*fall+phase);
        double wind=step(.0,4.71,fall)*sin(phase+t*.815);
        double wide=step(130.32,134.6,t);
        double whirl=step(136.54,138.88,t)*step(140.271,139.41,t);
        double slide=(44.+gust*(grain?.77:1.)+23.*swirl)*fall;
        double drift=free*(23.*arc+18.*sin(spinX)+41.*wind);
        double cross=sin(.0371*place+spinX+2.144);
        double along=place+276.-slide+drift+37.*swirl*free;
        double height=fall*speed-
             free*(11.775*swirl+7.981*cos(4.14*fall+phase)+4.7*sin(2.97*fall+phase+cross));
        height=max(.0,height);
        P p=v.project(along,-height,z);
        double turn=phase+twist*fall;
        double yaw=.514*sin(.741*turn)+.721*cos(turn*.37)+.39*cross+twist*fall*.119;
        double broadway=whirl*step(.03,.54,fall);
        if(broadway>.005){
            P q=p-P{0,-72};
            double r=length(q);
            double k=step(601.,115.,r);
            p=P{0,-72}+ford::spin(q,broadway*.269*k);
            yaw+=broadway*.621*k;
        }
        double sc=v.scale(z);
        if(after>0.){
            p.x+=.817*(sin(after*1.662+phase)-sin(phase))+7.91*after+1.09*cos(phase)*after;
            p.y+=2.313*after+.31*sin(3.51*after)*cos(phase);
            yaw+=.178*(sin(.79*after+phase)-sin(phase));
        }
        if(!v.sees(p,4.6*scale*sc+12.))return;
        double near=step(731.,-3121.,z);
        double r=scale*sc*(1.+.48*wide*near);
        if(grain)r*=1.+.253*wide;
        if(id%7==2&&z<-484.)r*=1.+.417*wide;
        if(air)strength*=air->weight(p,r);
        if(strength<.008)return;
        if(!grain){
            double settle=step(-.066,.192,age);
            yaw=mix(yaw,.052*sin(yaw*2.)+.081*sin(phase)+.178*sin(.79*after+phase),settle);
            if(after>0.){
                if(after<.94&&id%3==1){
                    double k=(.91-after)*strength;
                    double R=(2.9+23.421*after)*sc;
                    if(k>.01)ring({p.x-4.61*after,p.y-2.11*after},R,.214*R,phase+after,.588*k,id*8361+73);
                }
                Opacity shade(.612*strength*step(.0,.117,after));
                ellipse(p+P{.42,.371}*r,(flower?1.104:.84)*r,.213*r,0x17494b);
            }
            double flash=.533+.467*sq(cos(.87*turn));
            petal(p,r,yaw,turn,strength*(.753+.241*flash),colour,flower,settle);
        }else{
            double lit=step(.0,.82,.5+.5*sin(3.66*t+phase+turn*.617));
            double k=strength*(.52+.47*lit);
            if(screen(r)*k<.074)return;
            C lum=tint(0xcfa449,0xf9ffeca7,lit);
            Opacity tint(k);
            ellipse(p,(1.+.431*abs(sin(turn)))*r,r*.83,lum,0,0,yaw);
            if(id%29==3&&lit>.39&&z<0.){
                double h=r*lit;
                blade(p-P{h*3.16,h*.063},p,p+P{h*3.67,h*.08},.417*h,glint);
                blade(p-P{h*.07,h*2.58},p,p+P{h*.09,h*2.113},.46*h,pearl);
            }
        }
    }
};
inline void rain(const View& v,bool near,const Windows* air=nullptr){
    if(!v.calf||v.t<109.21||v.t>140.64)return;
    double t=v.t;
    double heavy=step(129.71,133.7,t)*step(140.63,139.07,t);
    double quiet=step(109.21,112.33,t)*step(130.91,127.07,t);
    for(int i=0;i<4167;i++){
        bool late=i%19!=0;
        if(late&&heavy<.001)continue;
        Floret a(i,late);
        if((a.z<0.)!=near)continue;
        a.draw(v,late?heavy:.78*quiet,air);
    }
}
}
