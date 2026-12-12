#pragma once
#include "fittings.h"
namespace solaire {
// The two wind-ruffled Kentias are built leaflet by leaflet. The thinner
// ends respond a little later to the open entrance than the stout stems.
inline void palm(Scene&s,V p,int seed,float h,float t){
    Rand r(seed);
    auto y=[&](float k){return p+Y*k;};
    s.shadow(p,.544,.529,.87);
    s.tube(y(0),y(.031),.224,bronze,30);
    s.cone(y(.03),y(.107),.214,.256,green,32);
    s.cone(y(.106),y(.518),.256,.337,Mat(0x19504F,.27,.13,0,ENAMEL),32);
    s.cone(y(.518),y(.571),.337,.318,blue,32);
    s.tube(y(.56),y(.581),.338,brass,32);
    s.tube(y(.58),y(.603),.322,ink,32);
    s.tube(y(.603),y(.607),.29,ebony,28);
    for(int i=0;i<34;i++){
        V n=radial(tau*i/34);
        s.cone(y(.113)+n*.255f,y(.506)+n*.332f,.0035f,.0065f,i%4==1?bronze:ink,4);
    }
    for(int i=0;i<64;i++){
        float q=r(.007,.021);
        V d=radial(tau*r())*r(.035f,.286f);
        s.ball(y(.607)+d,{q,.63*q,q},i%4==1?wood:ebony,5,3);
    }
    float breath=(step(7.81f,6.81f,t)+step(19.8f,21.8f,t)-step(29.0f,32.4f,t)
        +2.7f*(step(46.09f,47.67f,t)-step(51.72f,55.0f,t)));
    for(int i=0;i<14;i++){
        V d=radial(2.398f*i+r(-.18f,.18f)),axis=cross(d,Y);
        d.z*=.729f;axis.z*=.78f;
        float q=i/13.f,len=h*r(.435f,.673f)*(1-.53f*q),top=h*(.486f+.457f*q+r(-.037,.061));
        float w=r(.26f,.48f)*(1-.35f*q);
        V p0=p+d*r(.03f,.147f)+Y*.585f;
        auto stem=[&](float a){
            V tip=p0+d*(len*powf(a,1.87f))+Y*(top*(1.54f*a-.65f*a*a)-len*.517f*a*a*a);
            tip.z+=.018f*breath*a*a*sinf(2.19f*t+i*.471f-a*3.41f);
            return tip;
        };
        V last=stem(0);
        for(int j=1;j<=14;j++){
            float x=j/14.f;V next=stem(x);
            s.cone(last,next,.0131f-.0091f*x,.0129f-.009f*x,j<4?Mat(0x735D2C,.72,0,0,BARK):Mat(0x797633,.72),5);
            last=next;
        }
        const int colours[]={0x30451E,0x435E28,0x304E24,0x61782D,0x26472D,0x355F28,0x758434};
        for(int j=0;j<16;j++)for(float sign:{-1.f,1.f}){
            float u=.314f+j*.041f+r(-.008f,.008f);
            V root=stem(u),dir=norm(stem(u+.02f)-root);
            float l=w*(.31f+.71f*sinf((u-.26f)*pi/.74f))*r(.81f,1.2f);
            V lean=axis*(sign*l*.76f)+dir*(l*r(.43f,1.28f))+d*(l*.183f);
            V drop=Y*(-l*r(.43f,1.21f));
            V twist=norm(cross(lean,norm(Y+d*.73f)))*r(.014f,.037f);
            Mat m(colours[r.pick(7)],.52f,0,0,FOLIAGE);
            V prev=root,aa=root,bb=root;
            float flutter=.009f*breath*sinf(2.89f*t+7*u+i*1.77f);
            for(int k=1;k<=4;k++){
                float f=k*.25f;
                V next=root+lean*f+drop*(f*f)+Z*(flutter*f*f);
                V blade=twist*sinf(pi*f),a=next+blade-Y*(.006f*sinf(pi*f)),b=next-blade-Y*(.009f*sinf(pi*f));
                s.quad(prev,next,a,aa,m);s.quad(prev,bb,b,next,m);
                prev=next;aa=a;bb=b;
            }
        }
    }
}
// Seam-bound leather valises, buckles, rivets, handle and faded travel labels.
inline void valise(Scene&s,V p,float yaw,float w,float h,float depth,Mat hide,Mat edge){
    V x=radial(yaw),z=cross(x,Y);
    auto pt=[&](float a,float b,float c){return p+x*a+Y*b+z*c;};
    auto slab=[&](V q,float dx,float dy,float dz,Mat m){s.oriented(q,x*(.5f*dx),Y*(.5f*dy),z*(.5f*dz),m);};
    float a=w*.5f,b=h*.5f,c=depth*.5f;
    slab(p,w-.014f,h-.006f,depth-.013f,hide);
    for(int i:{-1,1}){
        slab(pt(0,0,i*(c-.004f)),w-.042f,h-.025f,.019f,hide);
        for(int j:{-1,1}){
            rail(s,pt(i*(a-.012f),j*(b-.013f),-c+.025f),pt(i*(a-.012f),j*(b-.013f),c-.025f),.011f,edge);
            rail(s,pt(-a+.026f,j*(b-.013f),i*(c-.004f)),pt(a-.026f,j*(b-.013f),i*(c-.004f)),.010f,edge);
            rail(s,pt(j*(a-.020f),-b+.018f,i*(c-.005f)),pt(j*(a-.020f),b-.018f,i*(c-.005f)),.009f,edge);
            for(int k:{-1,1}){
                V corner=pt(j*(a-.024f),k*(b-.022f),i*(c-.008f));
                slab(corner,.051f,.043f,.026f,edge);
                s.ball(corner+z*(i*.015f),{.005,.005,.005},brass,6,3);
            }
        }
        float j=i*(a*.621f);
        slab(pt(j,0,0),.045f,h+.002f,depth+.015f,edge);
        slab(pt(j,.032f,c+.012f),.053f,.044f,.012f,brass);
        slab(pt(j,.032f,c+.019f),.033f,.029f,.009f,hide);
        slab(pt(j,.032f,c+.024f),.005f,.032f,.003f,brass);
        slab(pt(i*.102f,b+.008,0),.043f,.025f,.059f,brass);
        s.tube(pt(i*.102f,b+.012f,0),pt(i*.086f,b+.065f,0),.011,edge,8);
    }
    rail(s,pt(-.087f,b+.065f,0),pt(.087f,b+.065f,0),.016,edge);
    s.tube(pt(.066f,-.026f,c+.011f),pt(.066f,-.026f,c+.017f),min(h*.204f,.063f),oat,20);
    s.tube(pt(.066f,-.026f,c+.017f),pt(.066f,-.026f,c+.019f),min(h*.154f,.051f),green,20);
    sunMark(s,pt(.066f,-.026f,c+.020f),x,z,.069f,gold,7);
}
inline void trolley(Scene&s){
    V p{3.932,0,1.956},u=radial(.262f),v=cross(u,Y);
    auto loc=[&](float x,float y,float z){return p+u*x+Y*y+v*z;};
    s.shadow(p,.87,.698,.76);
    s.oriented(loc(0,.171,0),u*.553f,Y*.023f,v*.363f,brass);
    s.oriented(loc(0,.201,0),u*.532f,Y*.008f,v*.346f,suede);
    for(int i:{-1,1}){
        for(int j:{-1,1}){
            V p=loc(.452f*i,.068,.281f*j);
            s.tube(p-u*.021f,p+u*.021f,.067,dark,15);
            s.tube(p-u*.023f,p+u*.023f,.041,brass,14);
            s.tube(p,p+Y*.103f,.015,bronze,7);
            s.shadow(p,.093,.112,.76);
        }
        V q=loc(0,.22,i*.328f);
        rail(s,q-.531f*u,q+.531f*u,.014,brass);
    }
    V p0=loc(0,1.341,-.223f);
    for(int i:{-1,1}){
        V p=loc(i*.497f,.18,-.223f);
        s.tube(p,p+Y*1.161f,.022,brass,12);
        s.tube(p+Y*.114f,p+Y*.127f,.033,shine,12);
        s.tube(p+Y*1.072f,p+Y*1.151f,.024,shine,12);
        s.tube(p,p+v*.522f+Y*.053f,.016,brass,9);
    }
    V q=p0+u*.497f;
    for(int i=1;i<=32;i++){
        float t=pi*i/32;
        V a=p0+u*(.497f*cosf(t))+Y*(.379f*sinf(t));
        s.tube(q,a,.022,brass,10);q=a;
    }
    s.tube(p0+Y*.376f,p0+Y*.449f,.022,shine,10);
    s.ball(p0+Y*.451f,{.051,.055,.051},brass,12,8);
    s.tube(loc(-.488,1.265,-.223),loc(.488,1.265,-.223),.013,shine,10);
    valise(s,loc(.008,.381f,.072f),.239f,.847f,.344f,.412f,suede,ebony);
    valise(s,loc(-.035,.692f,.023f),.348f,.748f,.274f,.353f,clay,oxblood);
    V box=loc(.043,.836,.013);
    s.tube(box,box+Y*.204f,.195,ink,30);
    s.tube(box+Y*.194f,box+Y*.215f,.207,shine,30);
    s.tube(box+Y*.215f,box+Y*.247f,.21f,green,30);
    rail(s,box+Y*.254f-X*.07f,box+Y*.254f+X*.07f,.008f,clay);
}
inline void chair(Scene&s,V p,float yaw,Mat velvet){
    V U=radial(yaw),F=cross(U,Y);
    auto local=[&](float u,float y,float z){return p+U*u+Y*y+F*z;};
    auto cushion=[&](V q,float w,float h,float d,Mat m,float ang){
        V y=Y*cosf(ang)-F*sinf(ang),z=F*cosf(ang)+Y*sinf(ang);
        s.oriented(q,U*(w-.078f)*.5f,y*(h*.5f),z*(d*.5f),m);
        for(int i:{-1,1}){
            V p=q+U*(i*(w-.082f)*.5f);
            s.tube(p-z*(d*.472f),p+z*(d*.472f),min(.065f,h*.5f),m,11);
        }
    };
    s.shadow(p,.76,.663,.63);
    for(int i:{-1,1})for(int j:{-1,1}){
        V a=local(i*.349,.011,j*.355),b=local(i*.293,.365,j*.239);
        s.cone(a,b,.014,.031,wood,8);s.tube(a,a+(b-a)*.156f,.018,shine,8);
        s.shadow(a,.092,.111,.82);
    }
    cushion(local(0,.296,0),.812,.141,.651,wood,0);
    cushion(local(0,.414,.035),.768,.142,.661,velvet,.042f);
    cushion(local(0,.681,-.304),.764,.14,.712,velvet,1.321f);
    for(int i:{-1,1}){
        V a=local(i*.421,.595,.322),b=local(i*.421,.686,-.298);
        s.oriented((a+b)*.5f,U*.047f,Y*.028f,(b-a)*.52f,wood);
        s.tube(a-Y*.286f,a,.018f,brass,8);
        s.tube(b-Y*.304f,b,.018f,wood,8);
    }
}
inline void salon(Scene&s,const Stage&a){
    palm(s,{-4.319,0,.824},457,2.429f,a.t);
    palm(s,{4.386,0,.801},752,2.361f,a.t);
    trolley(s);
    chair(s,{4.682,0,4.375},1.087f,Mat(0xA14C30,.69,0,0,FABRIC));
    chair(s,{4.788,0,6.377},1.991f,Mat(0xAD5236,.69,0,0,FABRIC));
    V p{4.649,0,5.37};
    s.tube(p,p+Y*.035f,.192,ebony,20);
    s.cone(p+Y*.035f,p+Y*.417f,.063,.022,brass,18);
    s.tube(p+Y*.417f,p+Y*.464f,.356,wood,30);
    s.tube(p+Y*.463f,p+Y*.486f,.353,oat,30);
    s.shadow(p,.54,.536,.73);
    s.box(p+V(-.038,.499,.027),{.303,.019,.217},oat);
    s.box(p+V(-.043,.512,.019),{.301,.009,.211},ink);
    tableLamp(s,p+V(.122,.489,.042),.847f);
    // Clerestory above the timber return.
    s.box({5.86,3.347,3.52},{.115,1.089,4.36},Mat(0xB6D2C8,.57,.08,.85,PLASTER));
    for(int j=0;j<5;j++)s.box({5.782,3.34,1.34+j*1.09},{.080,1.097,.071},brass);
    for(float h:{2.797f,3.554f,3.88f})s.box({5.77,h,3.52},{.076,.039,4.42},bronze);
    // A long floating credenza and the architect’s woven cobalt screen.
    s.box({5.779,.516,5.487},{.387,.691,4.175},ebony);
    s.box({5.753,.886,5.487},{.527,.065,4.204},oat);
    for(int i=0;i<10;i++){
        s.box({5.543,.524,3.622+i*.416},{.079,.641,.401},wood);
        s.box({5.493,.734,3.648+i*.416},{.047,.012,.091},brass);
    }
    s.box({5.926,2.087,5.344},{.08,1.87,3.992},wood);
    s.box({5.864,2.087,5.344},{.05,1.778,3.88},ink);
    frameTrim(s,{5.824,2.087,5.344},Z,X,3.879,1.793,.049,.042,brass);
    for(int i=0;i<23;i++){
        V q{5.817,2.088,3.491+i*.168};
        float dy=.50f*sinf(i*.276f),radius=.261f+.125f*sinf(i*.419f);
        Mat hues[]={green,blue,jade,Mat(0x356477,.41,.12),Mat(0xBB9155,.48,.25)};
        s.box(q+Y*dy,{.014,radius*2,.159},hues[i%5]);
        s.box(q+Y*(dy+radius+.043f),{.018,.014,.159},brass);
        s.box(q+Y*(dy-radius-.043f),{.018,.014,.159},brass);
    }
}
}
