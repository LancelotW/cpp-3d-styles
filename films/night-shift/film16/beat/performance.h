#pragma once
#include "rail.h"
namespace gazette::beat {
// A final pass at the radiocarpal joint. Radial deviation is small even
// when the hand is flexed. Rotate the whole hand with its forearm so
// that the thumb and the elbow continue to tell the same story.
inline V through(V a,V b,V v){
    V h=cross(a,b);double c=dot(a,b);
    return v+cross(h,v)+cross(h,cross(h,v))/max(1.e-8,1.+c);
}
inline void finishArm(Officer& o,const Page& p,int id,int i){
    Hand& h=o.hand[i];V shaft=norm(h.wrist-h.elbow);
    V d=norm(h.tip-h.wrist),n=plane(h.up,d);
    auto hand=[&](V dir,V back){
        d=norm(dir);n=plane(back,d);
    };
    double t=p.time;
    if(id==0&&!i&&(p.shot==Beckon||p.shot==Reach||p.shot==Return)){
        // An open, supinated hand. The fingers curl on the two beats
        // independently of the forearm. The second request is firmer.
        double ready=pulse(21.801,22.528,25.124,26.196,t);
        double call1=pulse(22.683,23.024,23.12,23.55,t);
        double call2=pulse(23.65,23.968,24.084,24.59,t);
        double curl=.849*call1+call2;
        double give=pulse(24.964,26.362,30.793,32.315,t);
        V sing=norm(o.F*(.893-.827*curl)-o.Rt*(.264-.164*curl)+Y*(.379+.518*curl));
        V thumb=norm(-o.Rt+Y*(-.463+.434*curl)+o.F*(.028+.297*curl));
        V open=norm(cross(thumb,sing));
        V release=norm(shaft-o.Rt*.092+Y*(.034+.156*give));
        V let=norm(mix(release,plane(o.F,-o.Rt)+Y*(.206+.113*sin((t-26.5)*2.16))-.047*o.Rt,give));
        V up=norm(mix(-o.Rt+o.F*.226-Y*.067,-o.Rt+Y*.149+o.F*.11,give));
        if(t>30.3){
            double home=pulse(30.87,31.923,34.41,35.24,t);
            // As the walker turns, a half closed hand draws in under
            // the sternum. It does not drop limp from the wrist.
            let=norm(mix(let,shaft+o.Rt*.072-Y*.18,home));
            up=norm(mix(up,o.F*.581-o.Rt*.81+Y*.392,home));
        }
        hand(mix(let,sing,ready),mix(up,open,ready));
        double unsure=pulse(27.733,28.117,28.203,28.573,t);
        double second=pulse(29.263,29.737,29.884,30.348,t);
        h.fold=mix(.379-.256*give+.079*unsure+.155*second,.073+.522*curl,ready);
        h.spread=mix(.193+.312*give,.463-.327*curl,ready);
    }else if(id==1&&!i){
        // The grip takes the radio toward the body. The long axis of
        // the instrument remains within a palm's breadth of vertical.
        double low=p.shot==Hush?smooth(roofcue::switchOff,roofcue::radioDown,t):1.-o.radio;
        V thumb=norm(Y-o.F*(.074+.045*low)-o.Rt*(.057-.04*low));
        V direction=norm(plane(shaft,thumb)+o.F*(.671-.436*low));
        hand(direction,norm(cross(thumb,direction)));
    }
    V r=norm(cross(d,n));
    double freedom=id==0&&i?(p.shot==Hush?pressed(o,p):smooth(.527,.946,seat(o,p))):0.;
    double bend=std::atan2(dot(shaft,n),dot(shaft,d));
    double side=std::atan2(dot(shaft,r),dot(shaft,d));
    double lateral=(id==1&&!i?.716:.38)+.472*freedom;
    double vertical=(id==1&&!i?.983:.694)+.196*freedom;
    // Limit in the actual palm frame, not merely in screen projection.
    double rate=max(abs(bend)/vertical,abs(side)/lateral);
    if(rate>.961){
        double excess=rate-.961;
        double f=1.-(.961+.039*excess/(excess+.039))/rate;
        V q=norm(mix(d,shaft,f));
        V b=through(d,q,n);d=q;n=plane(b,d);
    }
    h.up=n;h.tip=h.wrist+d*(.175*o.scale);h.palm=h.wrist+d*(.073*o.scale);
}
}
