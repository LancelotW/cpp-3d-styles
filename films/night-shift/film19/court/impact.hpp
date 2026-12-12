#pragma once
#include "arches.hpp"
namespace play {
// After the blow, beyond the main body of the shower, there is a brief
// close look into each of the larger pieces of water. The two axes contract
// in turn as the drop settles. The little inverted bank holds its horizon.
inline void flyingGlass(P p,P velocity,double radius,double stretch,double light,double opacity,
                        double age,int id) {
    if(radius<.001||!visible(p,radius*3.))return;
    double pixels=screen(radius);
    if(pixels<1.1){
        Opacity bead(opacity*sat(1.14*pixels));
        ellipse(p,radius*1.14,radius*.873,tint(0x7ec6c1,ice,light));return;
    }
    P axis=norm(velocity);
    double phase=tau*rnd(id,427),shape=rnd(id,791);
    double spin=phase+age*(10.7+7.16*rnd(id,74));
    double force=step(22.,304.,length(velocity));
    double recoil=(.081+.049*shape)*sin(spin)*force;
    double tail=(.428+.059*cos(spin*.74))*stretch*(.53+.74*shape)
               *sat(.00189*length(velocity));
    auto edge=[&](double angle){
        P n=vec(angle);
        double d=dot(n,axis),broad=1.-d*d;
        double bead=sq(max(0.,-d));
        double w=(.918+.093*shape)+(1.-2.*broad)*recoil-.141*broad*tail;
        return n*(w+.037*sin(3.*angle+spin*.632))-
          axis*(tail*bead*bead*(.819+.12*cos(3.*angle+phase)));
    };
    Place fore(p,radius);
    double detail=step(1.11,6.4,pixels);
    double gauge=mix(.183,.073,detail);
    double gleam=.57+.43*sin(phase*.48+5.61*age);
    Stroke boundary;
    for(int k=0;k<28;k++)boundary.L(edge(k*tau/28.));
    C tintWater=tint(0x277d83,0x9ad7c8,.356+.553*light);
    {
        Opacity stain(opacity*(.708+.191*gleam));
        paint(boundary,tintWater,0x114448,gauge);
    }
    double bank=.121*sin(.47*spin);
    {
        Opacity inside(opacity*(.437+.29*light));
        blade({-.719,.15+bank},{-.132,-.603+bank},{.717,-.143+bank},.38,tint(0x1c4b48,0x2e6979,shape));
        blade({-.758,.19+bank},{.019,.621+bank},{.754,-.04+bank},.324,tint(0x9ce6cc,0xd5e8bb,gleam));
    }
    {
        Opacity seam(opacity*.838*detail);
        ribbon({-.651,.134+bank},{-.227,.071+bank},{.207,.345+bank},
            {.748,-.025+bank},0x307a76,.107,8);
        swipe(.461,2.261,.136,cream,12,[&](double a){return edge(a)*.804;});
        swipe(.931,1.74,.078,0x65fffbc7,9,[&](double a){return edge(a)*.687;});
        if(tail>.211){
            double h=atan2(-axis.y,-axis.x);
            P w=edge(h)*.891;
            blade(w,w*.726+axis.perp()*.122,w*.495,.088,ice);
        }
    }
    Opacity dusk(opacity*.955);
    double sun=-2.326+.114*sin(.73*spin);
    P spec=edge(sun)*.64;
    ellipse(spec,.19+.103*gleam,.117+.04*gleam,0xc4fff9d6,0,0,sun+.5*pi);
    disk(edge(sun+.47)*.717,.092,pearl);
    disk(edge(.811)*.624,.052+.071*gleam,0x93fff2ac);
}
// The instant of impact is a point shared by the court, the elephant,
// the trajectory and the sound score. From then on each fragment has a
// launch time and a velocity, and meets its own reflection at the ford.
struct Fall {
    P origin,velocity;
    double birth,accel,level;
    P at(double age)const{return origin+velocity*age+P{0,accel*.5*age*age};}
    P speed(double age)const{return velocity+P{0,accel*age};}
    double ground()const{return (sqrt(std::max(0.,sq(velocity.y)-2.*accel*origin.y))-velocity.y)/accel;}
    // A spray has depth. In mirror space the vertical component turns
    // over, while the displacement up and down the river stays the same.
    // Front, reflection and secondary ring meet at one point.
    double drift(bool mirrored)const{return (mirrored?-level:level)/max(.0001,ground());}
    P project(double age,bool mirrored)const{return at(age)+P{0.,age*drift(mirrored)};}
};
struct Return {
    Cue c; double t,now;
    P first;
    double charge,width;
    bool shine=false;
    std::array<P,27> stones;
    Return(const Cue& note,double stamp,bool under):c(note),t(stamp),now(stamp-c.arrival()),first(c.target(c.arrival())),shine(under){
        for(int i=0;i<=26;i++){
            double u=i/26.;
            stones[i]=mix(first,c.target(c.arrival()+u*c.voice),.553);
        }
        charge=std::array<double,4>{.386,.891,.947,1.28}[c.id];
        width=std::array<double,4>{5.2,32.,30.,82.}[c.id];
    }
    P rock(double age)const{
        double u=sat(age/c.voice)*26.;int i=min(25,int(u));
        return mix(stones[i],stones[i+1],u-i);
    }
    Fall event(int i,bool wire)const{
        Dice d(c.salt()+(wire?612372u:47899u)+i*21413u);
        double delay=c.voice*power(d.f(),1.65);
        double portion=delay/c.voice;
        double force=step(.0,.181,portion);
        P o=rock(delay)+P{d.f(-.49,.76)*c.side,d.f(-.21,.33)}*(width*force);
        double scatter=1.04-.34*power(portion,2.11);
        double angle=d.f(-2.71,.93);
        double velocity=d.f(41.,396.)*charge*scatter;
        if(c.id==0)velocity*=1.112;
        if(!wire&&i%17==0)velocity*=1.467;
        double x=(cos(angle)*velocity+d.f(-24.,86.)*charge)*(wire?.87:1.);
        double y=sin(angle)*velocity;
        if(i%6==2)y=-abs(y)*.487+176.*charge,x*=.61;
        if(i%13==7)x=-abs(x)*.818;
        if(i%19==0){x*=.21;y=-d.f(208.,491.)*charge*scatter;}
        y+=.203*velocity*portion;
        double surface=d.f(2.82,47.5)*(i%2?1.:-1.)*(wire?.657:1.)*charge;
        return {o,{x*c.side,y},delay,981.,surface};
    }
    void pressure(bool behind)const{
        double u=now;
        if(u<0||u>c.voice+.47)return;
        int sheets=c.flood()?6:4;
        double sc=c.weight(),side=c.side;
        for(int j=0;j<sheets;j++){
            if(behind!=(j%2==1))continue;
            double dt=c.voice*(j*.81/(sheets-1));
            double local=(u-dt)/(c.flood()?.593:.462);
            if(local<=0||local>=1.)continue;
            double weight=life(local,1.);
            P origin=rock(dt);
            double k=std::array<double,4>{.351,.992,1.295,2.113}[c.id];
            double base=std::array<double,4>{3.4,7.1,9.,15.2}[c.id];
            double gain=step(.0,.33,local)*step(1.,.16,local);
            double z=(local*.88+.18);
            double peak=k*(18.+52.*z);
            double reach=std::array<double,4>{16.,37.,49.,86.}[c.id]*gain;
            if(!visible(origin,197.*k))continue;
            Dice dice(c.salt()+j*9918);
            double a=dice.f(0,tau),b=dice.f(0,tau);
            // Several folds in a sheet travel away from the blow at
            // different speeds. Its high places pull first into cups,
            // then into long necks, while the low rim folds back in.
            constexpr int lobes=6;
            struct Lobe{double u,size,reach,carry;};
            std::array<Lobe,lobes> tips;
            Dice ripple(c.salt()+192823u+j*3119u);
            for(int i=0;i<lobes;++i){
                double x=(i+ripple.f(.14,.91))/lobes;
                double y=.017*sin(b+3.09*local+i*1.139);
                double tilt=ripple.f(-.15,.159)+.117*local;
                tips[i]={x+y,ripple.f(.032,.092),ripple.f(.062,.328),tilt};
            }
            auto ray=[&](double u){
                double phi=mix(-2.413,.79,u)+.082*sin(7.143*u+b)+.067*sin(3.49*local+u*4.92);
                double f=.469+.125*cos(11.031*u+2.*a+.366*local)+.076*sin(23.461*u+b-local)
                     +.054*sin(38.72*u+.787*a+local)+.036*cos(68.47*u+.81*b+local*6.1);
                for(auto crest:tips){
                    double h=wavelet((u-crest.u)/crest.size)*crest.reach;
                    f+=h;phi+=crest.carry*h;
                }
                double l=peak*(.563+.846*gain)*(1.34-.431*local)*f;
                return P{std::cos(phi)*l+reach*.46,std::sin(phi)*l+.833*peak*sq(local)};
            };
            auto slip=[&](double u,double v){
                P p=ray(u);
                double bend=.368*sin(v*pi)*std::sin(u*pi);
                return origin+P{side*(p.x*v+.13*base*sin(5.141*u+a)+bend*peak*.195*sin(12.07*u+b)),p.y*v-peak*bend*.437};
            };
            auto band=[&](double lo,double hi,C color,double power){
                Stroke h;
                for(int i=0;i<=76;i++)h.L(slip(i/76.,hi));for(int i=76;i>=0;i--)h.L(slip(i/76.,lo));
                Opacity veil(power*weight);
                paint(h,color);
            };
            band(.03,.98,0x389f9a,behind?.511:.392);
            band(.323,.954,0x92d7c2,behind?.538:.557);
            band(.786,.998,0xdaead0,.666);
            for(int i=0;i<lobes;++i){
                double f=tips[i].u;
                auto tip=slip(f,1.);
                double size=base*(.211+tips[i].reach)*gain;
                if(size<.105)continue;
                P axis=norm(tip-origin);
                double l=size*(2.188+1.861*sin(b+i*.84+local*2.18));
                P q=tip+axis*l+P{side*.18*l,.84*l*local};
                auto tongue=[&](double u){
                    return bez(slip(f,.67),tip-P{.0,.46*l},q-.284*l*axis-P{.0,.427*l},q,u);
                };
                auto r=[&](double u){return size*(.742-.593*sm(u)+.091*sin(7.21*u+i));};
                filament(tongue,r,12,.87,weight*.732,false);
                drop(q,axis*(56.*k),size*.319,.53,.67,weight*.919);
            }
            for(int i=0;i<24;i++){
                double x=dice.f(.012,.983);
                double longness=dice.f(.45,1.167);
                auto ray=[&](double u){return slip(x+.047*sin(u*pi),u);};
                double h=dice.f(.346,2.26)*sc*gain*(1.+.35*k);
                Opacity shimmer(weight*dice.f(.378,.923));
                swipe(.05,longness,h,i%3?ice:0x489697,11,ray);
                if(i%2)disk(ray(longness),h*.47,pearl,darkLip,h*.112);
            }
            for(int i=0;i<16;i++){
                double x=dice.f(.0,.93),stride=dice.f(.022,.063);
                Opacity shimmer(weight*dice.f(.46,.971));
                swipe(x,x+stride,dice.f(.308,1.67)*sc*gain,i%3?cream:sugar,8,[&](double u){return slip(u,1.);});
            }
        }
    }
    void streams(bool behind)const{
        int count=std::array<int,4>{22,73,61,144}[c.id];
        for(int i=behind?0:1;i<count;i+=2){
            Fall b=event(i,true);
            double u=now-b.birth;if(u<.0)continue;
            Dice d(c.salt()+2124+i*3879u);
            double early=step(.531,.041,b.birth);
            double span=d.f(.071,.361)*(.72+.363*early);
            double ground=b.ground();
            // The head of a parting thread keeps falling. On the way down
            // the narrowing strand breaks and its pearls go on ahead of it.
            double length=std::min(ground,d.f(.26,.734)*(c.calf()?.886:1.13));
            double part=step(.73*length,length+.491*span,u);
            if(u>=length+span||u>ground+span)continue;
            double lo=max(.0,u-span*(1.-.533*part)),hi=min(u,ground);
            if(hi<=lo+.002)continue;
            bool loose=d.p(.223);
            double amp=d.f(.33,3.46)*charge*(loose?.51:1.)*(.53+.51*early);
            double phase=d.f(.0,tau);
            double rise=step(.003,.049,hi-lo);
            P across=norm(b.velocity).perp();
            double drift=b.drift(shine);
            auto line=[&](double k){
                double q=mix(lo,hi,k);
                return b.at(q)+P{0.,q*drift}+across*(q*amp*(.837*sin(26.*q+phase)+.481*cos(41.31*q-1.74*phase)));
            };
            auto width=[&](double k){
                double q=mix(lo,hi,k);
                double pinch=.83+.127*cos(33.*q+phase)+.146*sin(73.*q+.3*phase);
                return amp*rise*(1.26-.93*k)*pinch*(lo<=0.?1.:.27+.73*step(.0,.32,k));
            };
            double depth=d.f(.33,.89)*rise;
            double gleam=d.f(.31,.986);
            int n=13+int((hi-lo)*49.);
            filament(line,width,n,gleam,depth*(1.-part),!loose);
            if(u<ground){
                auto speed=b.speed(u)+P{0.,drift};
                double radius=amp*d.f(.319,.738);
                double active=depth*step(length+.91*span,length,u);
                drop(line(1.),speed,radius,1.,.784,active);
                if(part>.021){
                    for(int j=0;j<5;++j){
                        double a=.191*j+d.f(.012,.151);
                        double age=mix(lo,hi,a);
                        double width=d.f(.164,.568)*amp;
                        P sep=across*(d.f(-.41,.41)*part*amp);
                        double weight=step(.0,.43,part)*active;
                        if(weight>.012)drop(line(a)+sep,b.speed(age)+P{0.,drift},width,
                                            d.f(.471,1.),gleam,weight);
                    }
                }
            }
        }
    }
    void beads(bool behind)const{
        int count=std::array<int,4>{353,1261,1162,3011}[c.id];
        for(int i=behind?0:1;i<count;i+=2){
            Fall q=event(i,false);
            double a=now-q.birth;
            if(a<.0)continue;
            double fall=q.ground();
            Dice d(c.salt()+60313u+i*31051u);
            if(a<=fall){
                double drift=q.drift(shine);
                P p=q.at(a)+P{0.,drift*a},velocity=q.speed(a)+P{0.,drift};
                if(!visible(p,39.*charge))continue;
                double amount=power(d.f(),3.471);
                double radius=(.368+2.51*amount)*charge*(.94+.294*step(.0,.427,a));
                if(shine)radius*=.854;
                double mass=step(.0,.026,a);
                radius*=mass;
                if(screen(radius)<.176)continue;
                if(i%13==3&&velocity.len()>182.){
                    double tail=d.f(.011,.039);
                    auto tip=[&](double f){double dt=max(.0,a-f*tail);return q.at(dt)+P{0.,dt*drift};};
                    Opacity line(d.f(.348,.93));
                    swipe(.01,1.,radius*d.f(.409,1.489),i%3?ice:0x63bba8,7,tip);
                }
                double pull=d.f(.41,1.76),light=d.f(.33,1.),opacity=d.f(.592,.989);
                if((c.id==3&&t>=165.125)||(c.id==2&&t>=153.75)){
                    flyingGlass(p,velocity,radius,pull,light,opacity,a,i);
                }else drop(p,velocity,radius,pull,light,opacity);
            }else if(!behind&&!shine&&a<fall+.629&&i%7==1){
                double dt=a-fall;
                double r=charge*(3.218+39.*dt);
                P p=q.project(fall,false);
                if(!visible(p,r*2.2))continue;
                double active=step(.619,.027,dt);
                if(i%21==1)ring(p,r,r*.289,4.3*dt,.73*active,c.salt()+i*17315);
                if(dt<.215){
                    double r=d.f(1.413,5.136)*active*charge;
                    blade(p-P{2.16*r,0},p-P{0,r*.472},p+P{r,0},r*.55,ice);
                    int steps=2+i%3;
                    for(int k=0;k<steps;k++){
                       double up=d.f(36.,106.)*charge;
                       double h=(up-452.*dt)*dt;
                       double dx=d.f(-42.,42.),rr=charge*d.f(.423,1.071);
                       if(h>0.)drop(p+P{dx*dt,-h},{dx,-up+dt*904.},rr);
                    }
                }
            }
        }
    }
    void show(bool behind)const{
        if(now<0.)return;
        if(behind){beads(true);pressure(true);streams(true);}
        else{pressure(false);streams(false);beads(false);}
    }
};
inline void attack(const View&v,bool behind,bool reflection=false){
    const auto* q=cue(v.t);if(!q)return;
    if(reflection&&v.bottom()<3.)return;
    if(v.t<q->end()+.71){
        if(!reflection||v.bottom()>(q->calf()?54.:231.)){
            Stream s(*q,v.t);
            s.show(behind);
        }
    }
    if(v.t>q->arrival()){
        Return slosh(*q,v.t,reflection);
        slosh.show(behind);
    }
}
}
