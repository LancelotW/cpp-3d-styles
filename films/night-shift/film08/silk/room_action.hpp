#pragma once
#include "audio.hpp"
#include "cellophane.hpp"
#include "hall.hpp"

// The room participates only when somebody moves. No gag instruments, magic
// sting or substitute melody: the light operator works a real brass shutter
// and yoke, then the box makes its small, careful preparation in the silence.
namespace Reprise {
inline void shutter(Mix&m,double at,double v,double pan,uint64_t seed){
    Random r(seed);Low distance(2900.);Band housing(630.,.72),edge(1770.,.7);
    Mode catch1(217.,.026,.18),catch2(743.,.011,.11),catch3(1780.,.0067,.047);
    m.source(m.picture.at(at),.15,pan,.0102*v,Bus::Music,.39,[&](double t){
        double n=r.noise(),pressure=exp(-t/.0026)+.28*exp(-sq((t-.0123)/.0027));
        return distance((.28*n+.58*housing(n)+.22*edge(n))*pressure+catch1()+catch2()+catch3())*window(t,.15,.0004,.045);
    });
}
inline void yoke(Mix&m,double at,double length,double v){
    Random r(0x666f6c6c6f777370ULL);Low felt(720.),body(135.),strain(31.);
    Band collar(263.,.9),guide(579.,.87),bearing(1170.,1.2);
    m.source(m.picture.at(at),length,-.43,.0074*v,Bus::Music,.32,[&](double t){
        double u=t/length,n=r.noise(),motion=6*u*(1-u);
        double irregular=clamp(.64+strain(r.noise())*4.1,.12,1.3);
        double grit=.31*felt(n)-.29*body(n)+.62*collar(n)+.32*guide(n)+.058*bearing(n);
        return grit*motion*irregular*window(t,length,.035,.065);
    });
}
inline void gloveLift(Mix&m){
    Random r(803022);Low weave(1510.),bottom(330.),grain(34.);Band seam(940.,.64);
    constexpr double length=1.40;
    m.source(m.picture.at(22.291666667),length,-.025,.00147,Bus::Studio,.035,[&](double t){
        double n=r.noise(),cloth=weave(n),lo=bottom(cloth);
        double lift=.42*exp(-sq((t-.20)/.11))+.85*exp(-sq((t-.67)/.25))+.26*exp(-sq((t-1.12)/.105));
        double irregular=clamp(.64+grain(r.noise())*2.1,.20,1.10);
        return (cloth-.78*lo+.29*seam(n))*lift*irregular*window(t,length,.035,.09);
    });
}
inline void coat(Mix&m,double at,double length,double v,double pan,uint64_t seed){
    Random r(seed);Low cloth(1700.),bottom(220.);Band lapel(620.,.67);
    m.source(m.picture.at(at),length,pan,.0032*v,Bus::Studio,.13,[&](double t){
        double u=t/length,n=r.noise(),motion=sin(pi*u)*(.64+.36*sq(wave(3.1*u+.23)));
        double a=cloth(n);return (a-.82*bottom(a)+.34*lapel(n))*motion*window(t,length,.035,.07);
    });
}
inline void footTurn(Mix&m,double at,double v,double pan,uint64_t seed){
    Random r(seed);Low leather(940.);Band board(318.,.7),rub(1260.,.66);
    Mode heel(139.,.026,.09),grain(383.,.013,.055);
    m.source(m.picture.at(at),.28,pan,.0034*v,Bus::Music,.27,[&](double t){
        double n=r.noise(),motion=exp(-sq((t-.065)/.041))+.19*exp(-sq((t-.158)/.032));
        return (leather(n)*.52+board(n)*.48+rub(n)*.22)*motion*window(t,.28,.012,.09)
               +(heel()+grain())*window(t,.28,.007,.09);
    });
}
inline void roomAction(Mix&m){
    if(!(m.stem.empty()||m.stem=="effects"||m.stem=="mechanics"))return;
    coat(m,14.23,.49,.14,-.26,803001);
    footTurn(m,17.08,.32,-.24,803002);
    coat(m,17.11,.79,.12,-.21,803003);
    footTurn(m,18.08,.20,-.22,803004);
    shutter(m,20.875,1.,-.43,803011);
    yoke(m,20.5+13.37/24.,(31.-13.37)/24.,1.);
    shutter(m,21.791666667,.21,-.38,803012);
    gloveLift(m);
    coat(m,24.43,.71,.075,-.26,803031);
}

inline void audiencePalm(Mix&m,double at,double level,double pan,uint64_t seed,uint64_t seat=0){
    // The same pair of hands keeps a similar size, shape, and position
    // throughout the bow. The angle of contact changes on each stroke.
    Random hands(seat?seat:seed),r(seed^0x51663427ULL);
    double f=hands.between(570.,1230.)*r.between(.91,1.08);
    double hollow=hands.between(.13,.89),near=hands.between(.1,1.);
    double fast=r.between(.0020,.0054),slow=r.between(.011,.022);
    double first=r.between(.0006,.0037),second=first+r.between(.0013,.0053);
    Band hollowAir(f,1.29+hollow),slap(hands.between(1710.,3490.),.83);
    Band fingers(hands.between(3950.,6650.),.95);
    Low skin(6200.+1900.*near),distance(2690.+2890.*near);
    Mode heel(f*.52,.0071,.091),cup(f,.0037,.102+.141*hollow);
    Mode seam(1.94*f,.0021,.066),tip(3.74*f,.0017,.051);
    // Heel of hand, cupped palm, then the fingers, a few milliseconds
    // apart. Only the short edge component reaches the upper gallery.
    m.source(m.picture.at(at),.21,pan,level*1.115,Bus::World,1.31,[&](double t){
        double n=r.noise();
        double smack=.84*exp(-t/fast)+.45*exp(-t/slow);
        double close=.71*exp(-sq((t-first)/.0010))+.55*exp(-sq((t-second)/.0015));
        double brush=.19*exp(-sq((t-.017)/.0059));
        double body=heel()+cup()+seam()+tip();
        double blow=(.36*skin(n)+1.09*hollowAir(n)+.86*slap(n))*(smack+close*.42+brush);
        double last=.56*fingers(n)*(.69*smack+close+brush);
        return distance(body+blow+last)*window(t,.21,.00020,.06);
    });
}
inline void bowApplause(Mix&m){
    if(!m.use("applause"))return;
    Random r(0x7265707269736568ULL);
    // Preserve the tentative first three people. The rest answer her bow,
    // not an invisible cheer track; irregular hands stay spatially fixed.
    audiencePalm(m,44.30,.009,-.32,40001);
    audiencePalm(m,44.41,.007,.26,40002);
    audiencePalm(m,44.64,.009,-.12,40003);
    for(int person=0;person<79;person++){
        double at=person<14?r.between(44.52,45.12):person<56?r.between(44.93,45.59):r.between(45.31,45.88);
        double end=r.between(46.18,46.63),pace=r.between(.32,.55),pan=r.between(-.94,.94),level=r.between(.0027,.0052);int q=0;
        while(at<end){
            double weight=(.79+.21*r.unit())*(1.-.29*rise(46.10,46.66,at));
            audiencePalm(m,at,level*weight,pan,850000+person*181+(q++)*43,850000+person*181);
            at+=pace*r.between(.88,1.12);
        }
    }
    const double left[]={44.30,44.77,45.25,45.72,46.20};
    const double right[]={44.93,45.36,45.83,46.27};
    for(int j=0;j<5;j++)audiencePalm(m,left[j],j==0?.005:.0114,-.49,69000+j*79,69000);
    for(int j=0;j<4;j++)audiencePalm(m,right[j],.0112,.58,69500+j*83,69500);
}

inline Track newRoom(double duration){
    const double scale=duration/Reprise::duration;
    // The old Picture clock is deliberately 72 s so direct cue times above
    // remain new-edit seconds while duration arguments still scale the film.
    Mix m(72.*scale);
    roomAction(m);bowApplause(m);
    room(m.music,m.musicSend,1.23,.60);
    room(m.studio,m.foleySend,.51,.34);
    room(m.world,m.worldSend,1.72,1.35);
    const double delay[]={.031,.057,.089},amount[]={.50,.35,.22};
    for(int e=0;e<3;e++){
        Low l(3900.-450.*e),r(3700.-410.*e);int d=samples(delay[e]);
        for(int i=d;i<m.n;i++){
            const auto&s=m.worldSend[i-d];
            m.world[i].add(l(s.r)*amount[e],r(s.l)*amount[e]);
        }
    }
    Track out(samples(duration));HighPass left,right;
    for(int i=0;i<int(out.size());i++){
        double t=i*dt/scale;
        double hall=gain(APPLAUSE_BALANCE_DB)*(.45+.55*rise(44.30,45.12,t))*(1.-rise(46.69,46.75,t));
        double held=(1.-rise(27.2,27.5,t))+rise(44.296,44.3,t);
        double print=gain(PRINT_GAIN_DB)*smooth(t/.003)*smooth((Reprise::duration-t)/.006)*held;
        out[i].l=float(left(gain(WRAPPER_BALANCE_DB)*m.studio[i].l+m.music[i].l+hall*m.world[i].l)*print);
        out[i].r=float(right(gain(WRAPPER_BALANCE_DB)*m.studio[i].r+m.music[i].r+hall*m.world[i].r)*print);
        // The cut is deliberate. No lingering room modulation follows the
        // ovation into the new bag, and no added foley follows that cut.
        if((t>=27.5&&t<44.3)||t>=46.75)out[i]={};
    }
    return out;
}
}
