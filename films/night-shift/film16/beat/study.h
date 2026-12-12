#pragma once
#include "edition.h"
#include "cues.h"
// All motion in this file uses the cut clock. The eye finds the next
// subject before the head moves. At the end the mouth gives him away.
namespace gazette::beat {
inline double pulse(double a,double b,double c,double d,double t){return smooth(a,b,t)*smooth(d,c,t);}
inline double beatAt(double x,double t,double delay=.0){double q=t-x-delay;return smooth(-.046,.010,q)*smooth(.131,.029,q);}
struct Intent{
    double turn=0.,bank=0.,nod=0.,look=0.,high=0.,lift=0.,listen=0.,jaw=0.,bite=0.,open=0.,still=0.,happy=0.,blink=0.,point=0.,release=0.,wonder=0.;
    Intent(const Officer& o,const Page& p,int who){
        double t=p.time;
        if(!who){
            double reflect=smooth(30.29,31.16,t);
            double change=pulse(30.23,30.58,31.12,32.94,t);
            double stretch=pulse(26.03,27.22,30.39,31.63,t);
            double crook=.81*pulse(22.6,22.99,23.11,23.56,t)+pulse(23.65,23.95,24.06,24.52,t);
            if(t<=37.){
                turn=-(.106+.086*crook+.063*sin(4.21*t))*pulse(21.45,21.87,24.87,25.96,t);
                bank=.025*sin(2.41*t)-.036*stretch+.053*change;
                nod=.023-.058*crook+.026*stretch+.041*change-.079*pulse(32.24,32.91,33.16,34.16,t);
                look=.035+.185*stretch-.215*change+.17*pulse(32.14,32.56,32.91,34.2,t);
                high=-.14+.3*pulse(23.,25.1,29.98,31.,t)+.46*change;
                listen=.54*stretch;lift=.2+.24*stretch+.41*change+.292*pulse(32.1,32.5,33.8,34.49,t);
                bite=.56+.38*stretch-.433*reflect;
                wonder=.68*change+.61*pulse(32.2,32.54,33.76,35.1,t);
                open=.22+.29*crook+.39*stretch+.54*change-.19*reflect;
                happy=smooth(33.58,35.81,t)*.43;
                blink=beatAt(22.68,t)+beatAt(26.284,t)+beatAt(31.819,t)+beatAt(33.19,t);
            }else if(p.shot==Hush){
                // Eyes, then the little shift at the jaw, finally his arm.
                double cut=pulse(roofcue::turn,48.839,50.832,51.961,t);
                double dart=pulse(47.989,48.151,48.295,48.729,t);
                double back=pulse(50.717,50.906,51.384,51.971,t);
                turn=-1.733*cut-.047*pulse(48.51,48.812,48.938,49.286,t);
                bank=.014-.085*cut+.057*pulse(49.01,49.7,50.4,51.1,t);
                nod=-.045-.09*pulse(48.11,48.34,48.444,48.811,t)-.163*cut-.044*pulse(49.18,49.57,49.73,50.41,t)+.05*smooth(51.,52.4,t);
                look=-.058-.882*dart+.923*back-.805*cut-.084*pulse(49.26,49.45,49.77,50.1,t);
                high=.123-.063*cut-.166*pulse(49.21,49.41,49.93,50.03,t);
                // A brief tip of the chin above the raised shoulder.
                // His eyes stay with the other men as the hand settles.
                double stilling=pulse(48.338,48.857,49.204,49.677,t);
                nod+=.089*stilling;
                high-=.235*stilling;
                lift=.3+.64*pulse(48.,48.207,48.567,49.046,t)+.133*pulse(49.18,49.36,49.44,49.85,t);
                listen=.16+.44*cut;open=.127+.107*cut;
                still=pulse(48.49,48.93,50.51,51.05,t);
                bite=.277+.347*cut-.197*smooth(50.5,51.93,t);
                blink=beatAt(48.349,t)+beatAt(50.681,t)+beatAt(51.717,t);
                happy=.07+.8*smooth(50.792,52.23,t);
                wonder=.35+.25*smooth(50.78,52.35,t);
            }else happy=.46;
        }else if(who==1){
            double see=pulse(48.934,49.517,50.31,51.453,t);
            double dart=pulse(48.866,49.038,49.244,49.681,t);
            turn=.446*see-.055;bank=-.023-.041*see;
            nod=-.067-.205*see-.082*pulse(49.38,49.695,49.79,50.348,t);
            look=.083+.807*dart-.031*see-.273*pulse(50.13,50.29,50.43,51.27,t);
            high=.12-.32*see;listen=.45;lift=.16+.641*pulse(48.862,49.238,49.547,50.18,t);
            open=.37*smooth(49.475,49.075,t);blink=beatAt(49.636,t)+beatAt(51.566,t);happy=.51*smooth(49.63,52.2,t);
        }else{
            double voice=p.shot==Hush?smooth(49.603,49.256,t):1.;
            double side=pulse(49.1,49.569,50.014,51.3,t);
            turn=.358*side-.023;bank=-.06+.11*side;
            nod=-.089-.151*side+.036*voice*sin(12.7*t);
            look=.12+.56*pulse(48.983,49.17,49.33,49.66,t)-.18*smooth(50.,51.4,t);
            high=.28-.36*side;lift=.47+.39*side;listen=.16+.38*voice;
            blink=beatAt(49.29,t)+beatAt(50.81,t);
            open=voice*(.795+.163*sin(16.7*(t-48.))+.045*cos(8.274*t));
            happy=.36*smooth(49.8,51.78,t);
        }
        blink=sat(blink);open=sat(open);jaw=open*(who==2?13.:5.1);
    }
};
inline void observe(Officer& o,const Page& p,int id){
    Intent a(o,p,id);
    V up=norm(o.head.v),fore=norm(o.head.w),ear=norm(o.head.u);
    double yaw=a.turn;
    if(!id&&(p.shot==Reach||p.shot==Return)){
        // Track the retreating man, then let the eyes lead a glance
        // up at the pole. The nod ends a little after the pole passes.
        double t=p.time;
        V aim=o.aim+Y*.074;
        double check=pulse(32.674,33.376,33.606,34.608,t);
        fore=norm(aim-(o.neck+Y*.116)+Y*(.41*check));
        ear=norm(cross(fore,Y));up=norm(cross(ear,fore));
        a.nod+=.041*check-.073*pulse(30.317,31.158,31.264,32.271,t);
    }
    // A human turn pivots at the atlas. Only the last part of the chin's
    // arc is a movement of the head relative to the shoulders.
    fore=rotate(fore,Y,-yaw);ear=rotate(ear,Y,-yaw);up=rotate(up,Y,-yaw);
    fore=rotate(fore,ear,a.nod);up=rotate(up,ear,a.nod);
    ear=rotate(ear,fore,-a.bank);up=rotate(up,fore,-a.bank);
    double scale=o.scale*(p.roofDetail()?(id==1?1.067:id==2?1.014:1.044):(id==1?1.035:id==2?.972:1.));
    double crane=(p.shot==Hush?.013:.0);
    V p0=o.neck+o.A*(.014+crane)+o.B*(id==1?.037:.045);
    V eye=p0+up*(id==1?.077:.084)*o.scale+fore*.034;
    if(id==0)eye+=o.F*(.012*o.brace)+o.B*(.0028*sin(7.83*p.time));
    if(!id&&p.shot==Hush){
        double look=pulse(48.136,48.794,50.897,52.084,p.time);
        eye+=o.B*(0.0098*look)-o.F*(.0061*look);
    }
    if(id==2)eye+=o.A*(.015+.023*a.open);
    o.face=eye;o.head={eye,ear*scale,up*scale,fore*scale};
    o.chin=o.head.p(0,-.111,.084);o.top=o.head.p(0,.16,.024);
}
}
