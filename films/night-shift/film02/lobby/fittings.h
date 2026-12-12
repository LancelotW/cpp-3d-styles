#pragma once
#include "stage.h"
#include "signage.h"
namespace solaire {
inline const Mat brass(0xC89B52,.29,.82,0,BRASS),ivory(0xEAD6AE,.55,0,0,PLASTER),
    wood(0x733D23,.38,.08,0,WALNUT),blue(0x216260,.53,0,0,PLASTER),
    dark(0x242019,.4,.75,0,BRASS),black(0x1A1712,.7),shine(0xF0C679,.24,.84,0,BRASS),
    bronze(0x8E6032,.30,.76,0,BRASS),opal(0xFFDF9E,.34,0,2.75),
    ink(0x153D3C,.31,.17,.04,ENAMEL),jade(0x438982,.36,.08,0,ENAMEL),
    gold(0xF1BD65,.30,.58,.15,BRASS),oat(0xE1CAB1,.47,.01,0,STONE),
    whitewood(0xB16E3F,.36,.06,0,WALNUT),ebony(0x452819,.35,.09,0,WALNUT),
    green(0x0C3B38,.24,.16,0,ENAMEL),felt(0x0D342D,.70,0,0,FABRIC),
    clay(0xC18448,.42,.07,0,LEATHER),suede(0x813424,.53,0,0,LEATHER),
    oxblood(0x632124,.41,.06,0,LEATHER),nickel(0xE5D9BB,.18,.88,0,BRASS);
inline V radial(float t){return {cosf(t),0,sinf(t)};}
inline void ring(Scene&s,V p,V x,V y,float radius,float thick,Mat m,int count=48){
    V q=p+x*radius;
    for(int i=1;i<=count;i++){
        float theta=tau*i/count;
        V f=p+(x*cosf(theta)+y*sinf(theta))*radius;
        s.tube(q,f,thick,m,6);q=f;
    }
}
inline void arcBand(Scene&s,V p,V x,V y,float r,float w,float a,float b,Mat m,int count=48){
    V q0=x*cosf(a)+y*sinf(a);
    for(int i=1;i<=count;i++){
        float t=lerp(a,b,float(i)/count);V q=x*cosf(t)+y*sinf(t);
        s.quad(p+q0*(r-w),p+q*(r-w),p+q*r,p+q0*r,m);
        q0=q;
    }
}
inline void sunMark(Scene&s,V p,V u,V face,float scale,Mat ink,int rays=13){
    V v=Y*scale;u*=scale;
    V center=p-v*.185f;
    s.tube(center,center+face*.003f,.203f*scale,ink,24);
    for(int i=0;i<rays;i++){
        float a=.105f+(pi-.21f)*i/(rays-1);
        V d=u*cosf(a)+v*sinf(a),o=(u*sinf(a)-v*cosf(a))*.014f;
        float r=(i%2?.425f:.54f);
        s.quad(center+d*.246f-o,center+d*r-o*.62f,center+d*r+o*.62f,center+d*.246f+o,ink);
    }
    for(int i=0;i<3;i++){
        V d=p-v*(.204f+.056f*i)+face*(.004f+.001f*i),w=u*(.52f-.081f*i);
        s.quad(d-w,d+w,d+w-v*.019f,d-w-v*.019f,ink);
    }
}
inline void tableLamp(Scene&s,V p,float size){
    auto at=[&](float y){return p+Y*(size*y);};
    s.cone(at(0),at(.026),.115*size,.109*size,dark,24);
    s.cone(at(.026),at(.048),.109*size,.059*size,brass,24);
    s.tube(at(.045),at(.43),.0135*size,shine,10);
    s.tube(at(.261),at(.29),.031*size,brass,14);
    s.ball(at(.43),V(.145,.147,.145)*size,opal,24,12);
    s.tube(at(.565),at(.581),.045*size,shine,16);
}
inline void flutedLamp(Scene&s,V p,float height,float radius){
    s.box(p+Z*.044f,{radius*2.41f,height*1.095f,.085},bronze);
    s.box(p+Z*.002f,{radius*2.115f,height*1.04f,.011},dark);
    s.tube(p-Y*(height*.486f),p+Y*(height*.486f),radius,opal,18);
    for(int i=0;i<5;i++){
        float k=-.925f*pi+i*.212f*pi;
        V d=radial(k)*radius+p;
        s.tube(d-Y*(height*.483f),d+Y*(height*.483f),.0019,Mat(0xBB8347,.34,.73,.24),5);
    }
    for(int i:{-1,1}){
        V d=p+Y*(i*.483f*height);
        s.tube(d,d+Y*(i*.023f),radius*1.13f,brass,24);
        s.tube(d+Y*(i*.023f),d+Y*(i*.038f),radius*.85f,shine,20);
    }
}
inline void frameTrim(Scene&s,V p,V right,V n,float w,float h,float bw,float dep,Mat mat){
    for(int j:{-1,1}){
        s.oriented(p+right*(j*(w-bw)*.5f),right*(bw*.5f),Y*(h*.5f),n*(.5f*dep),mat);
        s.oriented(p+Y*(j*(h-bw)*.5f),right*(w*.5f-bw),Y*(.5f*bw),n*(.5f*dep),mat);
    }
}
inline void rail(Scene&s,V a,V b,float r,Mat m){
    s.tube(a,b,r,m,16);
    s.ball(a,{r,r,r},m,10,5);s.ball(b,{r,r,r},m,10,5);
}
}
