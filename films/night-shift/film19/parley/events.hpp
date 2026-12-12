#pragma once
#include "actors.hpp"

namespace current {
using namespace court;
struct Wake {
    P p;
    double birth,strength,scale,drive=0;
    int side=RED,kind=0,seed=1;
    double age(double t)const{return t-birth;}
    double span(double t)const{
        double u=max(0.,age(t));
        return (kind==1?6.:19.)*scale+(153.*u+44.*(1.-exp(-3.*u)))*sqrt(scale);
    }
};
inline std::vector<Wake> records(const View& v,const Pair& pair){
    std::vector<Wake> q;
    double t=v.t;
    auto admit=[&](P p,double launch,double power,double scale,int side,int kind,double push,int seed){
        if(t<launch-.005||t-launch>3.91||power<.017)return;
        if(!v.sees(p,795.*sqrt(scale)))return;
        q.push_back({p,launch,power,scale,push,side,kind,seed});
    };
    auto record=[&](const Pose& g){
        if((g.calf&&t<117.)||(!g.calf&&(t<48.19||(t>65.12&&(t<93.49||t>97.39)))))return;
        double sc=g.scale;
        for(int foot=0;foot<4;foot++){
            giants::Print stamp=g.gait[foot];
            for(int j=0;j<6;j++){
                if(stamp.down>t+.01||stamp.down<t-3.88)break;
                double when=stamp.down;auto previous=when-.004;
                auto print=[&](double s){
                    return g.calf?giants::youngStep(s,g.side,foot,sc):giants::footfall(s,g.side,foot,sc);
                };
                auto landing=print(when+.002);
                if(!g.calf&&when<giants::entry(g.side)-.001)break;
                double stride=abs(landing.pad.x-print(stamp.down-.426).pad.x)/sc;
                double power=step(.08,3.2,max(bed(landing.pad.x),bed(landing.pad.x+g.side*33.)))*(g.calf?.68+step(1.,62.,stride)*.27:1.);
                if(g.calf)power*=step(1.,15.,stride);
                if(when>93.4&&when<94.)power*=.441;
                P p{landing.pad.x,(foot&1?-6.5:3.5)*sc};
                admit(p,when,power,sc,g.side,0,sat(stride/92.),int(when*243.)*11+foot*413);
                stamp=print(previous);
                if(stamp.down>previous)break;
            }
        }
    };
    record(pair.red);record(pair.blue);
    if(v.shot==Shot::old&&t>=102.0&&t<106.){
        admit({1.7,1.},102.,.86,.93,RED,1,0.,622189);
    }
    if(!v.calf&&t>58.2&&t<65.){
       for(int side:{1,-1}){
          double stop=giants::arrest(side);
          admit({(side==1?-305.:356.),6},stop-.05,1.327,1.,side,2,1.,side>0?21431:52170);
       }
    }
    if(t>95.){
        for(auto g:{&pair.red,&pair.blue}){
            int side=g->side;
            double sip=v.calf?(side==1?120.16:124.85):(side==1?146.25:156.03);
            if(t>=sip-.3&&t<sip+5.76)for(int k=0;k<4;k++){
                double tap=sip-.24+k*(v.calf?.266:.441);
                P tip=giants::pose(tap,side,v.calf).tip;
                admit({tip.x,2.},tap,.308-.047*k,g->scale*.65,side,1,.01,k+42221);
            }
        }
        if(!v.calf){
            if(t>=169.71&&t<173.642){
                auto root=crowns::feather(169.72).root;
                admit(root,169.72,.16,.121,RED,1,0,5334);
            }
            int note=0;
            for(const auto& g:giants::game){
                double land=std::array<double,3>{171.44,196.33,197.83}[note];
                double x=std::array<double,3>{128.,-180.,164.}[note];
                if(note!=0&&t+1.e-5>land&&t<land+4.61){
                    admit({x,.7},land,.743,.97,g.side,1,0,71811+note*6331);
                    admit({x-19.*g.side,1.041},land+.258,.49,.818,g.side,1,0,42307+note*10291);
                }
                if(t>g.sip-.3&&t<g.sip+3.5){
                    P tip=giants::pose(g.sip,g.side).tip;
                    admit({tip.x,1.51},g.sip,.441,.631,g.side,1,0,9161+note*2711);
                }
                ++note;
            }
        }
    }
    return q;
}
}
