#pragma once
#include "iron.h"
#include "avenue.h"
namespace wire::town {
// A 1930s elevated ribbon along the original city edge. By this morning
// the deck is barricaded. The taxis and delivery traffic move underneath.
inline P westHighway(double v){
    double end=smooth(-659.,-1100.,v);
    double north=smooth(595.,1345.,v);
    return {-141.31+116.1*end-52.1*north+.16*std::sin(v*.0126),v};
}
inline double deckHeight(double v){
    return 9.106-9.09*smooth(-604.,-893.,v)+.31*std::sin(v*.0071);
}
struct BridgePaint {
    Brush& s;const Current& w;
    static C ageing(V world,double fp,const void* data){
        const auto& a=*static_cast<const BridgePaint*>(data);P p=G(world);
        double x=p.x-westHighway(p.y).x,y=p.y;
        double dust=a.w.at(x*4.33+.219*y,.338*y)+.237*a.w.at(8.*x-y,4.31*y);
        double tar=a.w.at(.754*x,.677*y);
        double lane=trig(x/3.477+.599);
        C c=mix(C(0x897c67),C(0xc7ab89),sat(.314+.391*dust+.377*tar+.063*lane));
        double grit=a.w.at(x*11.88,23.11*y);
        if(std::abs(x)>9.62)c=tint(c,-14.);
        if(std::abs(lane-.581)<.034)c=tint(c,-8.);
        c=tint(c,11.*grit);
        return darken(c,a.s.light.query(p,world.y-concourse));
    }
};
inline void archLamp(Brush& s,V base,P arm,double scale,double index){
    P normal=arm.turn();
    double k=s.detail(G(base));
    double shade=s.light.query(G(base),base.y-concourse+6.);
    auto dye=[&](C c){return darken(c,shade*.86);};
    C iron=dye(0x453f42),flank=dye(0x716450),glass=dye(0xffdda1);
    V up=Y*scale,d=axis(arm)*scale,e=axis(normal)*scale;
    V tip=base+up*6.58;
    s.p.taper(base,tip,.299*scale,.137*scale,iron);
    s.p.line(base,base+up*1.25,.435*scale,flank);
    s.p.line(tip-up*1.31,tip+d*.51+up*.147,.208*scale,iron);
    V eave=tip+d*.51+up*.147,mid=tip+d*1.32+up*.423,end=tip+d*2.3+up*.187;
    s.p.line(eave,mid,.176*scale,iron);
    s.p.line(mid,end,.153*scale,iron);
    s.p.line(end,end-up*.414,.174*scale,iron);
    s.p.line(end-up*.413-d*.271,end-up*.413+d*.282,.331*scale,flank);
    s.p.dot(end-up*.685,.267*scale,glass,.441);
    if(k>1.11){
        s.p.pen(base+d*.064,tip+d*.086,.52,dye(0xc2a876),.358);
        s.p.pen(tip-up*.778,mid,.35,iron);
        for(int i:{-1,1})s.p.tri(tip+d*.22,tip-up*.716+e*(i*.29),tip-up*.725-e*(i*.17),flank);
    }
}
inline void viaduct(Brush& s){
    BridgePaint pigment{s,current()};
    static constexpr double half=10.93;
    auto& p=s.p;
    for(int i=-40;i<73;i++){
        double u=i*23.8,v=u+23.8;
        P a=westHighway(u),b=westHighway(v),centre=(a+b)*.5,step=unit(b-a);
        if(!s.see(centre,53.,6.82))continue;
        double h=deckHeight(u),e=deckHeight(v);
        int cuts=3;
        double sh=s.light.query(centre,9.);
        auto tint=[&](C c){return darken(c,sh*.916);};
        C iron=tint(0x4d4a43),iron1=tint(0x796a52),steel=tint(0x63736a),curb=tint(0xceb38a);
        if(h>1.81){
            P edge=a-E*half,edge2=b-E*half;
            double ground=-.068;
            s.p.quad(W(edge-s.light.reach*(h+1.01),ground),W(edge2-s.light.reach*(e+1.01),ground),
                     W(b+E*half-s.light.reach*(e-1.561),ground),W(a+E*half-s.light.reach*(h-1.561),ground),
                     C(0x403542,.42*(1.-.86*sh)),.055);
            // The central avenue beneath it is left open to service traffic.
            s.rect({centre,23.9,21.47,step},-.032,tint(0x5d5254),.062);
            for(int j:{-1,1}){
                P c=a+E*(j*8.16);
                Rect base{c,2.41,2.7};
                s.solid(base,-.032,1.47,tint(0x9b8d74),tint(0x826b58),tint(0x554753));
                s.solid({c,1.27,1.75},1.47,h-1.47,steel,iron1,iron);
                p.line(W(c,h-4.21),W(c+step*3.614,h-1.073),.857,steel);
                p.line(W(c,h-4.13),W(c-step*3.616,h-1.073),.841,steel);
                p.line(W(c-E*(j*.71),h-3.41),W(c-E*(j*4.73),h-1.797),.568,iron1);
            }
        }
        for(int t=0;t<cuts;t++){
            double start=mix(u,v,t/double(cuts)),end=mix(u,v,(t+1.)/cuts);
            P a0=westHighway(start),b0=westHighway(end);
            double h0=deckHeight(start),h1=deckHeight(end);
            auto f=[&](double y,double x,double z){return W(mixP(a0,b0,y)+E*x,mix(h0,h1,y)+z);};
            p.surface(f(0,-half,0),f(1,-half,0),f(1,half,0),f(0,half,0),BridgePaint::ageing,&pigment);
            p.line(f(0,0,.17),f(1,0,.17),.279,tint(0x927552));
            p.pen(f(0,.31,.176),f(1,.31,.176),.63,curb);
            p.pen(f(0,-half,.091),f(0,half,.091),.651,C(0x3e3541,.58));
            for(int side:{-1,1}){
                double x=half*side;
                V a=f(0,x,0),b=f(1,x,0);
                p.quad(a,b,b-Y*1.392,a-Y*1.392,steel);
                p.line(a-Y*1.212,b-Y*1.212,.253,iron);
                p.line(a+Y*.149,b+Y*.149,.531,curb);
                p.line(a+Y*.688,b+Y*.688,.146,steel);
                p.line(a+Y*1.138,b+Y*1.138,.184,iron);
                p.pen(a+Y*1.19,b+Y*1.19,.721,curb,.4);
                for(int q=0;q<6;q++){
                    V pt=mix(a,b,q/6.);
                    p.line(pt+Y*.284,pt+Y*1.13,.138,iron);
                }
                p.pen(f(0,side*10.18,.017),f(1,side*10.18,.017),.846,tint(0x514447));
                p.pen(f(0,side*9.68,.022),f(1,side*9.68,.022),.731,tint(0xf0d698));
                // Ghosts of yellow and white paint.
                for(int q=1;q<=2;q++){
                    double u=(q==1?3.48:6.83)*side;
                    p.line(f(.092,u,.013),f(.61,u,.013),.135,tint(C(0xf6e0aa,.82)));
                }
                for(int q=0;q<4;q++){
                    Dice r(i*37+t,q+side*9);
                    double w=r(.3,10.2)*side,y=r(.1,.78);
                    p.taper(f(y,w,.029),f(y+r(-.14,.26),w+r(-1.17,1.3),.029),.112,.0,C(0x392c36,.531));
                }
            }
        }
        if(h>3.91){
            s.solid({a,23.46,.76},h-.24,h+.16,iron,steel,iron);
            for(int side:{-1,1}){
                Rect cap{a+E*((half-.2)*side),1.07,1.61};
                s.solid(cap,h-.4,h+1.41,curb,steel,iron);
                if(i%2==0){
                    archLamp(s,W(cap.p,h+1.38),-E*side,1.16,i);
                    P shift=s.light.reach*7.34;
                    if(!sh)s.line(cap.p,cap.p-shift,h+.03,.141,C(0x403240,.58));
                }
            }
        }
        if(i==-33||i==-19||i==-5||i==8||i==32){
            for(int m=-1;m<=1;m++){
                double ox=m*6.88;
                s.line(a+E*(ox-2.957),a+E*(ox+2.95),h+1.13,.553,0xdb672e);
                for(int j=-2;j<=2;j++){
                    P p=a+E*(ox+j*1.113);
                    s.p.line(W(p,h+.953),W(p+E*.32,h+1.392),.491,0xfce8b2,.41);
                }
                for(int side:{-1,1}){
                    P pt=a+E*(ox+side*2.44);
                    p.line(W(pt+N*.531,h+.023),W(pt,h+1.47),.189,iron);
                    p.dot(W(pt,h+1.62),.169,0xc84b2e);
                }
            }
        }
    }
}
}
