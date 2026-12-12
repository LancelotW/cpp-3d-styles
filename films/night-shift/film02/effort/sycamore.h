#pragma once
#include "last_try.h"
// One shred comes off a blocked brush. The second, whole leaf sits in
// the swept corridor until the great effort. Follow it up on the wide
// shot and meet it on the way down in the close shot.
namespace october {
inline V frecklePlace(float t){
    return spline(t,{{57.521,{-.036,.047,3.029}},{57.601,{-.055,.119,2.983}},
            {57.786,{-.114,.361,3.103}},{57.926,{-.045,.4218,3.229}},
            {58.023,{.008,.344,3.138}},{58.163,{.093,.252,3.072}},
            {58.373,{.194,.056,2.98}},{58.487,{.27,.007,2.885}},
            {58.564,{.297,.024,2.878}},{58.662,{.31,.008,2.86}}});
}
inline V redPlace(float t){
    return spline(t,{{61.055,{-.208,.011,2.284}},{61.128,{-.23,.117,2.24}},
       {61.355,{-.427,.675,2.084}},{61.605,{-.306,1.136,2.024}},
       {62.076,{-.478,1.497,2.408}},{62.43,{-.233,1.504,2.61}},
       {62.894,{.041,1.228,2.79}},{63.351,{-.108,1.033,2.627}},
       {63.77,{.265,.832,2.521}},{63.963,{.133,.599,2.628}},
       {64.132,{.053,.456,2.669}},{64.265,{-.104,.286,2.73}},
       {64.389,{-.099,.223,2.692}},{64.516,{.032,.156,2.598}},
       {last_try::land,{.061,.015,2.588}},{64.703,{.091,.049,2.618}},
       {64.789,{.054,.012,2.647}},{64.876,{.049,.016,2.652}},
       {64.921,{.048,.006,2.65}}});
}
inline void lastLeaf(Scene&s,float t){
    if(t<57.21f)return;
    if(t<60.71f){
        float loose=window(t,57.527,57.608,58.444,58.603);
        float u=ease(t,57.521,58.592),yaw=.819f+u*3.28f;
        float pitch=.128f+loose*(.487f+.162f*std::cos(u*15.1f));
        float roll=-.08f-tau*ease(t,57.546,57.944)+.737f*loose*std::sin(u*12.77f);
        float stick=window(t,57.75f,57.899f,57.969f,58.077f);
        yaw=lerp(yaw,3.185f,stick);
        pitch=lerp(pitch,1.241f,stick);
        roll=lerp(roll,-tau+.208f,stick);
        V p=frecklePlace(t); auto i=s.faces.size();
        Blade(s,p,.044f,yaw,pitch,roll,.203f,0xfa6408,4419,2,2).draw();
        shutter(s,i,velocity(t,frecklePlace));
    }
    float r=t-61.055f,air=window(t,61.051f,61.212f,64.619f,64.937f);
    float drift=window(t,63.651f,64.13f,64.594f,64.839f);
    float yaw=-1.84f+9.21f*ease(t,61.055f,64.687f)+.693f*air*std::sin(6.94f*r);
    float pitch=.07f+air*(.246f+.519f*std::sin(9.71f*r))+.445f*drift
              +.217f*bell((t-64.729f)/.062f)-.154f*bell((t-64.855f)/.026f);
    float roll=tau*ease(t,61.106f,61.67f)+air*(.613f*std::sin(8.51f*r)-.37f*std::sin(15.39f*r))
              -.035f+.262f*bell((t-64.624f)/.031f);
    float flex=.252f+.153f*air*std::cos(r*9.23f);
    V p=redPlace(t);auto mark=s.faces.size();
    Blade(s,p,.114f,yaw,pitch,roll,flex,0xe9360a,1837,3,0).draw();
    shutter(s,mark,velocity(t,redPlace));
}
} // october
