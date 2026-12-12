#pragma once
#include "portrait.hpp"
namespace dog::atelier {
// The two-and-a-half beats of the pivot are drawn in the round. The
// near temple parts from the far cheek and a second eye comes into view.
// His weight passes from one white foot to the other before he springs.
inline void Brush::frontChest(){
    group(89);
    auto s=m.s;Plane n(m.collar,m.collarAxis);
    auto at=[&](double x,double y){return s+P{x,y};};
    auto chest=from(n(.139,-.131))
        .C(n(-.041,-.105),at(-.169,-.195),at(-.204,-.061))
        .C(at(-.26,.134),at(-.119,.272),at(-.028,.291))
        .C(at(.118,.304),at(.244,.067),at(.19,-.101))
        .Q(n(-.062,.132),n(.152,.128));
    put(chest,k.coal,Part::Body,n.a);
    if(!shadow){
        stroke(at(-.199,.082),at(-.226,-.123),n(-.064,-.143),n(.175,-.094),.065,k.silk,.75);
        stroke(at(-.182,.021),at(-.171,-.116),n(-.038,-.084),n(.162,-.061),.051,k.blue,.9);
        stroke(at(.138,.047),at(.083,.167),at(.08,.212),at(-.012,.26),.033,k.deep,.94);
        fan(at(-.17,.044),at(-.193,-.116),n(-.078,-.07),n(.183,-.098),.039,.0046,32,30839,k.light,.42);
    }
    double shift=.074*m.profile;
    auto blaze=from(n(.167,-.045))
        .C(n(.018,-.033),n(-.161,-.095+.068*m.profile),at(-.08+shift,.117))
        .Q(at(-.032+shift,.239),at(.009+shift,.258))
        .C(at(.042+shift,.203),at(.136+shift,.106),at(.107+shift,-.024))
        .Q(n(-.009,.082),n(.146,.07));
    put(blaze,k.flax,Part::Blaze,n.a);
    if(shadow)return;
    auto light=from(n(.166,-.01)).C(n(-.064,-.023),n(-.161,-.043+.057*m.profile),at(-.041+shift,.131))
        .Q(at(.014+shift,.243),at(.03+shift,.201)).C(at(.077+shift,.116),at(.013+shift,-.094),n(.127,.058));
    put(light,k.white,Part::Blaze,n.a,1,true);
    fan(n(.084,-.012),n(-.113,-.038),at(-.029+shift,.056),at(shift,.223),.051,.0074,43,68101,k.bone,.88);
}
inline void Brush::turningFace(){
    group(90);
    double k0=m.profile,f=m.front,t=ease(.46,.969,f);
    double tilt=.003+.054*std::sin(pi*m.turn*2.)+.097*m.head*k0;
    Plane a(m.eye,tilt);
    P nose=m.nose,chin=m.jaw;
    Plane tip(nose,tilt);Plane jaw(chin,tilt);
    double left=-.154-.053*k0,right=.146-.048*k0;
    auto face=from(a(left,.006))
        .C(a(left-.007,-.079),a(-.115,-.157),a(-.028,-.157))
        .C(a(.025,-.167),a(right-.014,-.125),a(right,-.039))
        .Q(a(right+.024,.03),a(right-.012,.065))
        .C(a(right-.045,.119),jaw(.031,-.015),jaw(-.019,.002))
        .C(jaw(-.046,-.003),a(left+.029,.129),a(left,.006));
    put(face,k.coal,Part::Muzzle,a.n);
    // Draw the far eye under the muzzle and the near eye over it.
    auto ocular=[&](int i){
        bool other=i==1;
        double seen=other?ease(.679,.953,f):1.;
        if(seen<.02)return;
        double x=other?.078+.012*k0:-.081*ease(.47,.988,f);
        double y=other?-.011*k0:.002;
        Plane g(a(x,y),tilt+(other?-.089:.13));
        double h=(1.-m.blink)*.025;
        double sideways=.0047*k0,up=.0045*m.gaze;
        auto lowerLid=from(g(-.053,.013)).Q(g(-.012,.064),g(.031,.029))
            .Q(g(.004,.037),g(-.053,.013));
        put(lowerLid,k.warm,Part::Eye,g.a,seen*.88,true);
        fan(g(-.066,.004),g(-.049,.044),g(-.009,.057),g(.022,.033),.014,.0035,19,2387+i*251,k.rim,.48*seen);
        auto mask=from(g(-.049,.003)).Q(g(-.014,-.041),g(.032,-.032))
            .Q(g(.067,-.011),g(.028,.019)).Q(g(-.019,.045),g(-.049,.003));
        put(mask,k.deep,Part::Eye,g.a,seen,true);
        if(m.blink<.992){
            oval(g(.001),.028,h,tilt,k.ash,Part::Eye,seen);
            oval(g(.004),.0261,h*.974,tilt,k.deep,Part::Eye,seen);
            oval(g(.004+sideways,.002+up),.021,h*.854,tilt,tint(k.iris,k.deep,.139),Part::Eye,seen);
            oval(g(.004+sideways,.001+up),.0154,h*.745,tilt,k.deep,Part::Eye,seen);
            oval(g(-.001+sideways,-h*.479+up),.006,.0051,tilt,k.bone,Part::Eye,seen);
            tick(g(.017,.011),g(.004,.019),.0036,k.rim,seen,.005);
            stroke(g(.023,.002),g(.022,.014),g(.015,.019),g(.008,.021),.0049,k.sun,.72*seen);
            oval(g(.006+sideways,-h*.49+up),.0026,.0024,tilt,k.white,Part::Eye,seen*.54);
            stroke(g(-.033,.006),g(-.019,.031),g(.013,.033),g(.027,.012),.0032,k.silk,.94*seen);
        }
        stroke(g(-.046,.001),g(-.012,-h*1.54),g(.019,-h*1.28),g(.039,.001),.0063,k.rim,.91*seen);
        stroke(g(-.046,-.016),g(-.039,-.049),g(.017,-.065),g(.044,-.023),.021,k.silk,.91*seen);
        stroke(g(-.026,-.032),g(-.013,-.049),g(.017,-.059),g(.032,-.038),.008,k.rim,.9*seen);
        fan(g(-.027,-.03),g(-.013,-.049),g(.017,-.064),g(.054,-.034),.016,.0034,15,93781+i*145,k.light,.52*seen);
    };
    if(!shadow){
        auto crown=from(a(left+.01,-.011))
            .Q(a(-.15,-.143),a(-.026,-.152))
            .C(a(.031,-.167),a(right-.025,-.119),a(right,-.046))
            .Q(a(.061,-.068),a(.021,-.026))
            .Q(a(-.013,-.054),a(-.073,-.033));
        put(crown,k.blue,Part::Muzzle,a.a,.98,true);
        stroke(a(left+.023,-.031),a(-.126,-.13),a(-.057,-.151),a(.044,-.126),.052,k.silk,.92);
        stroke(a(left+.031,-.065),a(-.086,-.155),a(-.034,-.153),a(.032,-.137),.012,k.light,.98);
        fan(a(left+.014,-.033),a(-.111,-.139),a(-.048,-.151),a(.034,-.124),.043,.0043,31,4711,k.light,.67);
        stroke(a(left+.013,-.013),a(left+.011,.057),a(left+.057,.088),jaw(-.034,-.044),.052,k.warm,.84);
        stroke(a(left+.036,.007),a(left+.069,.073),a(left+.073,.078),jaw(-.052,-.044),.018,k.silk,.91);
        fan(a(left+.014,.013),a(left+.026,.046),a(left+.109,.114),jaw(-.051,-.034),.036,.0046,25,184231,k.light,.56);
        stroke(a(right-.023,-.007),a(right+.004,.051),jaw(.041,-.058),jaw(.022,-.007),.04,k.deep,.93);
        ocular(1);
    }
    auto lower=from(a(-.106,.04))
        .C(a(-.077,.094),jaw(-.05,.008),jaw(-.016,.011))
        .Q(jaw(.036,.024),jaw(.041,-.018))
        .L(tip(.03,.009)).Q(a(.071,.053),a(-.106,.04));
    put(lower,k.deep,Part::Muzzle,a.a);
    if(!shadow){
        stroke(a(-.091,.074),jaw(-.067,-.026),jaw(-.03,.006),jaw(.026,.005),.025,k.silk,.86);
        stroke(a(-.103,.064),jaw(-.089,-.032),jaw(-.024,.018),jaw(.019,.005),.0097,k.rim,.83);
        auto mouth=from(tip(-.088,.011))
            .Q(jaw(-.046,-.024),jaw(-.009,-.023))
            .Q(jaw(.021,-.022),tip(.017,.018));
        put(mouth,k.gum,Part::Muzzle,a.a,.94,true);
        stroke(tip(-.071,.021),jaw(-.056,-.043),jaw(-.033,-.026),jaw(-.008,-.028),.015,
            tint(k.gum,k.rose,.35),.87);
        fan(tip(-.071,.021),jaw(-.059,-.044),jaw(-.033,-.026),jaw(-.009,-.028),.014,.0033,16,772803,k.rose,.34);
    }
    auto bridge=from(a(-.071+.05*k0,.012))
        .C(a(-.055,.034),tip(-.121,.006),tip(-.079,.041))
        .Q(tip(-.037,.079),tip(-.003,.043))
        .C(tip(.045,.08),tip(.085,.019),tip(.049,-.012))
        .C(tip(.034,-.053),a(.072,-.021),a(.027,-.036))
        .Q(a(.002,.009),a(-.071+.05*k0,.012));
    put(bridge,k.coal,Part::Muzzle,a.a);
    if(!shadow){
        // Fine warm touches on the cheek catch the light that grazes
        // the bridge, even when only one temple is visible.
        P temple=a(-.113-.042*k0,.015),cheek=a(-.084,.086);
        fan(temple,cheek,jaw(-.115,-.058),jaw(-.041,-.038),.036,.0058,39,473648,k.warm,.68);
        fan(temple,cheek,jaw(-.12,-.041),jaw(-.063,-.044),.017,.0034,24,373812,k.rim,.49);
        auto noseBridge=from(a(-.017,-.022)).C(a(.013,.004),tip(-.059,-.046),tip(-.061,-.003))
            .L(tip(.037,-.014)).Q(a(.082,-.018),a(.036,-.047));
        put(noseBridge,k.blue,Part::Muzzle,a.n,1,true);
        stroke(a(.018,-.053),a(.051,-.033),tip(-.033,-.054),tip(.011,-.016),.028,k.silk,.98);
        stroke(a(.034,-.049),a(.076,-.032),tip(.011,-.052),tip(.019,-.028),.007,k.rim,.91);
        stroke(tip(-.117,-.012),tip(-.083,.018),tip(-.081,.033),tip(-.029,.051),.014,k.warm,.97);
        fan(a(.016,-.021),a(.014,-.017),tip(-.064,-.04),tip(.014,-.023),.032,.0042,31,5492,k.light,.6);
        for(int j=0;j<9;j++){
            double x=.032+.042*hash(j+322),y=.018+.027*hash(j+653);
            oval(tip(-x,y),.0031,.0022,tilt,k.deep,Part::Muzzle,.94);
            if(j%2==0)tick(tip(-x,y),tip(-x-.055,y+.012),.0018,k.flax,.71,.012);
        }
    }
    if(!shadow){
        fan(tip(-.035,.023),tip(-.075,.019),tip(-.108,.003),tip(-.153,-.013),.021,.0031,29,88988,k.rim,.43);
        fan(tip(-.052,.035),tip(-.086,.04),tip(-.14,.029),jaw(-.075,-.037),.026,.0031,23,4359,k.warm,.71);
        ocular(0);
    }
    double w=.041+.022*t;
    auto leather=from(tip(-w,-.009)).C(tip(-w,-.044),tip(w,-.042),tip(w,-.01))
        .C(tip(w,.008),tip(.026,.032),tip(.007,.035))
        .Q(tip(-.026,.042),tip(-w,-.009));
    put(leather,k.deep,Part::Muzzle,a.a);
    if(shadow)return;
    stroke(tip(-w+.007,-.013),tip(-.021,-.037),tip(.027,-.026),tip(w-.011,-.012),.014,k.light,.93);
    tick(tip(-.033,-.019),tip(.006,-.024),.0064,k.white,.92,-.004);
    for(int i=-1;i<=1;i+=2){
        stroke(tip(i*.016,.014),tip(i*.023,-.01),tip(i*(w-.005),-.009),tip(i*(w-.009),.001),.007,k.silk,.96);
    }
}
}
