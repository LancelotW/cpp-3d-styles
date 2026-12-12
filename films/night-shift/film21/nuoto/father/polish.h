#pragma once
#include "atelier.h"
namespace father {
// A six-piece Oxford on a slightly asymmetrical last. Cross-sections run
// from the curved back of the heel to the high-polished nose of the toe.
// Its outsole is the contact surface sampled by rollShoe in march.h.
struct Oxford{
    const Sole& l;
    float s;
    float top(float v)const{
        // Continuous slope from the counter to the toe. A glint can
        // travel over this contour in one piece as the ankle rolls.
        static constexpr Key rule[]={{0,.049f},{.046f,.085f},{.113f,.099f},{.204f,.113f},
            {.313f,.130f},{.365f,.133f},{.442f,.113f},{.539f,.086f},
            {.624f,.073f},{.711f,.067f},{.805f,.065f},{.907f,.058f},{.979f,.046f},{1,.040f}};
        constexpr int limit=sizeof(rule)/sizeof(Key)-1;
        int i=0;while(i<limit-1&&rule[i+1].t<v)i++;
        auto a=rule[max(0,i-1)],b=rule[i],c=rule[i+1],d=rule[min(limit,i+2)];
        float k=c.t-b.t,u=clamp((v-b.t)/k);
        return lerp(b.x,c.x,ease(u))+k*u*(1-u)*((1-u)*(c.x-a.x)/(c.t-a.t)-u*(d.x-b.x)/(d.t-b.t));
    }
    float shift(float v)const{return s*(.0063f*sinf(pi*v)-.011f*step(.618f,1,v));}
    V upper(float u,float v,float lift=0)const {
        float a=pi*u,ca=cosf(a),sa=max(0.f,sinf(a));
        float up=powf(sa,.826f);
        float base=shoeBase(v)+.0143f;
        float y=lerp(base,top(v),up);
        float ease=1.f-.066f*up*step(.681f,.246f,v);
        float x=shift(v)+ca*shoeWidth(v)*ease;
        float wrinkle=g(v,.61f,.052f)*sinf(142.f*v+3.4f*u)*.0013f;
        float extra=lift+wrinkle;
        return l.boot(x+extra*ca,y+extra*sa,shoeZ(v));
    }
    // Lift a narrow rail above the leather where it meets the stocking.
    // Draw it on the actual vamp, including the left-right bias in the last.
    V rim(float u,float turn=0)const{
        float a=tau*u,ca=cosf(a),sa=sinf(a);
        float z=-.008f+sa*(.0442f+.0054f*turn);
        float v=clamp((z-shoeStart)/(shoeEnd-shoeStart));
        float bias=(.001f*s-shift(v))/shoeWidth(v);
        float q=ca*(.841f+.051f*turn)+bias*(1-.81f*ca*ca);
        float extra=.0028f+.0037f*(1-turn)+.0008f*sq(sinf(pi*turn));
        return upper(acosf(q)/pi,v,extra);
    }
    V sole(float w,float v,float level)const {
        float r=1.042f+.019f*sinf(level*pi);
        return l.boot(shift(v)+shoeWidth(v)*w*r,shoeBase(v)+.0146f*level,shoeZ(v));
    }
    V heel(float w,float u,float level)const{
        float v=heelStation(u);
        float ease=.871f+.047f*level;
        float width=shoeWidth(v)*ease;
        width*=.91f+.09f*step(0,.05f,u)-.06f*step(.96f,1,u);
        return l.boot(shift(v)+w*width,lerp(heelBase(v),shoeBase(v)+.002f,level),shoeZ(v));
    }
};
inline void Maker::shoe(int side)const{
    float s=side;
    auto& l=f.foot(side);auto& B=l.boot;
    Oxford last{l,s};
    constexpr M heel{60,33,22,PAINT},edge{95,53,28,LEATHER},rubber{36,24,17,PAINT},
        hide{84,38,23,LEATHER},toe{69,29,19,LEATHER},thread{152,99,66,LEATHER},
        lace{46,32,29,WOOL};
    int length=lod>=2?48:24;
    for(int k:{0,1}){
        patch(res(8,3),length,[&](float u,float v){return last.sole(2*u-1,v,k);},k?edge:rubber,.07f);
        patch(res(8,3),12,[&](float u,float v){return last.heel(2*u-1,v,k);},k?heel:rubber,.09f);
    }
    for(int j:{-1,1}){
        patch(res(6,3),length,[&](float u,float v){return last.sole(j,v,u);},edge,.121f);
        patch(res(6,3),12,[&](float u,float v){return last.heel(j,v,u);},heel,.13f);
        patch(res(8,3),res(5,3),[&](float u,float v){return last.heel(2*u-1,j<0?0:1,v);},heel,.103f);
        seam([&](float u){return last.sole(j,u,.909f);},45,.00136f,M(126,80,49,LEATHER));
        seam([&](float u){return last.sole(j,u,.33f);},37,.00079f,rubber);
        if(lod>=2){
            seam([&](float u){return last.sole(j,.041f+.934f*u,.838f);},83,.00069f,thread,true);
            for(int i=0;i<4;i++)seam([&](float u){
                return last.heel(j,u,.19f+i*.189f);
            },14,.00051f,i%2?edge:M(38,24,21,LEATHER));
        }
    }
    surface(res(25,10),res(42,15),[&](float u,float v){return last.upper(u,v);},
        [&](float u,float v,int i,int j){
            return hide*(.964f+.055f*noise(i,j,9142)+.031f*sinf(v*13+u*9));
        },.116f);
    // A separate cap, counter, quarters and the two parallel rows of
    // stitches just either side of the high arch.
    auto toeLine=[](float u){return .704f+.017f*sinf(pi*u);};
    auto polish=[&](float u,float v){
        return last.upper(u,lerp(toeLine(u),1,v),.00168f+.00023f*sinf(u*14+v));
    };
    patch(res(26),res(13),polish,toe,.074f);
    seam([&](float u){return polish(u,0);},23,.00121f,M(93,57,38,LEATHER));
    seam([&](float u){return last.upper(u,toeLine(u)-.0147f,.00113f);},47,.00064f,thread,true);
    auto counter=[&](float u,float v){
        return last.upper(u,v*(.179f-.055f*sinf(pi*u)),.00201f);
    };
    patch(res(19),res(9),counter,M(65,28,18,LEATHER),.086f);
    seam([&](float u){return counter(u,1);},26,.00123f,edge);
    for(int j:{0,1}){
        auto wing=[&](float u,float v){
            float w=(.412f+.041f*step(.24f,.86f,v))*u;
            float station=.087f+.071f*u+v*(.40f+.037f*u);
            station+=.032f*sinf(2.39f*u+.21f)*step(.48f,1.f,v);
            return last.upper(j?1.f-w:w,station,.00254f+.00089f*sinf(v*pi));
        };
        patch(res(12),res(23),wing,M(83,37,24,LEATHER),.078f);
        seam([&](float u){return wing(u,1);},21,.00126f,M(46,29,23,LEATHER));
        seam([&](float u){return wing(u,.973f);},28,.00061f,thread,true);
        seam([&](float u){return wing(1,u);},24,.00132f,M(94,55,32,LEATHER));
    }
    if(lod){
        patch(res(52,16),res(7),[&](float u,float v){return last.rim(u,v);},
            M(81,35,17,LEATHER),.12f,true);
        V prev=last.rim(0);
        int n=res(56,16);
        for(int k=1;k<=n;k++){
            V cur=last.rim(k/float(n));
            if(lod==3)rod(prev,cur,.00236f,M(64,31,18,LEATHER),6,false);
            else line(prev,cur,.0021f,edge);
            prev=cur;
        }
        seam([&](float u){return last.rim(u,.79f);},94,.00059f,thread,true);
        // A punched row along the cap seam and a warm tongue laid under
        // the doubled bow. The small variation is tied to the same last.
        for(int j=0;j<res(26,9);j++){
            float u=(j+.5f)/res(26,9);
            V point=last.upper(u,toeLine(u)+.024f,.00189f);
            V across=unit(last.upper(u+.002f,toeLine(u))-last.upper(u-.002f,toeLine(u)));
            stud(point,across,B.z,{.00132f,.00112f,.00052f},M(49,26,16,PAINT),6,3);
        }
        patch(res(11),res(13),[&](float u,float v){
            float a=.5f+(2*u-1)*(.108f-.043f*v);
            return last.upper(a,.339f+.191f*v+.018f*sq(2*u-1),.0048f-.0029f*v);
        },M(68,31,16,LEATHER),.21f);
    }
    // Waxed laces standing just proud of the tongue. The two ends bounce
    // on their own as the near toe passes the shoe carrying his weight.
    auto hole=[&](int sign,int i){
        float at=.392f+i*.046f;
        return last.upper(.5f+.154f*sign,at,.00487f);
    };
    for(int i=0;i<4;i++){
        for(int sign:{-1,1}){
            V p=hole(sign,i);V up=unit(B.y-B.x*(.54f*sign)+B.z*.32f);
            if(lod>=1){
                stud(p,B.x,cross(up,B.x),{.0037f,.0037f,.00175f},M(88,58,35,BRASS),9,5);
                stud(p+up*.0014f,B.x,cross(up,B.x),{.00249f,.00249f,.00124f},rubber,8,4);
            }
            if(sign<0||i<3){
                V q=hole(-sign,min(3,i+(sign>0?1:0)));
                V a=mix(p,q,.27f)+B.y*(.0143f+.002f*sign);
                V b=mix(p,q,.72f)+B.y*(.0154f+.002f*sign);
                cord(p,a,b,q,.00195f,.00185f,lace,9,lod>=2);
            }
        }
    }
    V knot=last.upper(.502f,.379f,.0081f);
    stud(knot,B.x,B.y,{.009f,.0047f,.0069f},lace,10,6);
    for(int j:{-1,1}){
        float a=j,fly=l.air*(.64f+.31f*sinf(f.pulse+.36f*a));
        auto K=[&](float x,float y,float z){return knot+B.orient({x*a,y,z});};
        V bend=K(.034f+.006f*s*a,.0031f+.013f*fly,-.015f*a);
        cord(knot,K(.022f,.009f,-.006f),bend+B.y*.007f,bend,.00176f,.00175f,lace,8,lod>=2);
        cord(bend,bend-B.y*.005f,K(.014f,.001f,.0038f),knot,.00178f,.00173f,lace,8,lod>=2);
        V end=K(.045f+.0041f*a,-.023f+.022f*fly,.029f-.009f*a);
        cord(knot,K(.019f,.0074f,.009f),K(.039f,-.003f+.028f*fly,.019f),end,.00186f,.00164f,lace,9,lod>=2);
        rod(end,end+B.orient({a*.002f,-.006f,.003f}),.00181f,heel,6,false);
    }
    if(lod==3){
        for(int i=0;i<14;i++){
            float v=.552f+i*.012f;
            seam([&](float u){return last.sole(.82f*(2*u-1),v+.004f*sinf(pi*u),0);},9,.00031f,
                 M(66,44,32,LEATHER));
        }
        for(int j:{-1,1})for(int i=0;i<4;i++){
            V pin=last.heel(j*.71f,.21f+i*.203f,.016f);
            stud(pin,B.x,B.z,{.00177f,.00177f,.00042f},M(126,86,52,BRASS),7,4);
        }
    }
}
inline void Maker::trousers()const{
    auto& P=f.pelvis;
    constexpr M wool{214,201,174,LINEN},crease{193,173,142,LINEN};
    if(f.shot!=PATENT)stud(P(0,-.018f,0),P.x,P.y,{.173f,.132f,.116f},wool,24,14);
    for(int side:{-1,1}){
        float s=side;
        auto& l=f.foot(side);auto& B=l.boot;
        V hip=l.hip,knee=l.knee,ankle=l.ankle;
        V a=unit(knee-hip),b=unit(ankle-knee);
        V bow=normalTo(unit(P.z*1.14f+B.z),b);
        V forward=normalTo(P.z,a);
        V out=normalTo(P.x*s,a),lateral=normalTo(B.x*s,b);
        float crook=clamp(1-dot(a,b));
        float high=.073f+.015f*l.air+.024f*crook;
        V hem=ankle-b*high+bow*.008f;
        // A dark blue sock shows only at the break of the trouser. Its
        // fine vertical ribs keep their registration with the ankle.
        auto hose=tube({{B(0,.065f,-.011f),.034f,.035f},{ankle,.036f,.040f},
                {ankle+unit(B.y*.662f-b*.338f)*.021f,.036f,.039f},
                {ankle-b*.059f,.037f,.038f},{ankle-b*.081f,.039f,.041f},
                {ankle-b*.139f,.046f,.045f}},lateral,M(33,43,53,WOOL),20,2,.033f,.117f);
        if(lod>=1)for(int i=0;i<res(19);i++){
             float w=tau*i/res(19);
             seam([&](float q){return hose.point(.21f+.753f*q,w);},10,.00067f,M(52,61,67,WOOL));
        }
        if(f.shot!=PATENT){
            auto thigh=tube({{hip-a*.063f,.062f,.089f},{hip-a*.031f,.082f,.098f},
                 {hip+a*.027f,.087f,.103f},{mix(hip,knee,.265f)+forward*.002f,.082f,.096f},
                 {mix(hip,knee,.47f)-forward*.002f,.076f,.084f},{mix(hip,knee,.721f),.069f,.074f},
                 {knee-a*.066f+forward*.006f,.067f,.071f},{knee-a*.037f,.066f,.072f},
                 {knee-a*.021f-forward*.004f,.069f,.073f},{knee+forward*.002f,.067f,.068f},
                 {knee+a*.041f,.056f,.061f},{knee+a*.066f,.017f,.024f}},
                 out,wool,23,2,.024f,.14f);
            seam([&](float u){return thigh.point(.143f+.679f*u,.075f*sinf(2.2f*u));},28,.00124f,crease);
            seam([&](float u){return thigh.point(.247f+.56f*u,s*pi*.5f);},26,.0011f,ivory);
        }else{
            tube({{knee-a*.174f,.068f,.075f},{knee-a*.076f,.068f,.071f},
                  {knee-a*.035f,.067f,.072f},{knee,.067f,.069f},{knee+a*.035f,.052f,.058f}},
                 out,wool,22,2,.018f,.12f);
        }
        stud(knee,bow,lateral,{.068f,.067f,.067f},wool,17,10);
        // The break is cut into the wool radially. The cuff and cloth
        // share the calf axis even as the off-centre folds change shape.
        V depth=unit(cross(b,lateral));
        float height=dot(hem-knee,b);
        auto shin=[&](float u,float v){
            float theta=u*tau,ca=cosf(theta),sa=sinf(theta);
            float down=lerp(-.048f,height+.0016f,v),d=height-down;
            float fall=sinf(2.47f*theta+.98f*s+.91f*l.air);
            float breakAt=.069f-.008f*ca+.009f*sa*s+.006f*l.air;
            float wrinkle=(.0056f+.0019f*crook)*g(d,breakAt,.0158f)-.0034f*g(d,breakAt+.018f,.016f);
            wrinkle+=.002f*g(d,.111f+.026f*ca,.022f)*fall;
            wrinkle+=.0013f*step(.028f,.069f,d)*sinf(theta*5+.73f*v+1.1f*s);
            wrinkle-=.0041f*step(.053f,.0395f,d);
            float press=.0024f*g(sa*s,1,.035f)*step(.044f,.107f,d)*step(-.012f,.091f,down);
            float r=.0638f+.0039f*g(v,.36f,.31f)+.0037f*sa*sa+wrinkle+press;
            r*=.69f+.31f*step(-.048f,-.01f,down);
            V c=knee+b*down+bow*(.008f*step(.57f,1,v)-.0057f*g(v,.511f,.217f));
            return c+(lateral*ca+depth*sa)*r;
        };
        patch(res(34,11),res(40,14),shin,wool,.133f,true,false,.029f);
        seam([&](float u){return shin(.0037f*s+.0029f*sinf(5*u),.103f+.789f*u);},36,.00109f,crease);
        seam([&](float u){return shin(s*.25f,.14f+.708f*u);},33,.00091f,ivory);
        auto turn=[&](float u,float v){
            float q=tau*u;
            V axis=lateral*cosf(q)+unit(cross(b,lateral))*sinf(q);
            float r=.068f+.0029f*sq(sinf(q))+.00092f*sinf(5*q+.87f*s)+.0012f*g(v,.91f,.092f);
            return hem+axis*(r+.0012f*sinf(pi*v))-b*(v*.045f+.0027f*cosf(2*q))+
                      bow*(.0028f*sinf(pi*v));
        };
        patch(res(32),res(7),turn,M(220,208,183,LINEN),.101f,true);
        patch(res(32),res(4),[&](float u,float v){
            return mix(turn(u,0),shin(u,1),v)+b*(.0009f*sinf(v*pi));
        },M(190,172,143,LINEN),.11f,true);
        seam([&](float u){return turn(u,1);},35,.00153f,crease);
        seam([&](float u){return turn(u,0);},35,.00136f,piping);
        seam([&](float u){return turn(u,.87f);},47,.00059f,stitch,true);
        // All three ceremonies cut above his calves, even at the bottom
        // of the kneel in blue. Keep the trousers for their moving shade.
        if(!f.ceremony)shoe(side);
    }
}
} // namespace father
