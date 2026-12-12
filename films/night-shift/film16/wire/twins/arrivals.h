#pragma once
#include "ground.h"
namespace wire::twins {
// Each person has a destination, a walking speed and a moment when
// conversation gives way to watching. Distance along the path drives
// both planted feet. The last stride gets shorter as the walker stops.
struct Arrival {
    V there,ahead;
    double stop,speed,bend,notice,phase,onset,m;
    int id,act;
    bool child,worker;
    int pair=0,swatch=-1;
    bool perched=false;
    double bearing=0.;
    double distance(double t)const{
        constexpr double slow=.934;
        double u=stop-max(16.,t);
        if(u<=0.)return 0.;
        return -speed*(u>slow?u-slow*.5:u*u/(2.*slow));
    }
    V direction(double d)const{
        return norm(ahead+perp(ahead)*(2.*bend*d));
    }
    V at(double t)const{
        double d=distance(t);
        return there+ahead*d+perp(ahead)*(bend*d*d);
    }
};
inline V uv(double u,double v){return {u,.0,v};}
inline double floorLevel(V q){
    for(auto& a:stairs){
        if(!a.hole(q.x,q.z))continue;
        double z=((a.alongEast?q.x:q.z)-a.level)*a.sign;
        double offset=max(0.,z);
        int tread=clamp(int(offset/4.28),0,2);
        double run=offset-tread*4.28;
        return rise*((tread+min(1.,(run+.135)/3.10))/3.-1.);
    }
    return .0;
}
struct Reservation{
    static constexpr int steps=72;
    std::array<V,steps> sample;
    double a=1e4,b=-1e4,l=1e4,r=-1e4;
    double radius=.334;
    bool clear(const Reservation& v)const{
        double d=radius+v.radius;
        if(a>v.b+d||b<v.a-d||l>v.r+d||r<v.l-d)return true;
        for(int i=0;i<steps;i++){
            V p=sample[i]-v.sample[i];
            if(len2(p)<d*d)return false;
            if(i==0||len2(p)>sq(d+1.391))continue;
            V e=sample[i-1]-v.sample[i-1]-p;
            if(len2(p+e*sat(-dot(p,e)/max(1.e-12,len2(e))))<d*d)return false;
        }
        return true;
    }
};
struct Procession{
    std::vector<Arrival> people;
    static bool valid(V p,const Forecourt& square){
        double x=p.x,z=p.z;
        if(!onPlaza(x,z,.737)||inTower(x,z,.977)||inWing(x,z,1.148))return false;
        if(below(x,z,.837)||fRadiusSq(x,z)<sq(15.77)||square.floorPlan.occupied(x,z))return false;
        // Leave the principal's line of travel clear. Two streams cross
        // behind the long pole before their owners come to a stop.
        if(x< -11.1&&x> -97.){
            double far=-17.1+.723*(x+23.);
            double other=-17.1+.288*(x+23.);
            double near=max(min(other,-17.1),far);
            if(z>min(far,other)-6.74&&z<near+6.01)return false;
        }
        if(max(abs(x-9),abs(z-9))<92.44)return true;
        for(const auto& gap:stairs){
            double centre=(gap.alongEast?z:x)-gap.centre;
            double depth=((gap.alongEast?x:z)-gap.level)*gap.sign;
            if(depth>12.331||abs(centre)>.5*gap.width+1.01)continue;
            if(abs(centre)>.5*gap.width-.88)return false;
            int n=gap.width>32.?7:gap.width>21.?5:4;
            double pitch=(gap.width-.944)/(n-1);
            if(abs(centred((centre+.5*gap.width-.472)/pitch))*pitch<.511)return false;
        }
        return true;
    }
    explicit Procession(const Forecourt& square){
        R r(761,871);
        std::vector<Reservation> slots;
        people.reserve(624);slots.reserve(624);
        int id=1000;
        auto place=[&](V p,V heading,double stop,double speed,double bend,int act,bool child=false,bool worker=false){
            id++;
            double notice=stop+r(-1.117,.47);
            if(stop<19.9)notice+=r(1.,6.);
            double cue=29.85+min(.827,len(p)*.0081)+r(.0,.731);
            double scale=child?r(.581,.771):r(.889,1.116);
            Arrival walker{p,norm(heading),stop,speed,bend,notice,r(),cue,scale,id,act,child,worker};
            Reservation test;
            test.radius=(act==5?.372:.326)*scale;
            constexpr double step=26.852/(Reservation::steps-1.);
            auto reserve=[&](){
                test.a=test.l=1e4;test.b=test.r=-1e4;
                for(int i=0;i<Reservation::steps;i++){
                    V p=walker.at(16.+step*i);
                    if(!valid(p,square))return false;
                    test.sample[i]=p;
                    test.a=min(p.x,test.a);test.b=max(p.x,test.b);
                    test.l=min(p.z,test.l);test.r=max(p.z,test.r);
                }
                for(const auto& previous:slots)if(!test.clear(previous))return false;
                return true;
            };
            if(!reserve())return false;
            // Widen the approach around the corner of a planter or
            // landing if it falls between two consecutive heel marks.
            auto open=[&](){
                for(int j=1;j<4*Reservation::steps-4;j++){
                    double t=16.+j*(.25*step);
                    if(t>=stop)break;
                    if(j%4&&!valid(walker.at(t),square))return false;
                }
                return true;
            };
            if(!open()){
                walker.bend=bend-.0023;
                if(!reserve()||!open()){
                    walker.bend=bend+.0023;
                    if(!reserve()||!open())return false;
                }
            }
            V direct=gridE*walker.ahead.x+gridN*walker.ahead.z;
            V aim=hori(V{crossing(stop),0,0}-G(p.x,p.z));
            walker.bearing=std::atan2(dot(perp(direct),aim),dot(direct,aim));
            people.push_back(walker);slots.push_back(test);return true;
        };
        auto action=[&](){
            double q=r();
            return q<.264?0:q<.476?1:q<.557?2:q<.692?3:q<.799?4:q<.864?5:q<.929?6:7;
        };
        auto group=[&](double u,double v,int count,double spread,double reach,double first,double last,
                       double angle=0.,bool workers=false){
            int given=0;
            for(int attempt=0;given<count&&attempt<count*17;attempt++){
                double th=r(0.,tau),rho=std::sqrt(r());
                V p=uv(u+rho*spread*cos(th),v+rho*reach*sin(th));
                double spin=angle+.716*r(-1.,1.);
                if(attempt%5==4)spin=r(0.,tau);
                double stop=r(first,last);
                double speed=r(.61,1.513);
                if(attempt%3==2)speed*=r(.18,.57);
                int act=action();
                if(!given&&count>6)act=3;
                if(place(p,uv(cos(spin),sin(spin)),stop,speed,r(-.017,.017),act,false,workers))given++;
            }
        };
        // Three people catch sight of him first. Others turn towards them,
        // then the line, then raise an arm or the camera they brought along.
        place(uv(-8.416,-4.471),uv(.26,1.),19.114,.8,.009,4);
        place(uv(-7.201,-4.45),uv(.37,.826),20.33,.863,-.011,3);
        place(uv(-7.02,-5.317),uv(.31,.96),20.01,.82,-.014,2,true);
        if(people.size()>1){people[0].onset=29.85;people[1].onset=29.913;}
        // Travelling pairs enter as one unit and make room for each
        // other before we reserve the remaining paths.
        auto couple=[&](V p,V dir,double last,double speed,int tint,bool small=false){
            dir=norm(dir);
            size_t start=people.size();
            V offset=perp(dir)*(small?.696:.767);
            if(place(p,dir,last,speed,.0,1)&&place(p+offset+dir*.119,dir,last+.151,speed,.0,2,small)){
                auto& a=people[start];auto& b=people[start+1];
                a.pair=1;b.pair=-1;
                a.swatch=tint;
                a.notice=last-.79;b.notice=last-.221;
            }else{people.resize(start);slots.resize(start);}
        };
        couple(uv(-49.486,-11.631),uv(1.,.066),31.167,1.752,8,true);
        couple(uv(15.115,15.417),uv(-1.,.219),27.49,1.418,6);
        couple(uv(11.574,20.683),uv(-.95,.147),31.369,.866,2,true);
        couple(uv(-8.154,18.91),uv(.133,-1.),28.862,1.92,18);
        couple(uv(34.095,27.504),uv(-1.,.212),24.712,.684,17);
        couple(uv(-3.513,-27.471),uv(.0,1.),29.789,1.259,4,true);
        couple(uv(38.748,62.774),uv(-1.,.026),22.788,.413,11);
        // A father raises a child above the shoulders round him.
        if(place(uv(-53.031,-10.126),uv(1.,.081),20.604,.86,.0,0))people.back().perched=true;
        if(place(uv(16.017,-2.713),uv(-1.,.148),21.07,.94,.0,0))people.back().perched=true;
        // A late rush out into the light, stretching out, bunching up.
        auto runner=[&](double x,double z,double nx,double nz,double last,double speed,int tint){
            if(place(uv(x,z),uv(nx,nz),last,speed,.0,2))people.back().swatch=tint;
        };
        runner(15.936,10.303,-1.,.181,31.051,2.173,6);
        runner(16.573,9.023,-1.,.207,31.723,2.018,13);
        runner(17.942,7.316,-1.,.151,32.841,1.825,3);
        runner(19.702,10.111,-1.,.188,33.918,1.919,2);
        runner(21.655,8.866,-1.,.138,34.123,1.729,8);
        runner(-41.474,-5.873,1.,.133,30.867,2.11,18);
        runner(-42.966,-4.999,1.,.164,31.873,2.157,1);
        runner(-43.319,-7.119,1.,.172,32.1,1.887,2);
        runner(-45.191,-6.314,1.,.188,32.749,1.919,4);
        runner(-46.012,-7.321,1.,.1,33.472,1.84,11);
        group(-6.1,-3.19,18,5.969,3.971,18.4,29.66,.356);
        group(4.333,6.028,23,6.047,3.218,19.03,31.74,-2.464);
        group(-4.279,9.767,14,3.79,3.927,21.11,31.02,-1.97);
        group(9.138,-7.731,12,4.011,3.233,19.37,28.31,2.669);
        group(-11.443,-14.1,8,4.196,2.446,21.,33.5,1.143);
        group(.914,-19.74,11,5.241,6.201,22.31,33.11,1.498);
        group(13.981,17.124,9,4.684,1.493,19.46,32.341,-2.366);
        group(19.776,21.561,7,2.171,4.417,21.046,33.271,-1.477);
        group(22.814,11.661,8,6.447,3.216,22.94,35.173,3.061);
        group(-4.117,25.997,11,3.764,5.443,20.973,32.99,-1.02);
        group(-6.131,57.217,8,4.917,6.49,21.,32.739,-1.357);
        group(-21.694,-3.374,9,4.677,4.179,20.12,34.832,.178);
        group(-40.784,-2.376,8,6.829,3.717,22.478,33.72,-.183);
        group(-71.232,-4.352,7,4.829,4.316,22.,32.4,-.136);
        group(-48.637,-56.517,6,5.272,3.976,20.114,29.774,1.881,true);
        group(-21.195,-33.712,6,5.193,4.277,20.111,32.78,1.211);
        group(-33.911,-41.188,9,8.169,3.471,20.21,33.879,.868);
        group(-59.21,-56.423,7,5.493,3.273,21.114,34.832,1.018,true);
        group(-11.533,-66.773,9,4.281,8.211,22.866,36.412,1.629);
        group(-5.971,-40.211,13,5.729,6.541,19.,37.991,1.77);
        group(43.141,1.107,9,8.933,2.129,24.,36.904,2.885);
        group(62.408,7.813,7,6.06,4.805,22.123,36.456,2.663);
        group(78.783,29.721,13,5.633,4.433,22.444,38.678,3.021);
        group(20.338,65.614,8,4.726,4.431,21.074,30.72,-2.301);
        group(5.899,46.793,8,4.481,4.019,20.34,31.102,-1.85);
        // Catchments around the fountain are uneven. One man stands
        // almost alone and his neighbour hasn't looked up from his paper.
        for(int i=0;i<72;i++){
            double a=r(0.,tau),rad=r(16.61,22.77);
            if(r()<.376)a=r(2.337,4.911);
            V dir=uv(cos(a),sin(a)),p=uv(fountainU,fountainV)+dir*rad;
            double x=r();
            V d=x<.65?perp(dir)*r.sign():-dir;
            place(p,d,r(17.6,32.18),r(.036,.729),r(-.011,.011),action(),i%29==9);
        }
        for(int i=0;i<8;i++){
            double a=(i+.027)*tau/8.;
            V d=uv(cos(a),sin(a)),q=uv(fountainU,fountainV)+d*34.031;
            group(q.x,q.z,4,3.853,3.431,21.441,34.114,a+pi);
        }
        // Commuters from all four open flights. Some walk on, while a
        // single briefcase, a hand shading a face or a hat stops beside them.
        for(auto& door:stairs){
            int given=0;
            int maxCount=door.width>32.?32:door.width>21.?23:24;
            for(int i=0;i<220&&given<maxCount;i++){
                double x=door.centre+r(-.453,.453)*door.width;
                double stop=r(27.781,42.043),speed=r(.694,1.144);
                double z=door.level+door.sign*(r(1.183,26.856)+speed*(stop-16.));
                V p=door.alongEast?uv(z,x):uv(x,z);
                V d=door.alongEast?uv(door.sign,0):uv(0,door.sign);
                if(place(p,d,stop,speed,r(-.002,.002),action()))given++;
            }
        }
        // Single walkers and the pairs still in step from the train.
        int given=0;
        for(int i=0;i<447&&given<91;i++){
            double u=r(-87.63,79.17),v=r(-72.433,81.016);
            V p=uv(u,v);
            double a=r(0.,tau),stop=r(28.386,41.973),speed=r(.829,1.543);
            V dir=uv(cos(a),sin(a));
            if(!place(p,dir,stop,speed,.0114,action()))continue;
            given++;
            if(i%3==1&&place(p+perp(dir)*1.131,dir,stop+.13,speed,.0114,action()))given++;
        }
    }
};
} // namespace wire::twins
