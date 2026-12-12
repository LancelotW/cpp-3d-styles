#pragma once
#include "gait.hpp"
namespace muster {
using namespace ford;
inline void rattle(P p,double scale,double swing,C cap,bool fine) {
    Place at(p,scale,swing);
    ellipse({0,.69},.58,.94,0,tea,.47);
    ellipse({0,.69},.58,.94,0,electrum,.21);
    Stroke body({0,1.19});body.Q({-2.31,1.38},{-1.78,3.45},5)
        .Q({-1.11,5.31},{.99,4.71},5).Q({2.33,4.13},{1.51,2.12},5).Q({1.22,1.04},{0,1.19},4);
    paint(body,cap,walnut,.22);
    blade({.62,1.62},{1.96,3.03},{.65,4.47},1.36,0x936529);
    jet({-1.29,2.89},{-1.34,1.76},{-.14,1.68},glint,.49,.19);
    jet({-1.86,2.84},{-.26,3.62},{1.8,2.73},0x70412b,.29,.26);
    if(fine){
        jet({-1.84,2.56},{-.34,3.19},{1.51,2.6},leaf,.21,.16);
        disk({-.57,4.05},.31,tea);
        jet({-.53,4.04},{.45,4.51},{1.49,3.84},tea,.29,.089);
        disk({-.84,2.16},.16,pearl);
    }
}
inline void shoe(const Mount& a,const Hoof& f,bool near,int d){
    Place local(f.sole,1.,f.tilt);
    C hoof=near?0x4d3530:0x322629, shoeMetal=near?0x807369:0x45393b,light=near?0x926851:0x60514b;
    Stroke iron({-7.46,-1.68});iron.Q({2.52,-1.36},{9.94,-1.56})
      .Q({11.09,-1.32},{10.52,-.02},4).Q({.97,.51},{-7.38,.06},5);
    paint(iron,shoeMetal,carbon,.34);
    Stroke shoe({-7.63,-1.61});
    shoe.Q({-7.96,-4.03},{-6.14,-7.27},6).Q({-6.14,-8.41},{-5.31,-8.41},4)
       .Q({-1.33,-10.61},{3.97,-9.94},7)
       .B({5.21,-8.26},{7.81,-5.01},{10.66,-2.78},7)
       .Q({11.03,-1.84},{10.01,-1.46},5)
       .Q({3.1,-.96},{-7.63,-1.61},7);
    paint(shoe,hoof,soot,d>=2?.38:.63);
    if(d>=1){
        Clip crop(shoe);
        Stroke lightSide({-2.86,-10.31});
        lightSide.B({-1.87,-7.62},{.86,-3.01},{1.86,-1.23}).L({8.77,-.38}).Q({3.01,-6.41},{1.86,-11.46});
        paint(lightSide,light);
        quill({-2.41,-10.16},{-1.83,-7.83},{.41,-3.46},{2.74,-.84},0xaa8b69,1.32,.29);
        quill({-7.42,-8.43},{-6.51,-6.91},{-7.67,-4.1},{-6.74,-1.31},near?0x765142:0x504039,1.73,.36);
        blade({5.71,-8.43},{6.67,-5.27},{10.41,-2.31},.91,0xb38763);
        if(d>=2){
            Dice chips(a.id+91);
            for(int i=0;i<26;i++){
                double x=chips.f(-7.73,5.64),u=(x+6)*.374;
                jet({x,-10.94},{x+.37*u,-5.88},{x+u,-.8},i%2?shade(hoof,.69):shade(light,1.19),
                    chips.f(.054,.19),chips.f(.04,.13),5);
            }
            quill({-7.41,-4.31},{-2.11,-6.47},{.46,-6.29},{7.66,-6.73},0xb79070,.13,.068,8);
            jet({-6.87,-3.91},{-3.07,-5.01},{6.7,-6.05},0x483238,.16,.058);
            blade({4.76,-3.21},{4.7,-2.77},{7.11,-2.57},.43,shade(light,1.31));
        }
    }
    if(d>=1){
        for(int i=0;i<5;i++) {
            P nail={-5.3+2.94*i,-1.02-.24*cos(i*1.1)};
            disk(nail,.412,0x574537,carbon,.14);
            line(nail-P{.14,.19},nail+P{.11,.06},lead,.18);
        }
        jet({5.64,-.73},{7.63,-.87},{9.96,-.74},0x90d0bb93,.54,.13);
    }
}
inline void shank(const Mount& a,const Hoof& f,bool fore,bool near,int d) {
    C hide=near?a.hide:shade(a.hide,.72),low=shade(hide,.69),high=shade(hide,1.23);
    C sock=near?a.stocking:shade(a.stocking,.75),dark=shade(sock,.66),light=shade(sock,1.47);
    C border=a.ink;
    P pastern=f.ankle,toe=f.sole,lo=toe+spin({-.91,-7.87},f.tilt);
    P p=norm(lo-pastern),n=P{p.y,-p.x};
    P heel=toe+spin({-5.56,-7.69},f.tilt),hoof=toe+spin({4.26,-9.13},f.tilt);
    Stroke fetlock(pastern-n*4.83);
    fetlock.B(pastern-n*4.41+p*1.6,mix(pastern-n*3.96,heel,.61),heel,5)
        .Q(lo+p*3.81,hoof,6)
        .B(mix(hoof,pastern+n*4.37,.51),pastern+n*4.15+p*2.89,pastern+n*4.98-p*1.17,6);
    paint(fetlock,sock,border,d>=2?.41:.72);
    {
        Clip crop(fetlock);
        blade(pastern-n*2.4,mix(pastern,lo,.58)-n*1.8,lo-n*3.34,4.37,dark);
        blade(pastern+n*1.53,mix(pastern,lo,.56)+n*2.81,lo+n*3.19,2.41,light);
    }
    shoe(a,f,near,d);
    P V=f.ankle-f.knee;
    double L=V.len();V/=L;
    P U={V.y,-V.x};
    Place at(f.knee,U,V);
    Stroke cannon({-5.12,-4.31});
    if(!fore)cannon.Q({-10.81,-3.42},{-7.47,2.61},6).Q({-5.22,4.16},{-4.57,8.12},6);
    else cannon.B({-7.47,-.57},{-4.81,4.33},{-4.23,8.11},7);
    cannon.B({-4.06,L*.55},{-3.07,L-7.96},{-5.12,L-1.81},6)
       .Q({-5.76,L+1.93},{-4.71,L+4.51},5)
       .L({-3.87,L+3.09}).L({-3.36,L+4.23}).L({-2.73,L+3.36})
       .Q({.09,L+2.09},{3.37,L+3.76},6)
       .B({6.72,L+.94},{4.24,L-4.09},{4.08,L-6.36},6)
       .B({2.89,L*.61},{4.43,6.87},{5.43,3.74},6)
       .Q({7.88,-.34},{5.03,-4.51},6).Q({-.42,-8.81},{-5.12,-4.31},6);
    paint(cannon,hide,border,d>=2?.42:.63);
    {
        Clip clip(cannon);
        quill({-5.46,-4.14},{-2.38,6.41},{-5.48,L-8.66},{-.54,L},low,5.23,1.96,8);
        blade({1.44,4.34},{2.91,16.4},{1.63,L-6.18},3.76,high);
        jet({-1.87,4.91},{-.56,L-8.83},{-2.17,L-.4},low,1.06,.39);
        jet({-.4,8.61},{.34,L*.64},{.87,L-6.32},shade(hide,.81),1.61,.13);
        double k=a.leader?(fore?.46:.61):.61+.13*(rnd(a.id)-.5);
        double h=L*k+1.63*(near?1.:-1.);
        Stroke patch({-9.,h+2.6});
        for(int i=0;i<=17;i++){
            double s=i/17.;
            patch.L({-5.8+s*11.65,h+1.11*sin(8*s+a.id)+.8*sin(4.31*s)+rnd(a.id,i)*1.01});
        }
        patch.L({10.,L+6.38}).L({-9.,L+6.38});
        paint(patch,sock);
        quill({-3.97,h+1.71},{-2.31,h+8.64},{-3.78,L-3.14},{-2.47,L+2.71},dark,2.57,4.62,7);
        jet({2.81,h+1.61},{1.06,L-4.12},{3.81,L+.81},light,1.74,.21);
        jet({-1.47,h+2.11},{-1.11,L-4.12},{-2.23,L+2.9},shade(sock,.8),1.04,.23);
        blade({-2.74,L-.11},{.26,L-4.29},{3.99,L-.81},2.61,shade(sock,.85));
        if(d>=2) {
            for(int j=0;j<32;j++) {
                double x=-5.11+10.24*rnd(a.id+156,j),y=h-1.06+1.3*sin(x*.83)+rnd(j,9)*3.88;
                jet({x,y},{x+.21,y+1.42},{x+.15,y+2.84},j%2?sock:shade(sock,.76),.049,.16,5);
                double k1=rnd(a.id,j,44);
                jet({x,L-7.31+6.6*k1},{x+.41,L-4.33+6.*k1},{x-.11,L-.67+6.*k1},
                    j%2?shade(sock,.74):light,.176,.054,4);
            }
            quill({-6.51,-2.47},{-3.29,-.26},{-2.92,7.19},{-3.08,h},high,.63,.16);
            jet({.32,5.81},{.04,12.8},{.69,h},shade(hide,.43),.58,.089);
        }
    }
    if(d>=1){
        for(int i=0;i<(d>=2?13:4);i++){
            P t={-4.67+1.31*rnd(i,a.id),L-.33+1.91*rnd(a.id,i)};
            quill(t,t+P{-.86,1.67},t+P{-.04,2.71},t+P{-1.18*abs(sin(i*.56)),3.69+1.38*rnd(i)},
                i%2?border:dark,.23,.04,6);
        }
        for(int j=0;j<4;j++){
            P t={2.31+j*.43,L-1.27+1.46*rnd(j,5)};
            jet(t,t+P{.63,1.08},t+P{.73,2.03},dark,.19,.057,4);
        }
        if(fore||a.leader||a.drum) {
            double y=L-8.69;C strap=a.thong;
            P l={-4.57,y-1.01},b={-1.04,y+.45},z={1.31,y+.43},r={4.47,y-.66};
            ribbon(l,b,z,r,border,4.33);ribbon(l,b,z,r,strap,3.71);
            ribbon(l,b,z,r,shade(strap,1.36),.51);
            for(double h:{-1.25,1.25}){
                P x={0,h};ribbon(l+x,b+x,z+x,r+x,warmGold,.63);
            }
            double angle=-.31*f.tilt+.13*sin(4*timeL+a.id)+.6*f.air/29.*sin(tau*f.step+.86);
            for(int k=0;k<4;k++) {
                P p=bez(l,b,z,r,(k+.51)/4.);
                boss(p,1.03,leaf,bark,d>=2);
                if(k%2==0)rattle(p+P{.13,.94},.93,angle+.11*k,gilt,d>=2);
            }
            if(d>=2){
                P q={-4.81,y};
                tassel(q,6.36,a.thong,.37+angle,true,a.id);
                tassel(q+P{.51,-.59},5.1,shade(a.thong,1.29),.16+angle,true,a.id+5);
            }
        }
    }
}
inline void forearm(const Mount& a,const Hoof& f,bool fore,bool near,int d) {
    P down=f.knee-f.joint;double L=down.len();down/=L;
    Place at(f.joint,P{down.y,-down.x},down);
    C hide=shade(a.hide,near?1.:.72),deep=shade(hide,.59),low=shade(hide,.78),light=shade(hide,1.19);
    C border=a.ink;
    double back=fore?-9.61:-13.37;
    Stroke forearm({back,-5.81});
    forearm.B({back-3.4,L*.13},{-5.14,L*.46},{fore?-5.17:-7.37,L-2.61})
        .Q({fore?-3.91:-6.27,L+3.97},{.81,L+4.13})
        .Q({6.57,L+3.98},{6.51,L-1.76})
        .B({5.81,L-10.74},{14.98,L*.27},{9.87,-5.37})
        .Q({.64,-15.17},{back,-5.81});
    paint(forearm,hide);
    {
        Clip clip(forearm);
        Stroke shadow({back,-8.06});
        shadow.Q({-1.94,1.28},{-2.94,16.18})
            .Q({-1.92,L*.62},{1.84,L-1.14})
            .Q({-5.89,L-10.41},{-5.46,L+7.39}).L({-17.42,L+6.88}).L({-17.,-8.});
        paint(shadow,low);
        if(fore) {
            blade({-6.91,-6.52},{-.41,9.19},{-.63,L-9.53},5.44,deep);
            blade({10.46,.64},{6.76,L*.33},{5.71,L-10.27},7.11,light);
            quill({-6.17,1.01},{-2.17,11.13},{-5.81,L-9.22},{-3.31,L-2.64},deep,1.71,.31);
        } else {
            blade({-9.73,-.81},{-2.86,4.48},{-6.71,L-6.12},8.42,deep);
            quill({7.81,3.16},{11.82,L*.39},{3.61,L-7.21},{5.41,L-1.22},light,3.56,.74);
        }
        Stroke knee({-5.86,L-2.8});knee.Q({-1.81,L+.48},{1.22,L-6.17}).Q({2.31,L-1.13},{6.94,L-2.04})
             .Q({3.81,L+2.06},{1.94,L+1.69}).Q({-2.12,L+4.33},{-5.86,L-2.8});
        paint(knee,deep);
        blade({1.96,L-3.48},{3.33,L-3.21},{4.93,L-2.61},1.87,light);
        if(d>=2){
            for(int i=0;i<15;i++){
                double x=-5.42+10*rnd(i,6),y=-2.1+17.73*rnd(i,5);
                jet({x,y},{x+.32,y+5.71},{x*.59,y+9.34+rnd(i,6)*4.},i%2?deep:light,.117,.063,5);
            }
        }
    }
    quill({back,-5.81},{back-3.4,L*.13},{-5.14,L*.46},{fore?-5.17:-7.37,L-2.61},border,.71,.36);
    quill({6.51,L-1.76},{5.81,L-10.74},{14.98,L*.27},{9.87,-5.37},border,.42,.63);
    jet({-2.71,L+3.71},{1.64,L+6.19},{5.08,L+2.43},deep,.73,.16);
}
inline void haunch(const Mount& a,const Hoof& f,bool fore,bool near,int d){
    C base=near?a.hide:shade(a.hide,.73),low=shade(base,.72),shadow=shade(base,.58),light=shade(base,1.15);
    P v=f.joint-f.root;double L=v.len();v/=L;P r={v.y,-v.x};
    Place at(f.root,r,v);
    double breadth=fore?15.41:23.85;
    double m=fore?10.31:13.31;
    Stroke h({-breadth,-2.74});
    h.B({-breadth-5.74,6.42},{-m-8.73,L-11.81},{-m+1.03,L+2.78})
        .B({-.81,L+12.3},{m+3.13,L+8.8},{m+.95,L-.33})
        .B({m+1.36,L*.51},{breadth+2.14,6.95},{breadth,-2.2})
        .Q({3.13,-9.14},{-breadth,-2.74});
    paint(h,base);
    {
       Clip clip(h);
       blade({-breadth-1.7,-3.66},{-breadth+1.35,L*.93},{-.89,L+5.4},16.34,low);
       blade({.37,L+1.1},{m-6.12,L*.41},{breadth-2.6,-13.21},12.31,light);
       quill({-breadth,-7.87},{-16.42,L*.45},{-7.83,L-.37},{2.51,L+5.29},shadow,7.83,.78);
       quill({-1.91,-5.3},{-8.37,L*.44},{-.96,L*.74},{5.5,L+.78},low,3.86,.31);
       if(d>=1){
           blade({-5.79,L+2.26},{.56,L+10.16},{9.61,L+.69},5.36,shadow);
           blade({-.39,L-6.8},{5.12,L-5.73},{7.84,L-11.79},2.21,light);
           quill({-6.72,-7.41},{-14.24,8.33},{-2.14,L-9.48},{-.23,L-4.8},light,1.57,.29);
           jet({breadth,-3.73},{breadth-3.42,4.82},{m,11.72},shade(base,1.31),1.51,.31);
       }
    }
    quill({-breadth,-2.74},{-breadth-5.74,6.42},{-m-8.73,L-11.81},{-m+1.03,L+2.78},a.ink,.31,.63);
    quill({m+.95,L-.33},{m+1.36,L*.51},{breadth+2.14,6.95},{breadth,-2.2},a.ink,.56,.15);
    if(d>=1)quill({-.81,L+2.6},{2.09,L+5.93},{4.12,L+5.46},{5.83,L+4.81},shadow,1.14,.16);
}
inline void horseLeg(const Mount& a,const Canter& c,int id,int d){
    const Hoof& f=c.hoof[id]; bool near=id%2==0,fore=id<2;
    if(!bounds(std::min(f.knee.x,f.sole.x)-60,-172,std::max(f.knee.x,f.sole.x)+60,12))return;
    if(visible((f.knee+f.ankle)*.5,53))shank(a,f,fore,near,d);
    if(visible((f.knee+f.joint)*.5,44))forearm(a,f,fore,near,d);
    if(visible((f.joint+f.root)*.5,68))haunch(a,f,fore,near,d);
}
} // namespace muster
