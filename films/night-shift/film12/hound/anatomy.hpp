#pragma once
#include "brush.hpp"
namespace dog::atelier {
inline void Brush::tail(){
    group(10);
    auto at=[&](double u){
        u=clamp(u)*4;int j=std::min(3,int(u));double v=u-j;
        P a=m.tail[std::max(0,j-1)],b=m.tail[j],c=m.tail[j+1],d=m.tail[std::min(j+2,4)];
        return cubic(b,b+(c-a)/6,c-(d-b)/6,c,v);
    };
    auto edge=[&](double u,double h){
        double radius=.0057+.0351*std::pow(1.-clamp(u),1.37);
        P normal=(at(u+.001)-at(u-.001)).unit().perp();return at(u)+normal*(h*radius);
    };
    auto ribbon=[&](double start,double end,double a,double b,Ink ink,double alpha,Part label){
        int n=std::max(4,int((end-start)*cuts*38.));
        auto q=from(edge(start,a));
        for(int i=1;i<=n;++i)q.L(edge(mix(start,end,i/double(n)),a));
        P tip=at(end),tangent=(tip-at(end-.005)).unit();
        q.Q(tip+tangent*.009,edge(end,b),3);
        for(int i=n-1;i>=0;--i)q.L(edge(mix(start,end,i/double(n)),b));
        put(q,ink,label,m.tail[2]-m.tail[0],alpha);
    };
    ribbon(0,1,-1,1,k.deep,1,Part::Tail);
    if(shadow||wool)return;
    ribbon(.02,.921,.52,.927,graphic?k.coal:k.blue,1,Part::Detail);
    if(graphic)return;
    for(int i=0;i<4;i++){
        double low=.092+i*.218,high=low+.235;
        stroke(edge(low,.76),edge(mix(low,high,.25),.88),edge(mix(low,high,.75),.86),
               edge(high,.71),.0071-i*.00117,block?k.light:mini?k.rim:k.silk,oil?.79:.93);
    }
}
inline void Brush::foot(int i){
    auto& l=m.leg[i];bool far=i&1,front=i<2;
    group(30+i);P a=l.ankle;
    double weight=clamp(l.weight);
    double phi=l.toe;
    Plane d(l.paw,phi);
    double width=1.+.075*weight;
    // The projected paw broadens across its knuckles as it comes
    // towards us. At the crossover its centre stays over the same pad.
    double across=m.front*m.front;
    auto D=[&](double x,double y){
        double u=(width*x-.021*across)*(1.-.186*across);
        return d(u,y-.011*across*ease(.009,.078,-y));
    };
    Bone c(a,D(-.018,-.043));
    Ink shadowTone=front?(far?k.ash:k.flax):(far?k.far:k.coal);
    Ink bright=front?(far?k.flax:k.white):(far?k.coal:k.blue);
    Ink nail=front?k.ash:k.warm;
    Part label=front?Part::Sock:Part::Paw;
    // Carpus and pastern. Leave the accessory pad jutting out behind.
    double w=front?.034:.037;
    auto segment=from(c.start(-.037,.006)).Q(c.start(-.034,-w),c(.17,-w*.971))
        .C(c(.35,-w*.80),c(.687,-w*.79),c(.935,-w*.996))
        .Q(c.end(.043,-.034),c.end(.034,.018))
        .C(c.end(.028,.035),c(.75,.026),c(.57,.027))
        .Q(c(.29,.028),c(.163,w*1.046))
        .C(c(.094,w*1.285),c.start(-.034,w*.76),c.start(-.037,.006));
    put(segment,shadowTone,label,c.a);
    if(!shadow&&!wool){
        put(from(c.start(-.017,-.016)).C(c(.28,-.038),c(.72,-.022),c.end(.016,-.039))
            .L(c.end(.003,-.001)).C(c(.69,.011),c(.16,-.004),c.start(-.017,-.016)),bright,Part::Detail,c.a,far?.63:.95);
    }
    // Offset toes are sewn into the ankle rather than attached as ovals.
    // The pad flattens and the two long central toes spread on loading.
    auto pad=from(D(-.06,-.036))
        .Q(D(-.065,-.081),D(-.027,-.090))
        .C(D(.006,-.098),D(.019,-.071),D(.049,-.069))
        .Q(D(.079,-.068),D(.082,-.052),4)
        .C(D(.104,-.048),D(.109,-.024),D(.097,-.014),4)
        .Q(D(.089,-.004),D(.075,-.006),3)
        .Q(D(.068,.0004),D(.052,-.001),3)
        .L(D(.002,-.001))
        .C(D(-.033,.001),D(-.061,-.006),D(-.06,-.036),5);
    put(pad,shadowTone,label,d.a);
    if(shadow)return;
    if(!wool){
        put(from(D(-.045,-.058)).Q(D(-.041,-.096),D(-.015,-.088))
            .C(D(.017,-.083),D(.027,-.065),D(.056,-.064))
            .Q(D(.089,-.058),D(.088,-.035)).Q(D(.085,-.024),D(.072,-.032),3)
            .Q(D(.071,-.012),D(.039,-.018),3)
            .C(D(.018,-.038),D(-.04,-.013),D(-.045,-.058)),bright,Part::Detail,d.a,far?.81:1.);
        if(!graphic){
            stroke(D(.038,-.057),D(.054,-.056),D(.069,-.037),D(.066,-.017),.0071,nail,.86);
            stroke(D(.011,-.047),D(.026,-.048),D(.04,-.027),D(.037,-.013),.0053,nail,.71);
            tick(D(.075,-.051),D(.083,-.027),.0035,nail,.87,-.0031);
            if(!far)tick(D(.016,-.054),D(.061,-.05),.009,front?k.bone:k.silk,.88,-.015);
            if(oil){
                fan(D(-.029,-.074),D(-.014,-.052),D(.037,-.049),D(.07,-.039),
                    .025,.0037,11,18149+29*i,front?k.bone:k.light,front?.74:.43);
                fan(c(.09,-.008),c(.24,-.024),c(.745,-.015),c(.953,-.009),
                    .026,.0031,14,18149+49*i,front?k.bone:k.silk,.51);
            }
        }
    }else{
        put(from(D(-.034,-.056)).Q(D(.012,-.108),D(.029,-.072)).Q(D(.085,-.067),D(.083,-.029))
            .L(D(-.011,-.024)),bright,label,d.a,.91,true);
    }
}
inline void Brush::leg(int i){
    group(20+i);
    bool rear=i>=2,far=i&1;
    auto& l=m.leg[i];
    Bone a(l.root,l.elbow),b(l.elbow,l.ankle);
    double eff=.962+.044*m.energy+.052*l.weight;
    double broad=rear?.178*eff:.105*eff;
    Ink dark=far?k.deep:k.coal;
    Ink shade=far?k.far:k.blue;
    Ink grey=far?k.blue:k.silk;
    // Stifle / elbow to hock / wrist. The proximal bow carries the muscle.
    double th=rear?.085:.067,thin=rear?.032:.028;
    auto shin=from(b.start(-.043,.017))
        .Q(b.start(-.051,-th),b(.13,-th*.96))
        .C(b(.347,-th*.813),b(.62,-thin*.69),b.end(-.035,-thin))
        .Q(b.end(.017,-thin*1.55),b.end(.029,-.013))
        .Q(b.end(.037,.017),b.end(.017,.033))
        .Q(b.end(.004,rear?.055:.042),b.end(-.008,rear?.049:.039),3)
        .C(b(.86,thin*.777),b(.76,thin*.814),b(.68,thin*1.041))
        .C(b(.46,th*.707),b(.35,th*.969),b(.165,th*.854))
        .Q(b.start(-.039,th*.72),b.start(-.043,.017));
    put(shin,dark,Part::Leg,b.a);
    if(!shadow){
        put(from(b(.037,-th*.27))
            .Q(b(.218,-th*1.02),b(.407,-th*.471))
            .C(b(.691,-thin*.502),b(.849,-thin*.831),b.end(.01,-thin*.359))
            .Q(b(.869,.0043),b(.66,-.002))
            .C(b(.457,-.003),b(.313,th*.312),b(.037,-th*.27)),
            shade,Part::Leg,b.a,far?.633:.96,true);
        if(!wool&&!graphic){
            stroke(b(.12,-th*.72),b(.365,-th*.49),b(.42,-thin*.57),b(.86,-thin*.567),
                rear?.016:.013,grey,far?.61:.82);
            stroke(b(.21,th*.59),b(.38,th*.637),b(.536,thin*.629),b(.82,thin*.43),
                rear?.019:.011,k.deep,.92);
            stroke(b(.49,th*.385),b(.706,thin*.496),b(.836,thin*.37),b.end(-.001,.033),
                rear?.011:.009,far?k.blue:k.warm,.82);
            tick(b.end(-.038,-thin*.76),b.end(.007,-thin*.513),.009,grey,.92,-.009);
            if(oil||block){
                int strands=oil?17:3;
                fan(b(.11,-th*.453),b(.305,-th*.614),b(.635,-thin*.338),b(.956,-thin*.522),
                    .027,.0035,strands,25167+i*351,far?k.silk:k.light,far?.24:.51);
            }
        }
    }
    if(!rear){
        // Uneven change of coat across the lower quarter of each forearm.
        double v=far?.747:.634;
        auto sock=from(b(v+.011,.034)).Q(b(v+.005,.028),b(v+.026,.019),3)
          .L(b(v-.016,.014)).L(b(v,.009))
          .Q(b(v-.059,-.008),b(v-.039,-.016),3)
          .L(b(v-.064,-.021)).L(b(v-.019,-.032))
          .C(b(.771,-.026),b(.879,-.022),b.end(-.022,-.032))
          .Q(b.end(.019,-.037),b.end(.032,-.018))
          .C(b.end(.039,.009),b.end(.022,.049),b.end(-.007,.039),5)
          .Q(b(.84,.022),b(v+.011,.034));
        put(sock,far?k.ash:k.flax,Part::Sock,b.a);
        if(!shadow){
            put(from(b(v-.007,-.018)).L(b(v+.044,-.011))
                .C(b(.8,.012),b(.9,.007),b.end(.019,.003))
                .L(b.end(.001,-.025)).C(b(.89,-.02),b(.765,-.033),b(v-.007,-.018)),
                far?k.flax:k.white,Part::Sock,b.a,1,true);
            if(oil)fan(b(v-.016,-.011),b(v+.051,-.013),b(.85,-.017),b.end(.011,-.017),
                   .031,.00394,19,142871+i*11,k.bone,far?.58:.87);
        }
    }
    // Shoulder blade and haunch. The two profiles displace along the long
    // bone, one hollow and the other distended, when the joint flexes.
    double w=broad,cap=rear?.133:.097,distal=rear?.083:.057;
    // Under load, the end of the scapula remains under the mantle
    // while the humerus swings. Taper the same paint stroke up into that
    // blade. The skin in the crook rounds off the bend at the ulna.
    double load=action::movingInk(pose.c.t)*ease(.731,1.,m.lunge);
    if(pose.c.move==Move::Rise)load=action::arc(pose.c.u,.0,.215,.774,1.);
    load=std::max(load,m.bow);
    double shoulder=rear||far?0.:load;
    P mantle=m.s+P{-.108,-.118};
    P blade=(mantle-a.start(-cap,.021))*(.572*shoulder);
    P tip=a.start(-cap,.021)+blade;
    double round=rear?0.:load*ease(.291,.966,-dot(a.n,b.a));
    auto ham=from(tip)
       .C(a.start(-cap,-w*.697)+blade*.65,a.start(-.04,-w*1.013)+blade*.19,a(.125,-w*.947))
       .C(a(.346,-w*.864),a(.627,-distal*.893),a.end(-.018,-distal*.93))
       .C(a.end(.046,-distal*.942),a.end(.068+.009*round,distal*.314),a.end(.041,distal*.679))
       .C(a(.883,distal*1.164),a(.683,w*.641),a(.518,w*.827))
       .C(a(.297,w*1.137),a(.182,w*1.074)+blade*.07,a(.051,w*.942)+blade*.2)
       .Q(a.start(-cap*.978,w*.619)+blade*.83,tip);
    put(ham,dark,Part::Leg,a.a);
    if(round>.001){
        double side=.042+.022*round;
        auto skin=from(a.end(-.117,.042))
            .C(a.end(-.067,side*1.24),a.end(.014,side*1.12),a.end(.043,side*.81))
            .C(b.start(-.009,side*1.17),b.start(.079,.059),b.start(.134,.031))
            .L(b.start(.095,-.029)).Q(l.elbow-a.a*.038+b.a*.041,a.end(-.109,-.041))
            .L(a.end(-.117,.042));
        put(skin,dark,Part::Leg,a.a);
    }
    if(shadow)return;
    auto lit=from(a.start(-.088,-w*.196)+blade*.83)
        .C(a.start(-.047,-w*.851)+blade*.41,a(.029,-w*.771)+blade*.13,a(.138,-w*.789))
        .C(a(.437,-w*.592),a(.626,-distal*.707),a(.887,-distal*.693))
        .C(a(.733,-.007),a(.595,-.009),a(.46,w*.056))
        .Q(a(.146,w*.241)+blade*.10,a.start(-.088,-w*.196)+blade*.83);
    put(lit,shade,Part::Leg,a.a,far?.673:.975,true);
    if(wool||graphic)return;
    stroke(a.start(-.054,-w*.314)+blade*.76,a(.068,-w*.831)+blade*.17,a(.29,-w*.685),a(.702,-distal*.762),
        rear?.044:.039,grey,far?.44:.82);
    stroke(a(.184,w*.658),a(.51,w*.844),a(.589,w*.392),a(.946,distal*.626),
        rear?.056:.041,k.deep,.89);
    stroke(a(.083,w*.548),a(.18,w*.527),a(.421,w*.601),a(.644,w*.218),
        rear?.036:.03,far?k.coal:k.warm,far?.63:.91);
    stroke(a(.341,-w*.089),a(.511,w*.094),a(.72,-distal*.181),a(.874,-distal*.165),
        rear?.036:.027,grey,.72);
    if(!far){
        tick(a(.758,-distal*.222),a(.953,-distal*.683),.023,grey,.87,.017);
        tick(a(.796,-distal*.582),a(.978,-distal*.381),.01,oil?k.light:k.silk,.85,-.009);
        if(rear)stroke(a(.287,w*.756),a(.454,w*.616),a(.665,w*.345),a(.904,distal*.625),
            .0091,mini?k.rim:k.silk,.76);
    }
    if(oil||block){
        double n=far?.58:1;
        fan(a.start(-.074,-w*.31)+blade*.74,a(.007,-w*.69)+blade*.27,a(.435,-w*.627),a(.706,-distal*.625),
            w*.64,.0056,oil?23:4,40272+i*15191,far?k.silk:k.light,.37*n);
        fan(a(.021,w*.32),a(.271,w*.528),a(.489,w*.374),a(.79,distal*.483),
            w*.71,.0043,oil?27:3,17426+i*987,far?k.blue:k.silk,.45*n);
        if(oil)fan(a(.005,-w*.14),a(.271,w*.03),a(.489,-w*.374),a(.91,-distal*.483),
            w*.65,.013,28,35726+i*1281,k.deep,.38*n);
    }
}
}
