#pragma once
#include "column.hpp"
namespace muster {
using namespace ford;
// Each man has a place when the procession reaches the ford. The last four
// paces vary from file to file. There is room for the chiefs to emerge onto
// the road in the middle, and separate paths through the mounted escort.
struct Camp {
    Seat home;
    Service job;
    int id;
    double height=1.;
    bool mount()const{return job==Service::horse||job==Service::naubat;}
    bool tall()const{return job==Service::colours||job==Service::shade;}
    bool famous()const{return id<=33;}
};
inline double fanZ(const Camp& c,double t){
    double z=c.home.z;if(c.famous())return z;
    bool r=c.home.side==RED;
    double s=step(r?13.76:19.01,r?39.14:40.32,t);
    double launch=r?.776:(z<0?.677:.619);
    if(!r)launch-=(z<0?.137:.174)*step(2630.,3910.,c.home.x);
    double from=mix(launch,1.,s);
    return copysign(255.+(abs(z)-255.)*from,z);
}
inline double saluteSpace(const Camp& c) {
    if(c.home.z<=0.)return 0.;
    int side=c.home.side;
    double z=c.home.z;
    double bank=-side*shoreX(side,z);
    double depth=-side*c.home.x-bank;
    // The far flank opens round either royal animal. The last companies
    // walk shorter stages with room for the banner at the centre to pass.
    double leading=(side==RED?3081.:3288.)+.307*z+81.*sin(z*.00322+side)+37.*cos(.00644*z);
    double offset=max(0.,leading-bank);
    return offset*(1.-.109*step(200.,2450.,depth));
}
inline double mobilize(const Camp& c,double t){
    double left=c.home.travel(t),room=saluteSpace(c);
    return left+room*sat(1.-left/2940.)*step(103.,77.,t);
}
inline int detailAt(const Camp& c,const View& v,Layer layer) {
    bool surface=layer==Layer::water;
    int id=c.id;
    bool redside=c.home.side==RED;
    double z=c.home.z,x=c.home.x;
    if(surface)return c.tall()?-1:-2;
    if(v.shot==Shot::madder){
        if(v.take<=1){
            if(id==11||id==20||id==31)return 2;
            return 1;
        }
        if(id==11||id==20||id==21||id==31)return 1;
        double d=abs(z+285.)+.8*abs(x+2420.);
        if(d<871.&&z<352.)return 1;
        if(z<-850.&&x>-2950.&&x<-2050.)return 1;
        if((d<1610.&&z<1100.)||c.tall())return 0;
        return -1;
    }
    if(v.shot==Shot::indigo){
        if(v.take==0) {
            if(id==32)return 2;
            return 1;
        }
        if(c.tall()||id==32||c.mount())return 0;
        return -1;
    }
    if(v.shot==Shot::trumpet){
        if(v.take<2)return id==11?2:1;
        if(id==11)return 2;
        double range=abs(z+285.)*.61+abs(x+2110.);
        if(range<572.)return 1;
        if(range<968.)return 0;
        return -1;
    }
    if(v.shot==Shot::signal)return 1;
    if(v.shot==Shot::crowns)return id==11||id==20||id==32?1:0;
    if(v.shot==Shot::ford) {
        if(v.take==1||v.take==2)return 0;
        if(c.tall()||c.mount()||abs(x)<2920.)return -1;
        if(v.take==3&&abs(x)<3420.)return -1;
        return -2;
    }
    if(v.shot==Shot::evening){
        if(v.take==0&&redside){
            double range=abs(x+2050.)+.54*abs(z-341.);
            // Fixed per figure throughout the pull. Keep the first few
            // faces clear without a band of dense ornament across the steps.
            double nudge=173.*(rnd(c.id,431)-.5);
            if(range<531.+nudge)return 1;
            if(c.mount()&&range>729.+nudge)return -1;
            if(range<967.+nudge||c.tall())return 0;
            return -1;
        }
        return c.tall()||c.mount()?-1:-2;
    }
    if(v.shot==Shot::charge&&v.take<=1)return c.famous()?1:0;
    return -1;
}
inline bool guardZone(const Camp& c){
    int side=c.home.side;
    double z=c.home.z,x=c.home.x;
    if(z>0)return false;
    bool west=side==RED;
    double zz=fanZ(c,west?8.:17.);
    const Seat& horse=west?stallion:nagara;
    double rel=side*(x-horse.x),s=horse.z-zz;
    if(abs(zz-horse.z)<104.&&abs(rel)<(c.mount()?260.:184.))return true;
    if(abs(z-horse.z)<102.&&abs(rel)<(c.mount()?269.:194.))return true;
    // The spare horse walks an additional place back. Its reins remain
    // behind the eye we follow on the opening rise.
    if(west&&c.mount()&&s<0&&s>-353.&&rel>-104.&&rel<248.)return true;
    if(!west)return false;
    // An opening in the escort allows a clean look from the white shade
    // to the player and from the lip of his bell down to the guard's hand.
    double x0=x-bugler.x;
    if(zz>-505.&&x0>-(c.mount()?252.:c.tall()?187.:133.))return true;
    if(zz>-711.&&x0>-(c.mount()?222.:c.tall()?153.:69.)&&
       (c.tall()||c.mount()||c.job==Service::lance||c.job==Service::sweptHorn))return true;
    return false;
}
inline const std::vector<Camp>& camp(){
    static const auto data=[] {
        std::vector<Camp> people;
        people.push_back({bugler,Service::theHerald,11,1.});
        people.push_back({stallion,Service::horse,31,1.});
        people.push_back({nagara,Service::naubat,32,1.});
        people.push_back({veteran,Service::shield,33,1.});
        people.push_back({{RED,-2311.,-348.,.012},Service::shade,20,1.});
        people.push_back({{RED,-2431.,-1175.,.014},Service::colours,21,1.073});
        people.push_back({{RED,-3014.,-321.,-.027},Service::colours,22,1.019});
        people.push_back({{BLUE,2316.,399.,-.031},Service::colours,23,1.039});
        people.push_back({{RED,-2176.,620.,-.088},Service::colours,24,1.079});
        people.push_back({{BLUE,2809.,1082.,-.002},Service::colours,25,1.074});
        for(int side:{RED,BLUE})for(int plane:{1,-1}){
            bool redside=side==RED;
            int base=(redside?2000:12000)+(plane<0?4500:0);
            // Horse companies follow the gaps between the wider platoons.
            for(int band=0;band<19;band++){
                bool riding=(band==3||band==4||band==9||band==14||band==15);
                Dice choose(base+band*161);
                double rz=276.5+band*91.81+int(band/4)*44.23+choose.f(-8.,12.5);
                double drift=choose.f(-.102,.106);
                double wing=rnd(base,band/4);
                double width=redside?2580.+274.*sin(.61*band+.81*plane):1615.-324.*wing;
                width*=1.-.27*step(915.,2110.,rz);
                double front=riding?196.+70.*wing:66.4+38.1*wing;
                if(band%4==2)front+=61.3;
                if(band>15)front+=37.16*(band-15);
                double speedBias=choose.f(-.17,.037);
                int unit=choose.pick(3);
                double advance=front+choose.f(-8.,23.);
                for(int i=0;i<36&&advance<width;i++){
                    int id=base+band*120+i;
                    Dice die(id);
                    double z=plane*(rz+die.f(-14.,13.52)+15.61*sin(i*.37+band*.61)+drift*advance*.31);
                    if(abs(z)<243.)z=plane*243.;
                    double x=shoreX(side,z)-side*(advance+die.f(-9.1,8.73));
                    double start=speedBias+.112*step(164.,2040.,advance)+die.f(-.051,.053);
                    Service job=riding?Service::horse:Service((unit+i/6)%3);
                    if(!riding&&die.p(.32))job=Service(die.pick(3));
                    if(riding&&die.p(.051))job=Service::naubat;
                    if(!riding) {
                        double factor=die.f();
                        if(factor<.053)job=Service::colours;
                        else if(factor<.064)job=Service::shade;
                        else if(factor<.088)job=die.p(.53)?Service::trumpet:Service::sweptHorn;
                    }
                    if((band==11||band==17)&&i==0)job=Service::colours;
                    bool hole=die.p(.072)&&i!=0;
                    advance+=riding?die.f(257.1,309.2):die.f(77.4,94.21);
                    if((i+1)%(riding?3:6)==0)advance+=die.f(33.,106.);
                    if(hole||id==16500)continue;
                    // Reserve the processional road and the open country
                    // around the two men who will discover the war is over.
                    Camp c{{side,x,z,start},job,id,die.f(.934,1.052)};
                    if(!redside&&x>3710.+166.*cos(z*.0021))continue;
                    if(redside&&x<-4870.&&z>384.&&z<1210.)continue;
                    if(guardZone(c))continue;
                    bool special=false,otherFlag=false;
                    for(const Camp& q:people){
                        if(q.home.side!=side)continue;
                        double dx=abs(q.home.x-x);
                        if(dx>335.)continue;
                        double dz=abs(q.home.z-z);
                        if(c.tall()&&q.tall()&&dz+dx<437.)otherFlag=true;
                        if(q.famous()&&dz<87.&&(dx<(q.mount()||c.mount()?198.:74.)))special=true;
                    }
                    if(special)continue;
                    if(otherFlag)c.job=Service::lance;
                    if(c.tall()&&redside&&z<0&&x>-2240.)c.job=Service::sweptHorn;
                    if((id==16506||id==17465)&&c.job==Service::colours)c.job=Service::bowman;
                    if(id==16501)c.home.z=-342.4;
                    people.push_back(c);
                }
            }
        }
        return people;
    }();
    return data;
}
inline void fanStep(const Camp& c,const View& v,double x,double z,Duty& m){
    if(c.famous()||v.t<13.75||v.t>40.33)return;
    // Hold the camera still and differentiate the lateral motion of the
    // file in the painting. The longitudinal travel is already in walk().
    double dt=.061;
    double advance=mobilize(c,v.t-dt)-mobilize(c,v.t+dt);
    if(advance<=.0001)return;
    double lateral=fanZ(c,v.t+dt)-fanZ(c,v.t-dt);
    P across=(v.ground(x,z+.5*lateral)-v.ground(x,z-.5*lateral))/(v.scale(z)*advance);
    m.along(P{double(m.side),m.slope}+across,double(m.side));
}
inline void atTheFord(const View& v,Layer layer,Company& company){
    bool reflection=layer==Layer::water;
    for(auto& c:camp()){
        int side=c.home.side;
        if(!pass(layer,c.home.z))continue;
        double z=fanZ(c,v.t);
        // The rostrum is inside the marching column on these three tight
        // lenses. A neighbouring file is physically behind the observer.
        if(v.shot==Shot::madder&&((v.take==0&&z<-882.)||(v.take==1&&z<-431.)))continue;
        if(v.shot==Shot::indigo&&v.take==0&&z<-735.)continue;
        if(v.shot==Shot::trumpet&&v.take<2&&z<-408.)continue;
        if(v.shot==Shot::charge&&v.take<=3&&z<0&&!(v.take==0&&c.id==11))continue;
        if(v.shot==Shot::signal&&v.take==3&&z<-313.)continue;
        double travel=mobilize(c,v.t);
        double x=c.home.x-side*travel,k=v.scale(z)*c.height;
        if((x-v.center.x)*v.scale(z)>v.span*.5+647.*k||
           (x-v.center.x)*v.scale(z)<-v.span*.5-647.*k)continue;
        double back=(shoreX(side,z)-x)*side;
        if(reflection&&back>267.)continue;
        if(v.shot==Shot::evening&&back<254.)continue;
        P foot=v.ground(x,z);
        if(!mightSee(v,foot,k,c.job,reflection))continue;
        int detail=detailAt(c,v,layer);
        double remaining=v.t<77.?max(0.,travel-saluteSpace(c)):travel;
        double shuffling=window(v.t,77.,78.7,101.,103.)*step(0.,145.,saluteSpace(c));
        Duty m{c.job,c.id,side,remaining/c.height,paceOf(side,v.t,c.home.delay)+shuffling,z,back};
        fanStep(c,v,x,z,m);
        company.push_back({m,foot,x,k,double(side),z,detail,reflection});
    }
}
} // namespace muster
