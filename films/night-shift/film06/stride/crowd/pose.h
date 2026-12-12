#pragma once
#include "score.h"

namespace crowd { namespace gallery {

struct Arm {
    V shoulder, elbow, wrist, knuckles;
};
struct Pose {
    V hip, collar, skull;
    V root[2], knee[2], ankle[2];
    Arm arm[2];
    double width, sex, coat, skirt, length;
    bool child, longhair;
    int style;
};

inline double stature(Seed a,int i,int r) {
    if(i==20&&r==3) return 1.05;
    return (.894+rand(a,5)*.165)*((a%19)==7?.75:1.);
}
inline Pose body(Seed a, int i, int r, const Motion& m) {
    Pose p={};
    p.sex=(a&1);
    p.child=(a%19)==7;
    p.skirt=(p.sex && rand(a,50)<.73);
    p.coat=(!p.child && rand(a,33)<.26);
    p.style=(a>>2)%8;
    p.longhair=p.sex&&p.style<4;
    if(i==20&&r==3) { p.sex=0; p.skirt=0; p.child=false; p.coat=1; p.style=2; }
    if(i==21&&r==3) { p.style=3; p.child=false; }

    double sway=m.swing*(.23+m.energy*1.7), lean=m.lean;
    double stride=m.walk*m.step;
    double center=(rand(a,56)-.5)*(3.+2.6*m.rise)+m.side*stride*.74;
    double lift=m.bounce*1.36, sit=1.-m.rise;
    const double hips=lerp(24.9,50.1,m.rise)+lift-lean*1.6;
    p.width=(.897+.27*rand(a,6))*(1.-.097*p.sex+.09*p.coat+.09*p.child);
    p.length=(p.child?.93:1.)*(.97+.06*rand(a,39));
    p.hip={center,hips};
    const double tilt=(2.65+2.4*m.rise)*(rand(a,15)-.5)+lean*3.7+m.walk*(.76*m.step+6.49*m.side)+sway;
    p.collar={p.hip.x+tilt,p.hip.y+(30.9-lean*4.3-.6*sit)*p.length+
              .21*m.nod+.61*m.energy*std::abs(m.swing)};
    p.skull={p.collar.x+1.65*lean+.6*tilt+.8*sit+.37*m.swing,
             p.collar.y+10.92+.53*m.nod-.85*lean+.64*m.energy};
    for (int j=0;j<2;++j) {
        double s=j?1.:-1.;
        double sideStep=stride*s;
        p.root[j]=p.hip+V{s*4.15,-.6};
        double baseFoot=s*(4.31+rand(a,91+j)*6.21)+.6*(1.-m.rise)*s;
        p.ankle[j]={baseFoot+sideStep*(5.5+5.75*std::abs(m.side)),3.12+std::max(0.,s*m.walk*std::cos(m.phase+2.76*stride))*3.55};
        p.knee[j]={s*(5.4+rand(a,93+j)*2.86)+sideStep*8.2+sit*(1.3+1.65*s)+p.hip.x*.5,
                   lerp(26.8+rand(a,60+j)*2.,26.55,m.rise)+.37*lift+lean*.53+m.walk*(2.-2.1*s*m.step)};
        Arm& u=p.arm[j];
        double widen=p.width*(9.47+.37*m.energy);
        u.shoulder=p.collar+V{s*widen,-1.82+(.72*m.swing+m.energy*.85)*s};
        V hanging=lerp(p.knee[j]+V{-s*1.58,3.1},p.hip+V{s*12.8,.24},m.rise);
        V elbow=lerp(p.hip+V{s*(12.05+p.width),11.2},p.hip+V{s*(12.43+p.width),14.35},m.rise);
        V wrist=hanging, fingers={-.91*s,-4.5}, bend=elbow;
        double up=0, other=j==0?.86:1.;
        double angle=rand(a,37);
        double shift=-1.8+3.7*rand(a,34)+m.swing*1.25;
        switch(m.gesture) {
            case Clap: {
                up=(angle<.21?16.7:(angle<.46?4.8:-7.8))-m.shoulder*(angle<.21?11.7:4.7);
                double sep=1.7+7.82*m.open;
                wrist=p.collar+V{shift+s*sep,up+1.13*s+.94*m.swing+.96*m.open};
                double bendUp=lerp(-15.66,-10.4,ease(-8.,4.8,up));
                bendUp=lerp(bendUp,4.5,ease(4.8,16.7,up));
                bend=p.collar+V{s*(13.57+1.34*m.open)+shift*.46,bendUp+1.14*m.open};
                fingers={-s*(.72+1.04*m.open),4.39-.4*m.open};
            } break;
            case Call: {
                wrist=p.skull+V{s*(4.65+1.16*m.open),-5.85-.63*m.swing};
                bend=p.collar+V{s*(14.3+2.64*m.open),-7.95+1.34*m.swing*s};
                fingers={-s*1.25,4.91};
            } break;
            case Hat:
            case Flag:
            case Salute:
            case Throw:
            case Scarves: {
                bool both=m.gesture==Throw||m.gesture==Scarves;
                if(j||both) {
                    double reach=(m.gesture==Scarves?18.9:m.gesture==Flag?11.4:22.7)-m.shoulder*4.5;
                    double spread=m.gesture==Scarves?16.:m.gesture==Hat?12.8:16.7;
                    double beat=3.74*m.swing*other;
                    wrist=p.collar+V{s*spread+(both?beat:s*beat),reach+2.7*m.nod*s+2.62*m.open};
                    bend=p.collar+V{s*(15.7+3.4*m.nod)+.45*beat,(reach>14.?9.1:1.4)+2.19*m.open};
                    fingers={s*(1.62+.93*m.nod),4.27};
                } else {
                    wrist=p.hip+V{-7.8,12.76+2.*m.nod};
                    bend=p.hip+V{-15.,10.67};
                    fingers={3.44,2.51};
                }
            } break;
            case Camera: {
                wrist=p.skull+V{s*6.84,-3.8};
                bend=p.collar+V{s*16.46,-4.1+.4*m.nod};
                fingers={-s*1.68,4.76};
            } break;
            case Book: {
                wrist=p.hip+V{6.54*s,14.35+1.96*m.swing};
                bend=p.hip+V{14.63*s,11.24};
                fingers={-s*1.94,3.94};
            } break;
            case Cloth: {
                wrist=p.hip+V{9.7*s,11.09+8.51*m.energy+1.27*m.swing};
                bend=p.hip+V{14.74*s,12.26+.92*m.swing};
                fingers={-s*.79,-3.89};
            } break;
            case Point:
                if(j==((a&128)?1:0)) {
                    wrist=p.collar+V{s*33.14,-8.46+1.8*m.nod};
                    bend=p.collar+V{s*21.46,-4.45};
                    fingers={s*5.71,-1.6};
                }
                break;
            case Gaze:
                if(j && angle<.38) {
                    wrist=p.skull+V{5.,3.89}; bend=p.collar+V{16.46,.35};
                    fingers={-3.94,1.23};
                } else if(angle>.76) {
                    wrist=p.collar+V{-4.6*s,-13.3+2.77*s};
                    bend=p.collar+V{13.3*s,-15.14};
                    fingers={-3.5*s,1.3*s};
                }
                break;
        }
        double intensity=m.reach;
        if(m.gesture==Cloth) intensity=1.;
        else if(m.gesture==Gaze||m.gesture==Book||m.gesture==Camera) intensity=std::max(intensity,m.focus*.92);
        if(m.rear) intensity=0.;
        u.wrist=lerp(hanging,wrist,intensity);
        u.elbow=lerp(elbow,bend,intensity);
        if(m.walk>0.) {
            u.wrist.x-=sideStep*8.3;
            u.wrist.y+=std::abs(stride)*5.3;
            u.elbow.x-=sideStep*4.15;
        }
        u.knuckles=u.wrist+lerp(V{-s*1.13,-4.84},fingers,intensity);
        if(m.gesture==Hat&&j==1) {
            V brim=p.skull+V{5.46,3.79};
            double prepare=m.brim,tip=m.tip;
            V grasp=lerp(hanging,brim+V{1.2,-4.17},prepare);
            u.wrist=lerp(grasp,wrist,tip);
            u.knuckles=lerp(lerp(hanging+V{-1.,-4.4},brim,prepare),wrist+fingers,tip);
            u.elbow=lerp(lerp(elbow,p.collar+V{17.63,1.84},prepare),bend,tip);
        }
    }
    return p;
}

} } // namespace crowd::gallery
