#pragma once
#include "marks.hpp"

namespace wire::gull {

// Through the updraft outside the corner, across the roof, then a pass
// through the gap, below the morning sun. A C2 curve through survey marks.
// The nonuniform knot intervals are intentional. The velocity is part of
// the gesture. We cross the wire in the air at less than 8 m/s.
struct Mark { double t; V p; };
inline constexpr Mark marks[]{
    {-12,{-78,76,245}},
    {0,{-151,59,156}}, {9,{-148,44,55}}, {18,{-124,34,-35}},
    {25,{-80,24,-95}}, {31,{-26,27,-132}}, {37,{32,24,-141}},
    {43,{85,19,-117}}, {48,{88,18,-70}},
    {53,{49,13,-32}}, {54.5,{36.5,10.5,-23.5}}, {56,{28.3,9.5,-12}},
    {57,{30,9,-3}}, {58,{37,9,1.5}}, {59,{45.5,10,.25}},
    {60.5,{56,14.6,-9.5}}, {62,{64,20.5,-20}},
    {64,{70,27,-35}}, {66,{85,32.5,-41}}, {68,{100,35,-30}},
    {70,{103,33.5,-11}}, {72,{97,28.5,6.5}}, {74,{81.1,22.5,18.5}},
    {76,{59.2,15.7,21.6}}, {77,{49.0,11.6,16.76}}, {78,{41.38,7.89,8.12}},
    {78.62,{37.08,5.81,4.15}}, {79.26,{32.62,4.39,2.73}},
    {80.05,{27.54,3.81,3.58}}, {80.92,{21.1,3.68,4.2}},
    {81.80,{14.15,3.64,4.19}}, {82.60,{7.74,3.88,4.63}},
    {83.62,{-.32,5.86,7.91}}, {84.92,{-7.95,9.9,17.42}},
    {87,{-16,15,35}}, {90,{-40,18,58}}, {94,{-78,24,76}},
    {101,{-109,33,135}}, {108,{-60,37,173}},
    {115,{8,38,148}},{121,{65,31,119}}, {125,{87,26,85}},
    {128,{86,20,58}}, {131,{66,17,39}}, {133.5,{45,15.8,30.8}},
    {135,{32,14.3,29.8}}, {137,{14.7,12.5,30}},
    {139,{-4,13.6,31.4}},{142,{-33.4,18.2,37.1}},
    {146,{-69,26,58}},{152,{-112,31,105}},{164,{-133,42,210}}
};
struct Air {
    static constexpr int n=sizeof(marks)/sizeof(marks[0]);
    V d2[n]{};
    Air(){
        // Tridiagonal equations for curvature. Natural outer handles.
        double p[n]{};
        for(int i=1;i<n-1;++i){
            auto [ta,a]=marks[i-1];auto [tb,b]=marks[i];auto [tc,c]=marks[i+1];
            double h=tb-ta, k=tc-tb, f=1./(2*(h+k)-h*p[i-1]);
            d2[i]=(((c-b)/k-(b-a)/h)*6-d2[i-1]*h)*f;
            p[i]=k*f;
        }
        for(int i=n-2;i>0;--i)d2[i]-=d2[i+1]*p[i];
    }
    V at(double t,int order=0)const{
        int i=std::clamp(int(std::upper_bound(marks,marks+n,t,
            [](double x,const Mark&m){return x<m.t;})-marks)-1,0,n-2);
        auto [a,u]=marks[i];auto [b,v]=marks[i+1];
        double h=b-a,g=(t-a)/h,r=1-g;
        if(order==2)return mix(d2[i],d2[i+1],g);
        if(order==1)return (v-u)/h+(d2[i]*(1-3*r*r)+d2[i+1]*(3*g*g-1))*(h/6.);
        return mix(u,v,g)+(d2[i]*(r*r*r-r)+d2[i+1]*(g*g*g-g))*(h*h/6.);
    }
};
inline const Air air{};

inline double ease(double a,double b,double t) {
    double u=sat((t-a)/(b-a));
    return u*u*u*(10+u*(6*u-15));
}
inline double pulse(double a,double b,double c,double d,double t){
    return ease(a,b,t)*(1-ease(c,d,t));
}
inline double sq(double a){return a*a;}
inline double bell(double t,double a,double width){return std::exp(-sq((t-a)/width));}

// Each stamp names the first downward crossing at the humerus.
// A burst finishes more softly than it begins, the recovery going out
// into the air until the wings are loaded once again.
struct Flurry { double start,duration,strength; int count; };
inline constexpr Flurry bursts[]{
    {6.3,.406,.83,3}, {18.9,.416,.71,2}, {32.9,.438,.92,3},
    {46.6,.415,.74,2}, {53.28,.413,.78,2}, {56.98,.444,.84,2},
    {59.06,.435,.9,3}, {61.3,.413,.94,4}, {64.39,.452,.83,3},
    {70.2,.435,.64,1}, {76.39,.412,.67,2},
    {81.89,.459,1.0,2}, {83.79,.411,.82,3}, {86.35,.444,.69,2},
    {95.5,.432,.81,3}, {106.1,.446,.88,2}, {119.38,.403,.93,3},
    {128.11,.448,.81,2}, {135.74,.454,.86,2}, {146.6,.441,.72,2}
};
struct Beat {
    double w=0,phase=0;
    explicit Beat(double t){
        for(Flurry a:bursts){
            if(t<a.start-.48||t>a.start+a.duration*a.count+.22)continue;
            double k=(t-a.start)/a.duration;
            w=pulse(-.74,-.095,a.count-.89,a.count-.14,k)*a.strength;
            phase=tau*(k+.025*std::sin(tau*k*.5));
        }
    }
};
inline V shoulder(double t){
    Beat b(t);
    // The sustaining beats send a small vertical impulse through the
    // shoulders. The eyes, separately stabilised, absorb most of it.
    return air.at(t)+Y*(.016*b.w*std::sin(b.phase-.42)
       +.036*std::sin(2.05*(t-80.92))+.016*std::sin(3.69*(t-80.92)));
}

struct Basis {
    V p,f,u,r;
    V operator()(double x,double y,double z)const{return p+x*f+y*u+z*r;}
    V operator()(V a)const{return (*this)(a.x,a.y,a.z);}
    V dir(V a)const{return a.x*f+a.y*u+a.z*r;}
    void bank(double a){
        V U=u;u=u*std::cos(a)+r*std::sin(a);
        r=r*std::cos(a)-U*std::sin(a);
    }
    void pitch(double a){
        V F=f;f=f*std::cos(a)+u*std::sin(a);
        u=u*std::cos(a)-F*std::sin(a);
    }
    void yaw(double a){
        V F=f;f=f*std::cos(a)+r*std::sin(a);
        r=r*std::cos(a)-F*std::sin(a);
    }
};
inline Basis base(V p,V f){
    f=norm(f);
    V r=norm(cross(f,Y));
    return {p,f,cross(r,f),r};
}
struct Actor {
    double t;
    Beat beat;
    Basis spine,skull;
    double bank=0,pitch=0,look=0,cant=0,turn=0,call=0;
    explicit Actor(double T):t(T),beat(t){
        spine=base(shoulder(t),air.at(t,1));
        V pull=(air.at(t+.35,1)-air.at(t-.23,1))/.58+9.81*Y;
        bank=std::atan2(dot(pull,spine.r),dot(pull,spine.u))+
             .031*std::sin(2.4*t-.65)+.012*std::sin(5.42*t+1.22);
        spine.bank(bank);
        pitch=.045+.012*std::sin(2.35*t-.7)+.028*beat.w*std::sin(beat.phase+.42);
        spine.pitch(pitch);
        // The bird notices the walker, then lets the right eye hold him
        // while the body banks through. The left eye is ours to see.
        call=pulse(53.44,53.55,54.08,54.17,t);
        look=.29*pulse(79.88,80.23,81.27,81.78,t)+.71*pulse(80.39,80.689,81.13,81.55,t);
        turn= .028*std::sin(2.12*t)+.052*std::sin(.781*t+.3)
              +.105*pulse(79.42,79.67,80.43,80.88,t)
              -.045*pulse(81.0,81.24,81.44,81.83,t);
        cant=.398*look+.089*pulse(80.52,80.71,81.06,81.36,t)
            +.056*std::sin(.934*t+.07);
        V h=spine(.184+.007*look,.032-.014*look,0)+Y*(-.009*beat.w*std::sin(beat.phase-.42));
        skull=base(h,spine.f);
        skull.yaw(turn);
        skull.pitch(-.084+.124*call-.380*look-.021*std::sin(3.31*t)
                    -.022*beat.w*std::sin(beat.phase+.42));
        skull.bank(bank*.265+cant);
    }
    double search()const{return .91*pulse(80.04,80.31,81.13,81.49,t);}
    V eye(int side)const{
        double q=search();
        return skull(.01372-.000425*q,.010-.00063*q,(.04625+.00013*q)*(side<0?-1:1));
    }
};
}
