#pragma once
#include "cabins.h"
namespace summer {
namespace granite {
constexpr M sunny{232,158,55,PAINT}, canary{251,194,54,IVORY};
inline void wheel(V c,float r,int s,bool close){
    V d=Z*float(s);
    int n=close?32:16;
    float R=r;
    // Cross-lacing on either side of the whitewall. Rubber tread, cream
    // fillet and rolled metal rim are three individual rings.
    lathe(c,d,X,M(66,63,55,MATTE),{{r*.84f,-.02f},{r*.953f,-.024f},{r,.0f},
              {r*.968f,.021f},{r*.90f,.031f},{r*.838f,.027f}},n);
    lathe(c,d,X,china,{{r*.938f,.025f},{r*.894f,.033f},{r*.835f,.028f},{r*.825f,.014f}},n);
    lathe(c,d,X,shine,{{r*.852f,.019f},{r*.81f,.015f},{r*.805f,-.016f},{r*.86f,-.019f}},n);
    rod(c-d*.087f,c+d*.037f,.058f,brass,n);
    rod(c+d*.032f,c+d*.055f,.038f,china,n);
    rod(c+d*.052f,c+d*.061f,.022f,cinnabar,7);
    for(int j=0;j<12;j++){
        float k=turnS*j/12;
        V p=X*sinf(k)+Y*cosf(k),q=X*sinf(k+.202f)+Y*cosf(k+.202f);
        if(close)rod(c+p*R*.817f,c+q*.037f+d*.013f,.0048f,salt,5,false);
        else line(c+p*R*.817f,c+q*.037f+d*.013f,.006f,salt);
        line(c+p*R*.817f,c-q*.020f-d*.021f,.0047f,steel);
    }
}
inline void soda(V p,M colour,bool close){
    int n=close?10:7;
    lathe(p,Y,X,colour,{{.037f,0},{.041f,.013f},{.041f,.157f},{.034f,.179f},
         {.024f,.19f},{.016f,.204f},{.014f,.256f},{.019f,.262f}},n);
    rod(p+Y*.053f,p+Y*.13f,.042f,fr,n,false);
    rod(p+Y*.089f,p+Y*.097f,.0424f,corallo,n,false);
    rod(p+Y*.256f,p+Y*.266f,.0185f,brass,n);
}
inline void urn(Front f,bool close){
    int n=close?16:10;
    lathe(f.o,Y,X,shine,{{.126f,0},{.139f,.01f},{.139f,.021f},{.119f,.039f},
       {.093f,.064f},{.093f,.105f},{.132f,.147f},{.141f,.151f}},n);
    lathe(f.o,Y,X,M(244,171,43,GLASS),{{.138f,.146f},{.151f,.157f},{.151f,.481f},
       {.138f,.519f},{.119f,.539f},{.100f,.556f}},n);
    rod(f.at(0,.417f),f.at(0,.486f),.152f,.151f,M(253,215,158,GLASS),n,false);
    lathe(f.o,Y,X,shine,{{.109f,.541f},{.136f,.55f},{.137f,.565f},{.079f,.599f},
       {.024f,.609f},{.020f,.629f},{.028f,.638f},{.018f,.654f},{0,.654f}},n);
    for(int j=0;j<9;j++){
        V u=horizontal(j*turnS/9);
        rod(f.at(0,.169f)+u*.15f,f.at(0,.468f)+u*.15f,.0044f,ice,5,false);
    }
    // A stamped citrus slice on a pressed brass boss. The seven
    // segments are picked out individually and separated by white pith.
    rod(f.at(0,.314f,.122f),f.at(0,.314f,.158f),.069f,brass,close?24:12,false);
    f.lip(0,.314f,.159f,.149f,.141f,china,close?24:16);
    if(close){
        f.lip(0,.314f,.16f,.136f,.129f,canary,24);
        f.lip(0,.314f,.161f,.125f,.119f,fr,24);
        for(int i=0;i<7;i++){
            float a=.197f+turnS*i/7,b=a+turnS/7;
            disc(f.at(0,.314f,.162f),f.r*.0565f,Y*.053f,i%2?miele:canary,4,a+.058f,b-.054f);
        }
        f.lip(0,.314f,.163f,.018f,.016f,fr,9);
        V root=f.at(.026f,.366f,.165f),tip=f.at(.082f,.395f,.163f);
        tri(root,f.at(.048f,.396f,.164f),tip,salvia);
        tri(root,f.at(.064f,.365f,.164f),tip,bottle);
    }else f.lip(0,.314f,.161f,.114f,.104f,miele,14);
    rod(f.at(0,.19f,.13f),f.at(0,.19f,.267f),.018f,brass,7);
    rod(f.at(0,.145f,.252f),f.at(0,.227f,.252f),.019f,brass,7);
    rod(f.at(-.043f,.24f,.252f),f.at(.043f,.24f,.252f),.0097f,walnut,7);
    rod(f.at(0,.017f,.22f),f.at(0,.033f,.22f),.085f,shine,n);
}
inline void carretto(const Workshop& a){
    Front q({-5.18f,.16f,6.69f});
    bool close=a.c.shot==PLAN||a.px(q.at(0,.98f))>116;
    auto Xo=[&](float x,float y,float z){return q.at(x,y,z);};
    rod(Xo(-.235f,.263f,-.341f),Xo(-.235f,.263f,.341f),.025f,steel,8);
    for(int s:{-1,1}){
        float z=s*.316f;
        wheel(Xo(-.235f,.263f,z),.263f,-s,close);
        q.block(-.235f,.284f,s*.236f,.098f,.158f,.063f,brass);
        rod(Xo(.358f,.349f,s*.191f),Xo(.332f,.081f,s*.232f),.025f,brass,7);
        rod(Xo(.31f,.074f,s*.232f),Xo(.39f,.074f,s*.232f),.016f,aged,7);
        V cap=Xo(.365f,.074f,s*.266f);
        rod(Xo(.365f,.074f,s*.202f),cap,.074f,ink,close?16:10);
        rod(cap,Xo(.365f,.074f,s*.279f),.036f,shine,close?14:8);
        if(close){
            V hinge=Xo(.36f,.177f,s*.266f);
            rod(hinge,cap,.014f,aged,7);
            rod(Xo(.351f,.183f,s*.208f),hinge,.017f,brass,7);
            rod(Xo(.365f,.074f,s*.279f),Xo(.365f,.074f,s*.289f),.016f,brass,8);
        }
    }
    sill(q.at(0,.349f),q.r,q.f,1.055f,.607f,.063f,.072f,verde);
    sill(q.at(0,.587f),q.r,q.f,1.034f,.549f,.443f,.054f,sunny);
    sill(q.at(0,.754f),q.r,q.f,1.048f,.557f,.039f,.057f,fr);
    sill(q.at(0,.824f),q.r,q.f,1.103f,.599f,.068f,.057f,brass);
    sill(q.at(0,.859f),q.r,q.f,1.126f,.626f,.037f,.068f,china);
    q.block(.054f,.584f,.278f,.816f,.288f,.017f,corallo);
    q.block(.054f,.584f,.288f,.787f,.262f,.011f,salt);
    for(float x:{-.315f,.421f})for(float y:{.478f,.687f})
        q.lip(x,y,.295f,.017f,.017f,brass,8);
    capitals(q.at(.055f,.581f,.298f),X,Y,"LIMONATA",.093f,verde,.133f,.152f);
    q.pane(.046f,.494f,.298f,.479f,.008f,sunny);q.pane(.046f,.667f,.298f,.479f,.008f,sunny);
    for(float x:{-.486f,.486f})for(float z:{-.219f,.219f}){
        rod(q.at(x,.878f,z),q.at(x,1.834f,z),.017f,salt,7);
        rod(q.at(x,.88f,z),q.at(x,.941f,z),.023f,brass,8);
        rod(q.at(x,1.747f,z),q.at(x,1.834f,z),.022f,brass,7);
    }
    // Raised centre tube with a narrow double-pitched striped hood.
    for(float x:{-.486f,.486f}){
        for(float s:{-1.f,1.f})rod(q.at(x,1.786f,s*.289f),q.at(x,2,0),.013f,brass,6);
    }
    rod(q.at(-.583f,2.001f),q.at(.583f,2.001f),.021f,brass,8);
    for(int s:{-1,1}){
        Front side(q.at(0,2.018f),q.r*float(s));
        tele::canopy(a,side,1.172f,.351f,.197f,11,limone,17.3f,close?2:1,.133f,false);
        rod(q.at(-.575f,1.799f,.306f*s),q.at(.575f,1.799f,.306f*s),.016f,salt,6);
    }
    urn(q.shift(-.292f,.878f,-.036f),close);
    for(int i=0;i<5;i++)soda(q.at(-.016f+.094f*i,.878f,-.151f),i%2?M(39,119,98,GLASS):M(215,140,57,GLASS),close);
    q.block(.248f,.924f,.107f,.373f,.093f,.217f,fr);
    q.block(.248f,.958f,.107f,.392f,.018f,.226f,verde);
    Tin rnd(2188);
    for(int k=0;k<9;k++){
        float x=.106f+(k%3)*.119f+rnd.r(-.012f,.012f),y=.986f+(k>5?.067f:.0f);
        V p=q.at(x,y,.068f+(k>5?.054f:k/3*.093f));
        V u=unit(V{1,rnd.r(-.51f,.51f),rnd.r(-.31f,.31f)});
        M m=canary*rnd.r(.917f,1.063f);
        egg(p,{.055f,.044f,.043f},m,u,Y,close?12:8,close?6:4);
        if(close){
            rod(p-u*.048f,p-u*.061f,.0144f,.0048f,m,6,true);
            rod(p+u*.051f,p+u*.062f,.006f,.003f,salvia,5);
        }
        if(k%2==0){
            V root=p+u*.016f+Y*.035f,q1=p+u*.043f+Y*.06f+q.f*.017f;
            V tip=p+u*.09f+Y*.071f+q.f*.011f;
            tri(root,q1+Y*.012f,tip,salvia);
            tri(root,q1-Y*.014f,tip,bottle);
        }
    }
    V cups=q.at(-.026f,.88f,.142f);
    rod(cups,cups+Y*.186f,.037f,.056f,salt,10);
    for(int k=0;k<6;k++){
        V p=cups+Y*(.118f+.012f*k);rod(p,p+Y*.004f,.051f+k*.0017f,corallo,10,false);
    }
    rod(cups+Y*.187f,cups+Y*.189f,.047f,warm*.72f,10);
    for(float d:{-1.f,1.f}){
        rod(q.at(.501f,.646f,.229f*d),q.at(.63f,.78f,.229f*d),.018f,brass,7);
    }
    rod(q.at(.63f,.78f,-.251f),q.at(.63f,.78f,.251f),.024f,walnut,8);
}
} // namespace granite
inline void Workshop::lemonade()const{
    if(casting({-5.18f,1.203f,6.69f},1.343f))granite::carretto(*this);
    for(int i=0;i<2;i++){
        V p{i?-4.07f:1.17f,.16f,i?6.692f:6.57f};
        if(!casting(p+Y*1.451f,1.824f))continue;
        bool near=px(p+Y*1.6f)>125;
        tele::sunshade(*this,p,i?2.609f:2.452f,i?.845f:1.014f,i?limone:fragola,.242f+i*.16f,
                       i?.127f:-.096f,near?2:1,30-i);
    }
}
} // namespace summer
