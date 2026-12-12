#pragma once
#include "bearing.h"
#include "cues.h"

namespace gazette::beat {
// The men on the roof. All three stand on measured shoe prints. The
// legs are solved *after* the weight shift. Shoulder turn is shared by
// the pelvis, ribs and neck, with the eyes a few frames ahead.
namespace roof {
using namespace roofcue;
inline double ease(double a,double b,double t){
    double u=sat((t-a)/(b-a));
    return u*u*(3.-2.*u)+1.25*u*u*(1.-u)*(1.-u)*(2.*u-1.);
}
inline V arc(V a,V b,V via,double k){return norm(mix(a,b,k)+via*(4.*k*(1.-k)));}
inline void footprint(Leg& f,V at,V dir,double pitch,double lift,double size){
    f.step={at,dir,pitch,lift};
    f.axis=dir*cos(pitch)+Y*sin(pitch);f.up=Y*cos(pitch)-dir*sin(pitch);
    f.across=cross(dir,Y);
    double h=std::max(.0,-sin(pitch)*.189)+std::max(.0,sin(pitch)*.074);
    f.ankle=at+Y*((.087+lift+h)*size);
    f.heel=f.ankle+(-.066*f.axis-.083*f.up)*size;
    f.toe=f.ankle+(.187*f.axis-.073*f.up)*size;
}
inline void suit(Officer& o,V hips,V slant,double yaw,double twist,double width,double stretch){
    V lower=rotate(o.Rt,Y,twist);
    // The shorter leg sets the height, avoiding a stiff knee or a
    // sliding ankle as the load crosses from right to left.
    for(int i=0;i<2;++i){
        auto& l=o.leg[i];V p=hips+lower*((i?1.:-1.)*width);
        double dy=sqrt(max(.07,sq(.876*o.scale)-len2(hori(p-l.ankle))));
        double excess=p.y-l.ankle.y-dy;
        hips.y-=.5*(excess+sqrt(sq(excess)+.000009));
    }
    o.hip=hips;
    for(int i=0;i<2;++i){
        auto& l=o.leg[i];double j=i?1.:-1.;
        l.hip=hips+lower*(j*width);
        l.knee=hinge(l.hip,l.ankle,l.step.dir+lower*(.079*j),.443*o.scale,.437*o.scale);
    }
    o.B=norm(slant);o.A=plane(rotate(o.F,Y,yaw),o.B);o.S=norm(cross(o.A,o.B));
    o.neck=hips+o.B*(.565*o.scale)+o.F*stretch;
}
inline void lineOfSight(Officer& o,const Page& p,int id,V mark){
    V eye=norm(mark-(o.neck+Y*.109));
    V ear=norm(cross(eye,Y));
    o.head={o.neck,ear,norm(cross(ear,eye)),eye};
    observe(o,p,id);
}
// The free elbow starts to open before the palm rises. Describe this
// arm from shoulder to fingertips: interpolating a free hand in a
// straight line can cause the elbow to turn inside out near the chest.
inline void signal(Officer& o,const Page& p){
    double t=p.time;
    double start=ease(lift+.018,stop-.026,t),rise=ease(lift-.051,stop,t);
    double down=ease(lower,level,t),release=ease(50.79,51.94,t);
    double fade=ease(50.883,52.07,t);
    double rebound=pulse(49.767,50.043,50.145,50.519,t);
    double rest=1.-release;
    V F=o.F,L=-o.Rt;
    auto local=[&](double f,double y,double side){return norm(F*f+Y*y+L*side);};
    V shoulder=o.neck-o.S*(.179+.009*start*rest)+o.A*(.009+.022*rise*rest)
                  -o.B*(.067-.014*start*rest+.013*down*rest);
    V upper=arc(local(-.656,-.694,.213),local(-.088,-.487,.906),L*.116,start);
    upper=norm(mix(upper,local(-.271,-.514+.056*rebound,.84),down));
    upper=arc(upper,local(-.536,-.79,.292),L*.098,release);
    V fore=arc(local(.92,-.326,-.204),local(.222,.916,.35),L*.171+F*.269+Y*.156,rise);
    fore=arc(fore,local(-.344,.355+.117*rebound,.904),L*.071,down);
    fore=arc(fore,local(.943,-.306,-.163),F*.589+Y*.369-L*.14,fade);
    V elbow=shoulder+upper*.311;
    V wrist=elbow+fore*.293;
    double palmUp=ease(lift-.012,stop+.028,t);
    double press=ease(lower+.04,level+.023,t);
    V dir=arc(local(.627,-.739,-.331),local(.053,.994,.106),L*.165+F*.334+Y*.149,palmUp);
    V back=arc(local(.681,.184,.712),local(.813,.021,-.584),F*.54,palmUp);
    dir=arc(dir,local(-.24,.012+.136*rebound,.972),L*.066,press);
    back=arc(back,local(.302,.951,.073),F*.199,press);
    dir=arc(dir,local(.49,-.772,-.441),F*.52+Y*.16-L*.15,fade);
    back=arc(back,local(.481,-.218,.856),F*.36,fade);
    dir=norm(mix(dir,fore,.414*pulse(51.18,51.452,51.62,51.966,t)));
    auto& h=o.hand[0];
    h.anchor=shoulder;h.elbow=elbow;h.wrist=wrist;h.tip=wrist+dir*.175;h.up=plane(back,dir);
    h.fold=mix(mix(mix(.372,.048,palmUp),.093+.025*rebound,press),.312,fade);
    h.spread=mix(mix(mix(.117,.29,palmUp),.18,press),.136,fade);
    h.style=Extend;
    finishArm(o,p,0,0);
}
// The other hand keeps the man over the drop, then lets go in two
// stages. First the fingertips unhook. The wrist skims over the coping
// while the elbow folds behind the ribs, then it falls beside the hip.
inline void support(Officer& o,const Page& p){
    double t=p.time;
    double q=ease(peel,freeHand,t),peeling=ease(peel,peel+.246,t);
    double loose=ease(peel+.395,freeHand-.044,t);
    V a=o.neck+o.S*.181-o.B*(.057+.016*(1.-q))+o.A*.014+o.F*(.013*(1.-q));
    V rest=o.hip+o.Rt*.272+o.F*.073+Y*.026;
    V w=cubicPoint(planted,{41.35,2.05,-.866},{41.841,2.018,-.906},rest,q);
    double clearance=pulse(50.288,50.559,50.824,51.131,t);
    w+=Y*(.023*peeling*(1.-q)+.029*clearance)+X*(.044*clearance)
       -Z*(.074*sq(sin(pi*q)));
    // As the wrist crosses the arm's midline, roll the plane
    // towards the back. Keep the elbow guide clear of the line
    // from shoulder to wrist to avoid a snap on the way down.
    double roll=ease(peel+.117,peel+.607,t);
    V hint=norm(o.Rt*(.831-.214*roll)-o.F*(.306+.961*roll)-Y*(.237-.099*roll));
    V d=arc(handaxis,-Y+o.F*.184+o.Rt*.014,o.F*.077,loose);
    V back=arc(handback,o.Rt+o.F*.31,o.Rt*.245,loose);
    fitArm(o,1,a,w,d,back,hint);
    auto& h=o.hand[1];h.style=q<.078?Rail:Relaxed;
    double uncurl=ease(peel+.147,freeHand-.132,t);
    h.fold=.086+.27*uncurl;h.spread=.43-.32*uncurl;
    finishArm(o,p,0,1);
}
inline void sergeant(Officer& o,const Page& p){
    double t=p.time;
    double twist=pulse(turn+.102,49.064,50.812,51.979,t);
    double give=pulse(49.17,49.797,49.927,50.274,t);
    double settled=ease(49.986,51.204,t);
    double load=pulse(50.113,50.968,51.147,51.626,t);
    double change=pulse(51.084,51.622,51.782,52.302,t);
    double step=ease(rightHeel-.592,rightHeel,t),other=ease(leftHeel-.438,leftHeel,t);
    o.F=norm(-X+.169*Z);o.Rt=cross(o.F,Y);
    V footA=mix(V{42.056,northDeck,-.464},V{42.216,northDeck,-.487},other);
    V footB=mix(V{41.863,northDeck,-.742},V{42.28,northDeck,-.813},step);
    auto move=[&](int i,V foot,double k,double stride){
        double arc=sin(pi*k),s=arc*arc;
        V axis=norm(-X+Z*(i?-.016:.225));
        footprint(o.leg[i],foot,axis,.136*arc*cos(pi*k),s*stride,o.scale);
    };
    move(0,footA,other,.038);move(1,footB,step,.061);
    V hips=mix(V{41.99,1.676,-.632},V{42.239,1.708,-.644},ease(50.64,52.102,t));
    hips+=o.Rt*(-.035*twist-.051*load+.046*change)+o.F*(.008*twist-.024*give);
    hips.y+=.004*sin(3.1*t)-.012*pulse(48.184,48.468,48.52,48.991,t)-.011*give
            -.021*load+.004*sin(pi*step)-.016*change+.006*sin(pi*other);
    double yaw=.084+.768*twist-.047*give-.048*change;
    V tilt=Y+o.F*(.032+(.315-.098*twist)*(1.-settled)+.014*give)
            +o.Rt*(.065-.125*twist-.032*load+.026*change);
    suit(o,hips,tilt,yaw,.216*twist-.078*change,.095,.009+.02*(1.-settled));
    o.brace=1.-ease(peel,freeHand,t);
    lineOfSight(o,p,0,{36.02,3.787,.532});
    signal(o,p);support(o,p);
}
inline void partners(Officer& o,const Page& p,int id){
    bool radio=id==1;double t=p.time;
    double notice=radio?pulse(48.948,49.491,50.283,51.354,t):pulse(49.096,49.612,50.463,51.426,t);
    double drift=radio?ease(switchOff,radioDown,t):ease(callEnds-.112,soleDown+.336,t);
    double settle=radio?pulse(49.816,50.17,50.243,50.816,t):pulse(50.096,50.387,50.437,50.833,t);
    double breath=sin((radio?3.17:2.61)*t+.713);
    o.F=norm(-X-Z*(radio?.262:.344));o.Rt=cross(o.F,Y);
    V centre=radio?V{44.121,northDeck,.999}:V{45.643,northDeck,2.336};
    double foot=ease(soleUp,soleDown,t);
    double over=pulse(49.486,49.937,50.144,50.647,t);
    for(int i=0;i<2;i++){
        double j=i?1.:-1.;
        V place=centre+o.Rt*(j*(radio?.204:.163))+o.F*(j*(radio?.098:-.132));
        double stride=0,pitch=0,lift=0;
        if(!radio&&!i){
            stride=foot;place-=o.F*.155*foot;place-=o.Rt*.035*foot;
            pitch=.164*sin(2.*pi*foot);lift=.042*sq(sin(pi*foot));
        }
        V axis=norm(o.F+o.Rt*(j*(.154+.062*stride)));
        footprint(o.leg[i],place,axis,pitch,lift,o.scale);
    }
    V hips=centre+Y*(radio?.891:.901)+o.Rt*(radio?-.048+.111*drift:-.05+.082*drift+.079*over);
    hips+=o.F*(radio?.038-.068*drift:.057-.133*drift-.049*over);
    hips.y+=.004*breath-.022*settle+.014*drift-(radio?.008:.029)*notice;
    V tilt=Y+o.F*((radio?.104:.256)*(1.-drift)+.03*drift+.017*settle)
              +o.Rt*((radio?-.071:.05)+notice*.046);
    suit(o,hips,tilt,radio?-.143-.187*notice:.127-.134*notice,radio?-.063:.032,
         radio?.115:.097,.012+.003*breath);
    lineOfSight(o,p,id,{35.431,3.339,-.041});
    posture(o,p,id);
}
} // roof
}
