#pragma once
#include "audio.hpp"

struct TravellingString {
    vector<double> data;int writeAt=0;
    explicit TravellingString(int capacity):data(capacity,0.){}
    double read(double delay)const{
        double p=writeAt-delay;
        while(p<0)p+=data.size();while(p>=data.size())p-=data.size();
        int j=int(p),k=j+1==int(data.size())?0:j+1;double fraction=p-j;
        return data[j]+fraction*(data[k]-data[j]);
    }
    void write(double x){data[writeAt]=x;if(++writeAt==int(data.size()))writeAt=0;}
};

// Two travelling waves meet a nonlinear bow. At low relative velocity the
// hair sticks; at higher velocity it slips. Different body resonances and
// bow positions distinguish the violin, viola and cello.
struct BowedBody {
    TravellingString bridge,neck;
    Low stringLoss,dc,edge;
    Band a0,b1,b2,wood,hill;
    double ratio,period;int family;
    BowedBody(double f,int familyIn,double bowPosition,double bodyScale=1.):
        bridge(int(SR/f*1.08)+24),neck(int(SR/f*1.08)+24),
        stringLoss(familyIn==2?6600.:familyIn==1?8700.:10400.),dc(29.),edge(familyIn==2?5600.:familyIn==1?7300.:9200.),
        a0((familyIn==2?106.:familyIn==1?190.:280.)*bodyScale,3.4),b1((familyIn==2?190.:familyIn==1?350.:465.)*bodyScale,7.8),b2((familyIn==2?282.:familyIn==1?430.:565.)*bodyScale,7.0),
        wood((familyIn==2?570.:familyIn==1?890.:1380.)*bodyScale,3.5),hill((familyIn==2?1430.:familyIn==1?2250.:2720.)*bodyScale,1.4),ratio(bowPosition),period(SR/f-.44),family(familyIn){}
    double tick(double bowVelocity,double relativePeriod,double pressure,double grain){
        double d=period*relativePeriod;
        double b=bridge.read(d*ratio),n=neck.read(d*(1.-ratio));
        double rb=-.9975*stringLoss(b),rn=-.999*n;
        double relative=bowVelocity-(rb+rn)+grain;
        double friction=.75+std::abs(relative)*pressure;
        friction=friction*friction;friction=min(1.,1./(friction*friction));
        double transfer=relative*friction;
        neck.write(rb+transfer);bridge.write(rn+transfer);
        double raw=b-dc(b);
        if(family==2)return edge(.18*raw+.40*a0(raw)+.50*b1(raw)+.45*b2(raw)+.35*wood(raw)+.85*hill(raw));
        if(family==1)return edge(.14*raw+.30*a0(raw)+.32*b1(raw)+.46*b2(raw)+.40*wood(raw)+.80*hill(raw));
        return edge(.11*raw+.15*a0(raw)+.28*b1(raw)+.36*b2(raw)+.42*wood(raw)+1.20*hill(raw));
    }
};
