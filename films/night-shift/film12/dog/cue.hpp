#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
namespace dog {
inline constexpr unsigned red=0xf32c1e;
struct P {
    double x=0,y=0;
    P operator+(P a)const{return {x+a.x,y+a.y};}
    P operator-(P a)const{return {x-a.x,y-a.y};}
    P operator*(double u)const{return {x*u,y*u};}
    P operator/(double u)const{return {x/u,y/u};}
    P perp()const{return {-y,x};}
    double len()const{return std::hypot(x,y);}
    P unit()const{return *this/std::max(1.e-12,len());}
};
inline P rotate(P a,double phi){double co=std::cos(phi),si=std::sin(phi);return {co*a.x-si*a.y,si*a.x+co*a.y};}
enum class Style {Oil,Wool,Miniature,Graphic,Block,Shadow};
enum class Move {Gallop,Trot,Walk,Tiptoe,Stand,Sleep,Wake,Rise,Bow,Sniff,Duck,Leap,Land,Swim,Shake,Rear,Turn};
enum class Part {Body,Leg,Paw,Sock,Blaze,Collar,Ear,Eye,Muzzle,Tongue,Tail,Detail};
struct Plate {
    std::vector<P> points;
    unsigned rgb=0;
    double alpha=1,grain=0;
    Part part=Part::Body;
    int id=0;
    bool detail=false;
};
struct Cue {
    double t=0,x=831,y=792,g=288,angle=0,sx=1,sy=1;
    int face=1;
    Move move=Move::Gallop;
    double phase=0,u=0,pitch=0,lift=0,gaze=0,wag=-1,ears=0,mouth=-1,tongue=-1,blink=-1,wet=0,carry=0,glide=0;
    P pad[4]={};
    bool aim=false;
    P target;
    void lookAt(P v){target=v;aim=true;}
    void lookAt(double a,double b){lookAt({a,b});}
    P at(P v)const{return P{x,y}+rotate({v.x*face*g*sx,v.y*g*sy},angle);}
    P local(P v)const{v=rotate(v-P{x,y},-angle);return {v.x/(face*g*sx),v.y/(g*sy)};}
};
inline double stride(Move m){
    return m==Move::Gallop||m==Move::Duck?4.25:m==Move::Walk?1.36:m==Move::Trot?2.12:m==Move::Tiptoe?.88:0.;
}
inline Cue chase(double t){Cue c;c.t=t;c.phase=(t-18.)*2.25;return c;}
inline double matchTime(int i){return i==4?86.:18.+16*i;}
inline Cue match(int i,double dt=0){
    auto c=chase(matchTime(i)+dt);
    if(i==4){c.x=1010;c.y=820;c.g=423;c.face=-1;c.move=Move::Stand;c.carry=c.wet=1.;}
    return c;
}
inline void paint(CGContextRef g,const std::vector<Plate>& list,bool shadow=false){
    CGContextSaveGState(g);
    if(shadow)CGContextBeginPath(g);
    for(auto& s:list){
        if(s.points.size()<3)continue;
        if(!shadow)CGContextSetRGBFillColor(g,((s.rgb>>16)&255)/255.,((s.rgb>>8)&255)/255.,(s.rgb&255)/255.,s.alpha);
        if(!shadow)CGContextBeginPath(g);
        double winding=0;
        if(shadow)for(size_t i=0,j=s.points.size()-1;i<s.points.size();j=i++){
            auto a=s.points[j],b=s.points[i];winding+=a.x*b.y-b.x*a.y;
        }
        CGContextMoveToPoint(g,s.points[0].x,s.points[0].y);
        for(size_t i=1;i<s.points.size();i++){
            auto p=s.points[winding<0?s.points.size()-i:i];
            CGContextAddLineToPoint(g,p.x,p.y);
        }
        CGContextClosePath(g);if(!shadow)CGContextFillPath(g);
    }
    if(shadow)CGContextFillPath(g);
    CGContextRestoreGState(g);
}
}
