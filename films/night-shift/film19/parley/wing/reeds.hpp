#pragma once
#include "../api.hpp"
// Our teller is the needle of crimson on a lotus at the opening. Revealing
// the whole frieze only to return at the end to six centimetres of it.
namespace wing {
using namespace ford;
struct Wake {
    P pos,vel; double pitch,sweep,pressure,whir,look,tail,lean,z;
};
inline Wake path(double t) {
    Wake q{};
    auto dash=[&](double a,double b){return step(a,b,t);};
    auto at=[&](double a,double wt){double x=(t-a)*wt;return exp(-x*x);};
    double pulse=sin(5.5*t+.2*sin(8.8*t));
    double jitter=sin(t*16+.21*sin(t*7.2));
    q.look=.050*pulse+.032*jitter;q.tail=.022*pulse;q.lean=.016*sin(8.3*t);q.z=1;
    if(t<20){
        q.look+=.22*dash(1.41,1.58)-.42*dash(2.05,2.17)+.145*dash(2.88,3.03);
        q.look-=.15*dash(4.15,4.3);
        q.pressure=-.061*at(1.72,5)+.049*at(2.33,4)-.125*at(4.63,4)+.104*at(5.119,10);
        q.sweep=.29*at(.51,9.5)+.25*at(.68,12.2)+.18*at(1.604,16)+.88*at(3.11,9.8)+
            .39*at(3.35,10.2)+.18*at(3.63,16)+.093*at(4.42,9);
        q.tail+=.149*at(3.58,3.5)-.079*at(4.78,5.5);
        q.whir=dash(5.13,5.27);
        double u=sat((t-5.25)/1.31);
        q.pos=bez({0,0},{14.44,-27.62},{30.02,-7.6},{93.6,-52.35},u);
        q.pitch=-.437*at(5.315,10.25)+.12*at(5.72,10.3)-.17*dash(5.82,6.36);
        q.z=1-.254*sm(u);
    }else{
        // Two arcs into a stationary hover, then a braking, backward tug
        // of the wings. Front feet stretch down before the abdomen settles.
        double k=step(202.647,204.67,t);
        q.pos=t<203.83?bez({-148,-24},{-73,-33},{-24,1.5},{-11.6,-7.9},sat((t-202.15)/1.68)):
          t<204.107?bez({-11.6,-7.9},{-9.88,-8.99},{-10.94,-9.7},{-9.49,-8.45},(t-203.83)/.277):
          bez({-9.49,-8.45},{-6.6,-6.05},{-.27,-1.29},{0,0},sat((t-204.107)/.563));
        q.whir=1-dash(204.656,204.79167);
        q.sweep=.52*at(204.814,16.4)+.129*at(205.04,13)+.37*at(207.55,15.47)+.16*at(207.737,22);
        q.look+=.29*dash(205.28,205.48)-.39*dash(206.53,206.69)+.21*dash(207.802,207.94);
        q.tail+=.173*at(204.8,8.6)-.088*at(205.16,4.6);
        q.pitch=.1*at(203.35,3)-.345*at(203.93,4.6)+.326*at(204.25,6.3)-.21*at(204.58,8.);
        q.z=mix(.51,1.,k);
        q.pressure=.111*at(204.718,19)-.06*at(204.99,11);
    }
    return q;
}
inline void lace(double t,int which,double speed,double open,double clamp,double blur=0){
    bool far=which<0;int outer=abs(which)==2;
    double delay=outer?.76:-.23;
    double s=sin((t+blur)*tau*34.71+delay*1.29+.82*sin(t*9.3)),lift=.81*s+.19*s*s*s;
    double al=clamp*(.393+.15*outer+.045*far+.019*sin(t*10+which));
    double theta=mix(al+.477*open,.42+lift*1.19+.21*outer,speed);
    double l=(outer?3.477:3.105)*(1-.06*far)*(1-.16*speed*(1-lift*lift));
    double w=(outer?.413:.516)*(1.-.32*open)*(1-.57*speed*fabs(lift));
    P a=vec(pi+theta);P y=-a.perp();
    Place bone({-.024+.241*outer,-.227+.046*far},a*l,y*w);
    auto hem=[&](double u,double v){
        double arc=sin(pi*u);
        double wid=.504*pow(max(0.,arc),.624)*(.357+.9*u)+.034*(1-u);
        double flex=.138*arc*(.4*lift*speed+1.)-.098*u*u;
        return P{u,flex+v*wid};
    };
    Stroke contour(hem(0,1));
    for(int k=1;k<=44;k++)contour.L(hem(k/44.,1));
    for(int k=43;k>=0;k--)contour.L(hem(k/44.,-1));
    {Opacity shine(far?.25:.382);ford::paint(contour,far?0x92d7cd:0x32fff4cd);}
    // Width is in the geometric mean of this frame's basis vectors.
    double unit=1./sqrt(l*w);
    {
        Opacity glazing(far?.58:.78);
        pen(contour,far?0x384335:0x352419,.023*unit);
        auto run=[&](double start,double end,double y0,double y1,C pigment,double thickness){
            Stroke z(hem(start,y0));
            for(int i=1;i<=30;i++){
                double k=i/30.;
                z.L(hem(mix(start,end,k),mix(y0,y1,k)));
            }
            pen(z,pigment,thickness*unit);
        };
        run(.005,.994,.85,.745,0xdfb27e,.0176);
        run(.005,.967,.45,.04,0x472920,.0121);
        run(.156,.928,.31,-.49,0x755b42,.0131);
        run(.019,.675,-.03,-.69,0x937d5c,.011);
        run(.37,.886,-.012,.865,0xc09757,.0116);
        for(int i=3;i<25;i++){
            double k=.0353*i+.04+.0122*sin(7.6*i+which);
            double y0=-.99,y1=.357-.41*k;
            line(hem(k,y0),hem(k-.037,y1),0x5b4d37,.0075*unit);
            if((i%2)==0||i>12)line(hem(k-.037,y1),hem(k-.014,.96),0x564436,.009*unit);
            if(i>11)line(hem(k-.028,.4),hem(k+.008,.394),0xcc936d,.007*unit);
        }
        ford::paint({hem(.781,.87),hem(.858,.948),hem(.892,.18),hem(.808,.263)},outer?lac:bark,ink,.012*unit);
        run(.02,.256,.94,.97,glint,.021);
    }
    if(!far&&!outer){
        Opacity sheen(sat(.54+.47*cos(1.38*t+theta+open*6.6)));
        for(int i=0;i<3;i++)line(hem(.45+.038*i,-.45),hem(.31+.04*i,.94),i==2?glint:pearl,.023*unit);
    }
}
inline void fan(double t,int i,double flight,double snap){
    if(flight>.20){
        for(double v:{-.0057,.0057}){Opacity o(.185*flight);lace(t,i,flight,snap,1,v);}
    }
    Opacity alpha(1.-.32*flight);lace(t,i,flight,snap,1);
}
}
