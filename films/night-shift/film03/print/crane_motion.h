#pragma once
#include "atelier.h"

// SECOND IMPRESSION  |  character animation in paper coordinates
// Frames are fractional, local to the shot. No simulation or accumulated state.
namespace cranes {
using Mark = edition::wood::Pt;
namespace relief {
using namespace edition::wood;
inline Pt unitAngle(double a) { return {std::cos(a),std::sin(a)}; }
inline Pt turn(Pt p, double a) { auto z=unitAngle(a); return {p.x*z.x-p.y*z.y,p.x*z.y+p.y*z.x}; }
inline Pt bez(Pt a,Pt b,Pt c,Pt d,double t){double u=1-t;return a*(u*u*u)+b*(3*t*u*u)+c*(3*t*t*u)+d*(t*t*t);}
inline Pt quad(Pt a,Pt b,Pt c,double t){return lerp(lerp(a,b,t),lerp(b,c,t),t);}
struct Pose {
    int id=0;
    Pt body={630,620};
    double dir=-1,size=1,angle=0;
    // Local film negative always has the bird looking to screen right.
    Pt head={130,-342}, neck={87,-228}, tipIn={99,-312}, neckIn={135,-108};
    double billAngle=.115, gape=.0, eyes=1, wind=0, ruffle=0;
    double wingOpen=0, beat=0, flight=0, look=1, yaw=0;
    double legsX[2]={-66,14},legsY[2]={920,920};
    double bow=0;
    double toes[2]={0,0}, airborne=0, flex=0, fan=0, call=0;
    void plant(int i,Pt ground,double theta=0){legsX[i]=(ground.x-body.x)/(dir*size);legsY[i]=ground.y;toes[i]=theta;}
    void mount(int i,Pt off,double theta=0){plant(i,world(off),theta+angle);}
    Pt world(Pt p) const { p=turn(p,angle)*size; return body+Pt{p.x*dir,p.y}; }
    Pt local(Pt p) const { p=(p-body)*(1./size); return turn({dir*p.x,p.y},-angle); }
    Pt foot(int n) const {return {body.x+dir*legsX[n]*size,legsY[n]};}
    Pt skull(Pt p)const{return head+turn({p.x*look,p.y},billAngle*(look>=0?1:-1));}
};
inline Pose pose(const char* s,double f,int id);
inline Pt wingEnd(const Pose& p,int n);
} // relief
inline Mark eye(const char*s,double f,int b){auto p=relief::pose(s,f,b);return p.world(p.skull({7,-3}));}
inline Mark bill(const char*s,double f,int b){auto p=relief::pose(s,f,b);return p.world(p.skull({129,4}));}
inline Mark foot(const char*s,double f,int b,int leg){return relief::pose(s,f,b).foot(leg);}
inline Mark wing(const char*s,double f,int b,int side){return relief::wingEnd(relief::pose(s,f,b),side);}
inline Mark body(const char*s,double f,int b){return relief::pose(s,f,b).body;}
}

#include "crane_act.h"
