#pragma once
#include "brushwork.hpp"
namespace muster {
using namespace ford;
// Coordinates in the midsagittal plane, with the ear as the pivot. The lip
// and the mouthpiece are the same point, including the player's last puff.
struct Thought {
    double awake=1, gaze=.35, glance=0, brow=0, proud=0;
    double wind=0, smile=0, laugh=0, wet=0;
    double wag=0;
};
inline P lip(const Thought& e) {return {11.18+.76*e.wind,4.82+.18*e.wind-.22*e.smile};}

inline void eye(const Dress& a,const Thought& e,int d) {
    C skin=a.skin, linework=0x2b1c1c;
    double u=e.awake, joy=e.smile, lift=e.brow, blink=1-u;
    double y=-1.9-.4*joy+.5*blink-.14*lift, h=(1.67-.54*e.laugh+.43*lift)*u;
    double x=7.27;
    P tail={4.41,y-.51+.39*blink}, front={9.54,y+.03};
    P c1={6.68,y-h*.76-.28},c2={8.5,y-h*.77+.04}, c3={8.38,y+.66*h},c4={6.2,y+.65*h};
    if(d>=2) {
        Stroke wash({2.02,y-2.33});
        wash.Q({7.65,y-5.48-lift},{10.16,y-1.42},6).L({10.35,y+1.87}).Q({9.34,y+.7},{8.96,y+1.16})
           .Q({5.2,y+1.81},{2.02,y-2.33});
        paint(wash,shade(skin,.881));
        blade({4.21,y-1.97},{7.27,y-3.25},{9.61,y-1.16},1.23,shade(skin,1.11));
        jet({9.08,y+1.74},{7.18,y+2.22},{4.89,y+.57},shade(skin,.66),.21);
        jet({8.87,y+1.88},{7.2,y+2.59},{5.83,y+1.52},shade(skin,1.19),.27);
        quill({9.02,y-.85*h-.13},{7.72,y-.92*h-.74},{5.91,y-.87*h-.42},{3.85,y-1.12},shade(skin,.46),.17,.035);
    }
    Stroke shape(tail);shape.B(c1,c2,front,8).B(c3,c4,tail,8);
    if(h>.29) {
        paint(shape,0xffedc8,linework,.185);
        Clip rim(shape);
        P pupil={x+e.gaze*.85,y-.04+.61*e.glance};
        disk(pupil,1.19,0x67442b,linework,.2);
        ellipse(pupil+P{.075,0},.685,.97,soot);
        if(d>=2) {
            arc(pupil,{.93,0},{0,.93},.41,1.8,0xaf6431,.127,5);
            ribbon(tail,c1,c2,front,0x3b241b,.59);
        }
        disk(pupil+P{.31,-.29},.213,pearl);
        if(d>=3)disk(pupil+P{.56,.1},.072,pearl);
    }
    quill(front,c2,c1,tail,linework,.41,.27);
    jet({6.33,y-.29-h*.32},{4.26,y-.44},{3.2,y-1.06},linework,.46,.036);
    if(d>=2) {
        for(int i=0;i<4;i++) {
            double w=.12+.07*i;P v=bez(tail,c1,c2,front,w);
            jet(v,v+P{-.45,-.07},v+P{-.62,-.31},linework,.135,.032,4);
        }
        jet({4.22,y-.69},{3.37,y-.32},{2.74,y-.35},shade(skin,.63),.16);
        if(e.smile>.11) {
            double s=joy;
            jet({4.56,y+.13},{4-.31*s,y+.43},{3.6-.91*s,y+.7+s*.65},shade(skin,.62),.152);
            jet({4.15,y+.13},{3.71,y+.51},{3.03-.64*s,y+.45+s*.18},shade(skin,.5),.139);
        }
    }
    double by=-4.5-lift*1.42-joy*.38;
    P a1={1.57,by+.32+.95*e.proud},b={4.06,by-1.18+.42*e.proud},c={6.03,by-1.36},f={9.95,by+.06+1.28*e.proud};
    Stroke brow(a1);brow.B(b,c,f).Q(f+P{.39,.44},f+P{-.54,.52},5)
       .B(c+P{-.05,.67},b+P{1.04,.11},a1);
    paint(brow,0x39211c);
    if(d>=2) {
        for(int i=1;i<19;++i) {
            double q=i/20.;P z=bez(a1,b,c,f,q);
            jet(z+P{.04,.29},z+P{.36,.02},z+P{.5,-.067-rnd(i,a.id)*.16},0x281818,.089,.022,5);
        }
        quill(a1+P{1,.03},b+P{.25,-.17},c+P{0,-.32},f+P{-.27,-.19},shade(skin,.69),.064);
    }
}

inline void fan(const Dress& a,const Thought& e,int d){
    // A threadbare bunch of red cloth at the ear, a useful weather vane.
    double w=e.wet,flip=.061*sin(4.33*timeL)+.041*sin(6.91*timeL+.55)+e.wag;
    Place knot({-8.93,-9.61},1.,flip*(1-.61*w)-.8*w);
    C under=0x6e1c26,redLac=a.herald?0xc62c21:a.scarf;
    for(int k=0;k<5;k++) {
        Place piece({0,0},1.,-.111*k-.26);
        double r=11.2+1.05*sin(k*.92)-1.84*(k==4), s=1.6+.51*sin(k*1.8);
        Stroke leaf({0,0});leaf.B({-.32,-3},{-s-1.04,-r*.41},{-s,-r+.51},6).L({-.62,-r})
           .L({.14,-r+1.33}).L({.29,-r-.49}).L({s,-r-.94}).Q({s+.39,-r*.41},{0,0},6);
        paint(leaf,shade(redLac,.88+.131*(k%3)),under,.22);
        jet({.31,-1},{-.174,-6.24},{s-.52,-r-.75},shade(redLac,1.35),.56,.14);
        if(d>=2){
            jet({-.19,-2},{-.38,-7},{-s+.21,-r+.4},under,.38);
            jet({.45,-r+2},{s*.59,-r+1.81},{s-.37,-r+1.42},gold,.206);
            jet({s*.71,-r+.18},{s,-r-.81},{s+.22,-r-1.45-.74*rnd(k)},shade(redLac,.86),.147,.053);
        }
    }
    boss({-.45,-.5},1.43,warmGold,tea,d>=2);
    disk({-.53,-.61},.56,0x216756,tea,.155);
}

inline void turban(const Dress& a,const Thought& e,int d){
    C base=tint(a.cap,shade(a.cap,.78),e.wet), sh=shade(base,.68), mid=shade(base,.91), bright=shade(base,1.43);
    C dark=shade(base,.43), inky=tint(walnut,base,.085);
    double size=a.herald?1.:.97+.08*rnd(a.id,11);
    Place at({.45,-.48},size,(rnd(a.id,10)-.5)*.11+(a.friendOf?.128:0));
    Stroke dome({-11.65,-3.28});
    dome.B({-14.83,-4.57},{-15,-10.33},{-12.32,-13.56})
        .Q({-10.3,-15.79},{-7.13,-15.58})
        .B({-5.92,-19.85},{.95,-19.91},{3.53,-19.02})
        .Q({9.9,-19.34},{11.18,-15.77}).B({13.55,-14.91},{13.62,-11.22},{11.2,-8.71})
        .L({7.44,-8.41}).B({.01,-8.26},{-5.11,-4.87},{-11.65,-3.28});
    paint(dome,base,inky,.43);
    if(d==0){
        double fold=.51*sin(.33*a.id);
        quill({-12.1,-6.03},{-8.9,-13.71+fold},{5.38,-14.61},{10.34,-14.12},sh,2.04,.39,5);
        quill({-11.87,-9.37},{-8.74,-10.43},{-1.91,-13.66},{2.47,-18.41},dark,.97,.31,6);
        jet({-10.43,-12.47},{-.89,-17.3},{9.71,-14.94},bright,1.13,.41,5);
        jet({-10.74,-4.35},{-.13,-10.44},{11.37,-11.33},sh,2.13,.89,5);
        jet({-10.74,-4.35},{-.13,-10.44},{11.37,-11.33},a.trim,1.24,.66,5);
        disk({6.88,-11.26},1.27,leaf,tea,.41);
    }
    if(d>=1){
        Clip shape(dome);
        paint(Stroke({-14.6,-1.91}).B({-8.66,-10.61},{2.82,-10.33},{6.57,-21.67}).L({-17.86,-24.58}).L({-16.8,-7.34}),mid);
        for(int i=0;i<13;i++) {
            double q=i/12.,x=-10.63+19.32*q,yy=-14.17+3.9*q;
            P start={x-2.41,yy+1.36},b={x+3,yy-.65},c={x+6.42,yy-5.12},end={x+6.07,-21.51};
            quill(start,b,c,end,i%3?sh:dark,.29+.075*(i%4),.095,7);
            if(d>=2) {
                quill(start+P{.24,0},b+P{.19,.57},c+P{.68,0},end+P{.19,0},bright,.39,.18,8);
                jet(b+P{1.03,-1.2},c+P{.55,.11},end+P{-.43,0},shade(base,.77),.165,.064);
            }
        }
        for(int i=0;i<7;i++){
            double q=i/6.;
            P a0={-16.5,-10-5.8*q},b={-10.41,-9.4-8.13*q},c={-5.19,-11.81-7*q},z={2.33,-17.99-5*q};
            quill(a0,b,c,z,i%3?sh:dark,.38,.1,8);
            quill(a0+P{0,.37},b+P{0,.13},c+P{0,.41},z+P{0,.8},bright,.36,.14,8);
        }
        Stroke side({-14.82,-8.24});
        side.B({-7.63,-7.54},{-1.16,-12.69},{8.1,-17.75}).L({18.36,-13.88}).L({17.24,1.34}).L({-13.82,1.25});
        paint(side,sh,dark,.21);
        for(int i=0;i<7;i++) {
            double q=i/6.;
            P a0={-16.95,-10.24+6.29*q},b={-11.41,-8.6+4.84*q},c={-4.84,-10.61+6.14*q},z={14.25,-20.99+6.57*q};
            Stroke band(a0);band.B(b,c,z,9).B(z+P{.1,.75},b+P{1.5,.98},a0+P{0,2},8);
            paint(band,shade(base,.89+.14*rnd(a.id,i)));
            quill(a0,b,c,z,i%3?sh:dark,.24,.11,9);
            quill(a0+P{0,.37},b+P{0,.13},c+P{0,.41},z+P{0,.8},bright,.32,.19,8);
        }
        if(d>=2){
            for(int k=0;k<19;k++){
                P p={3.7+11.63*rnd(k,2),-13.54-4.74*rnd(k,8)};
                quill(p,p+P{.55,-.27},p+P{.95,-.58},p+P{1.31,-.8},k%3?sh:bright,.121,.038,5);
            }
        }
        Stroke turn({-10.9,-3.13});
        turn.B({-5.12,-9.74},{7.13,-12.1},{14.88,-16.13},10).L({17,-4.46}).L({-9.46,1.22});
        paint(turn,base,inky,.25);
        for(int i=0;i<5;i++){
            double y=.74*i;
            P l={-9.84,-4.03+.6*y},m={-3.54,-9.55+y},n={3.35,-9.96+y},r={14.83,-15.27+1.2*y};
            quill(l,m,n,r,i%3?sh:dark,.38,.12);
            jet({-2.01,-8.13+y},{3.25,-8.51+y},{11.3,-12.61+y},bright,.33,.12);
        }
        if(d>=2){
            for(int i=0;i<32;i++){
                P p={mix(-13,13,rnd(i,3)),mix(-13,-19,rnd(i,4))};
                jet(p,p+P{.38,-.19},p+P{.69,-.51},i%3?sh:bright,.085,.048,4);
            }
        }
        // The patterned selvedge folds over the forehead, with a second row of
        // broken gold, the wrong side of the fabric peeping out at the temple.
        P a0={-11.63,-3.12},b={-3.1,-8.06},c={1.93,-10.38},z={13.6,-12.89};
        C edge=a.herald?0xb83723:a.friendOf?cream:a.trim;
        ribbon(a0,b,c,z,inky,1.72);
        ribbon(a0,b,c,z,edge,1.39);
        ribbon(a0,b,c,z,tint(edge,gold,.66),.72);
        if(d>=2)for(int i=0;i<30;i++) {
            P x=bez(a0,b,c,z,(i+.24)/30.);
            disk(x,.25,i%3==0?rice:0x8f4a28);
            line(x+P{-.15,-.46},x+P{-.48,-.78},warmGold,.127);
        }
        if(a.friendOf||a.id%5==2){
            for(int i=0;i<42;i++){
                P q={-14+3.13*(i%9)+.79*((i/9)%2),-18.72+2.6*(i/9)};
                if(q.y<-10.21+.2*q.x) {
                    disk(q,.35,shade(base,.74));
                    disk(q+P{0,-.085},.23,peach);
                    disk(q+P{0,.21},.094,warmGold);
                }
            }
        }
    }
    pen(dome,inky,.32);
    if(a.herald||a.id%7==0)fan(a,e,d);
    if(d>=1) {
        double u=sin(timeL*4.41+a.id)*.39;
        quill({-8.19,-5.03},{-7.42,-2.59},{-5.84,-2.75},{-4.72,-4.15},goldink,.39,.26);
        if(a.friendOf||a.id%3==0){
            beadString({-9.1,-8.83},{-.27,-3.76+u},{7.32,-7.8},{9.66,-12.03},.39,24,pearl,tea,d>=2);
            boss({9.7,-12.2},1.08,warmGold,tea);
            disk({9.91,-12.29},.46,jade,carbon,.13);
        } else {
            boss({-7.12,-5.14},1.1,gold);
            disk({-7.1,-5.19},.41,0x96602b);
        }
    }
}
} // namespace muster

namespace muster {
inline void ear(const Dress& a,const Thought& e,int d) {
    C skin=a.skin,shade1=shade(skin,.78),shade2=shade(skin,.49);
    Stroke shellL({1.24,-2.36});
    shellL.Q({-.3,-4.18},{-2.38,-3.48},5)
        .B({-4.57,-2.66},{-3.47,.03},{-2.27,1.37},7)
        .B({-1.31,2.75},{-1.9,3.67},{-.66,4.06},5)
        .Q({.88,4.55},{1.19,2.46},5);
    paint(shellL,skin);
    taper(shellL,walnut,.49,.14);
    jet({1.13,-1.34},{-2.11,-5.26},{-2.77,-1.34},shade2,.26,.14);
    if(d>=2){
        Stroke inner({-1.14,.16});
        inner.B({-2.89,-.59},{-2.04,-2.35},{-1.43,-2.23})
            .Q({.48,-1.35},{.26,-.21}).Q({-1.38,.26},{.38,1.52}).Q({-.93,2.8},{-.76,1.07});
        paint(inner,shade1);
        jet({-.69,1.95},{.98,.92},{-.55,.5},shade2,.22,.09);
        jet({-.35,-.07},{-2.2,-.69},{-1.22,-2.54},shade2,.27,.081);
        jet({-2.97,-.36},{-2.43,1.07},{-1.53,1.65},shade(skin,1.29),.34,.073);
        leafMark({-.54,-2.21},{.59,-1.31},{.56,-.94},shade(skin,1.28),.54);
    }
    Place hoop({-.31,3.19},1.,e.wag*1.21+.077*sin(timeL*3.7+a.id));
    arc({-.47,1.47},{1.38,0},{0,1.56},-1.72,4.19,tea,.61,14);
    arc({-.47,1.47},{1.38,0},{0,1.56},-1.71,4.17,gilt,.34,14);
    if(a.beard!=4){
        disk({-.39,3.01},.73,gold,tea,.19);
        disk({-.39,3.68},.73,pearl,tea,.125);
        disk({-.62,3.49},.25,white);disk({-.35,4.37},.29,gold,tea,.11);
    }
    disk({0,0},.52,warmGold,tea,.18);
    disk({-.16,-.13},.18,pearl);
}

inline void beard(const Dress& a,const Thought& e,int d) {
    if(!a.beard)return;
    double u=e.wet,l=e.laugh,s=e.smile,w=e.wind;
    C dark=a.beard==4?0x43332b:0x251a1c,shine=tint(dark,a.skin,.27);
    if(a.beard>=2&&!a.herald) {
        double length=a.beard==2?1.75:a.beard==3?1.86:4.64;
        double chin=10.59+1.72*l;
        Stroke jaw({.43,1.81});
        jaw.B({1.23,2.68},{1.09,4.62},{3.16,5.27+.92*l},7)
           .B({5.28,5.79+1.1*l},{5.56,8.52+1.89*l},{9.74,7.65+2.09*l},7)
           .Q({11.72,7.46+2.09*l},{11.24,chin+.45*length},6)
           .Q({10.96,chin+length},{9.36,chin+.88*length},5)
           .B({2.69,chin+1.03*length},{-.32,5.88},{.43,1.81},10);
        paint(jaw,dark);
        if(d>=2) {
            for(int i=0;i<22;i++){
                double t=(i+.45)/22.;
                P p=bez({1.43,3.18},{1.59,8.71},{5.91,chin},{10.43,chin+.74},t);
                quill(p+P{-.42,-1.02},p+P{-.15,.01},p+P{.1,.24},p+P{.76,.41},i%3?0x694536:0x674331,.11,.039,6);
            }
            for(int i=0;i<33;i++){
                double k=(i+rnd(i,6)*.5)/33.;
                P r=bez({1.06,2.37},{2.35,9.48+1.4*l},{9.44,6.58+1.91*l},{10.71,8.1+2.1*l},k);
                double len=(1.52+length*.41)*(.38+.75*rnd(i));
                jet(r,r+P{.03,len*.6},r+P{.79,len},i%4?shine:shade(shine,1.24),.09,.025,5);
            }
            for(int i=0;i<21;i++){
                double k=(i+.52)/21.;
                P r=bez({.76,3.41},{.65,9.26+1*l},{7.9,chin+length},{10.52,chin+length*.84},k);
                jet(r+P{.05,-.61},r+P{.18,.11},r+P{.59,.53*rnd(i,3)},dark,.156,.035,6);
            }
        }
    }
    if(a.beard==2)return;
    // The long, waxed tips begin the film unassailable.
    double wet=sat(u-.03*sin(timeL*2.2)),y=.16*w-.79*s+.53*l;
    P root={10.72+.27*w,3.86+.19*w-.26*s};
    P end={2.09+.53*wet-.6*s,2.33+3.25*wet-.83*s+y};
    P m1={7.41,2.86+y},m2={2.59,8.88-.87*s+y};
    P outer={1.69+.87*wet,1.66+5.69*wet-.81*s+y};
    Stroke m(root);m.B(m1,m2,end)
       .B({2.39+.41*wet,5.17+2.42*wet+y},{6.67,4.54+y},{8.49,4.69-.41*s+y})
       .Q({10.11,4.28+.23*w-.37*s},root,5);
    paint(m,dark);
    quill({8.55,4.22-.31*s},{4.2,5.51+y},{2.49,6.98-.81*s+y},outer,dark,.867,.038);
    if(d>=2) {
        for(int i=0;i<12;++i) {
            double k=(i+.3)/12.;
            P a0=mix(root,end,k*.45);
            a0.x=10.46-.73*k+.27*w;a0.y=3.71+.98*k-.38*s+.1*w;
            P f1={7.38+.38*k,3.04+1.16*k+y},f2={2.01+.93*k,8.65+1.24*k-s+y};
            P g=end+P{.49*k,.73*rnd(i,12)};
            quill(a0,f1,f2,g,i%3?shine:dark,.084,.032,8);
        }
        quill({8,4.19-.36*s},{3.38,6.61-.81*s+y},{3.29,5.49+2.5*wet-.81*s+y},outer+P{-.51,.33},dark,.113,.036,9);
        if(a.herald&&u>.1) {
            double r=fract((timeL-171.43)/1.69);
            double f=step(0,.8,r);
            drop(outer+P{-.04,.41+1.29*f},u*(.29+.5*f));
        }
    }
}

inline void portrait(const Dress& a,const Thought& e,int d) {
    if(!bounds(-22.,-25.,17.,18.))return;
    C c=a.skin, flesh=tint(c,0xb64231,.18), bone=shade(c,1.21);
    C redShadow=tint(shade(c,.68),0x8d3225,.24), light=shade(c,1.13);
    C contour=tint(walnut,c,.04);
    double smile=e.smile, wind=e.wind, laugh=e.laugh;
    double nostril=(a.friendOf?2.22:2.52+.38*rnd(a.id,1))-.29*smile;
    double tip=a.friendOf?11.86:12.51+.97*rnd(a.id,4)+.24*e.proud;
    P m=lip(e), bottom=m+P{-.32-.27*smile,.81+2.03*laugh+.19*wind};
    P chin={9.61+.33*wind-.55*smile,10.35+1.97*laugh+.61*wind};
    P back={.66-.48*wind,4.6+.84*wind};
    P start={-4.76,-9.1},bridge={a.friendOf?9.94:10.31,-2.42};
    Stroke face(start);
    face.B({3.41,-15.79},{9.29,-12.84},{10.04,-6.31})
        .Q({10.96,-4.04},bridge,6)
        .B({a.friendOf?9.71:10.64,-.42},{tip+.18,a.friendOf?.99:1.77},{tip,nostril-.55},7)
        .Q({tip-.36,nostril+.23},{11.08,nostril+.16},6)
        .L({10.79,nostril+.52})
        .Q({10.38,3.73-.22*smile},m+P{.04,-.36},6)
        .Q(m+P{.24,-.13},m,4);
    P corner={7.86+.91*wind-.68*smile,5.16+.21*wind-1.21*smile-.05*laugh};
    face.Q(m+P{.34,.54},bottom,5)
        .Q(bottom+P{-.18,.81},bottom+P{-.89,1.01},5)
        .B(bottom+P{-.87,1.48},chin+P{2.16,-1.06},chin,7)
        .B({6.77-.23*wind,11.37+2.06*laugh+1.14*wind},{1.62-1.13*wind,8.03+1.46*laugh+1.21*wind},back,9)
        .B({-1.67,2.56},{-7.13,-.41},start,9);
    paint(face,c);
    if(d>=1){
        Clip wash(face);
        Stroke cheek({-4.1,-8.13});
        cheek.Q({3.39,-5.96},{3.23,-1.72}).B({2.57,.42},{1.84,4.38},{5.86,7.53+wind+1.6*laugh})
             .Q({8.32,10.17+wind+2.22*laugh},{13.59,8.47+wind+1.26*laugh})
             .L({12.74,16.96}).L({-9.85,10.03});
        paint(cheek,shade(c,.89));
        jet({1.18,2.42},{.5,9.16+2.06*laugh},{8.19,10.55+wind+1.96*laugh},redShadow,.64,.16);
        Stroke cast({-1.02,-5.41});
        cast.Q({6.39,-8.13},{11.3,-7.81}).L({12.63,-15.74}).L({-3.1,-14.43});
        paint(cast,shade(c,.71));
        blade({10.15,-6.94},{9.68,-5.48},{10.11,-3.76},1.01,bone);
        blade({10.27,-1.54},{11.07,.58},{tip-.33,nostril-.52},.69,shade(c,1.29));
        Stroke wing({9.99,-1.78});
        wing.Q({9.68,.76},{9.17,1.8},6).Q({9.51,3.04},{10.89,3.16},5)
            .L({tip,nostril-.5}).Q({10.19,2.23},{9.99,-1.78});
        paint(wing,shade(c,.87));
        leafMark({9.38,2.38},{9.31,1.08},{10.36,1.36},bone,.56);
        ellipse({10.54,2.55-.27*smile},.69,.239,contour,0,0,-.185);
        quill({10.17,1.46},{8.65,1.01},{8.67,2.97},{10.2,3.04},shade(c,.41),.12,.085);
        blade({9.,2.8},{9.16,3.77},{8.15-.41*smile,4.17},.41,redShadow);
        quill({8.42,2.8},{7.72,3.41},{6.59,3.55},{5.83-.8*smile,5.22},redShadow,.22,.019);
        // Soft red mineral colour on cheek and the pressure of the breath.
        for(int k=0;k<6;k++){
            double q=k/6.,z=1.-.69*q;
            ellipse({5.14-.47*wind,1.64+.73*wind-.59*smile},(2.63+.51*wind)*z,(1.66+.91*wind)*z,
                  tint(c,flesh,.15+.78*q),0,0,.11-.32*wind);
        }
        if(d>=2){
            C hatch=tint(c,redShadow,.52);
            for(int k=0;k<22;k++) {
                double q=k/21.,x=2.81-.45*q-.52*wind;
                double y=.81+4.55*q+.42*wind;
                jet({x,y},{x-.45,y+.76},{x-.86,y+1.51+.21*rnd(k)},hatch,.062,.021,4);
            }
            leafMark({3.03,1.01},{4.73,.45},{7.24,.91},shade(c,1.12),.36+.22*wind);
            jet({9.69,7.96+2*laugh},{9.02,7.58+2*laugh},{8.2,7.76+2*laugh},redShadow,.26);
            leafMark(chin+P{.59,-2.13},chin+P{.68,-1.82},chin+P{-.54,-1.27},light,.58);
            for(int i=0;i<9;i++) {
                double x=4.31+3.12*rnd(i,3),y=1.41+1.15*rnd(a.id,i);
                disk({x,y},.054+.053*rnd(i,9),tint(flesh,redShadow,.55));
            }
            if(wind>.02){
                Opacity press(wind);
                jet({3.36,5.12},{4.81,7.21},{7.85,6.44},shade(c,.63),.219,.065);
                blade({3.57,3.72},{4.62,4.66},{5.87,4.65},.47,bone);
                blade({6.16,6.74},{7.66,6.34},{8.66,5.86},.35,shade(c,.75));
            }
        }
    }
    // The tip of the lip holds its point even when the jaw drops.
    Stroke upper(m);upper.Q(m+P{-.67,-.96},corner,5).Q(m+P{-.98,.48},m,4);
    paint(upper,0xa24037,walnut,.13);
    Stroke lower(corner);
    lower.Q(m+P{-.68,.29+.32*laugh},m,6).L(bottom).Q(bottom+P{-.69,.87},bottom+P{-1.42,.61},5).Q(corner+P{.31,.5},corner);
    paint(lower,0xc6573c,walnut,.149);
    if(laugh>.04){
        Stroke open(corner);
        open.Q({9.56,4.9-.52*smile},m).L(bottom+P{-.02,-.44})
            .B(bottom+P{-1.86,.28},corner+P{.92,.41},corner);
        paint(open,0x4f2424,walnut,.17);
        Stroke teeth(corner+P{.68,.52});
        teeth.Q({9.05,4.6-.41*smile},m+P{-.02,.12},5).L(m+P{-.15,.59+.31*laugh}).Q({9.26,5.83-.41*smile},corner+P{.68,.52},5);
        paint(teeth,0xffedbf);
        jet(bottom+P{-.45,-.63},bottom+P{-1.16,-.39},bottom+P{-1.76,-.76},0xc9634d,.28,.089);
    } else {
        jet(corner,m+P{-1.26,.24},m,contour,.216,.127,6);
    }
    if(d>=1){
        jet(bottom+P{-.24,.23},bottom+P{-.8,.48},bottom+P{-1.13,.31},0xffb579,.22,.084);
        jet(corner+P{.46,-.12},corner+P{-.17,.11},corner+P{-.33,.61},contour,.21,.035);
    }
    pen(face,contour,.344);
    // Shadow scallops and little curls of dark hair at the nape.
    Stroke hair({-8.14,-9.08});
    hair.Q({-2.84,-11.85},{4.39,-8.17},6)
        .Q({1.94,-6.31},{1.09,-3.31},7)
        .Q({.69,.32},{2.03,1.72},6).Q({.48,1.24},{.19,.16},6)
        .Q({-.12,1.21},{1.02,1.82},5).Q({-.31,2.61},{-1.1,1.59},6)
        .Q({-2.68,2.66},{-3.06,1.77},5)
        .Q({-3.93,4.34},{-5.88,3.36},5)
        .Q({-5.31,4.76},{-4.62,4.52},5).Q({-7.79,5.36},{-7.69,3.71},6)
        .Q({-10.43,4.49},{-9.68,2.24},6)
        .Q({-12.29,1.54},{-10.97,-.79},6)
        .Q({-12.67,-6.52},{-8.14,-9.08});
    paint(hair,0x2e2020,soot,.32);
    if(d>=2){
        for(int i=0;i<23;i++){
            double x=-10.63+i*.398,y=3.14-.059*sq(x+6.13)+rnd(i,7)*.82;
            quill({x-.25,-4.16},{x-1.03,-1.21},{x+.29,1.76},{x+.26,y},i%3?0x58382d:soot,.119,.031);
        }
        for(int i=0;i<13;i++){
            P p={mix(-10.77,-5.35,i/13.),1.51+1.91*rnd(i,a.id)};
            quill(p+P{-.15,-2.8},p+P{-.39,.17},p+P{1.03,.87},p+P{1.28,-.44},0x6b4535,.118,.038);
            quill(p+P{.09,-1.4},p+P{.18,1.11},p+P{1.39,1.89},p+P{1.39,.34},bayBlack,.147,.046);
        }
        for(int i=0;i<8;++i){
            double k=i*.25;
            quill({1.91-k,-6.36},{.43-k,-5.11},{.92-k,-.79},{2.39-k,1.43},i%2?0x694839:soot,.13,.056);
        }
    }
    eye(a,e,d);
    beard(a,e,d);
    ear(a,e,d);
    turban(a,e,d);
    if(d>=2&&e.wet>.06){
        double z=fract((timeL-170.6)*.71);
        P b=bez({6.,-8.7},{-.34,-1.03},{4.12,4.91},{3.39,7.68},z);
        drop(b,.27+z*.14,0x634e32,.27-z*.71);
        drop({-11.99,-3.7+.41*sin(timeL*2)},.53);
        double g=fract((timeL-170.12)*.49);
        if(g<.86)drop({10.48+g*.32,-8.93+g*g*.61},.24+g*.46);
        quill({-.86,-10.61},{-1.74,-9.29},{-5.15,-9.02},{-6.05,-7.47},0xd6dfbd,.28,.05);
        drop({-3.39,-8.83},.37);
    }
}
} // namespace muster
