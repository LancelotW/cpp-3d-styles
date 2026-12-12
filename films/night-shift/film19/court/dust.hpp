#pragma once
#include "actors.hpp"
#include "wet.hpp"
namespace march {
using namespace court;
using current::swipe;
constexpr C chalk=0xfae6ba, haze=0xebd19f, silt=0xe2b67c, clay=0xb97243, sun=0xffefc6;
inline bool close(const View&v){
    return (v.shot==Shot::madder&&v.take<2)||(v.shot==Shot::indigo&&v.take==0);
}
inline bool marching(const View& v){return v.t>=7.&&v.t<51.67;}
// An uneven wash of the ground colour in the space separating the featured
// horse, herald or percussionist from the noisier file on the other side.
// Paint this into the paper at his place in the order of march.
inline void gauze(const View& v,int id){
    if(!close(v))return;
    const bool mare=v.shot==Shot::madder&&v.take==0;
    const bool horn=v.shot==Shot::madder&&v.take==1;
    if((mare&&id!=31)||(horn&&id!=11)||(!horn&&!mare&&id!=32))return;
    double t=v.t;
    float amount=mare?.279f:horn?.233f:.264f;
    if(mare)amount+=.082*step(7.7,8.48,t);
    if(horn)amount-=.095*step(10.72,12.34,t);
    if(!mare&&!horn)amount-=.101*step(16.38,18.64,t);
    C air=mare?0xffedc4:horn?0xffeac1:0xffebbe;
    const int jump=page.ss*7,slide=page.ss*3;
    const int cols=(page.w+jump-1)/jump;
    std::vector<float> top(cols+1),bottom(cols+1);
    auto grain=[&](std::vector<float>& data,int y){
        double py=v.top()+(y+.5)*v.span/page.w;
        for(int i=0;i<=cols;i++){
            double px=v.left()+(jump*i+.5)*v.span/page.w;
            float u=.0133*(px-11.83*t),w=.0321*(py+12.941*t);
            float n=press.n(u,w)+.527f*press.n(2.13*u-.81*w+.33*t,2.17*w+.146*u)
                    +.213f*press.n(5.1*u+.6*w,5.1*w+t*.86);
            double high=.67+.41*step(.0,.73,y/double(page.h));
            data[i]=std::clamp(float(256*amount*(high+.196*n)),0.f,139.f);
        }
    };
    grain(top,0);
    for(int j=0;j<page.h;j+=slide){
        grain(bottom,j+slide);
        int last=min(page.h,j+slide);
        for(int y=j;y<last;y++){
            float u=(y-j)/float(slide);
            C* row=page.raster.data()+page.w*y;
            float a=mix(top[0],bottom[0],u);
            for(int k=0;k<cols;k++){
                float b=mix(top[k+1],bottom[k+1],u);
                int from=k*jump,end=min(page.w,from+jump);
                float delta=(b-a)/jump;
                for(int i=from;i<end;i++){
                    row[i]=over(row[i],air,int(a+.5));
                    a+=delta;
                }
                a=b;
            }
        }
        top.swap(bottom);
    }
}
// A softly feathered ochre eddy, broken by a scalloped upper line and
// a row of fine, torn wisps. Volumes are born on fixed, planted prints.
inline void scumble(P root,double broad,double high,double tilt,double phase,double time,
                    double density,C hue,bool rim=false){
    if(density<.009||high<=.02||broad<=.02||!visible(root,broad+high))return;
    double p=screen(broad);
    P right=vec(tilt);
    Place turn(root,right*broad,right.perp()*high);
    double x=phase,y=phase*1.747,z=phase*2.677+.69*time;
    int n=p<18?19:p<91?31:53;
    int rings=p<26?4:7;
    auto brush=[&](double u){
        double f=1.+.118*sin(3.*u+x+.91*time)+.104*sin(5.*u-.88*time+y)
            +.057*cos(9.*u+z)+.031*sin(16.*u+.38*z-.433*time)+.018*sin(28.*u+1.91*x+1.2*time);
        double a=cos(u),b=sin(u);
        return P{a*f-.138*b-.081*sq(b),b*f*(1.-.106*a)+.164*a};
    };
    vector<P> path;path.reserve(n);
    for(int i=0;i<n;i++)path.push_back(brush(tau*i/n));
    double loss=1.-std::pow(max(.03,1.-density),1./rings);
    for(int j=0;j<rings;j++){
        double f=j/double(rings-1);
        double s=mix(1.16,.174,f);
        double k=(.389+1.266*sin(f*pi*.92));
        Opacity haze(loss*k);
        Place move({.069*f,.101*f},s);
        flat(path,hue);
    }
    if(rim&&p>8.){
        Opacity gleam(.637*density);
        double a=pi+.37+.133*sin(phase),b=pi*1.493+.21*sin(time+phase);
        swipe(a,b,.021,sun,22,brush);
        swipe(b+.205,b+.716,.036,0xf4d49c,14,[&](double u){return brush(u)*.844;});
    }
}
// A little loop like the crest of a cloud in a folio. The brush runs out
// of paint before the turn completes. Its opening and pitch change in air.
inline void curl(P p,double radius,double phase,double t,double pressure,int side){
    if(!visible(p,radius*3.)||pressure<.023)return;
    Place root(p,radius,.037+.19*sin(t+.18*phase),side<0);
    auto cloud=[&](double q){
        double r=1.-.816*q+.024*sin(17.*q+phase);
        double a=2.157+(.749*t+.611*sin(phase))*q+tau*q;
        return P{1.28*r*cos(a)-.79*sq(1.-q),r*sin(a)+.27*r};
    };
    Opacity o(pressure);
    auto brush=[&](double a,double b,double power){
        swipe(a,b,.113*power,chalk,18,cloud);
        swipe(a+.09,b+.04,.043*power,sun,21,[&](double u){return cloud(u)*1.076;});
    };
    brush(.02,.36,.795);
    brush(.327,.827,.59);
    blade({-2.64,.749},{-1.57,.94},{-.811,.563},.119,haze);
}
inline double birth(const muster::Seat&seat,double t,double desired){
    double a=t-3.22,b=t;
    for(int j=0;j<22;j++){
        double c=.5*(a+b);
        if(seat.travel(c)>desired)a=c;else b=c;
    }
    return .5*(a+b);
}
// The kicked sand initially travels with the hoof. Finer grains lift off
// vertically and take much longer to settle than the warm, heavier gravel.
inline void print(P p,double age,double footprint,int side,unsigned seed,double density,bool grains){
    if(age<-.016||age>1.936||!visible(p,164.*footprint))return;
    double breath=step(-.008,.064,age);
    if(breath<.001)return;
    double scale=footprint;
    double z=step(1.871,.079,age)*breath;
    if(z<.001)return;
    Place root(p,scale,.0,side<0);
    for(int j=0;j<12;j++){
        Dice u(seed+j*8071u);
        int sense=j%4==3?1:-1;
        double lag=u.f(-.027,.091);
        double a=age-lag;if(a<0.)continue;
        double life=u.f(.683,1.583);
        if(a>=life)continue;
        double k=a/life;
        double loft=u.f(2.43,26.1);
        double distance=(1.-exp(-3.531*a))*u.f(4.27,31.81);
        double initial=u.f(-5.7,4.5);
        double x=initial+sense*distance-10.3*a;
        double y=u.f(-.67,2.)-(1.-exp(-2.54*a))*loft-1.96*a;
        double rise=.72+.49*sin(2.386*a+.81*seed+2.14*j);
        double r=u.f(3.81,13.74)*(.237+1.194*sqrt(k));
        double state=step(.0,.093,k)*step(1.,.143,k)*z;
        double power=u.f(.071,.218)*density*state;
        C hue=tint(silt,chalk,u.f(.23,1.));
        double phi=u.f(.0,tau);
        scumble({x,y},r*1.79,r*rise,u.f(-.266,.221),phi,1.34*a,power,hue,j%4==2);
        if(j%4==3&&screen(r)>14.)curl({x,y},r*.843,phi,a,power*1.35,sense);
    }
    if(!grains||age>.611)return;
    for(int j=0;j<98;j++){
        Dice u(seed+27849u+19571u*j);
        double a=age-u.f(-.009,.077);if(a<=.0)continue;
        double drag=u.f(1.87,4.36);
        double vx=u.f(-132.,112.);
        double rise=u.f(29.,158.)*(1.-.401*abs(vx)/132.);
        double G=u.f(337.,516.);
        double y=G*a*a-rise*a;
        if(y>=0.)continue;
        double x=u.f(-8.,7.)+(1.-exp(-drag*a))*vx/drag;
        double r=.059+.37*pow(u.f(),4.11);
        double dust=step(.009,.049,a)*step(.0,-1.2,y)*step(.617,.247,a);
        if(dust*screen(r)<.061)continue;
        Opacity bright(dust*density*u.f(.47,.947));
        C pigment=u.p(.421)?tint(clay,0x6f4832,u.f()):u.p(.282)?0xffffe394:0xecc88c;
        ellipse({x,y},r*1.104,r*.796,pigment,0,0,atan2(-rise+2.*G*a,vx));
        if(j%5==2)blade({x,y},{x-.11*vx*a,y+.091*rise*a},{x-.131*vx*a,y+.117*rise*a},r*.31,pigment);
    }
}
inline void hoof(const View& v){
    bool red=v.shot==Shot::madder&&v.take==0;
    bool blue=v.shot==Shot::indigo&&v.take==0;
    if(!red&&!blue)return;
    auto seat=red?muster::stallion:muster::nagara;
    auto coat=muster::horsecoat(red?31:32,seat.side,true);
    double t=v.t,remain=seat.travel(v.t),k=v.scale(seat.z);
    auto action=muster::gallop(coat,t,remain,1.);
    double stride=action.stride;
    for(int j=0;j<4;j++){
        const auto& foot=action.hoof[j];
        for(int pass=0;pass<2;pass++){
            double metric=remain+(foot.step+pass)*stride;
            double when=birth(seat,t,metric);
            double dt=t-when;
            if(dt>1.781)continue;
            double at=seat.travel(when+.004);
            auto model=muster::gallop(coat,when+.004,at,1.);
            auto& f=model.hoof[j];
            P delta=f.sole+P{2.4,.46+f.air};
            P start=v.ground(seat.x-seat.side*at,seat.z)+P{delta.x*seat.side,delta.y}*k;
            unsigned seed=745713u+uint32_t(round(when*100.))*15473u+j*15731u;
            print(start,dt,k,seat.side,seed,red?1.94:1.29,true);
        }
    }
}
inline void pad(const View& v,const Pair& p,bool before){
    if(v.t<7.||v.t>=51.52||v.calf)return;
    for(auto g:{&p.red,&p.blue}){
        if(!v.sees(g->shoulder+P{-.01,285},598.))continue;
        double scale=g->scale;
        for(int j=0;j<4;j++){
            if(bool(j%2)!=before)continue;
            auto stamp=g->gait[j];
            for(int k=0;k<3;k++){
                double when=stamp.down;
                if(when>=giants::entry(g->side)-.001||v.t-when>2.)break;
                auto a=giants::footfall(when+.002,g->side,j,scale);
                auto prior=giants::footfall(when-.003,g->side,j,scale);
                double air=step(3.,107.,abs(prior.pad.x-giants::footfall(when-.266,g->side,j,scale).pad.x));
                double power=1.03+.37*air;
                double dry=step(1.,-1.36,bed(a.pad.x));
                unsigned seed=594121u+unsigned(int(when*97.))*2777u+j*20143u+g->side*227u;
                print(a.pad,v.t-when,scale*1.48,g->side,seed,power*dry,v.shot==Shot::charge);
                stamp=prior;
            }
        }
    }
}
// Broad ground mist formed over many preceding footfalls, and detached
// scarves where the wind has lifted an outer edge clear of the regiment.
inline void plume(P foot,double scale,double val,int side,double age,unsigned seed,bool high,bool tip){
    if(!visible(foot,418.*scale)||val<=.01)return;
    Dice d(seed);
    double t=age;
    double state=step(.0,.64,t)*step(3.742,.88,t);
    double v=val*state;
    if(v<.009)return;
    double x=side*d.f(-38.,22.)+t*d.f(-41.,-17.);
    double y=-d.f(7.,34.)*t;
    if(high)y-=41.*t;
    double w=d.f(66.,171.)*(.48+sqrt(t)*.62);
    double h=w*d.f(.27,.63);
    double phase=d.f(.0,tau);
    double k=scale;
    P p=foot+P{x,y}*k;
    scumble(p,w*k,h*k,d.f(-.29,.319),phase,.79*t,v,tint(haze,chalk,d.f()),tip);
    if(tip&&screen(w*k)>13.){
        P extra=p+P{.43*w*side,-.451*h}*k;
        scumble(extra,w*.617*k,h*.73*k,.059,2.1+phase,1.08*t,v*.814,haze,true);
        curl(extra,h*.69*k,phase,t,v*.857,side);
    }
}
inline void road(const View&v){
    if(!marching(v)||v.t>45.4||v.span<463.)return;
    if(v.shot==Shot::crowns)return;
    for(int s:{1,-1}){
        if((s>0&&v.left()>-3280.)||(s<0&&v.right()<3510.))continue;
        double t=v.t;
        double stop=s>0?40.2:41.5;
        double total=s>0?3650.:muster::metric().back().u;
        for(int j=0;j<2400;j++){
            Dice d(41451u+j*911u+173u*s);
            double u=(s>0?0.:-884.)+j*(s>0?61.:91.74);
            if(u>total)break;
            double f=fract(t/3.742+d.f()),age=3.742*f;
            double event=t-age;
            double stopDust=step(stop,stop-3.6,event);
            if(stopDust<.01)continue;
            double lane=d.f(-212.,221.)+(j%7==1?128.:0.);
            P p;double scale,shade=1.;
            if(s==BLUE){
                double a=muster::chart(u+muster::toGo(s,event));
                if(a>shore::roadLength())continue;
                auto post=shore::post(v,a,lane);
                p=post.foot;scale=post.scale;
                shade=(.39+.61*step(.0,364.,abs(a-shore::gateA())))*
                      (.39+.61*step(.0,331.,abs(a-shore::gateB())));
            }else{
                double a=u+.483*muster::toGo(s,event);
                if(a>3738.)continue;
                auto q=muster::throughTheWest(a),dir=norm(muster::throughTheWest(a+1.)-muster::throughTheWest(a-1.));
                q+=dir.perp()*lane;
                p=v.ground(q.x,q.y);scale=v.scale(q.y);
                shade=.477+.523*step(2512.,2112.,a);
            }
            if(!v.sees(p,scale*546.))continue;
            double strength=d.f(.161,.339)*shade;
            plume(p,scale,stopDust*strength,s,age,13897u+j*773u,s<0&&j%3==0,j%4==3);
        }
    }
}
inline void files(const View& v,bool before){
    if(!marching(v)||close(v)||v.t>45.064)return;
    double t=v.t;
    for(const auto& c:muster::camp()){
        if((c.home.z>=0.)!=before)continue;
        int side=c.home.side;
        uint32_t key=23481u+911u*c.id;
        Dice d(key);
        if(!c.mount()&&!d.p(.259))continue;
        double stop=(side>0?40.2:41.5)+c.home.delay;
        double when=3.742*fract(t/3.742+d.f());
        double lag=t-when;
        double breath=step(stop+.31,stop-2.36,lag);
        if(breath<.008)continue;
        double z=muster::fanZ(c,lag);
        double x=c.home.x-side*muster::mobilize(c,lag);
        if((x-v.center.x)*v.scale(z)>v.span*.5+577.*v.scale(z)||
           (x-v.center.x)*v.scale(z)<-v.span*.5-577.*v.scale(z))continue;
        P p=v.ground(x,z);
        if(!v.sees(p,461.*v.scale(z)))continue;
        double size=c.height*v.scale(z)*(c.mount()?1.16:.89);
        double strength=d.f(.094,.223)*breath;
        if(!before)strength*=.693;
        if(v.span<299.)strength*=.741;
        plume(p,size,strength,side,when,key,c.mount()&&c.id%4==2,c.id%8==3);
    }
}
// Seen from the far hills the road is picked out a second time, just to
// leeward of its stones, in a ragged stroke of almost colourless dust.
inline void windrow(const View& v){
    if(!marching(v)||v.span<793.||v.t>45.6||v.shot==Shot::crowns)return;
    double t=v.t;
    for(int side:{1,-1}){
        if((side>0&&v.left()>-3300.)||(side<0&&v.right()<3850.))continue;
        double soft=step(791.,2519.,v.span);
        int n=side<0?243:51;
        for(int j=0;j<n;j++){
            unsigned seed=71201u+unsigned(j)*731u+side*131u;
            Dice d(seed);
            double stop=side>0?40.2:41.5;
            double age=4.311*fract(t/4.311+d.f()),birth=t-age;
            double low=step(.0,.687,age)*step(4.31,1.131,age);
            double bright=step(stop+.61,stop-4.,birth)*low*soft;
            if(bright<.009)continue;
            double rest=side<0?(j+.451)*shore::roadLength()/n-1541.:(j+.1)*71.-338.;
            double a=rest+(side>0?.47:1.)*muster::toGo(side,birth);
            double lane=d.f(-288.,274.)+.191*age*74.;
            P p;double size=1.;
            if(side<0){
                if(a>shore::roadLength())continue;
                auto at=shore::post(v,a,lane);
                p=at.foot;size=at.scale;
                double mask=step(49.,561.,min(abs(a-shore::gateA()),abs(a-shore::gateB())));
                bright*=.21+.79*mask;
            }else{
                if(a>3710.)continue;
                auto q=muster::throughTheWest(a);
                p=v.ground(q.x,q.y+lane);size=v.scale(q.y+lane);
                bright*=.66;
            }
            if(!v.sees(p,791.*size))continue;
            double run=sin(1.212*birth-.00131*a);
            double width=d.f(148.,346.)*size*(.69+.424*sqrt(age));
            double high=width*d.f(.287,.639);
            double lift=(age*d.f(42.,141.)+d.f(36.,82.))*size;
            double shift=(27.7+.146*lift)*age*size;
            double angle=d.f(-.316,.032);
            P q=p+P{shift,-lift};
            double veil=bright*d.f(.204,.392)*(.826+.375*run);
            scumble(q,width,high,angle,d.f(0.,tau),age,veil,0xfce8b9,true);
            scumble(q+P{.45*width,-.56*high},.71*width,.67*high,angle,d.f(0.,tau),age,veil*.81,0xffedc3);
            if(j%3==2)curl(q+P{.49*width,-.667*high},high*.717,3.14*run,age,.61*veil,1);
        }
    }
}
inline void rear(const View& v,const Pair& pair){
    if(!marching(v))return;
    files(v,true);road(v);windrow(v);
    pad(v,pair,true);
}
inline void footlights(const View& v,const Pair& p){
    if(!marching(v))return;
    pad(v,p,false);
}
inline void front(const View& v){
    if(!marching(v))return;
    files(v,false);hoof(v);
}
}
