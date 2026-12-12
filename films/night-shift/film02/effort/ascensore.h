#pragma once
#include "fittings.h"
#include "polisher_motion.h"
namespace solaire {
// An electromechanical landing lantern. The pointer comes down to Terra
// while the porter is crossing the wreckage in the foreground.
inline void dial(Scene&s,const Stage&a){
    V p{0,2.753,8.806};
    auto half=[&](float r,Mat material,float z){
        V u=p-Z*z;
        for(int i=0;i<48;i++){
            float b=pi*i/48,e=pi*(i+1)/48;
            s.tri(u,u+(X*cosf(b)+Y*sinf(b))*r,u+(X*cosf(e)+Y*sinf(e))*r,material);
        }
    };
    half(.349f,bronze,.0f);half(.327f,shine,.003f);half(.303f,black,.005f);
    Mat porcelain(0xEBCB8E,.47,.07,.49,ENAMEL);
    half(.288f,porcelain,.007f);
    arcBand(s,p-Z*.009f,X,Y,.19f,.004f,.04f,pi-.04f,bronze);
    for(int i=0;i<6;i++){
        float t=.21f+(pi-.42f)*i/5;
        V dir=X*cosf(t)+Y*sinf(t);
        char label[2]={i?char('0'+i):'T',0};
        engraved(s,p+dir*.228f-Z*.010f,-X,.048f,.059f,label,"Futura-Medium",0,porcelain,ink);
        s.tube(p+dir*.132f-Z*.012f,p+dir*.167f-Z*.012f,.0047f,dark,5);
    }
    float up=1-step(59.00f,62.68f,float(automatic64::hotel(a.t)));
    if(float(automatic64::hotel(a.t))>62.68f)up-=.013f*expf(-(float(automatic64::hotel(a.t))-62.68f)*9)*sinf((float(automatic64::hotel(a.t))-62.68f)*28);
    float th=.21f+(pi-.42f)*.6f*up;
    V dir=X*cosf(th)+Y*sinf(th),perp={dir.y,-dir.x,0};
    p-=Z*.022f;
    s.tri(p-perp*.017f,p+perp*.017f,p+dir*.197f,Mat(0x842B1A,.34,.17,.08,ENAMEL));
    s.tube(p,p-Z*.018f,.031,brass,22);
}
inline void liftInterior(Scene&s){
    // Mahogany and verdigris panelling, knots bookmatched along a handrail.
    Mat flatWood(0x895037,.35,.08,0,WALNUT);
    s.box({0,1.25,11.284},{2.34,2.61,.115},ebony);
    s.box({0,2.526,10.12},{2.37,.12,2.36},ivory);
    for(float sign:{-1.f,1.f}){
        s.box({sign*1.159,1.37,10.16},{.073,2.76,2.361},ebony);
        s.box({sign*.563,2.438,10.17},{.648,.053,1.49},opal);
        s.box({sign*1.059,2.386,10.115},{.121,.152,2.31},brass);
        s.box({sign*1.055,.071,10.115},{.146,.142,2.28},green);
        s.box({sign*1.042,.156,10.115},{.126,.021,2.28},shine);
        for(int j=0;j<5;j++){
            V p{sign*1.108,1.246,9.282+j*.423};
            s.box(p,{.064,2.211,.405},flatWood);
            s.box(p+Z*.209f-X*(sign*.028f),{.022,2.211,.012},brass);
            frameTrim(s,p-X*(sign*.033f),Z,X,.367f,2.13f,.005f,.007f,bronze);
        }
        s.box({sign*1.043,.877,10.13},{.105,.121,2.241},green);
        rail(s,{sign*.97,.865,9.3},{sign*.97,.865,11.04},.027,brass);
        for(int j=0;j<3;j++){
            float z=9.39f+j*.759f;
            s.tube({sign*1.049,.865,z},{sign*.96,.865,z},.019,brass,10);
        }
        // Vertical lanterns light the cropped leaves and cast in the back.
        flutedLamp(s,{sign*.929,1.632,11.132},1.178f,.064f);
    }
    s.box({0,.066,11.105},{2.17,.132,.167},green);
    s.box({0,.14,11.114},{2.17,.016,.162},brass);
    for(int j=0;j<5;j++){
        V p{(j-2)*.424,1.24,11.157};
        s.box(p,{.406,2.204,.079},j%2?Mat(0x7C4428,.35,.07,0,WALNUT):flatWood);
        s.box(p+X*.212f-Z*.042f,{.010,2.175,.023},brass);
        frameTrim(s,p-Z*.041f,X,Z,.367f,2.099f,.006f,.006f,bronze);
    }
    s.box({0,.892,11.079},{2.168,.149,.097},green);
    for(int side:{-1,1})s.box({0,.892+side*.072,11.017},{2.168,.014,.035},shine);
    rail(s,{-.975,.869,10.956},{.975,.869,10.956},.031,brass);
    for(int i=-1;i<=1;i++)s.tube({i*.823,.87,11.069},{i*.823,.87,10.95},.017,brass,10);
    s.box({0,1.669,11.097},{1.64,1.06,.084},ink);
    frameTrim(s,{0,1.669,11.023},X,Z,1.687f,1.078f,.030f,.061f,brass);
    frameTrim(s,{0,1.669,11.048},X,Z,1.543f,.943f,.005f,.016f,shine);
    sunMark(s,{0,1.772,11.039},-X,-Z,.539f,gold,19);
    engraved(s,{0,1.41,11.045},-X,.84f,.087f,"HOTEL SOLE","GillSans-SemiBold",.26f,ink);
}
inline void elevator(Scene&s,const Stage&a){
    liftInterior(s);
    if(a.shot==10){
        s.box({0,1.22,9.01},{2.44,2.48,.064},bronze);
        return;
    }
    Mat brassPlate(0xBA8146,.365,.81,0,LIFT_BRASS);
    Mat marble(0xD8C6AB,.41,.08,0,STONE);
    s.box({0,3.276,9.083},{1.82,1.695,.227},wood);
    for(float i:{-1.f,1.f}){
        s.box({i*3.451,2.064,9.052},{5.185,4.16,.217},ebony);
        // Paired burl slabs and fine slim returns.
        for(int j=0;j<8;j++){
            float x=.94f+.493f*j;
            s.box({i*(x+.242),2.04,8.961},{.479,4.081,.083},wood);
            s.box({i*(x-.004),2.059,8.927},{.013,4.11,.022},brass);
        }
        s.box({i*1.459,1.593,8.90},{1.049,3.18,.123},marble);
        s.box({i*1.433,1.567,8.825},{.689,2.97,.034},green);
        frameTrim(s,{i*1.433,1.567,8.806},X,Z,.702f,2.995f,.028f,.019f,brass);
        frameTrim(s,{i*1.433,1.567,8.797},X,Z,.605f,2.88f,.006f,.009f,bronze);
        for(int j=-5;j<=5;j++){
            float x=i*1.433+j*.051f;
            s.box({x,1.59,8.802},{.006,2.764,.009},j%2?ink:Mat(0x33514A,.4,.24,0,WALNUT));
        }
        // A Travertine outer pier with a tapered series of bright returns.
        for(int j=0;j<5;j++){
            float x=2.045f+j*.061f;
            s.box({i*x,2.04,8.886+j*.012},{.048,4.113,.115},j%2?whitewood:wood);
        }
        s.box({i*2.356,2.05,8.914},{.027,4.147,.118},brass);
        s.box({i*3.546,.129,8.837},{5.21,.258,.169},ebony);
        s.box({i*3.546,.262,8.806},{5.21,.021,.163},brass);
        // Luminous opaline glass suspended in a fine brass cage.
        flutedLamp(s,{i*1.435,1.862,8.747},.979f,.077f);
        // Brass reveal extends to the aluminium running channel.
        s.box({i*.938,1.279,8.882},{.169,2.565,.217},bronze);
        s.box({i*.878,1.254,8.780},{.043,2.507,.058},shine);
        s.box({i*1.018,1.363,8.759},{.041,2.717,.069},brass);
        s.box({i*.906,1.212,9.108},{.123,2.42,.12},brass);
        // The two doors run behind the facing so their leading edges read at any gap.
        float cx=i*(.427f+.865f*a.lift);
        s.box({cx,1.22,9.013},{.853,2.443,.065},brassPlate);
        s.box({cx-i*.412f,1.22,8.975},{.011,2.439,.009},dark);
        s.box({cx-i*.401f,1.22,8.974},{.007,2.439,.012},shine);
        s.box({cx,1.22,8.975},{.744,2.354,.013},brassPlate);
        frameTrim(s,{cx,1.222,8.964},X,Z,.733,2.294,.009,.005,bronze);
        frameTrim(s,{cx,1.222,8.962},X,Z,.701,2.264,.003,.003,shine);
        for(int j=0;j<6;j++){
            float x=cx+i*(.226f+j*.0125f);
            s.box({x,1.215,8.961},{.003,2.185,.006},j%2?brass:bronze);
        }
        // Inlaid half-sun divided at the central seam.
        V p{cx-i*.427f,1.281,8.95};
        for(int j=0;j<3;j++){
            float r=.235f+j*.029f;
            arcBand(s,p,X*i,Y,r,j?.004f:.008f,-pi*.47f,pi*.47f,j==2?bronze:shine,42);
        }
        for(int j=-8;j<=8;j++){
            float a=pi*j/18.f,outer=(j%2?.518f:.579f);
            V u=X*(i*cosf(a))+Y*sinf(a),v=(X*(-i*sinf(a))+Y*cosf(a))*.0024f;
            s.quad(p+u*.329f-v,p+u*outer-v,p+u*outer+v,p+u*.329f+v,bronze);
        }
    }
    // Landing call. A tiny amber jewel changes only when a departure is due.
    s.box({-1.434,.987,8.737},{.134,.277,.046},brass);
    s.box({-1.434,.987,8.712},{.098,.236,.017},dark);
    for(int j:{-1,1}){
        V p{-1.434,.987+j*.051,8.686};
        s.tube(p,p-Z*.013f,.036,shine,20);
        s.tube(p-Z*.013f,p-Z*.025f,.026,j>0&&float(automatic64::hotel(a.t))>61.63f&&float(automatic64::hotel(a.t))<62.8f?opal:ivory,20);
    }
    s.box({0,2.505,8.866},{2.091,.155,.254},brass);
    s.box({0,2.578,8.81},{2.099,.249,.163},green);
    s.box({0,2.697,8.796},{2.107,.024,.227},shine);
    s.box({0,2.462,8.783},{2.101,.024,.231},brass);
    engraved(s,{0,2.576,8.72},-X,1.613f,.125f,"ASCENSORE","GillSans-SemiBold",.385f,green,gold);
    s.box({0,2.892,8.989},{1.882,.482,.192},wood);
    dial(s,a);
    s.box({0,3.151,8.89},{4.078,.093,.26},brass);
    s.box({0,3.201,8.906},{4.135,.027,.263},ebony);
    s.box({0,.002,8.995},{1.815,.004,.229},brass);
    for(int j=0;j<10;j++){
        s.box({0,.0056,8.90+j*.020},{1.756,.004,.009},j%3?bronze:dark);
    }
    for(float side:{-1.f,1.f})s.shadow({side*1.64,0,8.834},1.06,.412,.54);
}
}
