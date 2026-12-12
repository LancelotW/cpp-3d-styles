#pragma once
#include "props.h"

namespace crowd { namespace gallery {

// Light comes through the gaps between spectators in front of the photographer.
// Resolve the reflections in a separate draw after all the heads in this bay.
template<class Project>
inline void bulbs(CGContextRef c,const Project& project,double t,int lo,int hi) {
    for(int r=0;r<48;++r) for(int i=lo-81;i<hi+81;++i) {
        Seed a=key(i,r);
        if((a&1023u)>41u || !seatThere(i,r) || !initial(i,r,a)) continue;
        if(r<=3&&i>=90&&i<=102) continue;
        double choice=rand(a,65),u=rand(a,59);
        double time=choice<.36?.015+1.73*u:choice<.59?1.368+.205*u*u:
                    choice<.83?1.493+.61*u:1.89+2.86*u;
        double dt=t-time;
        if(dt<-.012 || dt>.168) continue;
        auto pt=project(i+.5,r);
        if(pt.x< -112||pt.x>2112||pt.h<1.||pt.y< -35||pt.y>1120) continue;
        double q=rand(a,44),fire=1.-ease(.007,.151,std::max(0.,dt));
        if(fire<=.001) continue;
        double hot=std::max(0.,1.-std::max(0.,dt)*10.88);
        double size=(.202+.358*q+.536*q*q*q*q)*pt.h+3.78;
        double reach=size*(.19+.81*fire);
        double rot=-.43+.84*rand(a,34);
        if(q>.78) rot+=.47;
        const auto movement=perform(Scene::Full,t,i,r,a,party(i,r,a),{});
        const auto photographer=body(a,i,r,movement);
        V lens=lerp(photographer.arm[0].knuckles,photographer.arm[1].knuckles,.5);
        const double gauge=pt.h*stature(a,i,r)*.01;
        pt.y-=gauge*(lens.y+4.31);
        pt.x+=gauge*(lens.x+5.03)*((a&128)?-1.:1.);
        pt.h=100.;
        Ink b(c,pt,1.);
        const V u1={std::cos(rot),std::sin(rot)},u2={-u1.y,u1.x};
        auto glint=[&](double x,double y){return (u1*x+u2*y)*reach;};
        Pigment bleach=hot>.1?0xfffff7:0xffe58e;
        b.cut(bleach,{glint(-1.2,-.054),glint(-.19,.091),glint(-.53,.6),
                     glint(-.067,.23),glint(.04,1.08),glint(.13,.17),glint(.53,.49),
                     glint(.21,.071),glint(1.36,.018),glint(.18,-.09),glint(.51,-.61),
                     glint(.07,-.25),glint(-.04,-1.09),glint(-.126,-.21),
                     glint(-.37,-.46),glint(-.18,-.095)});
        if(hot>.02) {
            b.oval(0xfffff7,{0,0},reach*(.18+.12*hot),reach*(.18+.129*hot));
            if(q>.63) {
                b.taper(0xfffee7,glint(-.41,0.),glint(-1.93,.073),.86*hot,.17);
                b.taper(0xfffee7,glint(.32,0.),glint(2.2,-.062),.88*hot,.17);
                b.cut(bone,{glint(.13,.4),glint(.61,1.27),glint(.18,.35)});
                b.cut(0xfff4cb,{glint(-.27,.5),glint(-.49,.87),glint(-.208,.49)});
                b.oval(0xfff5d6,glint(-.81,-.26),1.4*hot,1.66*hot);
            }
        }
    }
}

struct Grip { V mark; Pigment skin; double raised,h; };
template<class Project>
inline Grip grip(const Project& project,Scene s,double t,int i,int r,int side) {
    Seed a=key(i,r); auto pt=project(i+.5,r);
    auto m=perform(s,t,i,r,a,party(i,r,a),{});
    auto p=body(a,i,r,m); auto d=wardrobe(a,i,r,1.,m.rise,false);
    double mirror=(a&128)?-1.:1.;
    const auto& arm=p.arm[side*mirror>0?1:0];
    double scale=pt.h*stature(a,i,r);
    return {{pt.x+arm.wrist.x*scale*mirror*.01,pt.y-(arm.wrist.y-.72)*scale*.01},
               d.face,m.energy,scale};
}

template<class Project>
inline void banner(CGContextRef c,const Project& project,Scene s,double t,Pair pair) {
    auto a=grip(project,s,t,pair.l,pair.row,-1);
    auto b=grip(project,s,t,pair.r,pair.row,+1);
    if(b.mark.x< -20.||a.mark.x>2020.||b.mark.x<a.mark.x) return;
    double held=ease(.04,.72,(a.raised+b.raised)*.5);
    double ht=.5*(a.h+b.h);
    double length=ht*(.043+.215*held),slant=std::sin(t*2.46+pair.row*2.)*.026;
    Ink ink(c,{0.,0.,100.},1.);
    ink.h=-1.;
    auto cloth=[&](double u,double v) {
        V p=lerp(a.mark,b.mark,u);
        double wave=std::sin(u*turn*1.85-t*3.1+v*1.3);
        double slack=4.*u*(1.-u);
        double drift=std::sin(t*2.37+u*7.1)*.018;
        return V{p.x+ht*(slant+.013*wave)*v,
                  p.y+length*v+ht*slack*(.049+.013*wave+v*drift)};
    };
    auto band=[&](Pigment dye,double left,double right,double top,double bottom) {
        double w=right-left;
        ink.cut(dye,{cloth(left,top),cloth(left+.176*w,top),cloth(left+.32*w,top),
                cloth(left+.51*w,top),cloth(left+.632*w,top),cloth(left+.796*w,top),
                cloth(right,top),cloth(right,bottom),cloth(left+.796*w,bottom),
                cloth(left+.632*w,bottom),cloth(left+.51*w,bottom),cloth(left+.32*w,bottom),
                cloth(left+.176*w,bottom),cloth(left,bottom)});
    };
    if(pair.pattern==0) {
        band(0xb92655,-.02,1.02,0.,1.);
        band(0xea433e,-.02,.69,.0,.97);
        band(0xf9b84b,-.02,1.02,.83,.91);
        band(0xf9d48e,-.02,1.02,.081,.146);
        if(held>.15) {
            // A hand-printed fan of track lanes, with a crease through the bend.
            for(int j=0;j<4;++j) {
                double start=.022+j*.113;
                ink.cut(j&1?0xffcf58:0xf9dfac,{cloth(start,.71),cloth(start+.11,.685),
                        cloth(start+.153,.58),cloth(start+.223,.249),
                        cloth(start+.3,.25),cloth(start+.196,.673),
                        cloth(start+.129,.761),cloth(start,.79)});
            }
            ink.cut(0x8d1a48,{cloth(.657,0.),cloth(.7,.97),cloth(.73,1.),cloth(.692,.37)});
            for(int i=0;i<3;++i) {
                double x=.758+.075*i;
                ink.cut(0xfcc75c,{cloth(x,.31),cloth(x+.032,.25),cloth(x+.032,.61),
                              cloth(x-.018,.73),cloth(x-.042,.71),cloth(x,.57)});
            }
        }
    } else {
        band(0xffdb98,-.018,1.021,0.,1.);
        band(0x087867,-.018,.336,0.,1.);
        band(0xc82a3e,.673,1.021,0.,1.);
        if(held>.15) {
            V center=cloth(.506,.46);
            ink.oval(0x885138,center,ht*.05,ht*.053);
            ink.cut(0x25514a,{cloth(.438,.6),cloth(.492,.77),cloth(.575,.57),
                        cloth(.538,.79),cloth(.483,.85),cloth(.452,.76)});
            ink.cut(0xf1a03c,{cloth(.458,.45),cloth(.52,.29),cloth(.5,.54),cloth(.55,.48),
                                cloth(.53,.66),cloth(.492,.63)});
        }
    }
    ink.cut(pair.pattern?0x086559:0x982046,{cloth(.06,.05),cloth(.083,.38),cloth(.112,.74),
                      cloth(.107,1.),cloth(.078,.99),cloth(.07,.68)});
    ink.cut(pair.pattern?0x971a3d:0x932040,{cloth(.942,0.),cloth(.892,.88),cloth(.913,1.),cloth(.933,.57)});
    for(auto g:{a,b}) {
        ink.oval(g.skin,g.mark,g.h*.0174,g.h*.0231);
        ink.taper(0xffc67d,g.mark+V{-.008*g.h,-g.h*.014},g.mark+V{.011*g.h,-g.h*.004},
                  g.h*.006,g.h*.004);
    }
}

} } // namespace crowd::gallery
