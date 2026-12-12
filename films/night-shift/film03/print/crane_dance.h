#pragma once
#include <initializer_list>
namespace cranes { namespace relief {
struct Cue { double t,v; };
inline double track(double t,std::initializer_list<Cue> keys) {
    auto a=keys.begin();
    for(auto k=a+1;k!=keys.end();++k){if(t<k->t)return mix(a->v,k->v,sm(a->t,k->t,t));a=k;}
    return a->v;
}
inline double arc(double t,double start,double end){double u=span(t,start,end);return u*(1.-u)*4.;}
inline double spring(double t,double impact,double duration=.77){
    double u=span(t,impact,impact+duration);
    return 2.08*std::sin(1.39*pi*u)*std::exp(-2.46*u)*(1-sm(.73,1.,u));
}
inline double danceBeat(double t,int id){
    // Radian angle of the humerus in the coronal plane. The wrist and
    // vanes follow independently. Each leap has two heavy downstrokes.
    double a=t-id*(.3+.07*sm(2.6,4.5,t)+.03*sm(6.4,7.3,t)-.06*sm(8.4,10.6,t));
    return track(a,{{0,-.33},{.66,-.49},{1.24,-.88},{1.96,-1.34},
          {2.69,.64},{3.27,-1.18},{4.05,.44},{4.51,-1.11},
          {5.00,-.29},{5.68,-.79},{6.25,-.57},{6.99,-1.36},
          {7.81,.78},{8.52,-1.24},{9.38,.66},{9.85,-1.19},
          {10.23,-.63},{10.88,-1.34},{11.54,.89},{12.27,-1.23}});
}
inline void wings(Pose&p,double open,double theta,double oldTheta,double time){
    p.wingOpen=lim(open);p.beat=theta;p.flex=lim(oldTheta-theta,-1.3,1.3);
    p.fan=time;
}
inline Pose dance(double t,int id){
    Pose p=invite(8.,id);
    double one=2.30+.30*id,down=4.50+.38*id,two=7.40+.4*id,drop=9.85+.30*id,up=11.20+.35*id;
    double a=arc(t,one,down),b=arc(t,two,drop),c=span(t,up,12.54+.35*id);
    double l=sm(one,down,t),m=sm(two,drop,t),opening=sm(.18,1.77,t);
    double air=a+b,finish=c*(2-c);
    double gather=lift(t,one-.63,one)+lift(t,two-.62,two)+lift(t,up-.56,up);
    double land=spring(t,down)+spring(t,drop,.66);
    double x0=id?1215:585,dir=p.dir;
    double x1=x0-dir*(id?59:85),x2=x0-dir*(id?9:6);
    double lateral=35.*a-32.*b;
    p.body.x=mix(mix(x0,x1,l),x2,m)-dir*lateral+58*finish*(id?.47:1.);
    p.body.y+=-a*(id?223:259)-b*(id?282:215)-345*finish+63*gather+62*land+2.22*lilt(t*1.92);
    p.angle+=.161*gather+.147*land-.17*a-.093*b-.16*finish;
    p.angle+=.096*std::sin(2*pi*span(t,one,down))*(-a)+.15*std::sin(2*pi*span(t,two,drop))*b;
    p.airborne=air+finish;
    // Both fixed contacts are assigned explicitly before the body moves.
    // The lead toes skim the lake .13 seconds ahead of the other foot.
    for(int j=0;j<2;++j){
        double delay=j?0.:.13,lag=j?.08:.0,front=j?1.:-1.;
        double q1=span(t,one+lag,down+delay),q2=span(t,two+lag,drop+delay);
        double alpha=arc(t,one+lag,down+delay),beta=arc(t,two+lag,drop+delay);
        double q=sm(up+lag,12.31+.35*id,t),phase=q1+q2;
        double x=mix(mix(x0+dir*(j?50.:0.),x1+dir*(j?69.:-20.),H(q1)),x2+dir*(j?24.:-58.),H(q2));
        double d1=std::sin(2*pi*q1),d2=std::sin(2*pi*q2);
        x+=dir*((-68*alpha+41*beta)+front*(62*alpha+42*beta)-(d1*alpha+d2*beta)*76.-101*q);
        double y=920.-alpha*((id?223:259)+33+23*front)-beta*((id?282:215)+57-19*front);
        double dt=span(t,up+lag,12.54+.35*id);y-=366.*dt*(2.-dt)+q*(j?31.:62.);
        double angle=(alpha+beta)*1.61-1.03*((q1>.5?1:0)*alpha+(q2>.5?1:0)*beta)*sm(.5,.95,phase-std::floor(phase));
        angle+=1.62*q+.38*(d1*alpha+d2*beta);
        p.plant(j,{x,y},angle);
    }
    double t0=t-id*.31;
    double open=track(t0,{{.00,0},{1.99,1},{4.5,1},
        {5.42,.32},{5.84,.29},{6.43,.65},{6.99,1},{9.88,1},{10.35,.7},{10.98,1.}});
    wings(p,open,danceBeat(t,id),danceBeat(t-.235,id),t+1.84*id);
    // The partners alternate who is tallest. A slight neck fold through
    // the top of each jump keeps the other crown within sight.
    foldHead(p,{113,-339},{67,-221},{72,-328},{131,-115},.193,opening);
    double watch=air*.81+gather*.54+land*.38;
    foldHead(p,{163,-257},{79,-195},{105,-255},{124,-133},.572,watch);
    double search=through(t,down+.07,down+.69,two-.94,two-.31);
    foldHead(p,{178,-207},{72,-177},{111,-223},{128,-114},.46,search*(id?.9:.38));
    foldHead(p,{165,-364},{103,-226},{123,-333},{132,-113},-.23,finish);
    if(id){
        // The answering crane wheels after its partner as the print opens.
        double change=sm(10.45,11.58,t);
        p.look=std::cos(pi*sm(10.56,11.06,t));
        foldHead(p,{-114,-295},{7,-227},{-61,-308},{126,-129},-.12,change);
    }
    breath(p,t+id*.34,.94);p.ruffle+=1.31*gather+.82*land;
    p.eyes*=1-blink(t,one-.55)-blink(t,down+.16)-blink(t,drop+.12);
    return p;
}
inline double airBeat(double t,int id){
    double u=t-(id?.22+.07*std::sin(t*2.):0.);
    return track(u,{{-.44,.76},{.24,-1.29},{1.,.846},{1.74,-1.27},{2.44,.75},
         {3.21,-.43},{3.98,-.38},{4.31,-1.21},{5.05,.87},{5.88,-.53},
         {6.53,-.33},{6.95,-1.27},{7.73,.76},{8.4,-.54},{9.42,-.31}});
}
inline Pose air(double t,int id){
    Pose p;
    p.id=id;p.dir=1;p.airborne=1.;p.flight=1;
    p.size=(id?.716:.842)+.028*std::sin(.7*t+.4+id*1.21);
    double u=t-id*.22;
    double theta=airBeat(t,id);
    wings(p,1,theta,airBeat(t-.229,id),t+2.5*id);
    double swing=std::sin(1.07*t-.9*id),winglift=.65*airBeat(t-.35,id)+.35*theta;
    p.body={ (id?1324.:484.)+39*std::sin(.73*u+id*.97)+26*std::sin(1.24*u),
             (id?690.:490.)-67*std::sin(.66*t+.76*id)-27*winglift+42*std::cos(.92*t+.42*id)};
    p.angle=-.079-.066*std::cos(.89*t+id*.21)+.016*theta;
    p.yaw=.34*std::sin(.77*t-1.59*id);
    p.head={392.+4.5*swing,-44.+8.4*std::sin(1.57*u)+4.7*theta};
    p.neck={248.,-42.+7.*std::sin(1.71*u+.34)+2.7*theta};
    p.neckIn={163,-64.+6*std::sin(.91*u)};
    p.tipIn={341.,p.head.y-6.1-4.*std::cos(1.36*u)};
    p.billAngle=.062+.033*std::sin(1.48*t)+.037*(id?1.:-1.);
    p.eyes=1-blink(t,2.28+.24*id)-blink(t,7.88-.51*id);
    for(int j=0;j<2;++j){
        p.mount(j,{j?-290.:-309.,(j?52.:25.)+10.6*std::sin(u*1.17+.44*j)+6.1*airBeat(t-.27,id)},3.064+.1*std::sin(t*2+.75*j));
    }
    p.wind=.43*lilt(t);return p;
}
inline Pose settle(double t,int id){
    Pose fixed=printPose(id,true),p=fixed;
    double ground=.55+.49*id;double clock=t-ground;
    double rise=std::max(0.,-clock),compress=spring(t,ground,.94);
    double approach=lim(rise/1.31),rest=1-sm(4.33,6.58,t);
    p.body.y+=-353.*approach+65.3*compress;
    p.body.x+=p.dir*(-48*approach+9*compress);
    p.angle+=-.19*approach+.143*compress;
    for(int j=0;j<2;++j){
        Pt h=fixed.foot(j);double u=lim(((j?0.:.13)-clock)/1.24);
        h.y-=315.*u;h.x+=p.dir*(31.-109.*(1-j))*u;
        p.plant(j,h,u*(j?.29:1.49));
    }
    auto beat=[&](double v){return track(v,{{-1.36,.32},{-.61,-.65},{.03,-1.26},{.53,-.39},{1.01,-.85},{1.94,-.35},{3.35,-.05}});};
    double o=track(clock,{{-1.33,1.},{.14,1.},{.79,.74},{1.07,.65},{1.98,.33},{2.79,.117},{3.23,0.}});
    wings(p,o,beat(clock),beat(clock-.24),t+id*1.91);
    p.airborne=approach;
    double dip=through(clock,.04,.58,1.02,2.23);
    foldHead(p,{143,-306},{81,-204},{103,-294},{139,-112},.1,1.-sm(-.18,1.05,clock));
    foldHead(p,{174,-246},{90,-181},{108,-233},{132,-127},.454,dip);
    foldHead(p,id?Pt{122,-317}:Pt{107,-343},id?Pt{83,-211}:Pt{74,-209},id?Pt{86,-303}:Pt{77,-330},
      {127,-115},id?.041:.22,through(clock,1.31,2.83,3.21,5.29));
    if(!id){double h=through(clock,2.68,3.59,3.78,5.1);
        p.head=p.head+Pt{19.,34.}*h;p.tipIn=p.tipIn+Pt{20.,31.}*h;p.billAngle+=.136*h;}
    // Counter-rotation through the impact keeps the arriving bills clear.
    double balance=1.-sm(1.61,2.81,t);
    double correction=-balance*(p.angle+.025);
    p.head=turn(p.head,correction);p.tipIn=turn(p.tipIn,correction*.93);
    p.head.x-=23.6*balance;p.tipIn.x-=18.1*balance;
    p.neck.x-=18.6*balance;
    p.billAngle+=correction*.28;
    p.eyes*=1-blink(clock,.18)-blink(clock,2.46)-blink(clock,id?4.01:4.8,.28);
    breath(p,t+id*.33,rest*.71);p.wind+=o*.38;p.ruffle+=1.43*compress+.92*lift(t,2.26,4.25);
    return p;
}
} }
