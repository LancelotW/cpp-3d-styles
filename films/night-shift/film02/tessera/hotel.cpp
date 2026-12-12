#include "fittings.h"
#include "ascensore.h"
#include "counter.h"
#include "continuity.h"
#include "autumn_park.h"
#include "salon.h"
namespace solaire {
static void shell(Scene&s){
    s.quad({-6,0,-.13},{6,0,-.13},{6,0,11.25},{-6,0,11.25},Mat(0x74978B,.27f,0,0,FLOOR));
    s.box({0,4.15,4.5},{12.1,.19,9.1},ivory);
    s.box({0,3.85,.03},{12,.34,.33},blue);
    s.box({0,3.704,.157},{12,.074,.031},wood);
    s.box({0,3.68,.19},{12,.022,.03},shine);
    for(float side:{-1.f,1.f}){
        s.box({side*6.05,2,4.46},{.12,4.16,9.08},blue);
        s.box({side*5.945,.09,4.5},{.126,.18,9.06},ebony);
        s.box({side*5.914,.186,4.5},{.098,.021,9.03},brass);
        s.box({side*5.653,3.938,4.55},{.795,.311,9.14},wood);
        s.box({side*5.294,3.79,4.55},{.119,.052,9.085},shine);
        for(int k=0;k<12;k++){
            float z=.42f+.762f*k;
            s.box({side*5.975,2.068,z},{.034,3.64,.013},Mat(0x153C38,.4,.05,0,PLASTER));
        }
        for(int k=0;k<5;k++){
            float z=.749f+1.83f*k;
            s.box({side*5.9,3.423,z},{.135,.706,.028},brass);
        }
        s.shadow({side*5.904,0,4.5},.26,7,.62);
    }
    for(int i=0;i<9;i++){
        float z=.403f+1.022f*i;
        s.box({0,4.023,z},{11.201,.065,.083},ebony);
        s.box({0,3.986,z},{11.203,.009,.033},shine);
    }
}
static void entrance(Scene&s,const Stage&a){
    // A narrow lacquered fanlight on bookmatched veneer, framed in aged brass.
    s.box({0,2.854,.032},{7.07,.262,.205},wood);
    s.box({0,2.987,.094},{7.131,.031,.105},shine);
    s.box({0,2.734,.104},{7.08,.029,.094},brass);
    s.box({0,2.862,.14},{6.961,.208,.032},green);
    s.box({0,2.771,.14},{6.961,.006,.044},brass);
    s.box({0,2.952,.14},{6.961,.006,.044},brass);
    engraved(s,{-1.525,2.857,.158},X,1.427f,.133f,"HOTEL","GillSans-SemiBold",.63f,green,gold);
    engraved(s,{1.525,2.857,.158},X,1.281f,.133f,"SOLE","GillSans-SemiBold",.68f,green,gold);
    for(float side:{-1.f,1.f}){
        sunMark(s,{side*3.063,2.861,.161},X,Z,.186f,gold,9);
        s.box({side*3.785,.067,-.045},{4.141,.134,.22},dark);
        s.box({side*3.787,.139,-.031},{4.149,.014,.231},brass);
        s.box({side*3.786,.079,.037},{4.14,.031,.089},wood);
        for(float x:{1.755f,3.48f,4.68f,5.84f}){
            s.box({side*x,1.86,-.042},{.087,3.80,.122},bronze);
            s.box({side*x,1.86,.030},{.024,3.80,.035},brass);
            s.box({side*x,1.86,-.117},{.049,3.80,.038},shine);
            s.box({side*x,.177,.022},{.111,.304,.106},bronze);
            s.box({side*x,.33,.022},{.128,.017,.109},brass);
            s.box({side*x,3.474,.016},{.11,.386,.136},wood);
            s.box({side*x,3.286,.025},{.11,.024,.148},shine);
        }
        s.box({side*3.793,1.094,-.044},{4.095,.027,.051},brass);
        s.box({side*4.666,2.861,-.036},{2.295,.055,.082},brass);
        s.box({side*4.666,2.868,.014},{2.295,.015,.023},shine);
        for(int i=0;i<3;i++){
            float x=side*(3.541f+i*1.11f);
            s.box({x,3.314,-.042},{.013,.748,.034},brass);
        }
        float off=side*(.851f+1.67f*a.door);
        for(float x:{-.825f,.825f}){
            s.box({off+x,1.353,.063},{.044,2.704,.051},brass);
            s.box({off+x,1.353,.093},{.008,2.704,.008},shine);
            s.box({off+x+.019f,1.353,.09},{.0015,2.704,.008},bronze);
        }
        s.box({off,2.67,.062},{1.694,.073,.060},brass);
        s.box({off,.063,.062},{1.694,.115,.066},bronze);
        s.box({off,.122,.062},{1.694,.014,.077},shine);
        s.box({off,.023,.095},{1.69,.007,.011},dark);
        s.box({off,1.093,.078},{1.667,.028,.047},shine);
        s.box({off,1.069,.063},{1.667,.009,.035},brass);
        // Frosted emblem on each moving pane.
        sunMark(s,{off,1.252,.088},X,Z,.245f,Mat(0xE8DEAF,.31,.17,.36,ENAMEL),13);
        for(float dx:{-.702f,.702f}){
            s.box({off+dx,.08,.101},{.041,.046,.014},brass);
            s.ball({off+dx,.080,.111},{.007,.007,.004},nickel,8,4);
        }
    }
    s.box({0,.002,0},{3.52,.004,.23},bronze);
    s.box({0,.006,.059},{3.52,.003,.029},dark);
    for(int i=0;i<6;i++)s.box({0,.00435,-.103+.022*i},{3.517,.001,.008},i%2?shine:bronze);
    // The photocell is mechanically hooded. Its small pilot turns amber
    // between the floor contact and the start of each rack movement.
    float sensed=max(step(20.09f,20.14f,a.t)-step(29.03f,29.14f,a.t),
                     step(45.75f,45.80f,a.t)-step(52.28f,52.42f,a.t));
    sensed=max(sensed,1-step(7.69f,7.84f,a.t));
    s.box({0,2.844,.167},{.429,.210,.121},brass);
    s.box({0,2.842,.23},{.391,.174,.061},dark);
    s.box({0,2.937,.235},{.407,.021,.139},bronze);
    s.tube({0,2.833,.251},{0,2.807,.298},.079,shine,28);
    s.tube({0,2.807,.298},{0,2.802,.307},.067,dark,28);
    s.ball({0,2.803,.306},{.057,.049,.026},Mat(0xB95612,.19,.14,.25f+3.25f*sensed,ENAMEL),18,8);
    for(int k:{-1,1})s.ball({k*.15,2.836,.263},{.012,.012,.006},shine,8,4);
}
// Companion panel. A simple 1960s marquetry sunrise over the lake
// opposite the plaque. Fine brass reflection lines radiate into the trees.
static void marquetry(Scene&s){
    V p{-5.906,1.982,5.692};
    s.box(p,{.094,2.122,1.091},wood);
    s.box(p+X*.069f,{.047,2.027,1.013},green);
    frameTrim(s,p+X*.092f,-Z,X,.991f,2.009f,.016f,.014f,brass);
    p+=X*.101f;
    sunMark(s,p+Y*.409f,-Z,X,.593f,gold,17);
    for(int side:{-1,1}){
        V e=Z*float(side);
        s.tri(p+e*.373f+Y*.193f,p+e*.373f-Y*.064f,p-Y*.064f,brass);
        s.tri(p+e*.202f+Y*.111f,p+e*.349f-Y*.064f,p-e*.099f-Y*.064f,gold);
    }
    for(int j=0;j<12;j++){
        float y=-.091f-j*.042f;
        float w=.361f-.012f*j;
        V q=p+Y*y;
        s.box(q,{.003,.007,w*2},j%2?gold:brass);
        s.box(q-Y*.021f,{.003,.008,w*.81},brass);
    }
}
void hall(Scene&s,const Stage&a){
    signs.clear();
    shell(s);entrance(s,a);elevator(s,a);
    // Morning company. Centre the counter and canopy together as one unit
    // on the brass floor bay. The brass inscriptions go with their frames.
    auto face=s.faces.size(),mark=signs.size(),contact=s.contacts.size();
    concierge(s,a);marquetry(s);
    float offset=tessera::axis-3.647f;
    for(size_t i=face;i<s.faces.size();i++){
        auto&f=s.faces[i];f.a.z+=offset;f.b.z+=offset;f.c.z+=offset;
    }
    for(size_t i=mark;i<signs.size();i++)signs[i].center.z+=offset;
    for(size_t i=contact;i<s.contacts.size();i++)s.contacts[i].p.z+=offset;
    palm(s,{-4.365,0,tessera::axis-2.94f},457,2.449f,a.t);
    palm(s,{-4.365,0,tessera::axis+2.94f},752,2.472f,a.t);
    for(float h:{-1.f,1.f}){
        V p{-5.89,1.823,tessera::axis+h*3.568f};
        s.box(p,{.137,2.553,.372},wood);
        frameTrim(s,p+X*.073f,Z,X,.329f,2.487f,.015f,.019f,brass);
        flutedLamp(s,p+X*.122f,1.395f,.072f);
    }
    if(a.shot==5){
        // Only the west edge of the avenue is in the camera. Keep the
        // original construction of the pavement, benches and pollards.
        using namespace october::garden;
        distant(s);avenue(s);litter(s,a.t);
        plane(s,a.t,{{-5.783,-.011,-5.462},2.321,2.622,.254,3.241,0xde7822,2},107816);
        plane(s,a.t,{{-9.479,-.011,-4.199},2.143,2.834,.171,2.256,0xe2a021,1},432727);
        plane(s,a.t,{{-12.76,-.011,-4.853},2.136,3.201,.186,1.858,0xca7d1d,1},550046);
        plane(s,a.t,{{-16.831,-.022,-5.19},1.782,2.685,.188,1.691,0x9a7926,0},592887);
        plane(s,a.t,{{-21.571,-.025,-5.577},1.618,3.146,.236,5.745,0x9f8626,0},641993);
    }
}
}
