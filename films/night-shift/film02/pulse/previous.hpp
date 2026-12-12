#pragma once
// The approved 97-second edition is synthesized on its original clocks.
// Its seven source dependencies are copied verbatim, with no runtime assets.
#define main automatic_first_edition_main
#include "previous/original/render.cpp"
#undef main
#include "previous/finale.hpp"

inline Track firstEditionPrint(){
    constexpr int seconds=78;
    Mix m(seconds);
    if(m.stem=="clock")return std::move(m.effects);
    music(m);acousticRoom(m);effects(m);HighPass left,right;
    for(int i=0;i<m.n;i++){
        const double t=i*dt,x=t*78./seconds;
        const double halt=1.-rise(5.98,6.10,x)+rise(16.98,17.22,x);
        const double sensor=1.-rise(19.94,20.15,x)+rise(27.08,27.30,x);
        const double perfect=1.-rise(33.17,33.65,x)+rise(61.25,61.46,x);
        const double lift=1.-rise(67.25,67.72,x)+rise(74.97,75.,x);
        const double score=halt*sensor*perfect*lift;
        const double print=gain(PRINT_GAIN_DB)*smooth(t/.009)*smooth((seconds-t)/.23);
        auto &s=m.effects[i];
        s.l=float(left(s.l+score*m.music[i].l)*print);
        s.r=float(right(s.r+score*m.music[i].r)*print);
    }
    return std::move(m.effects);
}

inline Track previousPrint(){
    Mix m(97.);
    auto original=firstEditionPrint();
    epilogueMusic(m);EpilogueFoley f(m);f.perform();acousticRoom(m);
    HighPass left,right;
    for(int i=0;i<m.n;i++){
        const double t=i*dt;
        const double score=1.-rise(88.58,88.96,t);
        auto &s=m.effects[i];
        s.l=float(left(s.l+score*m.music[i].l)*gain(PRINT_GAIN_DB));
        s.r=float(right(s.r+score*m.music[i].r)*gain(PRINT_GAIN_DB));
        if(i<samples(75.))s=original[i];
        if(i>=samples(94.))s=original[i-samples(19.)];
    }
    return std::move(m.effects);
}
