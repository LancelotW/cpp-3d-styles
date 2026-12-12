#pragma once
#include "trades.h"
namespace capua {
// A few dry leaves and wisps of debris are stripped from the treetops
// before the rolling ash reaches them. Every trajectory starts in the
// town, and is then engulfed at its own depth in the atmosphere pass.
inline void slipstream(Stage&g){
    if(g.shot!=SURGE||g.s<75.01f||g.s>79.33f)return;
    const V crowns[]={
        {-81.1f,21.5f,29.4f},{-62.1f,20.9f,32.8f},{-52.6f,15.6f,18.9f},
        {-35.8f,16.28f,23.2f},{-12.3f,22.4f,31.1f},{-20.2f,21.55f,33.8f},
        {12.61f,15.13f,18.2f},{24.4f,15.3f,19.2f},{38.8f,21.3f,26.7f},
        {42.1f,19.611f,27.611f},{63.2f,15.9f,26.1f},{83.9f,16.6f,30.5f}};
    int id=0;
    for(V at:crowns){
        for(int i=0;i<103;i++){
            RNG r(key(i,++id,71319));
            V from=at+V(r(-3.3f,3.11f),r(-1.36f,1.092f),r(-1.81f,2.221f));
            float t=g.s-arrival(from)+r(.054f,.428f);
            if(t<0||t>1.02f)continue;
            V gust=V(r(-20.77f,7.23f),r(1.117f,15.689f),r(-31.f,-14.82f));
            float k=t-.085f*(1-expf(-t*11.765f));
            V p=from+gust*k-Y*sq(t)*4.88f;
            float a=r(0,TAU)+t*r(-16.9f,24.723f);
            float b=r(0,TAU)+t*r(5.272f,19.921f);
            float span=(.037f+.139f*q4(r()))*ss(0,.065f,t)*ss(1.01f,.84f,t);
            V w=horizon(a),n=horizon(a+.5f*PI);
            V v=(Y*cosf(b)+n*sinf(b))*span*r(.131f,.431f);
            float fade=r(.057f,.216f);
            M m(V(fade,fade*.85f,fade*.61f),STRAW,id);
            g.tri(p-w*span,p+w*span,p+v,m);
            if(span>.113f)g.tri(p-w*span,p+w*span,p-v*.81f+Y*.023f,m);
        }
    }
}
}
