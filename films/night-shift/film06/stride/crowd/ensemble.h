#pragma once
#include "accents.h"
#include <vector>

namespace crowd { namespace gallery {

struct Passenger {
    int i,r,group;
    Seed a;
    Exit exit;
};
struct Queues {
    double seconds=-1.;
    int first=0,last=0;
    std::array<std::vector<Passenger>,48> rows;
    void plan(double t,int lo,int hi) {
        if(t==seconds && lo>=first && hi<=last) return;
        seconds=t; first=lo-28; last=hi+28;
        for(auto& line:rows) line.clear();
        for(int r=0;r<48;++r) for(int i=first;i<last;++i) {
            if(!seatThere(i,r)) continue;
            Seed a=key(i,r);
            int group=party(i,r,a);
            if(!group&&!initial(i,r,a)) continue;
            Exit exit=leaving(t,i,r,a,group);
            if(exit.submerge>=1.) continue;
            int depth=std::clamp(int(std::floor(exit.row+.5)),0,47);
            rows[depth].push_back({i,r,group,a,exit});
        }
        for(auto& row:rows) {
            std::sort(row.begin(),row.end(),[](const Passenger& a,const Passenger& b){
                return a.exit.row==b.exit.row?a.i<b.i:a.exit.row<b.exit.row;
            });
        }
    }
};

template<class Project>
inline void renderRow(CGContextRef c,const Project& project,Scene s,double seconds,
                      int row,int minSeat,int maxSeat) {
    if(row<0||row>=48) return;
    if(s==Scene::Leaving) {
        static thread_local Queues house;
        house.plan(seconds,minSeat,maxSeat);
        double dusk=ease(1.+row*.064,3.+row*.064,seconds-9.);
        for(const Passenger& v:house.rows[row]) {
            if(v.exit.seat<minSeat-2||v.exit.seat>maxSeat+2) continue;
            auto mark=project(v.exit.seat,v.exit.row);
            person(c,mark,seconds,s,v.i,v.r,v.a,v.group,v.exit,dusk);
        }
    } else {
        const bool full=s==Scene::Full;
        for(int i=minSeat;i<maxSeat;++i) {
            if(!seatThere(i,row)) continue;
            Seed a=key(i,row);
            int group=party(i,row,a);
            if(!group&&(!full||(!initial(i,row,a)&&!pressBox(i,row)))) continue;
            double step=(!full&&walker(i,row))?promenade(seconds):0.;
            auto mark=project(i+.5+step,row);
            Exit exit{i+.5,double(row),0.,0.,0.,0.,0.};
            person(c,mark,seconds,s,i,row,a,group,exit,full?0.:1.);
        }
        if(!full) {
            for(auto v:banners) if(row==v.row && minSeat<=v.r && maxSeat>v.l)
                banner(c,project,s,seconds,v);
        } else if(row==0) {
            bulbs(c,project,seconds,minSeat,maxSeat);
            railFlash(c,project,seconds);
        }
    }
}

} } // namespace crowd::gallery
