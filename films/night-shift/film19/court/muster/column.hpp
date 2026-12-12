#pragma once
#include "steel.hpp"
#include "pour.hpp"
#include "../shore/road.hpp"
namespace muster {
using namespace ford;
enum class Layer{behind,ahead,water};
struct Figure {
    Duty m;
    P at; // actual planting point in the painted chart
    double x,k,right,order;
    int detail;
    bool reflected=false;
};
using Company=std::vector<Figure>;
inline bool pass(Layer layer,double z){
    return layer==Layer::water||(z>=0)==(layer==Layer::behind);
}
inline bool mightSee(const View& v,P q,double k,Service job,bool mirror=false){
    double above=(job==Service::colours?458.:job==Service::lance?344.:job==Service::horse||job==Service::naubat?298.:
                  job==Service::shade?334.:job==Service::theHerald?230.:273.)*k;
    double across=(job==Service::colours?336.:job==Service::lance?269.:
                   job==Service::horse||job==Service::naubat?204.:job==Service::theHerald?216.:155.)*k;
    if(mirror)across+=.49*above;
    return q.x+across>=v.left()&&q.x-across<v.right()&&q.y+(mirror?above:25*k)>=v.top()&&q.y-(mirror?18.*k:above)<v.bottom();
}
inline double paceOf(int side,double t,double delay=0.){
    double cap=(side==RED?40.2:41.5)+delay;
    return step(cap,cap-1.83,t);
}
inline void inkFigure(const View& v,const Figure& f){
    P xaxis={f.right*f.k,0},yaxis={0,f.k};
    if(f.reflected)yaxis={-.46*f.m.side*f.k,-f.k};
    if(!f.reflected&&(f.m.id==31||f.m.id==32||f.m.id==11))ford::screenOfDust(v,f.m.id);
    Place stage(f.at,xaxis,yaxis);
    if(f.m.id==33&&v.shot==Shot::signal&&v.take==3&&!f.reflected)clang(musterSteel(v.t),3);
    else if(f.m.job==Service::theHerald)comic(v,f.detail);
    else if(f.m.riding())horseCompany(f.m,v.t,f.detail,f.reflected);
    else levies(f.m,v.t,f.detail,f.reflected);
}
inline void inOrder(const View& v,Company& row) {
    std::sort(row.begin(),row.end(),[](const Figure& a,const Figure& b){
        if(a.order==b.order)return a.m.id<b.m.id;
        return a.order>b.order;
    });
    for(auto& f:row)inkFigure(v,f);
}
// Walk the whole blue procession in distance measured with its own feet.
// d is distance on the map. u counts cm on the road the people experience.
// Turning the altitude into a continuous metric prevents companies from
// sliding through one another as the road recedes into perspective.
struct Waymark{double d,u;};
inline const std::vector<Waymark>& metric(){
    static const auto data=[] {
        std::vector<Waymark> w={{0,0}};
        constexpr double h=4.73;
        for(double d=h;d<shore::roadLength()+20.;d+=h)
            w.push_back({d,w.back().u+h/shore::track::reduce(d-.5*h)});
        return w;
    }();
    return data;
}
inline double chart(double u) {
    if(u<=0.)return u;
    const auto& a=metric();
    auto it=std::lower_bound(a.begin()+1,a.end(),u,[](const Waymark& a,double u){return a.u<u;});
    if(it==a.end())return a.back().d+(u-a.back().u)*shore::track::reduce(a.back().d);
    auto& l=*(it-1);auto& r=*it;
    return mix(l.d,r.d,(u-l.u)/(r.u-l.u));
}
struct Walker {
    Service job;
    int id;
    double rest,lane,wait,height;
};
inline const std::vector<Walker>& highRoad() {
    static const auto data=[] {
        vector<Walker> way;
        int batch=0;
        for(double u=-1034.;u<metric().back().u+132.;batch++){
            Dice die(batch+66134);
            bool riding=batch%7==1||batch%11==5;
            int rows=riding?die.pick(3)+2:die.pick(5)+6,files=riding?4:die.pick(3)+5;
            double bridge=die.f(0,1);
            double pace=riding?die.f(244.,297.):die.f(76.3,93.7);
            const Service base=bridge<.23?Service::bowman:bridge>.64?Service::shield:Service::lance;
            for(int j=0;j<rows;j++) {
                for(int i=0;i<files;i++){
                    int id=100000+batch*200+j*9+i;
                    double lane=mix(-224.,224.,double(i)/(files-1))+die.f(-9.4,9.4);
                    double scatter=die.f(-13.,13.)+sin(2.13*batch+i*.77)*17.34;
                    double wait=die.f(-.07,.034)+.16*(rnd(batch,71)-.5);
                    bool hole=die.p(riding?.066:.083);
                    if(hole&&i!=files/2)continue;
                    Service kind=riding?Service::horse:base;
                    if(riding&&j==0&&i==2&&batch%4==1)kind=Service::naubat;
                    if(!riding){
                        if(die.p(.23))kind=Service(die.pick(3));
                        if(j==0&&i==(batch%3+1))kind=Service::colours;
                        else if(j==1&&i==files-1&&batch%9==2)kind=Service::shade;
                        else if(j<2&&i==files-2&&batch%7==0)kind=Service::sweptHorn;
                        if(j==rows-2&&i==files-3&&batch%3==1)kind=Service::colours;
                    }
                    way.push_back({kind,id,u+scatter,lane,wait,die.f(.935,1.037)});
                }
                u+=pace*die.f(.96,1.04);
            }
            u+=die.f(riding?44.:57.,riding?124.:206.);
        }
        return way;
    }();
    return data;
}
inline void blueApproach(const View& v,Layer layer,Company& row){
    if(layer==Layer::water||v.right()<2940.||v.left()>14600.)return;
    bool near=v.shot==Shot::indigo&&v.take==0;
    double roadEnd=shore::roadLength();
    for(auto& actor:highRoad()){
        double distance=toGo(BLUE,v.t-actor.wait);
        double d=chart(actor.rest+distance);
        if(d>roadEnd)continue;
        if(layer==Layer::ahead&&d>2760.)break;
        if(layer==Layer::behind&&v.right()<5600.&&d>2100.)break;
        if(near&&(d>1400.||d<0.))continue;
        auto sample=shore::post(v,d,actor.lane);
        if(!pass(layer,sample.z))continue;
        double k=sample.scale*actor.height;
        if(!mightSee(v,sample.foot,k,actor.job))continue;
        auto bend=shore::track::sample(d).d;
        // Turn under the gate, where the soldiers disappear into shadow.
        int heading=bend.x>=0.?-1:1;
        double foreshorten=.517+.483*sqrt(abs(bend.x));
        double pace=paceOf(BLUE,v.t,actor.wait);
        int ink=actor.rest<9550.?-2:-3;
        if(v.shot==Shot::indigo&&actor.rest<4520.)ink=-1;
        if((actor.job==Service::horse||actor.job==Service::naubat)&&v.shot==Shot::indigo&&actor.rest<2750.)ink=0;
        if(actor.job==Service::colours&&actor.rest<9110.)ink=-1;
        if(near)ink=0;
        Duty m{actor.job,actor.id,BLUE,distance/actor.height,pace,sample.z,abs(sample.x)-2050.,
               .041*abs(bend.x)};
        if(actor.rest<10150.){
            P behind=shore::post(v,d+4.,actor.lane).foot;
            P ahead=shore::post(v,d-4.,actor.lane).foot;
            m.along((ahead-behind)/(8.*v.scale(sample.z)),heading*foreshorten);
        }
        // Sorting by the path on the page also works on the upward turns.
        row.push_back({m,sample.foot,sample.x,k,heading*foreshorten,sample.z+sample.rise*1.74,ink});
    }
}
// The short west road leaves its fortified gate almost towards us, swings
// past the palms, then joins the field from just behind the royal escort.
inline P throughTheWest(double u) {
    if(u<930.)return {-4680.-u,760.+.013*u};
    if(u<1940.)return bez({-5610.,772.09},{-6129.,775.09},{-6326.,1075.},{-6330.,1310.},(u-930.)/1010.);
    return {-6330.-.034*(u-1940.),1310.+u-1940.};
}
inline void redApproach(const View& v,Layer layer,Company& row) {
    if(layer!=Layer::behind||v.left()>-3920.||v.right()<-7630.)return;
    for(int j=0;j<41;j++)for(int i=0;i<7;i++){
        int id=81001+j*9+i;
        Dice d(id);
        if(d.p(.102)&&i!=3)continue;
        double wait=d.f(-.133,.09),travel=.483*toGo(RED,v.t-wait);
        double rest=16.31+86.01*j+71.62*(j/7)+d.f(-14.,14.)+19.2*sin(.81*i+j*.08);
        double u=rest+travel;
        if(u>3738.)continue;
        double scale=d.f(.93,1.04),lane=(i-3)*89.44+d.f(-13.14,13.44);
        auto bearing=[](double t){return (throughTheWest(t+2.)-throughTheWest(t-2.)).unit();};
        auto crossing=[&](double t){return throughTheWest(t)+bearing(t).perp()*lane;};
        P p=crossing(u),dir=bearing(u);
        P foot=v.ground(p.x,p.y);
        double k=v.scale(p.y)*scale;
        Service job=Service(d.pick(3));
        if(j%6==1&&i==(j%2?1:4))job=Service::colours;
        if(j%10==3&&i==5)job=Service::shade;
        if(j%5==3&&i==1)job=Service::trumpet;
        if(!mightSee(v,foot,k,job))continue;
        int ink=job==Service::colours?-1:-2;
        if(v.shot==Shot::madder&&v.take==2)ink=-1;
        Duty m{job,id,RED,travel/scale,paceOf(RED,v.t,wait),p.y,-p.x-2050.};
        double heading=.62+.38*abs(dir.x);
        P b=crossing(u+4.),a=crossing(u-4.);
        m.along((v.ground(a.x,a.y)-v.ground(b.x,b.y))/(8.*v.scale(p.y)),heading);
        row.push_back({m,foot,p.x,k,heading,p.y,ink});
    }
}
} // namespace muster
