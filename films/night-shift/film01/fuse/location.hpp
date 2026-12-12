#pragma once
#include "audio.hpp"

// Direct sound and three early returns. Off-axis sound takes a little longer
// to reach the far ear and loses some of its top. The returns belong to the
// location, not to the resonant timber room used by the score.
enum class Space {sea,road,field,plane,cab};
struct Arrival {
    int a,b,c;
    double send,sideDelay=24.;
    Low wall;
    explicit Arrival(Space s):wall(1700.){
        switch(s){
        case Space::sea:   a=3837;b=6121;c=10589;send=.099;wall.set(851.);break;
        case Space::field: a=1142;b=2471;c=5761;send=.089;wall.set(1510.);break;
        case Space::road:  a= 879;b=1693;c=2633;send=.161;wall.set(2162.);break;
        case Space::plane: a= 139;b= 271;c= 569;send=.217;wall.set(2300.);break;
        case Space::cab:   a=  81;b= 185;c= 317;send=.241;sideDelay=15.;wall.set(3220.);break;
        }
    }
    Low shadow{3050.};
    std::array<double,32> recent{};
    int next=0;
    void mix(Mix&m,int i,double x,double pan){
        double p=clamp(pan,-.96,.96);
        recent[next]=x;
        double lag=sideDelay*std::abs(p);int k=int(lag);
        double far=recent[(next-k)&31]*(1.-lag+k)+recent[(next-k-1)&31]*(lag-k);
        next=(next+1)&31;
        far+=.85*std::abs(p)*(shadow(far)-far);
        if(i>=0&&i<m.n)m.effects[i].add(sqrt(1.-.79*p)*(p>0?far:x),sqrt(1.+.79*p)*(p<0?far:x));
        double y=send*wall(x);
        if(i+a>=0&&i+a<m.n)m.effects[i+a].add(.94*y,.29*y);
        if(i+b>=0&&i+b<m.n)m.effects[i+b].add(.32*y,.86*y);
        if(i+c>=0&&i+c<m.n)m.effects[i+c].add((.39+.14*p)*y,(.42-.15*p)*y);
    }
};

// Time in the performance comes from the edit. Mode decays and sampling stay
// in real seconds so that a timing change doesn't transpose the machines.
struct Location {
    Mix &m;
    template<class Voice> void scene(double start,double finish,Space space,Voice voice){
        int a=samples(m.picture.at(start)),b=min(m.n,samples(m.picture.at(finish)));
        Arrival arrival(space);
        for(int i=a;i<b;++i){
            double t=m.picture.edit((i-a)*dt);
            auto [value,pan]=voice(t);
            arrival.mix(m,i,value,pan);
        }
    }
};
struct BandNoise {
    Band band;
    const double scale;
    BandNoise(double centre,double q):band(centre,q),scale(sqrt(3./band.a)){}
    double operator()(double r){return band(r)*scale;}
};

// A curl of wind around a fixture, or the lower eddy behind the truck.
// Long spaces between gusts let the landscape disappear into the dark.
inline void headland(Mix&m){
    if(!m.use("engine"))return;
    auto gust=[&](double t,double len,double pan,double level,double pitch,int seed){
        Random r(0x49abc187+seed);Low swell(1.72),vel(10.4),shade(980.*pitch);
        BandNoise lee(139.*pitch,.87),upper(391.*pitch,.86),wire(983.*pitch,1.59);
        Location{m}.scene(t,t+len,Space::sea,[&](double s){
            double u=s/len,v=r.noise(),buffet=swell(r.noise())*100.;
            double shape=window(s,len,.31*len,.42*len)*(.50+.36*sq(wave(.54*u-.12))+.14*wave(1.5*u));
            double low=lee(v),mid=upper(v),sky=wire(v);
            double air=shade(.60*low+.41*mid+.22*sky*rise(.1,.86,shape));
            double gain=level*shape*clamp(1.+.36*buffet+1.9*vel(v),.4,1.85);
            return std::pair{air*gain,pan*(1.-1.24*u)};
        });
    };
    gust(11.88,3.48,-.54,.0026,1.13,9);gust(13.31,2.94,.57,.0014,.65,18);
    gust(19.58,3.91,.58,.00192,.79,27);gust(21.24,2.82,-.43,.00164,1.15,6);
    gust(33.48,5.22,-.67,.0022,.85,14);gust(36.49,2.83,.55,.00148,1.48,17);
    gust(43.16,5.91,.42,.00164,.58,10);gust(44.47,4.58,-.67,.0011,.9,62);
    gust(54.06,4.,.67,.00174,.81,45);gust(57.08,5.11,-.45,.0014,.91,83);
    gust(78.25,5.76,.48,.00155,.84,29);gust(81.57,5.93,-.64,.00194,.65,37);
}
