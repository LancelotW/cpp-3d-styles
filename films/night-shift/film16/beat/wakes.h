#pragma once
// Five additional river runs for the reverse side of the story. Draw
// their tracks on the same clock as the working harbour. The wide white
// cuts are dragged out from a moving stern, splitting into finer teeth.
namespace gazette::port {
using namespace wire::town;
template<class F> inline void morning(F draw){
    draw({-1224.,-1026.},{-1.08,3.63},114.04,4746,0xbf5c38,3,92.);
    draw({-738.,-1205.},{.83,-5.36},114.0,2689,0xffda9d,0,68.);
    draw({-1044.,-994.},{-.64,-7.56},114.0,7342,0xf8d2a3,4,12.);
    draw({-833.,-391.},{-.28,2.75},43.,4891,0xba5029,1,24.);
    draw({-569.,-497.},{.087,-4.791},42.,236,0xf8c491,4,12.);
}
inline void ivory(Brush& s,P p,P dir,double speed,double beam,double length,int key){
    double t=s.f.t;
    int n=24;
    double tail=length*.643+speed*29.4;
    P across=dir.turn();
    P stern=p-dir*(length*.412);
    double k=s.ppm(p,water);
    if(k<.24||!s.see(stern-dir*(tail*.49),tail*.73+length*.58))return;
    auto from=[&](int side,double u,double j){
        double wobble=.614*std::sin(t*.54-key*.14-.157*u*tail)+.226*std::sin(t*1.4-u*tail*.415);
        double z=side*((.314+j*.306)*beam+u*tail*(.151+.041*j)+std::sqrt(u)*wobble);
        return W(stern+dir*(length*.378-u*tail)+across*z,water+.124+.013*j);
    };
    for(int side:{-1,1}){
        for(int j=0;j<2;j++){
            for(int i=0;i<n;i++){
                double a=double(i)/n,b=(i+1.)/n;
                if(j&&(i==2||i==9||i>17))continue;
                auto w=[&](double u){
                    double cut=j?.051:.104;
                    return (.294+beam*cut)*std::pow(1.-u,.78)*(.963+.36*sin(47*u+key*.752+t*2.));
                };
                V A=from(side,a,j),B=from(side,b,j);
                s.p.taper(A,B,w(a),w(b),0xfff5da,.081);
                if(!j){
                    s.p.nib(A,B,.876*(1.-a),.876*(1.-b),0xfffafa,.15);
                }
            }
        }
        for(int j=0;j<29;j++){
            Dice r(key,j+side*499+577);
            double age=fract(t*speed/tail+r());
            V A=from(side,age,r(-.75,1.36));
            double span=r(1.45,7.43)*(1.-age);
            double weight=(.447+.085*beam)*(1.-age);
            s.p.taper(A,A-axis(dir)*span+axis(across)*(side*.083*span),
                      weight,.041,0xfff9dd,.164);
        }
    }
    // A gap, then a second split of froth down the centre of the wake.
    auto top=[&](double age,double station){
        double u=speed*t-.284*age;
        return W(stern-dir*age+across*(station*(.74+.089*age)+.371*sin(u*.331+key*.081)),water+.1184);
    };
    for(int j=-2;j<=2;j++){
        double lo=0,full=tail*(.33+.24*nrand(j,key));
        V a=top(lo,j);
        for(int i=0;i<14;i++){
            double u=double(i+1)/14.,v=i/14.;
            V b=top(u*full,j);
            double w=(j?.058:.11)*beam+.37;
            s.p.taper(a,b,w*(1.-v),w*(1.-u),0xfff8e6,.082);
            a=b;
        }
    }
}
inline void cross(Brush& s){
    auto paint=[&](P at,P d,double when,U id,C trim,int type,double length=21.){
        P p=at+d*(s.f.t-when);
        double speed=size(d);
        if(!s.see(p,202.+length+speed*32.,6.))return;
        P dir=unit(d);
        if(id==4746||id==2689||id==7342||id==4891||id==236){
            Ship ship(s,p,dir,id,trim);
            if(type==0)ship.steamer(speed);
            if(type==1)ship.tug(speed,false);
            if(type==3)ship.coaster(length,length*.154,true,speed);
            if(type==4)ship.launch(speed,false);
        }
        if(type==5)return;
        if(type==0)length=68.;
        if(type==1||type==2)length=24.;
        if(type==4)length=12.;
        double beam=type==0?16.32:type==3?length*.154:type==4?3.82:8.7;
        ivory(s,p,dir,speed,beam,length,id);
    };
    morning(paint);
    boatPaths(paint);
}
}
