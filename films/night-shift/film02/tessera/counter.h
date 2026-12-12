#pragma once
#include "fittings.h"
namespace solaire {
inline void counter(Scene&s){
    constexpr float a=2.105f,b=5.189f,xc=-3.958f;
    auto layer=[&](float y0,float y1,float r,Mat side,Mat top){
        for(int sign:{-1,1}){
            float x=xc+sign*r;
            s.quad({x,y0,a},{x,y0,b},{x,y1,b},{x,y1,a},side);
            V l(xc,0,sign>0?b:a);
            for(int j=0;j<24;j++){
                float r0=j*(pi/24)*sign,r1=(j+1)*(pi/24)*sign;
                V d=radial(r0),f=radial(r1),p0=l+d*r,p1=l+f*r;
                s.smooth(p0+Y*y0,p1+Y*y0,p0+Y*y1,d,f,d,side);
                s.smooth(p0+Y*y1,p1+Y*y0,p1+Y*y1,d,f,f,side);
                s.tri(l+Y*y1,p0+Y*y1,p1+Y*y1,top);
                s.tri(l+Y*y0,p0+Y*y0,p1+Y*y0,side);
            }
        }
        s.quad({xc+r,y1,a},{xc+r,y1,b},{xc-r,y1,b},{xc-r,y1,a},top);
    };
    Mat deskTop(0xDBCCAF,.24,.06,0,STONE),slatted(0x874D2D,.36,.09,0,WALNUT);
    layer(.004,.091,.436,dark,ebony);
    layer(.083,.116,.498,bronze,dark);
    layer(.115,.143,.506,brass,dark);
    layer(.143,.894,.496,slatted,wood);
    auto rib=[&](V p,V n,int i){
        V u(-n.z,0,n.x);float r=i%11==0?.0064f:.0043f;
        s.oriented(p+Y*.521f+n*.001f,u*r,Y*.381f,n*.0058f,i%11==0?bronze:ebony);
        s.oriented(p+Y*.521f+n*.003f+u*(r+.002f),u*.0017f,Y*.381f,n*.0056f,whitewood);
    };
    for(int j=0;j<70;j++)rib({xc+.496f,0,a+(b-a)*j/70},X,j);
    for(int sign:{-1,1})for(int i=0;i<36;i++){
        V d=radial(sign*i*pi/36);
        rib(V(xc,0,sign>0?b:a)+d*.496f,d,i);
    }
    layer(.892,.906,.504,brass,wood);
    layer(.902,.913,.509,shine,wood);
    layer(.913,.988,.491,ebony,wood);
    layer(.985,1.009,.532,brass,dark);
    layer(1.009,1.063,.548,deskTop,deskTop);
    layer(1.063,1.073,.538,ivory,deskTop);
    // The bell is real spun metal down to its sprung cap and dark felt base.
    V q{-3.623,1.074,3.647};
    s.tube(q,q+Y*.019f,.091,dark,26);
    s.tube(q+Y*.018f,q+Y*.026f,.089,shine,26);
    s.tube(q+Y*.022f,q+Y*.056f,.031,bronze,12);
    s.ball(q+Y*.051f,{.077,.072,.077},brass,26,11);
    s.tube(q+Y*.041f,q+Y*.052f,.080,shine,28);
    s.tube(q+Y*.115f,q+Y*.147f,.006,brass,10);
    s.ball(q+Y*.15f,{.022,.008,.022},nickel,16,5);
    tableLamp(s,{-3.853,1.074,2.571},1.05f);
    tableLamp(s,{-3.853,1.074,4.723},1.05f);
    // Heavy guest register held open by a brass pencil, corners curled.
    V p{-3.726,1.078,3.22};
    s.box(p,{.333,.012,.435},oxblood);
    for(int j:{-1,1}){
        s.oriented(p+V(0,.026,j*.109),{.155,0,0},{0,.021,0},{0,.008,.102*j},ivory);
        s.oriented(p+V(0,.047,j*.109),{.154,0,0},{0,.001,0},{0,.008,.101*j},oat);
        for(int i=0;i<6;i++){
            s.box(p+V(-.108+i*.039,.048,j*.111),{.002,.002,.154},wood);
        }
    }
    s.tube(p+V(.008,.058,-.103),p+V(.103,.066,.179),.0045,shine,8);
    // A rotary desk telephone and an abandoned key.
    V base{-3.907,1.074,4.354};
    s.box(base+Y*.027f,{.247,.055,.282},dark);
    s.oriented(base+Y*.067f,{.102,-.019,0},{.008,.031,0},{0,0,.128},green);
    s.tube(base+V(.042,.105,0),base+V(.042,.113,0),.081,bronze,22);
    for(int i=0;i<10;i++){
        V d=radial(i*.572f);
        s.tube(base+V(.042,.114,0)+d*.059f,base+V(.042,.116,0)+d*.059f,.010,black,6);
    }
    s.tube(base+V(-.076,.158,-.143),base+V(-.076,.158,.143),.026,dark,12);
    for(int sign:{-1,1}){
        V p=base+V(-.076,.158,.119*sign);
        s.cone(p,p+V(.022,-.043,.011*sign),.031,.051,dark,14);
        s.tube(p+V(.022,-.045,.011*sign),p+V(.022,-.048,.011*sign),.051,black,14);
    }
    V last=base+V(-.076,.158,.132);
    for(int j=1;j<=68;j++){
        float f=j/68.f;
        V q=base+V(-.079f-.097f*sinf(f*pi)+.009f*cosf(63*f),.158f-.148f*f,.137f+.091f*sinf(f*pi)+.009f*sinf(63*f));
        s.tube(last,q,.004,dark,4);last=q;
    }
    for(int j=0;j<4;j++){
        V d{-3.817,1.085+j*.023,2.462+j*.014};
        s.box(d,{.293,.021,.212},j%2?oat:suede);
        s.box(d+Y*.010f,{.295,.003,.216},j%2?wood:green);
    }
    s.shadow({xc,0,3.71},.847,2.977,.74);
    for(int j=0;j<7;j++)s.shadow({xc,0,2.08+j*.54},.646,.87,.68);
}
inline void keycase(Scene&s){
    Rand r(34314);
    V p{-5.81,1.993,3.647};
    constexpr float width=2.614f,height=1.373f;
    s.box(p-X*.020f,{.237,height+.202f,width+.182f},wood);
    s.box(p+X*.102f,{.03,height+.047f,width+.052f},Mat(0x2A1912,.52,0,0,WALNUT));
    frameTrim(s,p+X*.127f,Z,X,width+.093f,height+.087f,.023,.097,brass);
    frameTrim(s,p+X*.119f,Z,X,width+.181f,height+.184f,.019,.091,whitewood);
    int cols=12,rows=5;
    for(int j=0;j<=cols;j++)s.box(p+V(.19,0,width*(float(j)/cols-.5f)),{.161,height,.013},whitewood);
    for(int j=0;j<=rows;j++){
        V h=p+V(.19,(float(j)/rows-.5f)*height,0);
        s.box(h,{.172,.024,width},wood);
        s.box(h+X*.087f,{.007,.009,width},brass);
    }
    for(int j=0;j<rows;j++)for(int k=0;k<cols;k++){
        V d=p+V(.208f,(float(j+.5f)/rows-.5f)*height,(float(k+.5f)/cols-.5f)*width);
        V hook=d+V(.018,.035,0);
        if(r()>.38f){
            V f=hook+V(.021,-.093,.024*r(-1,1));
            s.tube(hook,f,.003,brass,5);
            s.ball(hook,{.010,.012,.010},shine,6,4);
            s.ball(f,{.012,.042,.026},r()>.48f?bronze:suede,7,5);
            s.ball(f+X*.012f,{.005,.010,.008},shine,6,4);
        }else if(r()>.47f){
            s.oriented(d+V(.006,-.087,.012),{.036,0,0},{-.007,.043,.003},{0,.004,.077},oat);
        }
        V q=d+V(.071,.09,0);
        s.box(q,{.009,.031,.066},brass);
        s.box(q+X*.006f,{.003,.017,.041},ink);
    }
    s.box({-5.653,1.197,3.653},{.628,.106,3.131},wood);
    s.box({-5.686,.593,3.651},{.527,1.148,3.026},ebony);
    for(int j=0;j<6;j++){
        V b{-5.402,.589,2.393+j*.503};
        s.box(b,{.047,1.016,.485},wood);
        frameTrim(s,b+X*.028f,Z,X,.437,.965,.012,.014,bronze);
        rail(s,b+V(.065,.225,-.08),b+V(.065,.225,.08),.007,brass);
    }
}
inline void regulator(Scene&s,V p,float r,float t){
    s.tube(p-X*.079f,p,r,bronze,40);
    s.tube(p,p+X*.012f,r*.95f,dark,44);
    Mat dialMat(0xF2DAB1,.51,.0,.23,PLASTER);
    s.tube(p+X*.012f,p+X*.018f,r*.896f,dialMat,48);
    for(int i=0;i<60;i++){
        float theta=i*tau/60;
        V q=Y*cosf(theta)-Z*sinf(theta);
        s.tube(p+X*.020f+q*(r*(i%5?.771f:.68f)),p+X*.020f+q*(.841f*r),i%5?.0013f:.0043f,black,4);
    }
    auto hand=[&](float f,float len,float w,Mat m,float d){
        V q=Y*cosf(f*tau)-Z*sinf(f*tau),u=Z*cosf(f*tau)+Y*sinf(f*tau),where=p+X*d;
        s.tri(where-u*w,where+u*w,where+q*(len*r),m);
        s.tube(where-q*(r*.18f),where+q*(len*.75f*r),w*.43f,m,5);
    };
    // 08:06 at the middle dial. The sweep continues through the hold.
    float clock=8*3600+6*60+12+t-89.f;
    hand(clock/43200.f,.56f,.013,dark,.022);hand(clock/3600.f,.68f,.008,dark,.032);
    hand(clock/60.f,.735f,.003,oxblood,.039);
    s.tube(p+X*.019f,p+X*.042f,.011,brass,12);
}
inline void concierge(Scene&s,const Stage&a){
    counter(s);keycase(s);
    // A narrow canopy, striped underside and the three time-zone clocks.
    s.box({-4.878,3.445,3.647},{2.071,.14,4.79},ebony);
    s.box({-3.823,3.437,3.647},{.053,.148,4.793},wood);
    s.box({-3.818,3.379,3.647},{.073,.012,4.801},shine);
    for(int j=0;j<27;j++){
        float z=1.333f+j*.178f;
        s.box({-4.879,3.364,z},{2.022,.021,.033},whitewood);
    }
    for(int i=-1;i<=1;i++){
        V p{-5.848,3.033,3.647+i*.782};
        regulator(s,p,.222f,a.t-i*3600);
        if(i==0)continue;
        s.tube({-4.078,3.338,3.647+i*1.407},{-4.078,2.894,3.647+i*1.407},.006,brass,7);
        s.cone({-4.078,2.89,3.647+i*1.407},{-4.078,2.778,3.647+i*1.407},.094,.184,green,18);
        s.tube({-4.078,2.778,3.647+i*1.407},{-4.078,2.755,3.647+i*1.407},.175,opal,20);
    }
    V p{-5.906,1.982,1.602};
    s.box(p,{.094,2.122,1.091},wood);
    s.box(p+X*.069f,{.047,2.027,1.013},green);
    frameTrim(s,p+X*.092f,-Z,X,.991f,2.009f,.016f,.014f,brass);
    sunMark(s,p+X*.101f+Y*.409f,-Z,X,.593f,gold,17);
    engraved(s,p+X*.099f-Y*.082f,-Z,.725f,.312f,"Sole","SignPainter-HouseScript",.016f,green,gold);
    engraved(s,p+X*.099f-Y*.423f,-Z,.739f,.060f,"PORTINERIA","GillSans",.118f,green,gold);
}
}
