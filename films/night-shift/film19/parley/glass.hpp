#pragma once
#include "foretold.hpp"
#include "events.hpp"
#include "impact.hpp"
#include "turn.hpp"
#include "cassia.hpp"
namespace current {
using namespace court;
inline Plate silver;
inline Stroke aperture(P p,double radius,double tilt,double t,double phase=0){
    Stroke h;
    for(int i=0;i<240;i++){
        double a=i*tau/240;
        double r=radius*(1.+.021*sin(11.*a+phase+t*4.33)+.011*sin(16.*a-phase-2.7*t)+.019*cos(5.*a+t));
        h.L(p+P{r*cos(a),tilt*r*sin(a)});
    }
    return h;
}
inline double oldFront(double t){return 425.*step(103.36,105.19,t);}
inline void littleGlass(const Pair& p){
    Place over({0,32./.48-32.},{1./.48,0},{0,-1./.48});
    players(p);
}
inline void sceneInSilver(const View& v,const Pair& pair,bool people,const vector<Wake>& wakes){
    if(v.shot==Shot::tremor){herald::vision(v);return;}
    if(v.shot==Shot::regalia){
        herald::pendant(true,{-137.,138.21},1.414,-1.171,6);
        herald::pendant(false,{-76.,147.18},1.556,1.173,4);
        herald::spike({-77.16,153.61},1.334,1.17,11,sapphire,0x305254,.34);
        herald::spike({-138.,147.74},1.13,-1.319,19,0xa32522,0x305254,.21);
    }
    if(people)muster::mirror(v);
    if(v.bottom()<-7.||v.t<47.9)return;
    if(v.t>=190.){
        littleGlass(Pair(v.t,true));
    }else{
        Place down(P{0,0},P{1,0},P{0,-1});
        if(!wakes.empty())liquid::sprayUnderfoot(v,wakes,true,true);
        play::attack(v,true,true);
        players(pair);
        cassia::flower(v,true);
        if(!wakes.empty())liquid::sprayUnderfoot(v,wakes,false,true);
        play::attack(v,false,true);
    }
    {Place down(P{0,0},P{1,0},P{0,-1});trifle::answer(v,true);}
    if(v.t>168.41&&v.t<170.66){
        double u=step(169.72,170.63,v.t);
        Place quill(P{0.,230.-85.*u},P{1.,.0},P{.0,-1.+.744*u});
        Opacity pale(.479*(1.-u));
        crowns::plume(v.t);
    }
    // A ripple runs away from the joined trunks. Only the part of the
    // reflection inside it has remembered the elephants as they were.
    if(v.shot==Shot::old&&v.t>103.36){
        Stroke shape=aperture({2,151},oldFront(v.t),.648,v.t);
        Clip cut(shape);
        rect(v.left()-3,v.top()-3,v.span+6,v.height()+6,0);
        littleGlass(Pair(v.t,true));
    }
}
struct Bend {
    float x,y,m,h;
    Bend operator-(const Bend& q)const{return {x-q.x,y-q.y,m-q.m,h-q.h};}
    Bend operator+(const Bend& q)const{return {x+q.x,y+q.y,m+q.m,h+q.h};}
    Bend operator*(float k)const{return {x*k,y*k,m*k,h*k};}
    void operator+=(const Bend& q){x+=q.x;y+=q.y;m+=q.m;h+=q.h;}
};
struct Swell {
    float x,y,r,width,k,lower,upper;
};
struct Glass {
    const View& v;
    vector<Swell> events;
    double t,unit,clock,tilt,memory,sun,scale;
    bool heraldry,close,people;
    int start=-1,finish=-1;
    Glass(const View& view,const vector<Wake>& q,bool other):v(view){
        t=v.t;clock=t;people=other;
        unit=v.span/page.w;
        heraldry=v.shot==Shot::tremor;close=v.shot==Shot::regalia;
        tilt=.227+.241*v.pitch;
        memory=step(101.93,103.45,t)*step(107.31,106.27,t);
        sun=step(182.,201.,t);
        scale=v.calf?.51:1.;
        for(const auto& w:q){
           float a=w.age(t),r=w.span(t),k=w.scale;
           float f=float(w.strength*5.2*step(3.1,.05,a)*step(.0,.158,a)*sqrt(k));
           if(f<.014f)continue;
           float size=18.f*sqrt(k);
           float d=(r+size*6.f)*tilt;
           events.push_back({float(w.p.x),float(w.p.y),r,size,f,float(w.p.y)-d,float(w.p.y)+d});
        }
    }
    Bend dip(double x,double y)const{
        double dx,dy,k,c;
        if(heraldry){
            double s=t-.026*(y-73.)-.009*x;
            double tension=.031+.25*step(.73,2.11,s)+.63*step(2.36,5.37,s);
            double drum=sin(10.33*s-.31*sin(.78*s));
            double low=sin(1.56*y+.05*x+1.81*t+.71*sin(.41*x-.57*t));
            double ripple=sin(4.851*y+.24*x-3.82*t+.439*sin(1.03*x+.34*t));
            double edge=sin(15.05*y+.19*x+4.803*t+.64*sin(2.07*x+1.52*t));
            double high=press.n(x*1.44-.81*t,y*13.42-1.9*t);
            double surge=tension*(.52+.56*sq(.5+.5*drum));
            double shake=sin((y-75)*2.841+.133*x+5.78*s+.437*sin(.77*x+.187*t))*drum;
            dx=.072*low+.029*ripple+.017*edge+.021*high+surge*(.364*low+.474*ripple+.71*shake+.303*edge+.23*high);
            dy=.066*low+.014*edge+.027*high+surge*(.296*low+.252*ripple+.077*high);
            c=.017+.041*low+.061*edge+.049*high+.057*surge;
            k=.542+.046*low+.06*ripple+.084*high+.061*edge;
            k-=.18*step(74.,65.,y);
            k+=.13*step(64.,82.,y);
            k*=1.-.32*wavelet((x+1.7)/5.)*wavelet((y-74.)/3.6);
        }else if(close){
            double a=sin(.654*y-.129*x+1.41*t+.64*sin(.392*x-.71*t));
            double b=sin(1.733*y+.061*x-.989*t+.938*sin(.121*x+.17*t));
            double d=sin(3.91*y+.28*x+1.32*t+.76*sin(.616*x+.241*t));
            double e=press.n(.71*x-.43*t,6.122*y-.88*t);
            dx=.93*a+1.217*b+.511*d+.178*e;
            dy=.448*a+.32*b+.32*d+.078*e;
            k=(.455+.082*a+.148*b+.147*e+.087*d)*(1.-sunband(x,y,t)*.61);
            k*=1.-.74*step(205.93,209.07,t)*step(.12,.717,sunband(x,y,t));
            c=.027+.07*d+.06*e+.017*a;
        }else{
            double up=step(-.6,41.*scale,abs(y));
            double speed=.71+.11*v.calf;
            double a=sin(.049*y+.003*x+speed*t+.65*sin(.016*x+.24*t));
            double b=sin(.153*y-.024*x-1.65*t+.58*sin(.053*x+.033*y-.354*t));
            double d=sin(.526*y+.037*x+2.167*t+sin(.126*x+.735*t));
            double e=press.n(.027*x-.34*t,.292*y-.83*t);
            double f=press.n(.108*x+.46*t,.719*y-1.2*t);
            double depth=up*(.26+.796*step(1.,221.*scale,abs(y)))*scale;
            double storm=0,shards=0;
            for(const auto& h:events){
                if(y<h.lower||y>h.upper)continue;
                float u=x-h.x,w=(y-h.y)/tilt;
                float radius=sqrtf(u*u+w*w);
                float z=(radius-h.r)/h.width;
                if(abs(z)<5.75){
                    float q=h.k/(1+z*z);
                    storm+=q*sinf(3.86f*z+.812f);
                    shards+=q*cosf(z*4.22f);
                }
            }
            dx=depth*(4.82*a+2.52*b+1.83*d+1.96*e+1.54*f)+storm*(.96+.454*d);
            dy=depth*(1.47*a+.94*b+.57*d+.816*e+.707*f)+.41*shards;
            double post=between(t,189.,194.,202.1,204.);
            k=.597+.048*a+.066*b+.071*d+.124*f+.053*e+.10*post;
            k*=1.-.26*step(224.,611.,abs(y));
            if(!people)k*=step(-.4,4.1*scale,y);
            c=.009+.043*d+.031*e+.047*f+.0153*shards;
            if(t>197.37&&t<202.){
                double loose=step(197.37,198.88,t)*step(87.,6.,y)*step(788.,574.,abs(x));
                double wobble=sin(.462*y+.018*x+1.98*t)+.52*sin(.161*y-.041*x-2.38*t);
                dx+=loose*(8.03*wobble+3.716*b+2.47*f);
                dy+=loose*(3.37*d+1.16*f);
                k*=1.-loose*(.821-.119*wobble);
                c+=loose*.139;
            }
            if(memory>0){
                double z=sqrt(sq(x-2.)+sq((y-151.)*1.52));
                double front=oldFront(t);
                double pulse=.29+.773*wavelet((z-91.-73.*(t-103.))/79.);
                double amp=memory*(9.05*pulse+13.24*wavelet((z-front)/17.));
                double phase=z*.137-(t-102.)*11.23;
                dx+=amp*(sin(phase)*.79+.209*b+.127*e);
                dy+=amp*(cos(phase)+.264*d+.247*f);
                c+=.261*memory*wavelet((z-front-1.02)/7.856);
                k+=.11*memory;
            }
        }
        P p=silver.brush({x+dx,y+dy});
        return {float(p.x),float(p.y),float(256.*sat(k)),float(256.*max(0.,min(.57,1.243*c-.032)))};
    }
    void expose(){
        double y0=v.waterY(6400.);
        if(!people)y0=max(y0,-2.);
        int a=max(0,int((y0-v.top())/unit));
        int b=min(page.h,int((v.waterY(-4500)-v.top())/unit)+1);
        if(a>=b)return;
        const int stride=page.ss*(heraldry||close?3:5),stepY=page.ss*(heraldry||close?1:2);
        int count=(page.w+stride-1)/stride;
        vector<Bend> head(count+1),tail(count+1);
        auto row=[&](vector<Bend>& path,int j){
            double y=v.top()+(j+.5)*unit;
            Range r(v,y);double scale=1./max(1.,r.k);
            for(int i=0;i<=count;i++){
                double x=v.left()+(i*stride+.5)*unit;
                auto& p=path[i];
                if(x<r.west-2*stride*unit||x>r.east+2*stride*unit){p={};continue;}
                p=dip(x,y);p.m*=step(.0,29.,r.off(x))*r.flow;
            }
        };
        row(head,a);
        const int SW=silver.table.w,SH=silver.table.h;
        auto source=silver.table.raster.data();
        const auto white=close?0x9eeed79a:0xb5c5e4cd;
        for(int band=a;band<b;band+=stepY){
            row(tail,band+stepY);
            for(int j=band;j<min(band+stepY,b);j++){
                float f=(j-band)/float(stepY);
                auto out=page.raster.data()+j*page.w;
                Bend L=head[0]+(tail[0]-head[0])*f;
                for(int i=0;i<count;++i){
                    int first=i*stride,limit=min(page.w,first+stride);
                    Bend R=head[i+1]+(tail[i+1]-head[i+1])*f;
                    if(L.m+R.m>.77f){
                        Bend v=L;auto d=(R-L)*(1.f/stride);
                        for(int k=first;k<limit;k++){
                            int x=int(v.x),y=int(v.y);
                            C c=0;
                            if(unsigned(x)<unsigned(SW)&&unsigned(y)<unsigned(SH))c=source[y*SW+x];
                            if(c&&v.m>.43f){
                                auto reflected=over(out[k],c,std::clamp(int(v.m+.5f),0,256));
                                if(v.h>1.f)reflected=over(reflected,white,int(v.h));
                                out[k]=reflected;
                            }
                            v+=d;
                        }
                    }
                    L=R;
                }
            }
            tail.swap(head);
        }
    }
};
inline void reflect(const View& v,const Pair& pair,const vector<Wake>& wakes){
    bool book=v.shot==Shot::tremor||v.shot==Shot::regalia;
    bool crowds=!v.calf&&!book&&v.t>=22.&&v.t<202.&&(v.right()>1180.||v.left()<-1180.);
    if(v.bottom()<=v.waterY(6400.)||v.top()>=v.waterY(-4500.))return;
    if(!book&&!crowds&&(v.bottom()<-1.||v.t<47.9))return;
    if(!book&&!crowds&&v.t<190.){
        if(!v.sees({pair.red.shoulder.x,-pair.red.shoulder.y},561*pair.red.scale)
           &&!v.sees({pair.blue.shoulder.x,-pair.blue.shoulder.y},561*pair.blue.scale))return;
    }
    View overscan=v;
    overscan.span*=book?1.34:1.16;
    {
        Plate::Session sheet(silver,overscan,min(page.ss,book?3:2));
        sceneInSilver(overscan,pair,crowds,wakes);
    }
    Glass g(v,wakes,crowds);g.expose();
}
}
