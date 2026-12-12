#pragma once
#include "presspack.h"

namespace crowd { namespace gallery {

inline void extras(Ink& b,const Pose& p,const Dress& d,const Motion& m,Seed a,bool fine) {
    V L=p.arm[0].knuckles,R=p.arm[1].knuckles;
    double raised=ease(.08,.79,m.reach);
    if(m.gesture==Flag && m.reach>.17) {
        V staff=V{6.3+6.2*m.swing,20.8+2.62*m.nod}*raised,top=R+staff;
        b.taper(d.edge,R-staff*.21,top,.56,.41);
        V width=V{19.8-(m.swing+1.)*1.94,-1.24-1.14*m.nod}*ease(.12,.64,m.reach);
        V fall=staff*(-.44);
        auto fold=[&](double x,double y) {
            return top+width*x+fall*y+V{0.,(1.5+.91*m.swing)*std::sin(7.*x+1.1*m.nod)*x};
        };
        // Three hand-cut bands of a little Mexican flag, with a fleck on the centre.
        for(int j=0;j<3;++j) {
            double x=j/3.,end=x+.345;
            b.cut(j==0?0x007462:j==1?bone:0xe93828,
                  {fold(x,0),fold(x+.17,0),fold(end,0),fold(end,1),fold(x+.17,1),fold(x,1)});
        }
        if(fine) b.oval(cava,fold(.5,.52),1.09,1.17);
    }
    if(m.gesture==Hat&&m.tip>0.) {
        double angle=.46*m.swing*m.tip;
        V center=R-V{5.46,5.46*angle};
        straw(b,center,1.,angle,d.edge,d.accent,fine);
    }
    if(m.gesture==Scarves&&m.energy>.37) {
        V M=lerp(L,R,.5)+V{1.85*m.swing,-3.65+.71*m.nod};
        b.cut(d.accent,{L+V{-1.45,2.6},M+V{0.,2.64},R+V{1.4,2.77},R+V{1.56,-3.73},
                      M+V{.2,-3.12},L+V{-1.27,-3.01}});
        b.cut(d.edge,{L+V{-.55,.38},M+V{.02,-.06},R+V{.87,.61},R+V{.71,-.78},
                      M+V{0.,-1.42},L+V{-.48,-.88}});
        if(fine) {
            b.taper(d.accent,L+V{-1.,-.91},L+V{-4.+1.9*m.nod,-10.5},1.82,2.41);
            b.taper(d.accent,R+V{.63,-1.51},R+V{3.3+2.6*m.nod,-12.42},1.92,2.32);
        }
    }
    if(m.gesture==Book && (m.focus>.56 || m.energy>.27)) {
        V M=lerp(L,R,.5);
        b.cut(mix(d.edge,bone,.6),M,{{-6.66,5.11},{1.67,4.52},{6.76,6.17},{6.95,-4.46},
                        {1.2,-5.89},{-6.36,-4.85}});
        if(fine) {
            b.cut(d.seam,M,{{-5.45,3.83},{.6,3.52},{.84,1.61},{-5.4,1.96}});
            b.cut(d.accent,M,{{2.01,3.68},{5.72,4.62},{5.68,-2.22},{2.05,-3.45}});
        }
    }
    if(m.gesture==Camera && (m.focus>.61 || m.energy>.35)) {
        V q=lerp(L,R,.5);
        b.cut(d.hair,q,{{-4.6,2.37},{-1.45,2.33},{-.94,3.46},{1.78,3.56},{2.41,2.18},
                       {5.08,2.1},{5.24,-3.18},{-4.97,-3.36}});
        if(fine) {
            b.oval(d.edge,q,2.41,2.25);
            b.oval(indigo,q,1.8,1.77);
            b.taper(d.edge,q+V{-4.64,1.29},q+V{-2.91,1.22},.47,.5);
            if((a&1023u)<=41u) {
                b.taper(d.hair,q+V{3.46,1.39},q+V{5.03,4.3},.65,.55);
                b.oval(bone,q+V{5.03,4.31},1.86,1.77);
                b.oval(d.hair,q+V{5.03,4.31},.65,.64);
            }
        }
    }
    if(m.flash>.02) {
        V flash=p.skull+V{5.,1.07};
        double R=std::max(12.,std::min(73.,12.5/b.h))*(.44+1.04*m.flash);
        double x=R*(.73+rand(a,73)*.55),y=R*(.85+rand(a,74)*.53);
        Pigment c=m.flash>.58?0xfffae7:0xffdb80;
        b.cut(c,flash,{{-.11*x,.13*y},{-.96*x,.23*y},{-.15*x,-.02*y},{-.27*x,-.28*y},
                      {-.034*x,-.16*y},{.19*x,-1.04*y},{.12*x,-.16*y},{1.14*x,-.18*y},
                      {.16*x,.04*y},{.57*x,.52*y},{.06*x,.18*y},{-.17*x,.97*y}});
        b.oval(0xfffff4,flash,.21*x,.219*y);
    }
}

// For the highest and most distant seats the cut separates into three or
// four shapes. Shoulders, heads and palms still move on the same cues.
inline void small(Ink& b,const Pose& p,const Dress& d,const Motion& m,Seed a) {
    V C=p.collar,H=p.hip,N=p.skull;
    double w=p.width, walk=m.walk, rise=m.rise;
    double dx=m.side*m.step*m.walk;
    double spread=7.35+std::abs(dx)*4.4;
    if(m.rear) {
        if(walk>.07 && (a&3)!=1) {
            // Au dos. A narrow slash at the trailing edge of the pressed coat,
            // tangential while shuffling along a row, radial on the stairs.
            V along={m.side,(m.coming?-1.:1.)*(1.-std::abs(m.side))};
            V tail=H+V{0.,13.};
            double mark=(9.+rand(a,62)*14.)*walk;
            b.taper((a&16)?d.cloth:d.edge,tail-along*(mark*.68),
                    tail-along*mark,3.27,1.17);
        }
        double shadow=11.+rise*3.52;
        if(b.h>.092) {
            b.cut(d.shadow,{{H.x-spread-1.,H.y},{H.x+8.64,H.y+3.02},
                 {H.x+spread,3.7},{H.x+3.87,1.52},{H.x-2.46,13.8},
                 {H.x-spread,1.38},{H.x-spread-shadow,-1.79},{H.x-spread-2.74,4.15}});
        }
    } else {
        b.cut(d.pants,{{H.x-9.35,H.y+3.41},{H.x+9.32,H.y+2.44},
                       {p.ankle[1].x+3.34,1.55},{p.ankle[1].x-2.63,1.01},{H.x,22.75},
                       {p.ankle[0].x+2.6,.74},{p.ankle[0].x-3.2,1.9}});
    }
    const double reach=m.rear?13.1:11.89;
    b.cut(d.cloth,{{C.x-reach*w,C.y-3.2},{C.x-4.5,C.y+1.03},{C.x+4.42,C.y+1.42},
                   {C.x+reach*w,C.y-1.86},{C.x+12.15*w,C.y-15.8},
                   {H.x+10.62*w,H.y+.16},{H.x-8.11*w,H.y-2.4},
                   {H.x-11.48*w,H.y+3.44},{C.x-12.37*w,C.y-14.53}});
    if(m.rear) {
        b.cut(d.hair,N,{{-6.5,-3.43},{-6.77,3.65},{-2.6,7.3},
                        {4.15,6.26},{6.66,2.44},{4.75,-5.74},{-.37,-7.7}});
        if(m.coming) b.cut(d.face,N,{{-3.51,2.64},{4.95,3.32},{5.47,-.76},
                            {2.04,-6.79},{-2.96,-5.24}});
        if(a%9==2||a%13==6) straw(b,N+V{0.,2.1},1.12,.14,d.edge,d.accent,false);
        if(b.h>.12 || (a&3)==1) {
            b.cut((a&3)?d.edge:d.accent,{{C.x-10.8*w,C.y-.38},{C.x-3.62,C.y+1.77},
                   {C.x+6.15,C.y+.84},{C.x+3.11,C.y-2.18},{C.x-9.47*w,C.y-4.61}});
        }
        if(walk>.2 && b.h>.14) {
            V elbow=p.arm[0].elbow;
            b.taper(d.face,elbow,p.arm[0].wrist,2.5,1.67);
        }
    } else {
        b.cut(d.face,N,{{-6.2,3.26},{-4.22,5.65},{3.8,6.1},{6.34,1.7},{4.9,-4.7},
                       {.11,-7.82},{-4.6,-5.51}});
        b.cut(d.hair,N,{{-6.15,-1.32},{-6.56,4.27},{-3.72,6.37},{1.13,8.1},
                       {5.51,5.91},{5.8,3.19},{.05,3.54},{-3.38,1.09}});
        if((a%11==6 && m.gesture!=Hat)||(m.gesture==Hat && m.tip<=0.))
            straw(b,N+V{0.,3.45},1.,-.16,d.edge,d.accent,false);
        if(m.energy>.055 || m.gesture==Gaze || m.gesture==Camera) for(int j=0;j<2;++j) {
            auto& u=p.arm[j];
            V s=u.shoulder,e=u.elbow,q=u.knuckles;
            V d1=normal(e-s)*2.42,d2=normal(q-e)*2.08;
            b.cut(j?d.face:d.edge,{s+d1,e+d1,q+d2,q-d2,e-d1,s-d1});
        }
        extras(b,p,d,m,a,false);
    }
}

inline void person(CGContextRef c,P pt,double t,Scene s,int i,int r,Seed a,int group,
                   const Exit& exit,double dusk) {
    double scale=stature(a,i,r);
    double size=pt.h*scale;
    if(pt.h<1.3||pt.x<-size*.76||pt.x>2000.+size*.76||
       pt.y<-size*.25||pt.y>1000.+size*1.48) return;
    Motion m=perform(s,t,i,r,a,group,exit);
    Pose p=body(a,i,r,m);
    const bool press=s==Scene::Full&&pressBox(i,r);
    bool tiny=!press&&(m.rear?size<26.8:size<18.9);
    const bool fine=press||(size>=55. && !m.rear);
    Dress d=wardrobe(a,i,r,dusk,m.rise,tiny);
    Press rig;
    if(press) rig=cameras(a,i,t,m,p,d);
    if(m.rear) {
        double weight=exit.walk*(.58+.4*dusk);
        if(weight>.001) {
            Dress light=wardrobe(a,i,r,dusk*.21,m.rise,true);
            d.cloth=mix(d.cloth,light.cloth,weight);
            if((a&7)==2) d.cloth=mix(d.cloth,d.edge,weight*.43);
        }
        if(group) d.cloth=mix(d.cloth,d.edge,.18*dusk);
    }
    if(exit.submerge>0.) {
        pt.y+=pt.h*.61*exit.submerge;
        scale*=1.-.62*exit.submerge;
        d.cloth=mix(d.cloth,d.shadow,exit.submerge);
        d.edge=mix(d.edge,d.shadow,exit.submerge);
    }
    // A hand that claps to the right does not pull both feet through a mirror
    // when the runner draws level. Only the head turns to follow him.
    double hand=(a&128)?-1.:1.;
    if(press) hand=1.;
    if(walker(i,r)&&!m.rear&&s!=Scene::Full) hand=1.;
    if(m.rear) hand=1.29;
    Ink b(c,pt,scale,hand);
    if(tiny) { small(b,p,d,m,a); return; }
    if(!m.rear&&size>34.)
        b.cut(d.shadow,{{-17.4,1.29},{-7.21,3.41},{12.1,2.71},{11.69,.18},{-5.63,-1.15},{-22.41,-.82}});
    legs(b,p,d,m,a,fine);
    torso(b,p,d,m,a,fine);
    if(press) harness(b,rig,p,d,i);
    head(b,p,d,m,a,fine);
    for(int j=0;j<2;++j) limb(b,p.arm[j],p,d,m,a,j,fine);
    if(press&&rig.lens) telephoto(b,rig,p,d,i);
    else extras(b,p,d,m,a,fine);
}

} } // namespace crowd::gallery
