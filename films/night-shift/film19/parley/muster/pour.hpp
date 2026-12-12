#pragma once
#include "dhal.hpp"
#include "drench.hpp"
namespace muster {
using namespace ford;
constexpr C riverDark=0x16484b,riverBlue=0x237e81,riverGreen=0x4da299,riverWhite=0xe3e7c8, riverGlass=0x98d2b7;
// Aeration in the pool trapped at the curled end. A few large bubbles
// leave the bell in place of a note, one sitting on the rim until it pops.
inline void bubble(P p,double r,double phase){
    if(r<.04)return;
    Place at(p,r);
    C base=0x68afa1;
    {
       Opacity glaze(.59);
       ellipse({0,0},1.,1.,base);
    }
    arc({0,0},{1.,0},{0,1.},0.,tau,riverDark,.107,20);
    arc({0,0},{.93,0},{0,.93},.17,2.13,0x337a78,.14,7);
    arc({0,0},{.88,0},{0,.88},3.14+phase,5.31,0xeff2d7,.13,10);
    arc({0,0},{.74,0},{0,.74},.61,1.82,riverGlass,.162,7);
    ellipse({-.37,-.53},.31,.169,pearl,0,0,-.5);
    disk({-.6,-.14},.084,pearl);disk({.52,.28},.119,pearl);
}
inline void gargle(const Call& s,double t){
    if(t<171.46||t>173.65)return;
    const Trumpet& b=s.bug;
    P lip=b.fall(), well=b.tube(86.);
    for(int k=0;k<24;k++){
        double launch=k<20?171.51+.83*rnd(k,3):173.116+.089*rnd(k,77);
        double life=.13+.28*rnd(k,4),dt=t-launch;
        if(dt<0||dt>life+.09)continue;
        Trumpet at=herald(launch).bug;
        P q=at.tube(86.)+P{-1.6+8.5*rnd(k,19),1.3+3.7*rnd(k)};
        double vx=12.74+64.41*rnd(334,k),vy=-(37.51+73.21*rnd(k,49));
        P p=q+P{vx*dt,vy*dt+191.*dt*dt};
        if(p.y>q.y+5||p.x>q.x+22)continue;
        double u=dt/life,R=(.56+2.17*rnd(k,66))*min(1.,u*6.01);
        if(u<1.) {
            if(k%4)bubble(p,R,.65*cos(u*2.2));
            else drop(p,R*.64,riverDark,.36*pi+u*.29);
        }else if(R>1.){
            for(int j=0;j<5;j++) {
                P f=vec(tau*j/5.+k*.831);double x=(dt-life)*11.;
                blade(p+f*(R+.73*x),p+f*(R+1.88*x),p+f*(R+2.61*x+.31),.19,riverGlass);
            }
        }
    }
    for(int k=0;k<7;k++){
        double launch=171.69+.134*k,dt=t-launch;
        if(dt<0||dt>.46)continue;
        P q=herald(launch).bug.fall();
        P p=q+P{9.44*dt+7*dt*sin(k*3.41),33.57*dt+477.5*dt*dt};
        drop(p,.51+.43*rnd(k,11),riverDark,-.11+.23*sin(k));
    }
    if(t<172.52){
        for(int k=0;k<5;k++){
            P q=mix(well,lip,.13*k);
            bubble(q+P{.91*cos(t*21+k),.92*sin(2.03*k+t*31)},.71+.21*sin(13.8*t+4.1*k),.3);
        }
    }
    // A tremulous little meniscus, left behind when the brave attempt ends.
    if(t>172.43&&t<173.58) {
        double r=bell(t,172.39,172.97,173.57);
        bubble(lip+P{.71,-.72*r},.26+1.71*r,0.);
    }
}
inline double shieldLevel(const Catch& c,double x){
    double d=c.tilt;
    return c.shield.y+(x-c.shield.x)*tan(d)-.41;
}
inline void crown(P p,double r,double height,double side,int seed,double){
    if(r<.043||height<.048)return;
    Place at(p,r,0.,side<0);
    double h=height/r,u=.33*sin(timeL*32.71+seed*3.16);
    Stroke wave({-1.73,.42});
    wave.Q({.86,-h*.28},{1.16,-h*.79},6)
        .Q({1.11,-h*1.47},{2.17+u,-h*1.11},5)
        .Q({1.74+u,-h*.96},{2.01+u,-h*.54},5)
        .Q({2.59,-h*.77},{2.64+u,-h*.72},4)
        .Q({3.07,-h*.19},{4.87,.09},5).L({1.21,.49});
    paint(wave,riverGreen,riverDark,.074);
    quill({.1,.19},{2.21,-.37*h},{.92,-h*1.1},{2.14+u,-h*1.16},0xe0ecd1,.28,.06);
    jet({1.68,.09},{1.92,-h*.31},{2.44,-.52*h},pale,.19,.087);
}
struct Pour {
    P c{};double width=0;
};
inline Pour jetPoint(double t,double birth,const Catch&,double phase=0.){
    const auto src=herald(birth).bug;
    double age=t-birth;
    P q=src.fall()+P{3.24+.46*sin(17.1*birth),-2.87};
    double vx=18.5+6.32*sin(24.9*birth)+phase*9.7;
    double vy=62.9+5.26*sin(17.41*birth)+phase*1.4;
    P center=q+P{vx*age,age*vy+489.*age*age};
    double breadth=window(birth,174.069,174.171,174.54,174.91);
    if(birth<174.135)breadth=max(breadth,(.41+.21*bell(birth,174.095,174.103,174.119))*step(174.09,174.125,t));
    double radius=(4.41+.71*sin(47.*birth)+.36*cos(97.*birth))*breadth*sqrt(65./(67.+900.*age));
    return {center,radius};
}
// Solve for the emission time of the water now meeting the dish. Contact
// follows the wrist as well as the small sideways kick of the running jet.
inline double contactX(double t,const Catch& g){
    double a=max(174.095,t-.322), b=min(174.91,t-.041);
    for(int i=0;i<8;i++){
        double u=.5*(a+b);
        P p=jetPoint(t,u,g).c;
        if(p.y<shieldLevel(g,p.x))b=u;else a=u;
    }
    return jetPoint(t,.5*(a+b),g).c.x;
}
inline void burst(const Catch& g,double t,int seed,double birth,P root,double strength=1.,bool catchDrops=true) {
    double dt=t-birth;
    if(dt<0||dt>.61)return;
    double direction=rnd(seed,568)>.5?-1.:1.;
    double vx=direction*(26.4+141.*rnd(seed,1))*strength;
    double vy=-(48.22+146.2*rnd(seed,2))*strength;
    P dest=root+P{vx*dt,vy*dt+473.6*dt*dt};
    if(catchDrops&&abs(dest.x-g.shield.x)<27.1&&dest.y>shieldLevel(g,dest.x)+1.1)return;
    double m=(.26+1.21*sq(rnd(seed,9)))*strength*step(.61,.37,dt);
    if(m<.05)return;
    P velocity={vx,vy+947.2*dt};
    double angle=atan2(velocity.y,velocity.x)-pi/2;
    if(seed%4==0) {
        P vec=velocity*(.012+.016*rnd(seed));
        jet(dest-vec,dest-vec*.54-P{0,.12},dest,riverDark,m*.3,1.21*m,7);
        jet(dest-vec,dest-vec*.54-P{0,.21},dest,riverGlass,m*.13,.76*m,7);
    }
    if(m>.63)drop(dest,m,riverDark,angle);
    else disk(dest,m,riverGlass,riverDark,.149);
}
inline void drain(const Catch& g,const Call& c,double t){
    if(t<173.79||t>178.26)return;
    auto rim=c.bug.fall();
    double swell=window(t,174.282,174.405,174.82,175.153);
    if(t<174.241) {
        double s=window(t,173.89,174.14,174.19,174.275);
        drop(rim+P{.47,-.47+s*1.49},2.31*s,riverDark,-.42);
    }
    // Every contour is evaluated at a different emission time. The water
    // already in the air remembers the position from which it actually fell.
    if(t>=174.095&&t<175.22) {
        double start=max(174.095,t-.342),end=min(174.91,t);
        vector<Pour> q;
        for(int i=0;i<=45;i++) {
            auto a=jetPoint(t,mix(end,start,i/45.),g);
            double floor=shieldLevel(g,a.c.x);
            if(a.c.y>floor){
                if(!q.empty()) {a.c.y=floor;q.push_back(a);}
                break;
            }
            q.push_back(a);
        }
        if(q.size()>1){
            auto flank=[&](double left,double right,C pigment,C edge=0,double line=.36) {
                Stroke trail;
                for(int i=0;i<int(q.size());i++){
                    auto a=q[i];double t=i/double(q.size()-1);
                    double u=left+sin(a.c.y*1.281+timeL*39.)*.069;
                    trail.L(a.c+P{u*a.width,(-.283*u-.53*(1.-u*u))*a.width*std::exp(-11.*t)});
                }
                for(int i=int(q.size())-1;i>=0;i--){
                    auto a=q[i];double t=i/double(q.size()-1);
                    double u=right+.069*sin(a.c.y*.913+timeL*38.);
                    trail.L(a.c+P{u*a.width,(-.283*u-.53*(1.-u*u))*a.width*std::exp(-11.*t)});
                }
                paint(trail,pigment,edge,line);
            };
            flank(-1.,1.,riverBlue,riverDark,.34);
            flank(-.88,.73,riverGreen);
            flank(-.83,-.54,riverWhite);
            flank(-.31,.11,riverGlass);
            flank(.24,.43,0x6fb4a6);
            auto first=q.front();
            if(first.width>.43&&t<174.915){
                P left=first.c+P{-.96,.21}*first.width,right=first.c+P{.94,-.19}*first.width;
                ribbon(left,left+P{.23,-.64}*first.width,right+P{-.23,-.78}*first.width,right,riverDark,.37);
                blade(left+P{.37,-.11},first.c+P{-.29,-.66}*first.width,right+P{-.33,.15},1.18,riverGlass);
                jet(left+P{.41,-.17},first.c+P{-.41,-.76}*first.width,right+P{-1.03,-.51},riverWhite,.53,.13);
                P z=first.c+P{.69,-.68}*first.width;
                quill(left+P{.74,.17},first.c+P{-1.,-1.76},z+P{-.48,.61},z,riverGlass,.31,.186);
                quill(first.c+P{.4,-.76}*first.width,z+P{1.94,-.48},z+P{1.67,.67},right+P{-.39,.72},riverBlue,.42,.15);
                for(int k=0;k<5;k++){
                    double theta=(k-3.)*.46;
                    P bead=first.c+P{sin(theta)*.94,-cos(theta)*.46}*first.width;
                    disk(bead,.11+.097*sin(timeL*17.61+k),k%2?rice:riverGreen);
                }
            }
            if(q.back().c.y<shieldLevel(g,q.back().c.x)-1.) {
                P p=q.back().c;double w=q.back().width;
                if(w>.21) {
                    ellipse(p,w,w*1.31,riverGreen,riverDark,.174);
                    blade(p+P{-.81*w,.03},p+P{-.68*w,1.14*w},p+P{.4*w,.88*w},.39*w,riverWhite);
                }
            }
        }
        for(int k=0;k<37;k++){
            double birth=174.134+.714*rnd(k,2),age=t-birth;
            if(age<0||age>.27)continue;
            auto w=jetPoint(t,birth,g,rnd(k,89)-.5);
            double sign=k&1?1.:-1.;
            P pos=w.c+P{sign*(w.width+.71+age*31.*rnd(k,9)),.48};
            if(pos.y>shieldLevel(g,pos.x))continue;
            drop(pos,.36+.48*rnd(k,43),riverDark,-sign*.31);
        }
    }
    if(swell>.018){
        double x=contactX(t,g);
        P center={x,shieldLevel(g,x)};
        ellipse(center,11.77*swell,1.43*swell,riverGreen,riverGlass,.38);
        crown(center+P{-1.,0},2.79*swell,6.11*swell,.99,44,t);
        crown(center+P{1.7,.52},2.44*swell,8.7*swell,-1.,1,t);
        for(int k=0;k<13;k++){
            double x=rnd(k,45),q=1.5*x-.7;
            P y=center+P{q*13.,.45-1.46*sin(t*27.2+k*4.23)};
            disk(y,(.28+.57*rnd(k,13))*swell,k%3?riverGlass:rice);
        }
    }
    for(int k=0;k<104;k++){
        double birth=174.284+.69*rnd(k,91);
        if(t<birth||t>birth+.61)continue;
        Catch then=catchWater(birth,g.at);
        double x=contactX(birth,then)+4.3*(rnd(k,137)-.5);
        double height=shieldLevel(then,x);
        burst(g,t,k+13,birth,{x,height},.51+.46*rnd(k,3));
    }
    // Held empty for a beat. A surprisingly heavy last drop.
    constexpr double last=175.094;
    if(t>=174.863&&t<=175.32) {
        double dt=max(0.,t-last), form=step(174.86,last,t);
        P a=herald(min(t,last)).bug.fall()+P{.27,.19};
        double u=sat(dt/(175.32-last));
        P p=a+P{2.81*u,1.34*form+(shieldLevel(g,a.x+2.81)-a.y-1.34)*(.231*u+.769*u*u)};
        drop(p,form*(1.97+.27*bell(t,last,last+.05,last+.16)),riverDark,-.14);
    }
    if(t>=175.32&&t<175.74){
        double swell=bell(t,175.31,175.398,175.58);
        double x=herald(last).bug.fall().x+.27+2.81;
        P pt={x,shieldLevel(g,x)};
        crown(pt,1.96*swell,6.17*swell,-1.,5,t);crown(pt,1.21*swell,3.71*swell,1.,1,t);
        for(int k=0;k<13;k++)burst(g,t,k+214,175.32,pt,.68);
    }
    for(int k=0;k<34;k++){
        double side=k<13?-1.:1.;
        double release=k<13?175.611+.235*rnd(k,62):177.046+.592*rnd(k,62);
        double dt=t-release;
        if(dt<0||dt>.604)continue;
        auto dh=catchWater(release,g.at);
        P p=dh.dish({25.14*side,.37});
        // Droplets leave with the velocity of the point of release.
        P speed=(p-catchWater(release-.01,g.at).dish({25.14*side,.37}))*100.;
        p+=speed*dt+P{side*dt*(9.+19.*rnd(k)),486.*dt*dt};
        if(p.y>g.at.y+3.2)continue;
        drop(p,.26+.67*rnd(k,11),riverDark,-.36*side);
    }
}
inline void droplets(const Call& c,double t){
    if(c.face.wet<.1)return;
    P q=c.p.body({-9.17,-53.33});
    for(int i=0;i<12;i++){
        double r=fract(.32*t+rnd(i,4));
        P p=q+P{-1.17+4.12*rnd(i,6),8.34*r+4.12*rnd(i)};
        if(i>3) p=mix(c.arm[1].hinge,c.arm[1].root,rnd(i,6)*.74+.11)+P{1.21,3.21*r};
        drop(p,.194+.27*rnd(i,8),0x75433b,.12);
    }
    // Residual beads on tube, each accumulating before falling.
    for(int i=0;i<11;i++){
        double interval=1.21+2.43*rnd(i,413),clock=t/interval+rnd(i,45);
        double age=fract(clock)*interval,x=mix(31.,77.,rnd(i,342));
        const Trumpet& current=c.bug;
        P p=current.mouth(current.section(x).at(.96));
        double r=.14+.38*fract(clock);
        drop(p+P{.19,r},r,0x4f4b38,.14);
        if(age<.51){
            const auto past=herald(t-age).bug;
            P start=past.mouth(past.section(x).at(.96));
            P j=start+P{3.7*age,1.36+486.6*age*age};
            drop(j,.44+.2*rnd(i,961),riverDark,.05);
        }
    }
}
inline void comic(const View& v,int d){
    double t=v.t;
    const bool drench=v.shot==Shot::trumpet&&t>=170.&&t<171.;
    auto c=drench?overspray::pose(t-170.):herald(t);
    Catch g;
    bool wet=t>164.;
    if(wet){
        g=catchWater(t,(neighbour.feet(v)-bugler.feet(v))/v.scale(bugler.z));
        catchman(g,d);shield(g,d,t);hookRim(g,d);
    }
    trumpeter(c,d);
    if(d>=1&&wet){
        if(drench)overspray::draw(c,t-170.);
        droplets(c,t);gargle(c,t);drain(g,c,t);
    }
}
} // namespace muster
