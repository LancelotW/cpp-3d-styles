#pragma once
#include "ground.h"
namespace wire::twins {
// Trees, street furniture and the level changes of the plaza. From the
// wire a plane tree is first a pool of shadow, then a handful of ochre.
struct Garden{
    Forecourt& g;
    Studio& s;
    Canvas& c;
    double t;
    Garden(Forecourt& g):g(g),s(g.s),c(g.c),t(s.f.t){}
    void seat(Basis a){
        if(!g.cast&&!s.seen(a.o,1.6))return;
        C stone=mix(C(0xeee0bb),C(0xb2a89c),g.towers(site.inverted(a.o).x,site.inverted(a.o).z));
        for(int i:{-1,1})
            g.box(a,{.773*i,.167,0},{.313,.352,.693},0x826e5c,.737,.191);
        g.box(a,{0,.377,0},{2.427,.139,.762},stone,.838,.404);
        if(!g.cast)c.line(a.p(-1.17,.452,.287),a.p(1.17,.452,.287),.037,0xf8dbaf,.139);
    }
    void bin(Basis a){
        if(g.cast){g.solid(a,{0,.396,0},{.592,.745,.592});return;}
        if(!s.seen(a.o,1.1))return;
        s.tube(a.o,a.o+Y*.815,.344,C(0x635548),9);
        s.plate(a.o+Y*.829,gridE*.257,gridN*.257,0x2d2d34,9,.096);
    }
    void lamp(Basis a,double h=4.06){
        if(!g.cast&&!s.seen(a.p(0,h*.5),h*.5+1.2))return;
        g.box(a,{0,.189,0},{.364,.408,.365},0x5c514a,.767,.257);
        g.line(a.o,a.p(0,h),.153,C(0x6a5947));
        g.line(a.p(-.57,h),a.p(.57,h),.113,0x876c50);
        for(int i:{-1,1}){
            V cap=a.p(.418*i,h+.217);
            g.line(a.p(.418*i,h),cap,.293,C(0xb9a572));
            if(!g.cast){
                c.dot(cap,.265,C(0xe1d3ad),.192);
                c.dot(cap+Y*.166,.167,C(0x8d7151),.212);
            }
        }
    }
    void tree(Basis a,double height,double radius,int seed,bool crate=true){
        if(!g.cast&&!s.seen(a.p(0,height*.53),height*.53+radius))return;
        R r(seed,495);
        if(crate){
            g.box(a,{0,.23,0},{2.82,.46,2.82},0xc8b99d,.794,.441);
            g.box(a,{0,.479,0},{2.478,.083,2.478},0x5d5545,.681,.351);
        }
        double leg=radius*.0661+.049;
        V middle=a.p(r(-.19,.19),height*.416,r(-.18,.18));
        g.line(a.o,middle,leg*1.54,0x5a493c);
        double sway=.073*sin(t*.839+seed*.323)+.061*sin(t*1.114+dot(a.o,gridE)*.163);
        V rise=middle+Y*(height*.326)+gridE*sway;
        double h=hash(seed,919),lit=1.-.643*g.towers(site.inverted(a.o).x,site.inverted(a.o).z);
        C green=mix(C(0x586746),C(0x82904f),h);
        C low=mix(C(0x374952),C(0x49513a),lit*.947);
        for(int i=0;i<16;i++){
            double angle=i*2.39996323+seed*.31;
            double reach=radius*(i<6?.649:(i<13?.591:.194))*r(.64,1.154);
            double climb=height*(i<6?-.11:(i<13?.054:.164));
            V centre=rise+radial(angle)*reach+Y*(climb+height*r(-.056,.055))+gridN*(.39*sway);
            double size=radius*r(.323,.655)*(i>=13?.89:1.);
            V hinge=mix(middle,centre,.531)+Y*.373;
            if(i<8){
                g.line(middle,hinge,leg*.851,0x665547);
                g.line(hinge,centre,leg*.459,C(0x51443a));
            }
            V head=centre+Y*(size*.757),old;
            if(g.cast)head=centre+Y*(size*.441);
            double warm=sat(dot(radial(angle),s.sun)*.63+.34+i*.011);
            C body=mix(low,green,sat(.19+warm*.522+.327*r()+.013*i));
            C high=mix(body,C(0xd8b461),sat((.07+warm*.49)*lit+.053));
            for(int j=0;j<=9;j++){
                double a=j*tau/9.;
                V point=centre+radial(angle+a)*size*(1.+.265*noise(1.9+2.71*cos(a),3.27*sin(a),seed+13*i))
                        +Y*(size*.237*sin(2.*a+seed*.17));
                double exposure=sat(dot(norm(point-centre),s.sun)*.76+.281);
                if(j){
                    if(g.cast)g.leaf(head,old,point,head);
                    else{
                        C edge=mix(low,body,sat(.488+exposure*.492+.172*hash(i,j,seed)));
                        c.tri(head,old,point,high,edge,add(edge,5.3*hash(i,j,seed+1)));
                        V p=mix(head,point,.65),q=mix(old,point,.67);
                        c.nib(p,q,.811,.219,(exposure>.53?high:low).alpha(.749),.144);
                        if((i+j)%5==0)c.speck(q,.677,mix(body,cream,.237),.189);
                    }
                }
                old=point;
            }
        }
    }
    void flowers(Basis a,double w,double depth,int seed,double h=.572){
        R r(seed,744);
        C edge=0xc4af91;
        g.box(a,{0,h*.5,0},{w,h,depth},edge,.781,.431);
        g.box(a,{0,h+.023,0},{w-.313,.077,depth-.316},0x544b3a,.619,.312);
        if(g.cast||!s.seen(a.o,.5*(w+depth)+1))return;
        constexpr C petals[]={0xcd5230,0xffbc47,0xe08a37,0xc5402b,0xe5b558,0xf2ded2};
        int palette=int(6*hash(seed,3));
        for(int k=0;k<int(w*depth*3.14);k++){
            double x=r(.278-w*.5,w*.5-.278),z=r(.292-depth*.5,depth*.5-.292);
            V p=a.p(x,h+r(.097,.331),z);
            C leaf=mix(C(0x45503a),C(0x929449),r());
            c.dot(p,r(.113,.246),leaf,.095);
            if(k%3==0)c.dot(p+Y*.111,r(.087,.196),petals[(palette+(r()<.754?0:2))%6],.221);
        }
    }
    void border(double r,double width,double a0,double a1,int seed){
        // Stone coping outside a bronze tray. The plants do not follow the
        // exact centre line, so a formal terrace softens in the overhead view.
        auto p=[&](double a,double side,double y){return plazaCentre+radial(a)*(r+side)+Y*y;};
        int n=int((a1-a0)*r/.962)+1;
        double w=width*.5;
        for(int i=0;i<n;i++){
            double m=mix(a0,a1,i/double(n)),h=mix(a0,a1,(i+1.)/n);
            V a=p(m,-w,.54),b=p(m,w,.54),c0=p(h,w,.54),d=p(h,-w,.54);
            if(g.cast){
                g.leaf(a,b,c0,d);
                g.floorPlan.reserve((a+b+c0+d)*.25,radial(.5*(m+h)),width,(h-m)*r);
                continue;
            }
            C cap=add(C(0xcfb892),10.26*hash(i,seed));
            c.quad(a,b,c0,d,cap);
            c.quad(a,d,d-Y*.59,a-Y*.59,C(0x826856));
            c.quad(b,c0,c0-Y*.59,b-Y*.59,C(0x7a6751));
            V s0=p(m,-w+.177,.549),s1=p(m,w-.177,.549),s2=p(h,w-.177,.549),s3=p(h,-w+.177,.549);
            c.quad(s0,s1,s2,s3,C(0x554b36));
            c.line(a,b,.077,C(0x927962,.695),.073);
            R r0(i,seed);
            for(int j=0;j<9;j++){
                V q=p(r0(m,h),r0(-w+.304,w-.304),r0(.617,.732));
                double spread=r0(.15,.334);
                c.dot(q,spread,mix(C(0x445137),C(0x879044),r0()),.127);
                if(j%3==1)c.dot(q+Y*.136,spread*.536,
                    seed%3==0?C(0xf59031):seed%3==1?C(0xd35b2a):C(0xffd486),.196);
            }
        }
    }
};
inline void Forecourt::terraces(){
    Garden garden(*this);
    if(cast||s.seen(plazaCentre,48.)){
        auto outward=[](double a,double r){
            return gridAxis(fountainU+r*cos(a),fountainV+r*sin(a),0.,a+pi*.5);
        };
        for(int i=0;i<8;i++){
            double a=tau*(i+.5)/8.;
            double reach=.226+.036*hash(i,7);
            garden.border(26.689,1.946,a-reach,a+reach,791+i);
            for(int j:{-1,1}){
                garden.seat(outward(a+.084*j,24.344));
                garden.seat(outward(a+.087*j,29.133));
            }
            garden.lamp(outward(a-.224,29.719),3.861);
            if(i%2==0)garden.bin(outward(a+.203,29.376));
        }
        for(int j=0;j<5;j++){
            garden.tree(gridAxis(76.428,57.317+j*4.609),5.43+.446*hash(j,117),1.817,j+14);
            if(j!=0)garden.seat(gridAxis(72.106,57.721+j*4.53,0,pi*.5));
        }
        for(int j=0;j<6;j++){
            garden.tree(gridAxis(20.029+j*6.146,76.616),5.973+.549*hash(j,59),2.015,j+68);
            if(j%2)garden.flowers(gridAxis(17.061+j*6.146,76.599),2.958,1.687,j+61);
        }
    }
    // Three borders to the open crossing. The off-centre gap between
    // them lets the morning sun get to the people under the wire.
    for(int i=0;i<3;i++){
        double u=-71.322+i*18.341;
        garden.flowers(gridAxis(u,6.327),11.632,2.643,628+i);
        garden.seat(gridAxis(u+2.59,3.684));garden.seat(gridAxis(u-2.59,3.684));
        garden.lamp(gridAxis(u+6.55,5.986));
        garden.tree(gridAxis(u-7.84,6.347),6.611,2.003,i+724);
    }
    for(int i=0;i<3;i++){
        double v=-68.946+i*17.289;
        garden.flowers(gridAxis(6.646,v,0.,pi*.5),10.713,2.747,625+i);
        garden.seat(gridAxis(4.031,v-1.82,0.,pi*.5));
        garden.seat(gridAxis(4.031,v+1.82,0.,pi*.5));
        garden.tree(gridAxis(6.701,v-7.33),5.329+i*.413,1.742,i+33);
        garden.lamp(gridAxis(7.182,v+6.612));
    }
    // A cluster in the little court off Church Street.
    for(int i=0;i<4;i++){
        garden.tree(gridAxis(85.74+i*5.937,41.121),6.286,2.279,i+866);
        garden.tree(gridAxis(85.74+i*5.937,17.093),5.184,1.865,i+868);
    }
    for(int j:{-1,1})for(int i=0;i<4;i++){
        double u=-2.643+8.432*j,v=66.711+i*7.736;
        garden.lamp(gridAxis(u,v,0,pi*.5));
        garden.seat(gridAxis(u-.422*j,v+2.019,0,pi*.5));
    }
    for(int i=0;i<5;i++){
        Basis b=gridAxis(20.991+i*11.034,-8.781);
        garden.lamp(b.off(-4.233,.0,.0),4.373);
        garden.flowers(b,5.967,2.7,i+821);
        garden.seat(b.off(.0,.0,2.533));
    }
    for(int j:{-1,1})for(int i=0;i<6;i++){
        double u=-7.964+j*8.999,v=-80.+i*10.863;
        garden.lamp(gridAxis(u,v,0.,pi*.5),4.156);
    }
}
} // namespace wire::twins
