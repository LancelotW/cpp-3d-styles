#pragma once
#include "atelier.h"

namespace maestro {
struct Palm {
    V root,across,inner,forth,centre,wrist;
    bool right;
    Palm(const Frame& f,int side) {
        right=side>0;
        root=right?f.rhand:f.lhand;
        V joint=right?f.elbowR:f.elbowL;
        V arm=unit(root-joint);
        if(right){
            // A thumb-and-index grip. Let the stick turn inside the grip.
            // A small twist of the palm follows through the first knuckle.
            V outside=normalTo(f.coat.x-Y*.08f,arm);
            V h=unit(cross(outside,arm));
            V seated=normalTo(h*.64f-f.baton*.37f,arm);
            across=unit(seated);
            inner=unit(cross(across,arm));
            forth=unit(arm-inner*(.057f+.087f*step(66.15f,66.58f,f.t)));
            inner=unit(cross(across,forth));
            centre=root-forth*.045f-inner*.018f+across*.024f;
        }else{
            // A slow pronation through ninety degrees and on to supination
            // makes the transfer of authority readable without dialogue.
            V top=normalTo(f.coat.y,arm);
            V back=spin(top,arm,f.handRoll);
            across=unit(cross(arm,back));
            inner=-back;
            float present=step(96,168,f.handRoll);
            forth=unit(arm-inner*(.027f+.193f*present));
            inner=unit(cross(forth,across));
            centre=root;
        }
        wrist=centre-forth*.056f+inner*.002f;
    }
    V P(float a,float b,float c)const{return centre+across*a+inner*b+forth*c;}
};
inline void Maker::hand(int side,V wrist)const{
    Palm h(f,side);
    auto p=[&](float x,float y,float z){return h.P(x,y,z);};
    V x=h.across,y=h.inner,z=h.forth;
    bool right=h.right;
    float open=right?.13f:f.open,press=1-open;
    M palm=fade(flesh,honey,.10f);
    // A turned block for the palm, thicker on the thumb side. Recesses
    // between the bone plugs and a slight bow keep an open hand legible.
    tube({{wrist-z*.045f,.028f,.021f},{wrist-z*.026f,.031f,.024f},
        {wrist,.0335f,.0243f},{p(-.002f,0,-.033f),.040f,.0248f},{p(-.004f,-.001f,-.011f),.048f,.0258f},
        {p(0,-.0007f,.013f),.0474f,.0228f},{p(.002f,0,.031f),.043f,.0188f},
        {p(.002f,.001f,.043f),.031f,.0123f},{p(.000f,.002f,.048f),.004f,.002f}},
        x,palm,24,2,.031f,.23f);
    stud(p(-.024f,.011f,-.008f),x,z,{.022f,.036f,.015f},fade(palm,rouge,.14f),15,10);
    if(lod>0){
        // Fine marks from the brush across the soft heel of the hand.
        for(int i:{-1,1}){
            float a=i;
            cord(p(-.030f,.019f,-.031f),p(-.009f,.025f,-.021f+a*.003f),
                 p(.002f,.023f,.002f),p(.008f,.020f,.014f),.00062f,.00024f,i<0?sienna:honey,7);
        }
        cord(p(-.028f,.0195f,.023f),p(-.011f,.026f,.011f),p(.017f,.024f,.009f),
             p(.039f,.014f,.015f),.00066f,.00019f,sienna,7);
    }
    auto nail=[&](V knuckle,V tip,V right,V out,float r){
        V a=unit(tip-knuckle);
        V b=normalTo(right,a);
        V v=normalTo(out,a);
        if(dot(v,v)<.5f)v=unit(cross(a,b));
        V c=mix(knuckle,tip,.61f);
        M ivory=M(211,148,110,PAINT);
        // A small convex nail cut into the wooden fingertip. Pale
        // half-moons follow the curvature of the distal phalanges.
        auto plate=[&](float u,float w){
            float l=(u-.5f)*1.38f,d=(w-.5f)*1.49f;
            float s=sqrtf(max(.04f,1-.66f*sq(l)));
            return c+(b*(d*s)+a*l+v*(.827f-.31f*d*d-.146f*l*l))*r;
        };
        patch(res(6,3),res(6,3),plate,ivory,.17f);
        seam([&](float u){return plate(.86f,.13f+.75f*u)+v*(.031f*r);},5,r*.055f,M(239,195,145,PAINT));
    };
    auto digit=[&](int k,V a,V b,V c,V d,V across,V out,float r) {
        V i=unit(b-a),j=unit(c-b),l=unit(d-c);
        V normal=unit(cross(across,i));
        if(dot(normal,out)<0)normal=-normal;
        V plane=normalTo(across,l);
        V show=unit(cross(plane,l));
        if(dot(show,out)<0)show=-show;
        M hide=fade(flesh,rouge,k<4?.129f:.19f);
        V m1=mix(a,b,.48f)+normal*(.065f*r);
        V m2=mix(b,c,.58f)+normal*(.066f*r);
        tube({{a-i*(r*.87f),r*.72f,r*.86f},{a,r*1.05f,r*1.12f},
                   {m1,r*.93f,r*.96f},{b-i*(r*.33f),r*.96f,r*.98f},{b+i*(r*.44f),r*.63f,r*.76f}},
                   across,palm,11,2,.017f,.21f);
        M joint=fade(hide,sienna,.33f);
        stud(b,across,i,{r*.954f,r*.818f,r*.979f},joint,11,7);
        tube({{b-j*(r*.29f),r*.79f,r*.87f},{b+j*(r*.31f),r*.970f,r*.98f},
               {m2,r*.836f,r*.86f},{c-j*(r*.2f),r*.87f,r*.85f},{c+j*(r*.41f),r*.66f,r*.69f}},
               across,hide,11,2,.027f,.20f);
        stud(c,across,j,{r*.873f,r*.77f,r*.829f},joint,10,6);
        V outer=normalTo(across,l);
        tube({{c-l*(r*.35f),r*.64f,r*.65f},{c+l*(r*.19f),r*.845f,r*.845f},
             {mix(c,d,.60f),r*.877f,r*.83f},{mix(c,d,.85f),r*.744f,r*.63f},
             {d,r*.36f,r*.42f},{d+l*r*.074f,r*.048f,r*.05f}},
             outer,fade(hide,honey,.080f),11,2,.018f,.21f);
        if(lod){
            nail(c,d,across,show,r);
            for(int t:{-1,1}){
                V u=b+normalTo(normal,i)*r*.957f+i*(r*(.09f+.18f*t));
                cord(u-across*r*.65f,u-across*r*.26f+normal*r*.12f,u+across*r*.34f,u+across*r*.61f-normal*r*.12f,
                     .00041f,.00027f,t==1?sienna:honey,5);
            }
        }
        if(!right&&k==2){
            // A rubbed gold wedding band with a dark line around its edge.
            V loc=mix(a,b,.43f);
            rod(loc-i*.0033f,loc+i*.0033f,r*1.018f,r*1.04f,bronze,res(17,8),true);
            rod(loc+i*.0022f,loc+i*.0029f,r*1.062f,M(212,153,76,BRASS),res(18,8),false);
        }
    };
    constexpr float space[4]={-.0324f,-.0097f,.0128f,.0338f};
    constexpr float length[4]={1.015f,1.066f,.986f,.795f};
    constexpr float radii[4]={.0118f,.01193f,.0112f,.0098f};
    constexpr float start[4]={.034f,.038f,.033f,.024f};
    constexpr float divergent[4]={-.224f,-.048f,.104f,.34f};
    for(int k=0;k<4;k++){
        float l=length[k];
        float diverge=divergent[k]*(right?.14f:f.spread);
        V a=p(space[k],.0017f*abs(k-1.11f),start[k]);
        V forward=unit(z+x*diverge);
        V axis=normalTo(x,forward);
        auto toward=[&](float angle){return (forward*cosf(angle*deg)+y*sinf(angle*deg));};
        float hinge=right?22.f+4.f*k:lerp(43.f+2.f*k,1.5f+4.1f*k,open);
        float rootAngle=right?85.f+4.f*k:lerp(105.f+3.f*k,12.f+4.2f*k,open);
        float lastAngle=right?157.f+2.f*k:lerp(153.f+3.f*k,20.f+6.2f*k,open);
        if(!right&&k==0){
            hinge-=9.f*(1-f.spread);rootAngle-=13.f*press;lastAngle-=12.f*press;
        }
        V b=a+toward(hinge)*(.036f*l);
        V c=b+toward(rootAngle)*(.026f*l);
        V d=c+toward(lastAngle)*(.022f*l);
        if(right&&k==0){
            c=mix(c,h.root+z*.014f+y*.012f-x*.011f,.46f);
            d=mix(d,h.root+y*.012f-x*.007f-z*.006f,.82f);
        }
        V out=z*sinf(lastAngle*deg)-y*cosf(lastAngle*deg);
        digit(k,a,b,c,d,axis,out,radii[k]);
        if(lod>0){
            V n=p(space[k]*.85f,-.020f,-.014f);
            cord(n,mix(n,a,.42f)-y*.009f,a-y*.021f-z*.015f,a-y*.012f,.00128f,.0005f,honey,6);
        }
    }
    V a=p(-.028f,.007f,-.025f),b,c,d;
    if(right){
        b=p(-.049f,.017f,-.005f);c=p(-.053f,.027f,.020f);d=h.root-x*.010f+y*.008f;
    }else{
        b=p(-.044f-.006f*open,.017f,-.005f);
        c=p(-.045f-.028f*open,.032f,.013f);
        d=p(-.027f-.068f*open,.035f-.009f*open,.032f);
    }
    V bx=normalTo(z*.68f-y*.64f,unit(d-c));
    digit(4,a,b,c,d,bx,unit(-x*.7f+y*.28f-z*.33f),.01461f);
}
inline void Maker::arm(int side)const {
    Palm handpose(f,side);
    bool right=side>0;float s=side;
    V shoulder=right?f.jointR:f.jointL;
    V elbow=right?f.elbowR:f.elbowL;
    V wrist=handpose.wrist;
    V a=unit(elbow-shoulder),b=unit(wrist-elbow);
    V axis=normalTo(f.coat.x*s,a),outward=normalTo(f.coat.x*s,b);
    V inside=unit(b-a);
    V gather=normalTo(inside,a),ruff=normalTo(inside,b);
    V u=mix(shoulder,elbow,.57f);
    float crook=clamp((1.f-dot(a,b))*.75f);
    // The sleeve head stands proud of the back. Folds converge on the
    // inside of the elbow and open over the two visible cabinet hinges.
    auto upper=tube({{shoulder-a*.068f,.0003f,.00032f},{shoulder-a*.061f,.028f,.027f},{shoulder-a*.043f,.060f,.054f},
       {shoulder-a*.009f,.075f,.077f},{shoulder+a*.036f,.071f,.072f},
       {mix(shoulder,elbow,.29f)+axis*.005f,.061f,.064f},{u-axis*.003f,.055f,.054f},
       {mix(shoulder,elbow,.735f)-gather*(.003f+.003f*crook),.057f,.059f},{elbow-a*.048f-gather*.004f,.051f,.058f},
       {elbow-a*.033f-gather*.003f,.054f,.053f},{elbow-a*.018f+gather*.005f,.048f,.050f},
       {elbow-a*.004f,.052f,.052f},{elbow+a*.021f,.047f,.044f},{elbow+a*.041f,.023f,.027f},
       {elbow+a*.049f,.003f,.004f}},axis,cloth,23,2,.046f,.12f,.11f);
    // Under the raised sleeve, the padded head overlaps the back panel.
    // The lining closes its last half-millimetre around the swivel.
    stud(shoulder-a*.030f-f.coat.x*(.014f*s),axis,a,{.058f,.037f,.054f},cloth,18,12);
    stud(elbow,axis,a,{.051f,.048f,.050f},M(28,22,31,WOOL),20,13);
    V sleeve=wrist-b*.042f;
    V wr=mix(elbow,sleeve,.39f);
    auto fore=tube({{elbow-b*.041f,.028f,.033f},{elbow-b*.017f,.052f,.049f},
      {elbow+b*.013f,.052f,.056f},{elbow+b*.032f-ruff*(.004f+.004f*crook),.057f,.055f},
      {elbow+b*.044f-ruff*.004f,.049f,.051f},{wr+ruff*.004f,.053f,.057f},
      {mix(elbow,sleeve,.52f),.049f,.050f},{mix(elbow,sleeve,.66f),.044f,.043f},
      {sleeve-b*.027f,.042f,.042f},{sleeve-b*.0046f,.045f,.044f},
      {sleeve,.044f,.043f},{sleeve+b*.0025f,.040f,.039f},{sleeve-b*.001f,.034f,.033f}},
      outward,M(34,27,37,WOOL),25,2,.044f,.14f,-6.f);
    auto cuff=tube({{sleeve-b*.020f,.038f,.036f},{sleeve-b*.004f,.037f,.038f},
             {mix(sleeve,wrist,.68f),.036f,.035f},{wrist-b*.001f,.038f,.036f},
             {wrist+b*.002f,.037f,.035f},{wrist+b*.0031f,.031f,.030f}},
             outward,pearl,22,2,.017f,.14f);
    float neg=right?-1.f:1.f;
    seam([&](float t){return fore.point(.832f,tau*t);},35,.0011f,piping);
    seam([&](float t){return cuff.point(.49f,tau*t);},36,.00068f,M(179,146,105,LINEN));
    seam([&](float t){return upper.point(.18f+.72f*t,neg*.99f+.11f*sinf(4.24f*t));},21,.0012f,shade);
    seam([&](float t){return fore.point(.17f+.66f*t,neg*.92f+.163f*sinf(3.2f*t));},18,.00123f,shade);
    if(lod>0){
        for(int k=0;k<3;k++){
            float u=.733f-.066f*k;
            V v=fore.point(u,.18f*neg),n=unit(v-fore.at(u).p);
            stud(v+n*.0018f,b,cross(n,b),{.0063f,.0065f,.0026f},jet,10,5);
            line(v+n*.0042f-b*.0023f,v+n*.0044f+b*.0023f,.00045f,M(109,83,68,LEATHER));
        }
        V p=cuff.point(.446f,.13f*neg),n=unit(p-cuff.at(.446f).p);
        stud(p+n*.0014f,b,cross(n,b),{.0076f,.0076f,.0033f},bronze,14,7);
        stud(p+n*.0041f,b,cross(n,b),{.0056f,.0056f,.0025f},jet,12,6);
        // Hand-set gathering stitches around the shoulder head.
        seam([&](float t){return upper.point(.172f+.018f*sinf(tau*t),t*tau);},51,.00074f,piping,true);
    }
    hand(side,wrist);
}
inline void Maker::wand()const {
    V v=f.baton;
    auto p=[&](float y){return f.rhand+v*y;};
    auto ivory=M(250,239,213,IVORY);
    // One baton. The split ebony stock, brass ring and untinted wooden
    // taper are fitted end to end in the same grip.
    tube({{p(-.086f),.00047f},{p(-.084f),.006f},{p(-.076f),.0086f},
          {p(-.045f),.0092f},{p(-.018f),.0081f},{p(.016f),.0067f},{p(.031f),.0061f}},
         f.coat.y,M(46,24,16,VARNISH),14,2,.013f,.05f);
    rod(p(.019f),p(.031f),.0071f,.0068f,bronze,res(14,7),false);
    rod(p(-.079f),p(-.076f),.00875f,M(193,136,63,BRASS),res(14,7),false);
    rod(p(.030f),f.tip,.00594f,.00256f,ivory,res(14,8),true);
    if(lod>=2)stud(f.tip,normalTo(f.coat.x,v),v,{.00252f,.00258f,.00252f},ivory,9,6);
}
}
