#pragma once
#include "brush.hpp"
#include "water.hpp"
namespace giants {
struct Tube {
    static constexpr int sections=224;
    const Pose& g;
    const Inks& m;
    struct Ring {
        P c,d,n;
        double r;
        P operator()(double x,double y=0.)const{return c+(n*x+d*y)*r;}
    };
    Ring shaft(double t)const{
        double h=.0022+(.072*step(.851,.46,t)+.066*step(.592,.795,t)*step(1.,.941,t))*(1.-g.knot);
        P a=g.local(g.trunk(max(0.,t-h))),b=g.local(g.trunk(min(1.,t+h)));
        P tangent=norm(b-a),normal=tangent.perp();
        double r=.5*g.width(t)/g.scale;
        double taper=.061*g.pulse(.341,17.3*t)*step(.5,.82,t)*step(1.,.968,t);
        r*=1+.0091*sin(244.*t+.1*g.side)+.0067*sin(47.4*t)+taper;
        return {g.local(g.trunk(t)),tangent,normal,r};
    }
    // Outside skin starts on the brow. The shorter return line begins
    // inside the upper lip. Neither is a round tube stuck to a head.
    Ring hoop(double t)const{
        double neck=.285714285714286+.098*g.clinch;
        if(t>=neck){
            auto q=shaft(t);
            if(t>.795)q.c-=q.d*(q.r*.774*step(.795+.092*g.knot,1.,t));
            return q;
        }
        auto q=shaft(neck);
        auto a=shaft(neck+.004),b=shaft(neck-.004);
        P d0=norm(a(-1.)-b(-1.)),d1=norm(a(1.)-b(1.));
        d0=norm(mix(q.d,d0,step(.23,.87,dot(d0,q.d))));
        d1=norm(mix(q.d,d1,step(.23,.87,dot(d1,q.d))));
        double f=t/neck;
        double span=length(q(-1.)-g.face({150.22,5.1}));
        double rise=length(q(1.)-g.face({138.61,83.25}));
        P outside=bez(g.face({150.22,5.1}),g.face({151.13,5.1+.38*span}),
                      q(-1.)-d0*(.354*span),q(-1.),f);
        P inside=bez(g.face({138.61,83.25}),g.face({141.81,83.25+.266*rise}),
                     q(1.)-d1*(.33*rise),q(1.),f);
        P n=norm(inside-outside);
        double r=length(inside-outside)*.5;
        return {mix(outside,inside,.5),-n.perp(),n,r};
    }
    void end()const{
        Ring q=shaft(1.);
        Place b(q.c,q.d*q.r,q.n*q.r);
        // A single tactile finger on the dorsal side. The folded ventral
        // lip cups the second passage when the two snouts meet.
        double meet=window(g.s,97.55,97.864,98.16,98.75);
        double stroke=g.knot*(.57*g.pulse(2.11,-1.17*g.side)+.43*g.pulse(3.67,.21));
        double seek=.094*meet+.074*stroke-.059*g.sip+.031*g.blow;
        double yield=-.086*meet+.041*stroke+.043*g.sip;
        auto touch=[&](P p){
            double f=step(-.751,-.073,p.x);
            double k=f*step(-.129,-.716,p.y),h=f*step(-.087,.384,p.y);
            return p+P{k*seek+h*yield,k*(.547*seek-.133*yield)-h*(.294*yield)};
        };
        Stroke rim({-.775,-.944});
        rim.B({-.378,-1.056},{-.176,-1.107},{-.071,-.903})
            .B({.043,-.736},{-.169,-.433},{-.121,-.234})
            .B({-.094,.014},{.116,.462},{-.19,.744})
            .Q({-.37,.941},{-.772,.935}).Q({-.844,.076},{-.775,-.944});
        paint(moved(rim,touch),tint(m.flush,m.hide,.53));
        Stroke lip({-.529,-.751});
        lip.B({-.339,-.855},{-.172,-.84},{-.169,-.447})
           .B({-.119,-.073},{.024,.278},{-.174,.611})
           .Q({-.323,.858},{-.579,.713})
           .B({-.781,.495},{-.771,-.459},{-.529,-.751});
        paint(moved(lip,touch),tint(m.jaw,m.flush,.36),m.coal,.077);
        double vent=.73+.27*g.blow-.11*g.sip+.054*stroke-.291*window(g.s,96.14,97.226,98.43,100.43);
        ellipse(touch({-.46,-.36}),.16*vent,.302,m.black,m.shade,.073,-.082);
        ellipse(touch({-.374,.258}),.19*vent,.317,lampblack,m.shade,.072,-.214);
        sharp(moved(cubic({-.676,-.023},{-.584,-.113},{-.29,-.081},{-.126,.006}),touch),m.flush,.095);
        sharp(moved(cubic({-.504,.586},{-.298,.563},{-.137,.412},{-.204,.204}),touch),m.flesh,.063);
        sharp(moved(cubic({-.586,-.688},{-.479,-.816},{-.296,-.784},{-.206,-.621}),touch),m.pallid,.043);
        Stroke cushion({-.768,.914});
        cushion.B({-.415,.951},{-.054,.887},{-.041,.508})
               .Q({.002,.136},{-.216,-.039})
               .B({-.037,.442},{-.341,.784},{-.829,.721});
        paint(moved(cushion,touch),tint(m.flush,m.hide,.29));
        sharp(moved(cubic({-.695,.83},{-.383,.804},{-.104,.789},{-.133,.317}),touch),m.pallid,.082);
        Stroke finger({-.914,-.923});
        finger.B({-.552,-1.012},{-.226,-1.106},{-.079,-.934})
              .B({.044,-.783},{.059,-.599},{-.057,-.46})
              .Q({-.154,-.347},{-.24,-.56})
              .B({-.315,-.786},{-.542,-.815},{-.882,-.652});
        paint(moved(finger,touch),tint(m.flesh,m.hide,.365));
        sharp(moved(cubic({-.806,-.87},{-.452,-.978},{-.172,-1.126},{-.1,-.641}),touch),m.pallid,.063);
        sharp(moved(cubic({-.74,-.723},{-.403,-.903},{-.194,-.573},{-.185,-.42}),touch),m.shade,.052);
        Stroke outline({-.774,-.96});
        outline.B({-.584,-1.006},{-.197,-1.126},{-.062,-.904})
               .Q({.086,-.713},{-.048,-.441}).Q({-.18,-.24},{-.057,.075})
               .B({.171,.812},{-.213,.978},{-.774,.96});
        pen(moved(outline,touch),m.black,.087);
        for(int i=0;i<6;i++)sharp(quadratic({-1.11+i*.122,.56},{-.936+.116*i,.766},{-.935+i*.115,.951}),
                                    i%2?m.coal:m.hide,.041);
        for(int i=0;i<17;i++){
            double t=rnd(472,i),x=rnd(687,i);
            disk({-.854+.525*x,-.89+.129*t},.011+.035*rnd(47,i),i%3?m.pallid:m.coal);
        }
    }
    void draw(double begin=0.,double finish=1.)const{
        if(!bounds(56,-124,410,359))return;
        int first=max(0,int(floor(begin*sections))),last=min(sections,int(ceil(finish*sections)));
        if(last<=first)return;
        std::array<Ring,sections+1> rings{};
        for(int i=first;i<=last;i++)rings[i]=hoop(i/double(sections));
        auto strand=[&](double k){
            Stroke h;h.p.reserve(last-first+1);
            for(int i=first;i<=last;i++){
                double d=k;
                if(i==sections)d*=.96;
                P q=rings[i](d);
                h.L(q);
            }
            return h;
        };
        auto band=[&](double a,double b,C c){
            Stroke q=strand(a);join(q,strand(b),true);
            if(first<52){
                int n=last-first+1;
                for(int j=0;j<n&&j+first<52;j++){
                    double f=step(.0,52.,j+first);
                    if(a<=-1.&&b<0.)q.p[2*n-1-j]=mix(q.p[j],q.p[2*n-1-j],f);
                    if(a>=0.&&b>=1.)q.p[j]=mix(q.p[2*n-1-j],q.p[j],f);
                }
            }
            paint(q,c);
        };
        band(-1,1,m.hide);
        for(int j=0;j<10;j++){
            double a=(j+.5)/10.;
            band(.0+.95*a,1.,tint(m.hide,m.coal,.726*pow(a,1.39)));
            C light=tint(m.hide,m.haze,.931*step(.0,.525,a));
            band(-1.,-.052-.91*a,tint(light,m.shade,step(.532,1.,a)*.51));
        }
        band(-1.,-.929,tint(m.flesh,m.haze,.53));
        // Wrinkles remain in the same order as a trunk reaches, folds,
        // empties and recovers. A narrow ridge catches gold light.
        int count=g.calf?77:(g.side>0?113:104);
        double px=screen(1.);
        int key=g.side>0?1375:8232;
        double taken=window(g.s,dew::drink(g)-.28,dew::drink(g)+.24,dew::throwAt(g)+.77,dew::throwAt(g)+5.1);
        double spray=window(g.s,dew::hit(g),dew::hit(g)+.66,dew::hit(g)+.79,dew::hit(g)+7.11);
        for(int j=1;j<count;j++){
            double t=(j+.36*rnd(j,key))/count;
            if(t<max(.101,begin)||t>finish)continue;
            Ring q=hoop(t);
            if(!visible(q.c,1.61*q.r))continue;
            double a=1.731+1.91*rnd(j,19,key);
            double w=mix(.517,.283,t)*(.13+.87*step(.096,.224,t));
            bool strong=j%5==1||j%7==4;
            double bend=dot(hoop(t-.004).d-hoop(t+.004).d,q.n);
            double start=.74+.259*rnd(j,key,41),stop=.21+.73*rnd(j,key,16);
            P o=q.c+q.d*(a+std::clamp(bend,-.1,.1)*q.r*1.5);
            Stroke line=cubic(q(start),mix(q(.396),o,.81),mix(q(-.265),o,.817),q(-stop),9);
            C black=tint(m.hide,m.black,strong?.731:.392);
            if(strong||px>2.32)sharp(moved(line,-q.d*w*1.67),tint(m.haze,m.pallid,strong?.19:.062),w*.781);
            sharp(line,black,w*(strong?1.44:.86),.75);
            if(px>.87&&j%2){
                double shift=.59*rnd(j,9,key)+.25;
                sharp(quadratic(q(-.99,.024),q(-.929,.092),q(-shift,.106)),m.shade,w*.544);
            }
            if(px>.251&&j%2){
                double wet=taken*step(.662,.946,t)+spray*step(.796,.151,t);
                if(wet>.044){
                    double z=(rnd(j,key,46)-.5)*1.184;
                    dew::bead(q(z),.334+.813*rnd(j,key,721),.17*sin(13.161*t),wet);
                    if(rnd(key,182,j)<.41){
                        Opacity wetEdge(wet*.429);
                        sharp(moved(line,P{-.137,.191}),0x83ddf2db,.627);
                    }
                }
            }
            if(px>.35){
                int cnt=2+int(9.*rnd(j,39,key));
                for(int k=0;k<cnt;k++){
                    double z=rnd(key+94*k,39*j+4);
                    double lateral=-.937+1.78*sq(sq(z));
                    double a=sin(t*24.2+.34*g.side+4.51*lateral)+.67*sin(t*51.7-.56*g.side);
                    double amount=sat(.236-.37*lateral+.228*a);
                    if(rnd(j,key,k+845)>amount)continue;
                    P o=q(lateral)+q.d*((rnd(j,k,key)-.53)*2.7);
                    double r=(.129+sq(rnd(key,j+7,k))*.69)*(.83+.17*(1.-t));
                    C col=tint(m.hide,rnd(key,78*k,j)>.26?m.flesh:m.pallid,.47+.45*amount);
                    ellipse(o,r,r*(.57+.39*z),col,0,0,atan2(q.d.y,q.d.x)+t);
                }
            }
        }
        Stroke right=strand(1),left=strand(-1);
        taper(right,m.black,mix(.973,.447,first/double(sections)),mix(.973,.447,last/double(sections)));
        taper(left,m.black,mix(1.18,.558,first/double(sections)),mix(1.18,.558,last/double(sections)));
        if(px>.937&&finish>.847){
            // Tactile bristles turn with the skin. None of them bridges
            // the last small distance between the two lips.
            for(int i=0;i<43;i++){
                double t=.801+.174*rnd(key,i,149);
                if(t<begin||t>finish)continue;
                int k=i%3==1?1:-1;
                auto q=hoop(t);
                double l=.379+.847*sq(rnd(i,912,key));
                P start=q(k*.966),v=q.n*(k*l);
                P slip=q.d*(.131+.883*rnd(i,key,571));
                auto hair=quadratic(start,start+v*.733+slip*.411,start+v+slip,6);
                sharp(hair,i%7?tint(m.coal,m.black,.48):m.pallid,.083+.061*rnd(i,157,key),.173);
            }
        }
        if(finish>=1.)end();
    }
};
// A narrow wash under each crossing locates the weight of one curl on
// the other. The receiving contour confines all four glazes to skin.
inline void crossing(const Pose& a,const Pose& b,double u0,double u1,double weight){
    if(weight<.021||u0+.033>=u1)return;
    if(!visible(a.trunk(.82),129.*a.scale))return;
    Inks m(a),n(b);
    Tube top{a,m},low{b,n};
    Stroke field;
    for(int i=41;i<=112;i++)field.L(b.world(low.hoop(i/112.)(-.964)));
    for(int i=112;i>=41;i--)field.L(b.world(low.hoop(i/112.)(.964)));
    Clip receive(field);
    P sun={.546,.838};
    constexpr int count=56;
    std::array<Tube::Ring,count+1> ring;
    for(int i=0;i<=count;i++)ring[i]=top.hoop(mix(u0,u1,i/double(count)));
    for(int side:{1,-1}){
        Stroke core,outer;
        core.p.reserve(count+1);
        for(auto& q:ring)core.L(a.world(q(side*.996)));
        for(int pass=1;pass<=4;pass++){
            outer=core;
            for(int i=count;i>=0;i--){
                auto& q=ring[i];
                P normal=a.vectorToWorld(q.n*double(side))/a.scale;
                double blend=step(.0,6.,i)*step(56.,51.,i);
                double height=(.327+.784*max(0.,dot(sun,normal)))*(.411+.284*q.r)*blend;
                outer.L(core.p[i]+normal*(height*a.scale*(.25*pass)));
            }
            Opacity tint((.168-.018*pass)*weight);
            paint(outer,0x20151c);
        }
    }
}
inline double overpass(const Pose&r,const Pose&b){
    double finish=1.,best=.47;
    if(r.knot>.613){
        for(int i=89;i<=105;i++){
            double u=i/112.;
            P p=r.trunk(u);
            double margin=1000.;
            for(int j=17;j<=b.rings;j++){
                P a=b.chain[j-1],d=b.chain[j]-a;
                double f=sat(dot(p-a,d)/max(.0001,dot(d,d)));
                margin=min(margin,length(p-(a+d*f))-.5*(b.width((j-1+f)/b.rings)+r.width(u)));
            }
            if(margin>best){best=margin;finish=u;}
        }
    }
    return finish;
}
inline void weave(const Pose&r,const Pose&b){
    if(r.clinch>0.&&b.clinch>0.){
        // The calves roll under each other, then slip apart. Their upper
        // crossing catches the light while their muzzles stay in shadow.
        double fold=step(.14,.89,min(r.clinch,b.clinch));
        crossing(b,r,.251,.556,fold*.94);
        crossing(r,b,.478,1.,fold);
        Inks a(r),z(b);
        Tube near{r,a},far{b,z};
        Stroke veil;
        for(int i=48;i<=112;i++)veil.L(b.world(far.hoop(i/112.)(-1.111)));
        auto terminal=far.shaft(1.);
        veil.L(b.world(terminal(-1.19,.345)));
        veil.L(b.world(terminal(1.19,.345)));
        for(int i=112;i>=48;i--)veil.L(b.world(far.hoop(i/112.)(1.111)));
        Clip upper(veil);
        Place item(r.shoulder,r.scale,0.,r.side<0);
        near.draw(.407,1.);
        return;
    }
    if(r.knot<=0.||b.knot<=0.)return;
    // At the lower crossing the grey animal comes forward. Withdraw
    // this overpaint in the empty space between the two crossings,
    // only after the ends have visibly separated.
    double finish=overpass(r,b);
    double contact=step(.016,.24,r.knot);
    crossing(r,b,.573,finish,contact);
    if(finish<.999)crossing(b,r,.793,1.,step(.69,.875,b.knot));
    Place body(r.shoulder,r.scale,0.,r.side<0);
    Inks m(r);
    Tube{r,m}.draw(.572,finish);
}
}
