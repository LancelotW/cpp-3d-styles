#pragma once
#include "proof.hpp"
#include "giants/giants.hpp"
#include "crowns/crowns.hpp"
#include "shore/shore.hpp"
#include "muster/muster.hpp"
#include "wing/wing.hpp"
#include "lenses.hpp"

namespace court {
using namespace ford;
using giants::Pose;
struct Pair {
    Pose red,blue;
    Pair(double when,bool young):red(giants::pose(when,RED,young)),blue(giants::pose(when,BLUE,young)){}
    explicit Pair(const View& v):Pair(v.t,v.calf){}
};
inline bool reaches(const Pose& g){
   return visible(g.shoulder+P{-g.side*33.*g.scale,12.*g.scale},535*g.scale);
}
inline void person(const Pose& g){
   if(!reaches(g))return;
   giants::body(g);
   if(g.calf)return;
   giants::furniture(g);
   crowns::riders(g);
   giants::railings(g);
   crowns::hands(g);
}
inline void players(const Pair& p){
   person(p.blue);person(p.red);
   if(reaches(p.red)||reaches(p.blue))giants::weave(p.red,p.blue);
}

// A glass underneath the painting. The overscan is drawn from exactly
// this instant's moving linework, with a new view when refracting a detail.
struct Plate {
    Ground table{};
    View copy;
    Brush brush;
    struct Session {
        Plate& piece;
        View oldView;
        Brush oldBrush;
        Session(Plate& p,const View& v,int ss,C ground=0):piece(p),oldView(cam),oldBrush(br){
            int W=page.W,H=page.H;
            std::swap(page,p.table);
            begin(v,W,H,ss,ground);p.copy=v;p.brush=br;
        }
        ~Session(){
            std::swap(page,piece.table);br=oldBrush;cam=oldView;timeL=cam.t;
        }
        Session(const Session&)=delete;
    };
    C at(int x,int y) const {
       if(unsigned(x)>=unsigned(table.w)||unsigned(y)>=unsigned(table.h))return 0;
       return table.raster[y*table.w+x];
    }
};
}
