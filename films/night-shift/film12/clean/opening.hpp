#pragma once
#include "audio.hpp"

namespace fetchclean {
// The heel is a distant sound in a large room. The ball of the foot
// follows it. The smaller second contact comes from the same shoe.
inline void step(Mix&m,Random&r,double at,double v,double pan,double send=.56){
    double tune=r.between(.96,1.04),lag=r.between(.033,.048);
    Mode heel(113.*tune,.023,.48),board(219.,.019,.23),leather(463.*tune,.009,.17);
    Mode sole(149.*tune,.016,.27),seam(347.,.008,.10);
    Low round(1650.),felt(590.);
    m.source(m.picture.at(at),m.picture.span(.20),pan,.039*v,Bus::Studio,send,[&](double time){
        double t=time*114./m.picture.duration;
        double a=heel()+board()+leather()+.56*felt(r.noise())*exp(-t/.009);
        if(t>lag)a+=(sole()+seam())*smooth((t-lag)/.003);
        return round(a)*window(t,.20,.0017,.065);
    });
}
// Spring travel, rocker landing and the much smaller detent. The shell
// and the wall have different decay times. Nothing runs under the room.
inline void latch(Mix&m,double at,double v,double pan){
    Mode spring(1685.,.005,.27),rim(2741.,.004,.16),casework(476.,.005,.43);
    Mode wall(237.,.023,.22),lever(1017.,.004,.33),stop(727.,.0049,.23),plate(1788.,.004,.185);
    Mode edge(3241.,.0023,.24),returning(2326.,.0018,.158);
    Mode catch1(2378.,.0023,.24,.48),catch2(4512.,.0017,.17,.27),catch3(1450.,.004,.13);
    Low air(4760.);
    m.source(m.picture.at(at-.019),m.picture.span(.24),pan,.0093*v,Bus::Studio,.62,[&](double time){
        double t=time*114./m.picture.duration;
        double x=(spring()+rim())*window(t,.070,.0012,.016);
        if(t>=.019)x+=(casework()+wall()+lever()+edge())*rise(.019,.0195,t);
        if(t>=.0216)x+=(catch1()+catch2())*rise(.0216,.0220,t);
        if(t>=.045)x+=(stop()+plate()+returning()+catch3())*rise(.045,.04565,t);
        return air(x)*window(t,.24,.0005,.061);
    });
}
// A pad of cloth, the chin or a coated tail compressing the pile.
inline void pad(Mix&m,Random&r,double at,double v,double pan,double send=.105,double f=132.){
    double tune=r.between(.954,1.039);
    Mode sole(f*tune,.017,.49),rug(f*2.34,.010,.15),tip(507.*tune,.006,.065);
    Low felt(440.),round(1290.);
    m.source(m.picture.at(at),m.picture.span(.124),pan,.022*v,Bus::Studio,send,[&](double time){
        double t=time*114./m.picture.duration;
        return round(sole()+rug()+tip()+.38*felt(r.noise())*exp(-t/.010))*window(t,.124,.0025,.050);
    });
}
// As the fingers part, individual ridges lose contact with the rubber.
// Use the same gesture for the second invitation, in the closer framing.
inline void release(Mix&m,Random&r,double at,double length,double v,double pan){
    double wood=r.between(206.,270.);
    Mode touch(wood,.005,.16),skin(wood*2.31,.0041,.085);
    Low air(1460.);
    double next=0,w=0;
    m.source(m.picture.at(at),m.picture.span(length),pan,.0039*v,Bus::Studio,.16,[&](double time){
        double t=time*114./m.picture.duration,u=t/length;
        if(t>=next){
            next=t+r.between(.002,.012)*(1.4-u);
            w=r.between(-1.,1.);
            touch.x+=.20*w;skin.x+=.095*r.noise();
        }
        return air(touch()+skin())*window(t,length,.011,.036)*(.7+.3*sin(pi*u));
    });
}
}
