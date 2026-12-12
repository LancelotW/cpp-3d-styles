#pragma once
#include "fetlocks.hpp"
namespace muster {
using namespace ford;
inline void horseEye(const Mount& a,const Canter& c,int d){
    double lid=c.blink,wake=1.-lid,b=c.alarm;
    Place at({16.83,14.38},1.,.079-.036*b);
    C coat=a.hide,penumbra=shade(coat,.51),light=shade(coat,1.25);
    Stroke orbit({-9.,5.38});
    orbit.Q({-6.77,.91},{-6.41,-2.17})
       .B({-1.27,-6.84},{4.13,-4.77},{5.7,-3.12})
       .Q({4.65,2.21},{2.93,3.79})
       .Q({.46,5.94},{-4.11,4.53})
       .Q({-7.04,3.92},{-9.,5.38});
    paint(orbit,tint(coat,soot,.32));
    blade({-7.8,-.77},{-4.65,-6.77},{3.97,-3.27},3.19,penumbra);
    quill({-7.68,1.26},{-3.52,-8.41},{4.4,-5.61},{5.16,-3.41},light,1.16,.31,13);
    blade({-6.37,2.56},{-.23,6.69},{3.46,3.53},1.11,light);
    double h=3.65*lid*(1+.13*b);
    P l={-5.1,.32},r={4.6,1.21},ca={-2.33,-h+.38+wake*.64},cb={2.18,-h+.06+1.2*wake};
    P bc={2.36,1.36+.81*h},bd={-1.84,.42+.94*h};
    Stroke lens(l);lens.B(ca,cb,r,10).B(bc,bd,l,10);
    paint(lens,0xf0d3ab,soot,.49);
    if(h>.16){
        Clip u(lens);
        P centre={.42+.38*sin(.77*timeL+a.id),.46+.31*sin(timeL*.877)};
        disk(centre,3.52,0x6b3924,soot,.41);
        disk(centre,.73*3.52,0x402224);
        if(d>=2){
            for(int i=0;i<34;i++){
                P w=vec(i*tau/34.);
                line(centre+w*2.47,centre+w*3.31,i%4?0xb66b3a:0x753322,.14);
            }
        }
        ellipse(centre+P{.03,.31},2.83,1.33,0x151620,0x26171a,.19,-.018);
        arc(centre,{2.73,0},{0,2.37},.49,2.48,0x996238,.31,8);
        ribbon(l,ca,cb,r,0x27191c,1.11);
        blade({-2.34,.13},{-.41,-1.42},{2.91,-.41},1.26,0x463b3a);
        blade({-.17,.01},{1.12,.77},{2.71,.3},.44,0x966847);
        ellipse({-.68,-.5},.96,.47,0xe1e3d1,0,0,-.13);
        disk({.1,-.68},.36,pearl);
        disk({-1.96,-.13},.22,pearl);
        disk({1.21,-.77},.14,white);
        jet({-3.16,.79},{-2.73,2.09},{-1.11,2.34},0xf0b979,.19,.08);
    }
    quill(r,cb,ca,l,0x24191b,.71,.55);
    quill(l,bd,bc,r,0x25181b,.61,.32);
    jet({.21,1.61+.541*h},{-2.65,.27+.78*h},{-5.79,.06},0xb07347,.27,.069);
    quill({-5.36,-.51},{-1.,-h-.26},{1.44,-h-.1},{5.01,.95},0x160f12,.38,.21);
    if(d>=1){
        jet({-4.21,-1.12},{-2.61,-3.31},{1.33,-3.61},a.mid,.51,.21);
        jet({1.96,3.74},{5.72,2.61},{6.11,1.72},shade(coat,.65),.47,.093);
        for(int j=0;j<(d>=2?16:7);j++){
            double u=.031+.83*(j+.47)/(d>=2?16:7);
            P q=bez(l,ca,cb,r,u);
            double weave=rnd(j,a.id);
            quill(q,q+P{-.94,-.13},q+P{-.91,-.61-weave*.68},q+P{-1.43+.93*u,-.7-weave*.84},
                  j%3?soot:0x4d2e25,.134+.031*weave,.036,6);
        }
        for(int j=0;j<8;j++){
            double u=.11+.68*(j+.47)/8;
            P z=bez(l,bd,bc,r,u);
            jet(z,z+P{-.19,.61},z+P{-.66,.77+.29*rnd(a.id,j)},a.ink,.102,.024,4);
        }
        if(d>=2) {
            for(int j=0;j<37;j++){
                double q=rnd(j,a.id),k=rnd(j,3);
                P v=bez({-3.31,-3.64},{-1.04,-4.87},{3.3,-6.21},{4.71,-3.08},q);
                jet(v+P{-.31,-k},v+P{-.87,-k-.17},v+P{-1.14,-k-.31},j%3?a.mid:light,.116,.045,4);
            }
        }
        quill({-6.28,-.72},{-7.67,.86},{-8.46,.61},{-10.,.43},shade(coat,.41),.46,.069);
        quill({-6.,1.09},{-8.09,2.33},{-10.33,2.02},{-10.66,3.55},penumbra,.34,.09);
        quill({-5.91,2.24},{-6.63,3.17},{-7.96,3.34},{-9.32,3.84},light,.18,.05);
    }
}
inline void earTuft(const Mount& a,double angle,bool near,int d){
    Place hinge(near?P{.31,1.38}:P{6.24,2.31},near?1.:.94,angle,!near);
    C dark=shade(a.hide,.36),low=near?a.hide:a.mid,light=shade(a.hide,1.36);
    Stroke ear({-4.12,3.96});
    ear.B({-4.74,-1.53},{-8.01,-9.03},{-4.81,-16.71})
       .B({-3.47,-20.02},{-1.31,-22.93},{2.16,-23.37},9)
       .Q({-.63,-18.71},{1.91,-11.62},7)
       .B({3.21,-7.78},{4.11,-1.64},{2.87,3.01},7);
    paint(ear,low,a.ink,.44);
    Stroke cavity({-.81,1.37});
    cavity.B({-5.16,-3.47},{-6.74,-11.43},{-3.01,-16.78})
        .Q({-1.76,-19.62},{1.22,-22.61})
        .B({-3.07,-16.61},{2.18,-9.36},{1.57,-5.74})
        .Q({2.06,-1.44},{-.81,1.37});
    paint(cavity,dark);
    blade({-2.61,-3.43},{-5.17,-11.61},{-.28,-19.77},3.63,shade(a.hide,.66));
    blade({-6.1,-9.26},{-5.91,-19.34},{1.71,-22.76},1.76,light);
    jet({1.69,-22.72},{-.73,-18.41},{.46,-14.4},0xffd596,.57,.2);
    if(d>=1){
        for(int i=0;i<13;i++){
            double q=i/13.,y=mix(-16.27,-3.63,q),x=-4.76+.44*sin(q*4.46);
            jet({x,y},{x+1.44,y+.36},{x+2.36+1.1*rnd(i),y+1.58},i%3?a.flash:shade(a.flash,1.41),.198,.036,5);
        }
        quill({3.04,-.16},{3.6,-7.71},{-1.12,-16.71},{1.16,-21.91},dark,.71,.11);
    }
}
inline void muzzle(const Mount& a,const Canter& c,int d) {
    P nostril={38.03,39.06};
    double snort=c.snort;
    Place at(nostril,1.,-.74);
    C light=shade(a.muzzle,1.31),dark=shade(a.muzzle,.46);
    Stroke flare({-4.54,-5.11});
    flare.B({.19,-7.11},{5.11,-3.98},{5.1,.29},8)
         .Q({4.91,3.78},{1.53,5.27+.44*snort},6)
         .Q({-.79,6.33},{-3.26,3.06}).Q({-1.94,.44},{-4.54,-5.11});
    paint(flare,tint(a.muzzle,a.hide,.24));
    Stroke hollow({-2.84,-3.77});
    hollow.B({.41,-6.23},{4.36,-3.74},{4.19,.67+snort},9)
          .Q({3.99,3.96+snort},{.43,3.62+snort},6)
          .B({-.56,3.64},{.14,.17},{-1.54,-.88},6).Q({-3.37,-2.01},{-2.84,-3.77},5);
    paint(hollow,0x1f151c,dark,.39);
    blade({-.04,-4.34},{3.71,-4.13},{3.77,.21},1.96,0x67362c);
    jet({3.4,-2.84},{4.31,.49},{3.11,1.87+snort},0x3d2829,.94,.11);
    quill({-3.43,-4.28},{1.17,-7.39},{4.84,-3.77},{4.62,1.54},shade(a.muzzle,1.42),.94,.09);
    jet({2.14,4.23+snort},{.69,5.43+snort},{-1.83,3.07},light,.63,.21);
    disk({2.78,3.93+snort},.39,0xffc995);
    if(d>=2){
        jet({3.21,-2.93},{.55,-4.77},{-.31,-3.72},0xb97e55,.34,.16);
        for(int j=0;j<11;j++){
            P p={-3.46+1.63*rnd(j),-8.11+1.71*rnd(j,a.id)};
            jet(p,p+P{1.,.37},p+P{2.33,1.06},j%3?light:shade(a.muzzle,.67),.114,.04,4);
        }
    }
}
inline void skull(const Mount& a,const Canter& c,int d){
    C hide=a.hide,deep=shade(hide,.47),mid=shade(hide,.74),light=shade(hide,1.23);
    double lip=.6*step(-.28,.76,c.snort);
    Stroke head({-10.26,6.86});
    head.B({-9.81,-5.28},{6.54,-7.87},{15.26,-.9})
        .Q({20.03,2.61},{20.78,7.39})
        .B({21.93,10.33},{24.08,11.04},{24.39,14.51})
        .Q({24.44,17.24},{25.76,18.97})
        .B({30.27,25.84},{34.69,30.07},{40.86,35.62})
        .Q({44.72,37.46},{45.38,42.3})
        .Q({46.16,44.31},{44.49,46.19})
        .Q({41.74,49.36},{38.16,48.05})
        .Q({37.41,51.51+lip},{34.61,51.97+lip})
        .Q({28.03,53.18+lip},{25.9,48.68+lip})
        .Q({24.57,46.63},{23.61,44.38})
        .B({20.97,38.79},{15.45,36.81},{9.18,37.03})
        .B({-4.68,37.23},{-10.16,28.91},{-10.29,18.46});
    paint(head,hide);
    {
        Clip crop(head);
        Stroke jaw({-11.19,1.12});
        jaw.B({-10.21,10.38},{-3.88,13.51},{-1.46,19.81})
           .B({1.61,30.44},{10.21,31.18},{16.18,26.21})
           .Q({20.64,30.36},{25.19,43.21})
           .L({39.72,51.21}).L({32.43,61.49}).L({-18.46,34.64});
        paint(jaw,mid);
        blade({-7.89,21.18},{2.47,40.86},{15.88,32.46},6.44,deep);
        quill({-4.36,13.81},{-2.74,26.06},{10.63,31.94},{14.41,18.26},light,2.74,.34);
        blade({10.47,32.01},{22.69,27.81},{19.94,15.21},6.04,deep);
        blade({14.16,30.17},{22.84,28.54},{24.51,34.96},3.27,mid);
        quill({24.64,41.19},{24.,32.29},{27.38,29.31},{20.43,20.64},a.flash,3.71,.22);
        blade({16.41,18.38},{18.47,25.46},{21.16,27.38},1.19,light);
        blade({23.42,14.33},{27.93,25.96},{40.37,34.42},4.17,light);
        if(a.id==31||a.id%7==0){
            Stroke blaze({14.83,-.13});
            blaze.L({16.73,5.31}).L({20.86,9.07}).Q({23.03,10.81},{22.87,15.37},6)
                .Q({25.82,22.41},{29.73,26.47}).B({32.01,28.86},{36.02,34.81},{38.61,36.24})
                .L({44.06,39.63}).L({49.99,34.19}).L({26.26,-2.78});
            paint(blaze,0xe2c89d);
            quill({18.54,.12},{21.16,10.04},{20.91,15.24},{25.71,18.43},cream,.87,2.1);
            quill({25.67,19.13},{28.21,23.59},{33.82,30.33},{38.74,33.67},0xffedc8,1.24,2.26);
            if(d>=2){
                for(int j=0;j<33;j++) {
                    double u=(j+.5)/33.;
                    P q=bez({20.01,4.11},{22.44,21.36},{32.81,26.89},{40.08,38.87},u);
                    jet(q,q+P{-.53,-.31},q+P{-1.04*rnd(j,a.id),-1.3},j%3?0xd89567:0xe2c89d,.116,.037,4);
                }
            }
        }
        Stroke nose({18.71,42.51});
        nose.B({28.63,47.01},{29.48,37.61},{34.84,34.86})
            .Q({40.84,31.19},{48.32,44.36})
            .L({42.91,57.74}).L({25.41,58.09});
        paint(nose,a.muzzle);
        blade({24.24,41.21},{31.31,43.21},{34.68,38.79},2.54,shade(a.muzzle,1.17));
        blade({29.73,51.68},{34.71,54.34},{38.07,47.98},2.29,shade(a.muzzle,.44));
        quill({45.36,42.81},{43.26,46.61},{39.68,46.52},{35.71,44.68},shade(a.muzzle,1.35),1.93,.13);
        quill({25.41,44.14},{28.94,46.78},{32.81,44.91},{39.07,48.47},0x271b1d,.62,1.29);
        quill({26.22,44.22},{30.34,47.91},{35.73,45.13},{38.92,49.61},0xbd7661,lip*.74+.21,.19);
        leafMark({35.22,47.82},{34.86,48.99},{35.96,48.73},cream,.63);
        if(d>=2){
            for(int j=0;j<36;j++){
                P p={28.11+16.52*rnd(j,8),41.23+9.19*rnd(a.id,j)};
                disk(p,.063+.156*rnd(j+1),j%3?0x271b1d:shade(a.muzzle,1.44));
            }
            Dice hair(691+a.id);
            for(int j=0;j<184;j++){
                P p={hair.f(-1.61,30.41),hair.f(.48,37.81)};
                double u=.53*sin(.14*p.y+.23*p.x)+.43;
                quill(p,p+P{.21,u},p+P{.91,u+1.43},p+P{1.61,1.16}+vec(u)*.43,hair.p(.45)?mid:shade(hide,1.18),hair.f(.046,.14),.032,4);
            }
        }
        muzzle(a,c,d);
    }
    pen(head,a.ink,d>=2?.46:.77);
    horseEye(a,c,d);
    if(d>=1) {
        for(int i=0;i<(d>=2?17:8);i++){
            double u=rnd(i,11),q=rnd(i,4);
            P p=bez({38.18,47.04},{40.88,48.16},{44.73,45.54},{44.88,43.56},u);
            jet(p,p+P{1.56,.14+q},p+P{3.68+1.64*q,.24+2.84*q},i%4?a.ink:shade(hide,1.24),.124,.033,5);
        }
        for(int i=0;i<13;i++){
            P p={28.83+8.03*rnd(i,4),51.05+lip};
            jet(p,p+P{-.31,1.14},p+P{.91,1.31+1.68*rnd(i,9)},a.ink,.121,.034,5);
        }
    }
}
} // namespace muster

namespace muster {
inline void leather(P p,P b,P c,P q,double width,C fill,C edge,int d,int rivets=0,bool stud=false) {
    Stroke path(p);path.B(b,c,q,14);
    pen(path,edge,width+.67);pen(path,fill,width);
    if(d>=1) {
        for(int k:{-1,1}){
            Stroke trim;
            for(int i=0;i<=12;i++){
                double t=i/12.;
                P v=norm(quad(b-p,c-b,q-c,t)),r=bez(p,b,c,q,t);
                trim.L(r+v.perp()*((width*.5-.39)*k));
            }
            pen(trim,k>0?0xbe852b:0xffcf6b,width*.147);
        }
        if(d>=2){
            int n=(int)(length(q-p)*.71);
            for(int i=0;i<n;i++){
                double t=(i+.5)/n;
                P v=norm(quad(b-p,c-b,q-c,t)),r=bez(p,b,c,q,t);
                for(int k:{-1,1}){
                    P m=r+v.perp()*((width*.5-.68)*k);
                    line(m-v*.34,m+v*.51,i%3?cream:shade(fill,.59),.096);
                }
            }
        }
    }
    for(int i=0;i<rivets;i++){
        double u=(i+.5)/rivets;
        P x=bez(p,b,c,q,u);
        if(d<1)disk(x,width*.251,warmGold);
        else {
            boss(x,width*(stud?.33:.26),warmGold,tea,d>=2);
            if(stud&&i%3==1)disk(x,width*.16,0x156859,walnut,.14);
        }
    }
}
inline void horseRosette(P p,double scale,const Mount& a,int d){
    Place jewel(p,scale);
    disk({0,0},4.07,warmGold,tea,.41);
    disk({0,0},3.58,0x602625,0xfaca61,.34);
    for(int i=0;i<10;i++){
        P u=vec(i*tau/10.),x=u*3.07;
        ellipse(x,.96,.64,gilt,tea,.108,atan2(u.y,u.x));
        if(d>=2)disk(x-u*.29+P{-.11,-.11},.22,electrum);
    }
    disk({0,0},2.26,gilt,tea,.24);
    disk({0,0},1.64,a.stones,walnut,.23);
    disk({-.23,-.29},1.07,shade(a.stones,1.18));
    disk({-.61,-.73},.37,pearl);
    if(d>=2)for(int i=0;i<12;i++){
        P p=vec(i*tau/12.)*4.15;disk(p,.39,pearl,tea,.17);
        disk(p+P{-.09,-.12},.13,0xfffff2bc);
    }
}
inline void bridle(const Mount& a,const Canter& c,int d){
    C leatherC=a.thong,ink=0x412321;
    double motion=c.wind;
    P cheek={7.32,15.28},chin={27.93,43.19};
    // The cheek-pieces, noseband and throatlatch wrap the head. Follow
    // individual corners, rather than scaling a single shape with the bite.
    leather({-.93,.72},{-.1,3.1},{1.71,9.71},cheek,3.84,leatherC,ink,d,4);
    leather(cheek,{12.01,23.19},{23.06,34.79},chin,3.63,leatherC,ink,d,7);
    leather({1.1,11.23},{1.03,19.74},{-1.83,33.4},{-10.67,39.94},2.89,
        shade(leatherC,.78),ink,d,7);
    leather({20.94,38.73},{24.84,35.46},{31.44,31.01},{35.77,29.38},4.31,leatherC,ink,d,5,true);
    leather({-.33,.26},{7.13,.81},{19.94,3.36},{23.24,7.44},5.04,leatherC,ink,d,5,true);
    if(d>=1){
        beadString({1.3,2.13},{6.68,8.97},{14.25,3.31},{21.67,9.91},.66,19,pearl,tea,d>=2);
        beadString({.21,12.06},{-1.31,32.38},{-9.07,34.71},{-13.54,37.2},.79,20,leaf,tea,d>=2);
        beadString({2.51,16.76},{-.61,35.6+motion},{21.1,33.81},{24.91,37.42},.74,26,pearl,tea,d>=2);
    }
    horseRosette(cheek,1.,a,d);horseRosette({21.62,34.9},.82,a,d);horseRosette({2.3,1.1},.83,a,d);
    P ro={21.21,6.32};
    boss(ro,2.56,gilt,tea,d>=2);
    disk(ro,1.28,a.stones,walnut,.26);
    disk(ro+P{-.34,-.34},.43,pearl);
    // Rope and ring at the actual pivot of the bit.
    ellipse(chin,4.92,4.34,0,0x3a2020,2.12,-.25);
    ellipse(chin,4.92,4.34,0,0xcccb903b,1.39,-.25);
    arc(chin,{4.91,0},{0,4.21},3.37,4.78,glint,.74,9);
    arc(chin,{4.91,0},{0,4.21},.29,1.23,glint,.31,9);
    disk(chin,1.56,0xe5ae6d,ink,.34);disk(chin,.81,0x7b4a25);
    line(chin+P{-3.61,-1.77},chin,0xc6a250,.94);
    if(d>=1){
        for(int j=0;j<7;j++){
            double u=(j+.5)/7.;
            P cap=bez({1.97,25.86},{5.52,33.71},{21.61,32.64},{24.61,39.76},u);
            if(j%3==1)rattle(cap+P{.12,.57},1.13,-.14+motion*.26,warmGold,d>=2);
        }
        P base={1.87,17.71};
        beadString(base,base+P{1.31,1.76},base+P{2.19,4.69},base+P{.48,6.23},.64,6,leaf,tea,d>=2);
        tassel({3.01,23.89},10.77,a.thong,.21+motion*.23,d>=2,58);
        tassel({3.5,23.86},7.19,warmGold,-.1+motion*.22,d>=2,58);
        rattle({23.07,44.71},1.67,.21+.21*motion,gilt,d>=2);
    }
}
inline void forelock(const Mount& a,const Canter& c,int d) {
    double shift=c.wind;
    P base={7.81,-3.49};
    C dark=a.mane,light=shade(dark,1.23),flash=shade(dark,1.41);
    Stroke mane(base);
    mane.B({12.42,-7.11},{17.22,-3.97},{19.51,-.21})
        .B({21.78,2.71},{24.67,4.39},{28.44+shift,3.91})
        .B({26.23,6.17},{21.47,5.96},{17.36,3.46})
        .Q({11.54,.11},{8.3,-.49});
    paint(mane,dark,0x271a1e,.31);
    P tip={28.44+shift,3.91};
    for(int i=0;i<(d>=2?17:6);i++){
        double u=i/(d>=2?16.:5.),r=rnd(i,13);
        quill(base+P{-.87,4.77*u},{18.21,-11.08+8.4*u},{18.71,9.11+u*1.44},
              tip+P{1.18*r-.3*u,r*2.9-1.86*u},i%3?light:flash,.111+.19*r,.033);
    }
    quill({11.02,-3.11},{20.16,-7.6},{21.04,11.37+shift},{29.67,6.03},dark,.51,.066);
}
inline void headgear(const Mount& a,const Canter& c,int d) {
    double w=c.wind;
    Place at({9.97,-4.73},1.,w*.071-.07*c.alarm);
    C grounds=a.side==RED?0xbd271e:0x295389, shine=a.side==RED?0xfa7a3f:0x80baba;
    for(int i=0;i<7;i++){
        double q=(i-3)/3.;
        P b={-.11,-1.41},tip={3.46+7.6*q+w*1.16,-9.44+3.98*q*q};
        P cp={2.1+q*7.17,-4.46};
        blade(b,cp,tip,3.12,shade(grounds,.71+.33*rnd(i)),a.ink,.21);
        jet(b,cp+P{.53,-1.03},tip,shine,.61,.19);
        if(d>=2){
            jet(b+P{.31,0},cp+P{1.18,-.71},tip+P{.8,-.34},0xdfae5a,.23,.063);
            disk(tip,.49,cream,tea,.23);
        }
    }
    horseRosette({0,.36},1.09,a,d);
}
inline void facehorse(const Mount& a,const Canter& c,int d){
    Place p(c.poll,1.,c.nod);
    if(!bounds(-35,-36,68,76))return;
    earTuft(a,.46+c.ear*.6,false,d);
    skull(a,c,d);
    earTuft(a,-.13+c.ear,true,d);
    forelock(a,c,d);
    bridle(a,c,d);
    headgear(a,c,d);
}
} // namespace muster
