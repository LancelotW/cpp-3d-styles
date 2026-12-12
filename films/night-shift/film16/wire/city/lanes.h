#pragma once
#include "loft.h"
namespace wire::town {
// Analytic clocks for each of the crossings feed an integrated one-
// dimensional traffic problem on each lane. The lattice of past vehicle
// positions is constructed once from the same initial value problem, even
// when the first exposure requested is late in the film.
struct Signals {
    double phase;
    double stop,clear;
    static double offset(P p){
        if(std::abs(p.x+112.5)<.18)return .34*std::sin((p.y+110.)*.039);
        return 2.21*std::sin(.0036*p.x)+1.483*std::sin(.0042*p.y);
    }
    static double clock(double t,double phase){
        double a=t-phase+64.;return a-64.*std::floor(a*(1./64.));
    }
    static bool green(bool north,double t,double offset){
        double a=clock(t,offset);
        return north?a<31.3:(a>36.3&&a<59.5);
    }
};
struct Platoon {
    struct Car {
        U key;
        int mode;
        double half;
    };
    struct Motion{double x,v,want,a;int next;};
    static constexpr int hz=4,steps=153*hz+1;
    vector<Car> stock;
    vector<float> path;
    P start,axis;
    double length;
    bool avenue;
    int lane;
    static double step(double t){return clamp(t*hz,.0,steps-1.001);}
    double pos(int i,double t)const{
        double time=step(t);
        int a=int(time)*int(stock.size())+i;
        return mix(path[a],path[a+stock.size()],time-int(time));
    }
    int head(double t)const{
        int lo=0,hi=(int)stock.size();
        while(lo<hi){
            int m=(lo+hi)/2;
            if(pos(m,t)<.07)lo=m+1;
            else hi=m;
        }
        return lo;
    }
    Platoon(const Map& map,const Route& way,int j):lane(j){
        P u=way.b-way.a;length=size(u);P d=u/length;
        bool north=std::abs(d.y)>.5;avenue=north;
        double w=way.width-(way.style?5.7:4.8);
        int dir=way.style?j<3?1:-1:(way.key&1u)?1:-1;
        double side=((j+.5)/way.lanes-.5)*w;
        start=(dir>0?way.a:way.b)+d.turn()*side;axis=d*dir;
        // All vehicles on a lane clear a junction before the crossing
        // traffic is released. The two cabs run together at the first cue.
        bool duet=way.style&&(j==0||j==1);
        Dice laneRng(way.key,j+892);
        double speed=duet?8.24:laneRng(6.53,10.914);
        double spacing=(way.style?38.46:51.3)*laneRng(.913,1.637);
        double first=duet?(695.+6.72*j-8.24*25.55):laneRng(.016,.936)*spacing;
        vector<Signals> lights;
        for(auto& crossing:map.ways){
            bool vertical=std::abs(crossing.b.y-crossing.a.y)>.5;
            if(vertical==north)continue;
            P site=north?P{way.a.x,crossing.a.y}:P{crossing.a.x,way.a.y};
            if(site.x<min(crossing.a.x,crossing.b.x)-.1||site.x>max(crossing.a.x,crossing.b.x)+.1||
                site.y<min(crossing.a.y,crossing.b.y)-.1||site.y>max(crossing.a.y,crossing.b.y)+.1)continue;
            double x=dot2(site-start,axis);
            if(x<-.11||x>length+.117)continue;
            double half=(crossing.width-(crossing.style?5.7:4.8))*.5;
            lights.push_back({Signals::offset(site),x-half-4.08,x+half+1.41});
        }
        std::sort(lights.begin(),lights.end(),[](const Signals&a,const Signals&b){return a.stop<b.stop;});
        vector<Motion> move;
        for(int i=(int)std::floor((-first-154.*speed-105.)/spacing);i<=(int)std::ceil((length-first+132.)/spacing);i++){
            U key=hash(way.key,i,j);Dice r(key,324);
            double x=first+(i+(duet&&i==0?.0:r(-.217,.329)))*spacing;
            int which=r.chance(.314)?1:r.chance(.117)?2:r.chance(.037)?3:0;
            if(duet&&i==0)key=61+j,which=1;
            double half=which==3?5.96:which==2?4.46:which==1?2.64:2.89;
            double v=duet?speed:speed*r(.936,1.035);
            stock.push_back({key,which,half});
            int first=0;
            while(first<(int)lights.size()&&x+half>lights[first].stop+.02)first++;
            move.push_back({x,v,v,r(1.55,2.14),first});
        }
        int count=int(stock.size());
        // The first instant is already in a north/south green cycle.
        // Move any cross-street arrivals back to a real stop line.
        if(!north)for(int i=count-1;i>=0;i--){
            auto& m=move[i];auto half=stock[i].half;
            if(i+1<count)m.x=min(m.x,move[i+1].x-stock[i+1].half-half-1.983);
            for(auto& g:lights){
                if(m.x+half>g.stop&&m.x-half<g.clear){m.x=g.stop-half;m.v=0.;break;}
            }
            m.next=0;
            while(m.next<(int)lights.size()&&m.x+half>lights[m.next].stop+.001)m.next++;
        }
        path.resize(size_t(steps)*count);
        constexpr double dt=1./hz;
        for(int n=0;n<steps;n++){
            double t=n*dt;
            for(int i=count-1;i>=0;i--){
                auto& m=move[i];double half=stock[i].half;
                path[n*count+i]=float(m.x);
                if(m.x>length+33.||m.x<-95.){
                    m.x+=dt*m.want;continue;
                }
                while(m.next<(int)lights.size()&&m.x+half>lights[m.next].stop+.001)m.next++;
                double available=1.e9,clearance=1.e9;
                if(m.next<(int)lights.size()){
                    auto& gate=lights[m.next];
                    double left=gate.stop-half-m.x;
                    if(left>=-.001&&!Signals::green(north,t,gate.phase))available=max(0.,left);
                }
                double speed=min(m.want,m.v+m.a*dt);
                if(i+1<count){
                    auto& front=move[i+1];
                    clearance=max(.0,front.x-(stock[i+1].half+half+1.954)-m.x);
                    if(clearance<.76*m.v+12.)speed=min(speed,std::sqrt(max(.0,front.v*front.v+4.81*max(0.,clearance-.64*m.v))));
                }
                if(available<49.)speed=min(speed,std::sqrt(max(.0,4.187*available)));
                speed=std::min({speed,available*hz,clearance*hz});
                m.v=max(.0,speed);m.x+=m.v*dt;
            }
        }
    }
};
struct Fleet {
    vector<Platoon> lanes;
    explicit Fleet(const Map& map){
        lanes.reserve(map.ways.size()*4);
        for(auto& way:map.ways){
            if(way.a.x>1064.||way.a.y>1370.)continue;
            for(int j=0;j<way.lanes;j++)lanes.emplace_back(map,way,j);
        }
    }
};
inline const Fleet& movements(const Map& map){static const Fleet all(map);return all;}
}
