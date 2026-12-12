#pragma once
#include "composition.hpp"
#include "cellophane.hpp"
#include "hall.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=13.1;
constexpr double MUSIC_BALANCE_DB=-4.0;
constexpr double WRAPPER_BALANCE_DB=3.0;
constexpr double APPLAUSE_BALANCE_DB=12.0;
struct HighPass{
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*33.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};

// The complete original performance, re-synthesized from source on every run.
// Nothing is sampled from a saved soundtrack. The edit chooses exact samples
// only after every bow, reed, fold and hall reflection has been performed.
inline Track originalPerformance(double duration,bool revised=true){
    Mix m(duration);
        compose(m);wrapper(m);if(!revised)applause(m);
        // All original gestures are synthesized first, preserving the random
        // performance of every later fold. Only the obsolete glove lift is
        // removed; the new followspot introduces the still-held sweet.
        if(revised){int a=samples(m.picture.at(32.)),b=samples(m.picture.at(36.));
            std::fill(m.studio.begin()+a,m.studio.begin()+b,Stereo{});
            std::fill(m.foleySend.begin()+a,m.foleySend.begin()+b,Stereo{});}
        room(m.music,m.musicSend,1.45,.78);
        room(m.studio,m.foleySend,.51,.34);
        room(m.world,m.worldSend,1.72,1.35);
        const double musicDelay[]={.027,.059,.103},musicAmount[]={.50,.35,.20};
        const double hallDelay[]={.031,.057,.089},hallAmount[]={.50,.35,.22};
        for(int e=0;e<3;e++){
            Low ml(4800.-e*570.),mr(4600.-e*530.),hl(3900.-e*450.),hr(3700.-e*410.);
            int md=samples(musicDelay[e]),hd=samples(hallDelay[e]);
            for(int i=0;i<m.n;i++){
                if(i>=md){const auto&s=m.musicSend[i-md];m.music[i].add(ml(s.r)*musicAmount[e],mr(s.l)*musicAmount[e]);}
                if(i>=hd){const auto&s=m.worldSend[i-hd];m.world[i].add(hl(s.r)*hallAmount[e],hr(s.l)*hallAmount[e]);}
            }
        }
        HighPass left,right;
        for(int i=0;i<m.n;i++){
            double t=i*dt,x=t*72./duration;
            double music=gain(MUSIC_BALANCE_DB)*(1.-rise(5.996,6.,x)+rise(13.996,14.,x))
                *(1.-rise(16.496,16.5,x)+rise(45.996,46.,x))
                *(1.-rise(53.328,53.333333333,x)+rise(53.997,54.,x));
            music*=gain(-1.8*(rise(45.98,46.,x)-rise(53.98,54.,x)));
            double hall=gain(APPLAUSE_BALANCE_DB)*(.45+.55*rise(56.30,57.25,x))*(1.-rise(60.70,61.,x));
            // The box remains close to our ear: when the orchestra joins,
            // cellophane is the soloist, not a buried percussion effect.
            double solo=4.5*(rise(14.47,14.51,x)-rise(16.47,16.50,x))
                       +6.0*(rise(45.97,46.,x)-rise(52.88,53.08,x));
            double foil=gain(WRAPPER_BALANCE_DB+solo)*(1.-rise(67.996,68.,x)+rise(70.246,70.25,x));
            double print=gain(PRINT_GAIN_DB)*smooth(t/.003)*smooth((duration-t)/.006);
            auto&s=m.studio[i];s.l=float(left(foil*s.l+music*m.music[i].l+hall*m.world[i].l)*print);s.r=float(right(foil*s.r+music*m.music[i].r+hall*m.world[i].r)*print);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
        }
    return std::move(m.studio);
}
