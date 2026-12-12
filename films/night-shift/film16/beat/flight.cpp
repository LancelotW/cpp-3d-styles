#include "gazette.h"
#include "../wire/twins/blocking.h"
namespace gazette {
namespace {
constexpr double rad=pi/180.;
Camera sight(V eye,V target,double focal,double cx,double cy,double turn=0.){
    Camera c;
    c.eye=eye;c.forward=norm(target-eye);
    V r=norm(cross(c.forward,Y)),v=cross(r,c.forward);
    double d=turn*rad;
    c.right=r*std::cos(d)+v*std::sin(d);c.up=v*std::cos(d)-r*std::sin(d);
    c.focal=focal;c.cx=cx;c.cy=cy;c.focus=len(target-eye);c.aperture=0.;
    return c;
}
Camera orbit(V target,double r,double yaw,double pitch,double roll,double focal,double x,double y){
    double a=yaw*rad,b=pitch*rad;
    V d{std::sin(a)*std::cos(b),std::sin(b),std::cos(a)*std::cos(b)};
    return sight(target+d*r,target,focal,x,y,roll);
}
}
Page expose(Shot shot,double u,int w,int h){
    const Clock& c=clocking[shot];
    double t=mix(c.start,c.end,u),time=c.in+c.duration*u;
    Page page{shot,u,time,view(t,w,h),t};
    Frame& f=page.f;auto& lens=f.cam;
    double x=crossing(t);
    V mark=cable(x,f);
    double e=smooth(0.,1.,u);
    switch(shot){
        case Shoes:
            break;
        case Reveal:{
            // The matched step opens straight out over the south corner.
            // The city falls through a quarter turn while he barely moves.
            double flight=12.04+19.94*(.62*u+.38*e);
            lens=cameraAt(flight);
            lens.eye+=mark-cable(crossing(flight),flight);
            double d=-10.5*rad*std::sin(pi*u);
            V r=lens.right,v=lens.up;
            lens.right=r*std::cos(d)+v*std::sin(d);
            lens.up=v*std::cos(d)-r*std::sin(d);
            break;}
        case Beckon:{
            wire::twins::Officer o(true,f);
            // Leave space for the elbow: the curled hand and the
            // short sleeve must remain part of the same silhouette.
            V watcher=o.face+V{1.397-.067*e,.282+.035*u,.962-.121*e};
            V aim=mark+Y*1.01;
            lens=sight(watcher,aim,1496+91*e,547+57*u,419-55*u,-1.3+1.9*u);
            break;}
        case Reach:{
            double v=smooth(.23,1.,u);
            lens=orbit(mark+Y*.84+X*.046,5.48+1.31*v,-14.8+18.9*v,
                9.73-4.97*e,-1.47+1.32*e,2023-155*v,628+64*e,556);
            break;}
        case Return:{
            lens=orbit(mark+Y*.91,5.95+.86*u,14.+13.*e,3.4+4.6*u,1.5+1.9*e,
                1698.+180.*u,708+334*e,548.-26.*u);
            break;}
        case Pass2:{
            lens=orbit(mark+Y*.83,7.8-.80*u,23.-10.*u,2.25-4.2*u,3.-3.45*u,
                2010.,1390.-563.*u,535.+31.*u);
            break;}
        case Pass3:{
            lens=orbit(mark+Y*.91,5.72+.48*u,-26.+7.4*u,-11.2-3.3*u,-5.6+4.1*u,
                2112.,723.+521.*u,543.);
            break;}
        case Pass4:{
            lens=orbit(mark+Y*.809,18.67-1.54*u,-19.5+3.24*u,25.10+2.84*u,-6.1-3.7*u,
                3460.,1432.-660.*u,477.+49.*u);
            page.cityClock=42.61+2.05*u;
            break;}
        case Pass5:{
            lens=orbit(mark+Y*.94,9.84+3.24*u,-37.-8.2*u,10.1+4.96*u,5.25+4.42*u,
                1990.,720.+655.*u,620.-131.*u);
            break;}
        case Pass6:{
            lens=orbit(mark+Y*.291,2.83-.275*u,11.+5.3*u,6.3-4.4*u,4.6+6.4*u,
                2175.,1380.-576.*u,489.+14.*u);
            break;}
        case Pass7:{
            lens=orbit(mark+Y*.59,14.6+8.24*u,-17.6+29.7*u,80.1+6.52*u,14.-25.6*u,
                1765.,822.+491.*u,579.-136.*u);
            break;}
        case Hush:{
            double quiet=smooth(.086,.983,u);
            V foot=mix(V{41.597,2.316,-.594},V{42.124,2.46,-.609},quiet);
            V eye=foot+V{-1.918-.713*quiet,.227+.085*quiet,.373+.128*quiet};
            lens=sight(eye,foot-Y*(.182+.074*quiet),1802.-57.*quiet,548.-59.*quiet,490.,-2.2+2.20*quiet);
            break;}
        case Bow:{
            double low=bell(t,63.54,67.42,71.44,75.73);
            V aim=mark+Y*(.808-.222*low);
            lens=orbit(aim,6.53-.70*e,195.5+16.96*e,-7.4+3.78*e,
                       -.82+.68*e,2125.+93.*e,1007.+34.*u,529.+87.*low);
            break;}
        case Air:{
            // Keep the headline area untouched. Just the two shoulders of
            // Manhattan and the small mark of a man still crossing the page.
            double k=.48*u+.52*(1.-(1.-u)*(1.-u));
            double d=32.+64.*k;
            lens=orbit(V{21.65,.624,0.},d,5.1-6.1*k,-2.95+1.63*k,1.76-1.76*e,
                       1751.+416.*k,876.+130.*k,669.+10.*k);
            break;}
    }
    return page;
}
}
