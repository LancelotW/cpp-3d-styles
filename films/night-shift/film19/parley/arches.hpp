#pragma once
#include "splash.hpp"
namespace play {
using namespace liquid;
struct Cue {
   double send,time,voice,lift,mouth,thickness,width;
   int side,id;
   bool calf()const{return id<2;}
   bool flood()const{return id&1;}
   double arrival()const{return send+time;}
   double end()const{return arrival()+voice;}
   double weight()const{return calf()?.503:1.;}
   P target(double t)const{
       auto g=giants::pose(t,-side,calf());
       if(calf())return g.brow+g.vectorToWorld({5.,-4.61});
       auto m=crowns::marks(g);
       return side==RED?mix(m.crown,m.pin,.47):m.pin;
   }
   uint32_t salt()const{return 82371u+id*66269u;}
};
constexpr std::array<Cue,4> notes={{
    {121.75,.54,.733,38.,1.51,2.83,5.61,RED,0},
    {126.40,.63,.721,65.,2.22,11.87,43.0,BLUE,1},
    {151.25,.83,1.114,136.,4.81,11.14,34.,RED,2},
    {162.50,.88,1.262,161.,4.96,21.71,99.,BLUE,3}
}};
inline const Cue* cue(double t){
    for(int i=3;i>=0;i--){ auto& c=notes[i]; if(t>=c.send&&t<c.end()+(c.calf()?3.493:4.312))return &c;}
    return nullptr;
}
inline P wind(double a){return vec(a);}
inline double power(double u,double e){return std::pow(max(0.,u),e);}
struct Parcel {
   P tip,goal;
   double slope,pressure;
};
// Each drop remembers where the trunk was and the angle of the two little
// nostrils at emission. A release is sampled only along its own short clock.
// The coherent stream is the locus of those independent parcels in flight.
struct Stream {
    Cue c;
    static constexpr int n=36;
    std::array<Parcel,n+1> book;
    double t;
    P target;
    Stream(const Cue& q,double stamp):c(q),t(stamp),target(q.target(q.arrival())){
        for(int k=0;k<=n;k++){
            double u=k/double(n),a=u*c.voice;
            auto g=giants::pose(c.send+a,c.side,c.calf());
            double size=g.width(1.)*.5;
            double ratio=g.jet.y/g.jet.x;
            P flare=step(.081,.883,u)*c.width*(c.calf()?.261:.597)*P{
                .226*sin(u*6.7+c.id*1.18)+.166*sin(9.762*u+.337),
                .332*sin(9.58*u+.44)-.19*cos(13.01*u+c.id*1.46)};
            double gush=(1.+.144*sin(11.2*u+.929*c.id)+.056*sin(27.66*u+c.id*.8));
            auto at=c.target(c.arrival()+min(.89,a));
            book[k]={g.tip+g.jet*.069*size,mix(target,at,.226)+flare,ratio,gush};
        }
    }
    Parcel emitted(double a)const{
        double f=sat(a/c.voice)*n;
        int j=min(int(f),n-1);
        double k=f-j;
        const auto& l=book[j];const auto& r=book[j+1];
        return {mix(l.tip,r.tip,k),mix(l.goal,r.goal,k),mix(l.slope,r.slope,k),mix(l.pressure,r.pressure,k)};
    }
    // Slight foreshortening at the far end of the ballistic arc. Match
    // the emitter tangent at the very lip, then let gravity have its way.
    P arc(const Parcel& q,double u)const{
        P d=q.goal-q.tip;
        double drag=c.calf()?.19:.301;
        double lift=4.*c.lift;
        double aim=d.x*q.slope*(1.+drag)-(d.y-lift);
        double corrected=std::clamp(aim,-1.67*c.lift,1.98*c.lift);
        double v=1.-u;
        double roll=corrected*u*power(v,6.);
        return q.tip+P{d.x*(u+u*v*drag),d.y*u-lift*u*v+roll};
    }
    P at(double emission,double u,double across,double up,double arcBias=0)const{
        auto q=emitted(emission);
        P p=arc(q,u);
        double scale=c.width*(.061*u+.949*u*sqrt(max(u,0.)));
        return p+P{scale*across,scale*up-4.*u*(1.-u)*c.width*arcBias};
    }
    void body(int band,int count,double opening,double closing,double duration,double radius,double power0,int seed)const{
        double u0=max(.0,(t-c.send-closing)/duration),u1=min(1.,(t-c.send-opening)/duration);
        if(u0>=u1||u1<.0001||u0>1.)return;
        bool core=band==0;
        int flank=c.side;
        Dice d(seed);
        double q=band/double(max(1,count));
        double off=core?0.:q;
        double shove=core?0.:d.f(-.539,.492);
        double arch=core?0.:d.f(-.26,.251)-.2*q;
        double freq=d.f(9.,27.),phase=d.f(.0,tau);
        double slosh=core?.041:(c.calf()?.07:.123);
        double rise=power0*step(.0,.043,u1-u0);
        double weight=core?1.:d.f(.654,.955);
        auto point=[&](double f){
            double u=mix(u0,u1,f);
            double born=t-c.send-duration*u;
            double ripple=sin(phase+born*freq);
            P A=at(born,u,shove*flank,off,arch);
            double wind=c.width*u*(.126+.903*u);
            double twist=slosh*(ripple*.695+.293*cos(23.*born-.1*phase));
            return A+P{wind*.72*(.618*twist+.033*sin(6.9*u+phase)),wind*twist};
        };
        auto size=[&](double f){
            double u=mix(u0,u1,f),born=t-c.send-duration*u;
            auto q=emitted(born);
            double push=step(.0,.062,born-opening);
            double start=core?.233:.097;
            double decay=step(.0,c.flood()?.238:.168,closing-born);
            double r=mix(c.mouth,c.thickness,power(u,1.218));
            r*=1.-.95*step(core?.932:.843,1.,u);
            double knot=1.+.115*sin(freq*born+phase)+.076*cos(43.19*born)+.093*sin(12.941*u+.776);
            return r*radius*weight*(start+(1.-start)*push)*decay*q.pressure*knot;
        };
        int dots=std::clamp(int(133.*(u1-u0)),13,127);
        filament(point,size,dots,core?.623:.737,rise,true);
        P front=point(1.);
        double head=std::min(c.thickness*.434,.99*size(.946));
        if(u1<.996&&head>.011)drop(front,point(1.)-point(.96),head,.618,.92,rise);
        if(core){
            for(int i=0;i<6;++i){
                Dice d(seed+1361*i);
                double w=d.f(-1.,1.),rate=d.f(9.,18.),chase=d.f(0.,tau);
                auto ridge=[&](double a){
                    P x=point(a);
                    P normal=norm(point(a+.00042)-point(a-.00042)).perp();
                    double u=mix(u0,u1,a);
                    return x+normal*(size(a)*(w+.066*sin(rate*u-10.4*t+chase)));
                };
                double value=step(.0,.31,u1-u0);
                Opacity drawn(rise*d.f(.36,.77));
                swipe(.02,.946,c.mouth*d.f(.061,.23)*value,i%4?waterPearl:darkLip,46,ridge);
            }
        }
    }
    void jets(bool behind)const{
        if(t>c.end()+.27)return;
        int n=c.flood()?8:(c.calf()?1:4);
        if(c.id==3)n=12;
        int start=behind?-n:0;
        int end=behind?-1:n;
        for(int i=start;i<=end;i++){
            int seed=int(c.salt())+i*6137;
            Dice d(seed);double h=abs(i)/double(n);
            double opening=d.f(.012,.076)+.069*h;
            double closure=c.voice*(1.-d.f(.01,.23)*h);
            double duration=c.time*(1.+.081*h+d.f(-.012,.112));
            double width=d.f(.164,.659)*(1.-.421*h);
            double alpha=d.f(.459,.86);
            if(i==0){
                body(0,n,0,c.voice,c.time,1.,.963,seed);
                continue;
            }
            body(i,n,opening,closure,duration,width,alpha,seed);
        }
        // Fine transparent ropes part from the main stream, stretch,
        // acquire a round end and break. They never spring off the lip
        // at a direction unrelated to the active nostril.
        int extra=c.id==0?19:c.id==1?71:c.id==2?54:149;
        for(int i=0;i<extra;i++){
            if(bool(i%2)!=behind)continue;
            int seed=c.salt()+326831+i*22177;
            Dice d(seed);
            double a=d.f(-.31,.78)*c.voice;
            double b=a+d.f(.079,.31)*c.voice;
            if(b<.012||a>c.voice-.06)continue;
            a=std::max(.014,a);
            double begin=d.f(.131,.921);
            d.f(); // keep the independent strand and the small drops in register
            double life=c.time*(1.019+.124*begin);
            if((t-c.send-a)/life<begin)continue;
            double u=min(1.,(t-c.send-a)/life),w=max(0.,(t-c.send-min(c.voice,b))/life);
            w=max(begin,w);
            if(w+.004>=u)continue;
            double strength=step(.0,.056,u-w);
            int row=d.p(.571)?1:-1;
            double spin=d.f(.096,.921);double offset=d.f(.119,1.37)*row;
            double head=d.f(.591,1.342),bias=d.f(-.118,.471);
            auto point=[&](double s){
                double r=mix(w,u,s),born=t-c.send-r*life;
                return at(born,r,spin-.4,offset+sin(6.3*born+seed)*.051,bias);
            };
            double amp=strength*c.mouth*d.f(.077,.413);
            auto thick=[&](double s){return amp*(1.407-s*.813)*(.774+.226*sin(8.*s+i))*power(max(.0,4.*s*(1.-s)),.369);};
            filament(point,thick,14,.766,d.f(.511,.829)*strength,false);
            if(u<.991)drop(point(1.),(point(1.)-point(.821))*9.,amp*head,1.1,1.,strength);
        }
    }
    void particles(bool behind)const{
        int count=c.id==0?223:c.id==1?847:c.id==2?833:2270;
        if(t>c.end()+.71)return;
        for(int i=0;i<count;i++){
            if(bool(i%2)!=behind)continue;
            Dice d(c.salt()+917u+i*31471u);
            double birth=c.voice*power(d.f(),1.25);
            double age=t-c.send-birth;
            if(age<0.)continue;
            double offset=(d.f()+d.f()-1.)*1.97;
            double convergence=d.f();
            double life=c.time*(1.036+.157*abs(offset)+.14*convergence);
            double u=age/life;
            if(u>1.15||u<.053)continue;
            double k=step(.053,.237,u)*step(1.15,.869,u);
            double size=(.24+2.27*power(d.f(),3.59))*c.weight();
            if(c.id==0)size*=.787;
            if(screen(size)*k<.183)continue;
            double x=d.f(-.73,.61)*c.side;
            double loft=d.f(-.44,.71);
            P p=at(birth,u,x,offset,loft);
            P velocity=(p-at(birth,u-.004,x,offset,loft))/(.004*life);
            double stage=step(0.,.46,u);
            p.y+=stage*d.f(1.,8.)*u*u*c.weight();
            drop(p,velocity,size*k,d.f(.41,1.61),d.f(.061,1.),.927);
        }
    }
    void show(bool behind)const{
        if(behind){particles(true);jets(true);}
        else{jets(false);particles(false);}
    }
};
inline void rainbow(const View& v,bool behind){
    auto q=cue(v.t);if(!q)return;
    Stream s(*q,v.t);s.show(behind);
}
}
