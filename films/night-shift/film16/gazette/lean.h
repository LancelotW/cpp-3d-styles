#pragma once
// The right hand stays planted on the corner while the left turns to
// quiet the men. When the racket dies the weight travels from this hand
// to the far heel. The hips lead the small step back from the edge.
namespace gazette::watch {
using namespace wire::twins;
inline double retreat(double t){
    double x=t-49.81;
    return 119.598+.139*(t-48.)+.605*(x+std::sqrt(x*x+.027));
}
inline void inkHand(Hand& h,V wrist,V direction,V normal,V plane,double spread,double fold,Hold how){
    V line=norm(direction),back=norm(normal-line*dot(normal,line));
    V arc=wrist-h.anchor;
    if(len(arc)>.598)wrist=h.anchor+norm(arc)*.598;
    h.wrist=wrist;h.up=back;h.spread=spread;h.fold=fold;h.style=how;
    h.elbow=hinge(h.anchor,wrist,plane,.311,.293);
    h.palm=wrist+line*.067;
    h.tip=wrist+line*.166;
}
inline void lean(Officer& o,double t){
    double stop=smooth(51.03,49.71,t);
    double pulse=bell(t,48.14,48.91,50.77,52.21);
    double rock=bell(t,48.46,49.11,49.67,51.06);
    double twist=.146+.602*pulse-.07*rock;
    double step=1.-stop;
    V oldNeck=o.neck;
    auto oldHip=o.hip;
    V facing=o.F*std::cos(twist)-o.Rt*std::sin(twist);
    V tilted=norm(Y+o.F*(.346*stop+.039+.025*rock)+o.Rt*(.113*stop+.081*pulse-.019));
    o.B=tilted;
    o.A=norm(facing-tilted*dot(facing,tilted));
    V side=norm(cross(o.A,tilted));
    o.S=side*.917;
    // Keep the pelvis above a real supporting foot, still leaning into
    // the ledge. Only the chest and the left shoulder turn all the way.
    o.hip+=o.Rt*(.034*stop-.029*rock-.021*step)+X*(.014*stop)-Y*(.012*stop+.009*rock);
    for(int i=0;i<2;i++){
        auto& l=o.leg[i];double sign=i?1.:-1.;
        l.hip+=o.hip-oldHip+(side-o.Rt)*(.031*sign);
        l.knee=hinge(l.hip,l.ankle,o.F+o.Rt*(.113*sign),.443,.437);
    }
    o.neck=o.hip+tilted*.576+o.F*(.037*stop+.018*rock);
    o.face+=o.neck-oldNeck+o.A*(.034*pulse)+Y*(-.014*stop+.006*rock);
    o.head.o=o.face;
    for(int i=0;i<2;i++){
        double signal=i?1.:-1.;
        o.hand[i].anchor=o.neck-o.B*(.059+.008*i)-o.A*.007+side*(.159*signal);
    }
    auto& brace=o.hand[1];
    V rail{span+.269,northRise+.042,-.784};
    double release=smooth(49.78,51.22,t);
    V path=mix(rail,o.hip+o.Rt*.256+o.F*.112+Y*.089,release);
    path+=Y*(.184*std::sin(pi*release))-X*(.029*std::sin(pi*release));
    double curl=smooth(.143,.971,release);
    V aim=mix(-X-Y*.126,-Y*.96+o.F*.178-o.Rt*.315,curl);
    V up=mix(Y,-o.Rt+o.F*.405,curl);
    inkHand(brace,path,aim,up,-o.F*.708+o.Rt*.736-Y*(.52-.31*release),
            .213-.118*release,.068+.545*curl,release<.127?Rail:Relaxed);
    auto& left=o.hand[0];
    V rest=o.hip+o.F*(.171-.072*step)-o.Rt*(.113+.079*step)+Y*(.193-.079*step);
    V d=norm(o.Rt*(.49-.33*step)+o.F*(.548-.112*step)-Y*(.552+.223*step));
    inkHand(left,rest,d,-o.Rt*.48+Y*.69+o.F*.215,-o.F-o.Rt*.387,.14,.664,Relaxed);
}
}
