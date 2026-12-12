#pragma once
#include "winds.h"

namespace orchestra { namespace shop {

// Carved and gilt concert harp. The strings meet the two independently
// shaped rails at the same abscissa. The little levers follow the neck.
inline void harp(const Member& a,const Player& p,const Beat& b) {
    Basis r=a.seat;
    V left=unit(V{-1,0,-.095f}),front=unit(cross(left,Y));
    Basis h={r(-.089f,0,.197f),left,Y,front};
    M oak{143,65,25,VARNISH}, gilt{194,129,48,BRASS},woodGold{180,103,35,VARNISH};
    V foot=h(.79f,.129f,0),head=h(-.035f,1.328f,0);
    V d=unit(head-foot),q=orth(left,d);
    // The long hollow soundbox, broad at the foot.
    rod(foot,head,.15f,.055f,oak,12);
    for(float side:{-1.f,1.f}) {
        V a0=foot+front*(.119f*side)+q*.082f;
        V a1=head+front*(.044f*side)+q*.029f;
        quad(a0,a1,a1-q*.06f,a0-q*.194f,woodGold);
        line(a0,a1,.009f,brass);
        line(a0-q*.172f,a1-q*.049f,.005f,gilt);
        for(int j=0;j<7;++j) {
            float s=.12f+j*.123f;
            V m=mix(a0,a1,s)-q*(.073f-.05f*s);
            wire(m-d*.032f,m+q*.044f,m+d*.035f,.003f,brassDark,4);
        }
    }
    rod(foot+q*.135f,head+q*.045f,.036f,.014f,brass,9);
    // A shaped plinth and the string pedal rack.
    h.block(.818f,.092f,0,.232f,.066f,.173f,oak);
    h.block(.818f,.149f,0,.237f,.012f,.176f,gilt);
    h.block(.818f,.044f,0,.235f,.011f,.175f,brassDark);
    for(float s:{-1.f,1.f}){
        for(float t:{-1.f,1.f}) {
            V x=h(.818f+t*.171f,.034f,s*.114f);
            egg(x,{.05f,.033f,.053f},gilt,left,Y,9,4);
        }
        for(int j=0;j<4;++j) {
            V x=h(.705f+j*.061f,.077f,s*.157f);
            rod(x,x+front*(s*.094f)-Y*(.015f+.005f*(j%2)),.009f,.014f,brass,6);
        }
    }
    auto rail=[&](float u) {
        V A=h(-.037f,1.31f,0),B=h(.282f,1.72f,0),C=h(.601f,1.33f,0),D=h(.92f,1.809f,0);
        return cubic(A,B,C,D,u);
    };
    V pillar=h(.938f,.147f,0),crest=rail(1);
    rod(pillar,crest,.047f,.039f,woodGold,12);
    for(int j=0;j<9;++j) {
        float angle=tau*j/9;
        V side=h.l*cosf(angle)+h.f*sinf(angle);
        rod(mix(pillar,crest,.12f)+side*.045f,mix(pillar,crest,.88f)+side*.039f,.0062f,gilt,5,false);
    }
    for(float u:{.025f,.065f,.118f,.878f,.924f,.943f,.991f}) {
        V x=mix(pillar,crest,u);
        float w=u<.05f||u>.96f?.085f:.057f;
        rod(x-Y*.013f,x+Y*.012f,w,w+.009f,gilt,12);
        rod(x+Y*.012f,x+Y*.021f,w+.009f,brassDark,12);
    }
    rod(crest,crest+Y*.081f,.09f,.04f,gilt,11);
    egg(crest+Y*.107f,{.043f,.069f,.043f},foil,h.l,Y,12,5);
    for(float side:{-1.f,1.f}) {
        for(int j=0;j<3;++j) {
            V p0=crest-Y*(.019f*j)+h.f*(side*.034f);
            ribbon(p0-h.l*.017f,p0-h.l*.174f+Y*.101f,p0-h.l*.123f-Y*.085f,.017f,.006f,gilt,6);
        }
    }
    V old=rail(0);
    for(int j=1;j<=24;++j) {
        V next=rail(j/24.f);
        for(float side:{-1.f,1.f}){
            V off=front*(.041f*side);
            V A=old+off,B=next+off;
            quad(A+Y*.066f,B+Y*.066f,B-Y*.062f,A-Y*.062f,woodGold);
            line(A+Y*.05f,B+Y*.05f,.008f,foil);
            line(A-Y*.052f,B-Y*.052f,.006f,brassDark);
        }
        rod(old+Y*.054f,next+Y*.054f,.043f,gilt,8,false);
        rod(old-Y*.055f,next-Y*.055f,.044f,oak,8,false);
        old=next;
    }
    for(int j=0;j<34;++j) {
        float u=.043f+.817f*j/33.f;
        V top=rail(u),bot=mix(head,foot,(u*.957f-.025f)/.825f);
        V base=bot+q*(.052f+.093f*u);
        base+=left*dot(top-base,left);
        M string=(j%7==2)?M(144,40,29,SILK):(j%7==5)?M(49,34,48,SILK):M(226,198,130,SILK);
        line(top,base,.0016f+.0007f*u,string);
        rod(top-front*.055f,top+front*.055f,.0063f,brassDark,6);
        rod(top+front*.052f,top+front*.065f,.009f,foil,6);
        rod(base-front*.009f,base+front*.009f,.0056f,gilt,5);
    }
    for(int arm=0;arm<2;++arm) {
        float phase=0,follow=0;
        auto rise=[&](float cue) {
            float s=(b.time-cue)*(cue>=46?1.5f:1.f)+.031f*arm;
            phase+=bell(-.014f,.149f,.226f,.62f,s);
            follow+=bell(-.076f,.062f,.143f,.274f,s);
        };
        for(float cue:OrchestraCadence::harpRises)rise(cue);
        rise(float(OrchestraCadence::finalChord));
        float x=(arm?.231f:.471f)-phase*(arm?.083f:.103f);
        float pos=(arm?1.127f:.916f)+.10f*phase;
        float side=arm?1.f:-1.f;
        V hand=h(x,pos,side*(.048f+.03f*phase));
        glove(a,p,arm,{hand,-front*side+Y*(.65f+.32f*follow)-left*.18f,Y+left*.12f,.28f+.47f*follow});
    }
}

// Profile of spun metal. The wide, shallow cymbal and the kettle use the
// same lathe but differ in both bell curve and the direction of the grain.
struct Turn {float radius,height;};
template<int N> inline void spun(V centre,V axis,V radius,const Turn (&form)[N],M m,int around) {
    V other=unit(cross(axis,radius));
    for(int k=1;k<N;++k){
        Turn a=form[k-1],b=form[k];
        float u=b.radius-a.radius,v=b.height-a.height;
        for(int j=0;j<around;++j) {
            float t=tau*j/around,s=tau*(j+1)/around;
            V x=radius*cosf(t)+other*sinf(t),y=radius*cosf(s)+other*sinf(s);
            V A=centre+x*a.radius+axis*a.height,B=centre+x*b.radius+axis*b.height;
            V C=centre+y*b.radius+axis*b.height,D=centre+y*a.radius+axis*a.height;
            V nx=unit(axis*u-x*v),ny=unit(axis*u-y*v);
            M alloy=m*(.986f+.023f*rs(j,115));
            smooth(A,B,C,nx,nx,ny,alloy);
            if(a.radius>.0001f)smooth(A,C,D,nx,ny,ny,alloy);
        }
    }
}
inline void drum(const Member& a,const Player& p,const Beat& b) {
    Basis r=a.seat;
    for(int arm=0;arm<2;++arm) {
        float side=arm?1.f:-1.f;
        V h=r(.366f*side,.891f+.048f*arm,.464f);
        float w=arm?.365f:.327f;
        M copper(153,68,33,BRASS),hide(202,172,120,LEATHER),rim(87,45,30,BRASS);
        const Turn skin[]={{0,-1.21f*w},{.204f*w,-1.19f*w},{.544f*w,-1.041f*w},
           {.747f*w,-.85f*w},{.91f*w,-.561f*w},{.96f*w,-.296f*w},{.976f*w,-.086f*w}};
        spun(h,Y,r.l,skin,copper,22);
        V foot=h-Y*(.831f+.048f*arm);
        rod(h-Y*(1.18f*w),foot,.033f,.021f,rim,8);
        for(int j=0;j<3;++j) {
            float theta=tau*j/3.f+.273f;
            V spoke=r.l*cosf(theta)+r.f*sinf(theta);
            V toe=foot+spoke*(w*.88f);
            bent({h+spoke*.92f*w-Y*.097f,foot+spoke*w*.83f,toe},.0135f,rim);
            rod(foot,toe,.015f,rim,6);
            egg(toe-Y*.026f,{.034f,.034f,.034f},blackWood,X,Y,7,4);
        }
        rod(h-Y*.045f,h-Y*.004f,w,w*.987f,rim,22);
        rod(h-Y*.005f,h,w*.977f,hide,22);
        loop(h,r.l*w,r.f*w,.009f,foil,24,0,tau,true);
        for(int j=0;j<9;++j) {
            float theta=tau*j/9;
            V spoke=r.l*cosf(theta)+r.f*sinf(theta),d=unit(cross(Y,spoke));
            V pin=h+spoke*(w+.013f);
            rod(pin+Y*.015f,pin-Y*.089f,.0096f,brass,6);
            rod(pin-d*.022f+Y*.014f,pin+d*.022f+Y*.014f,.0079f,silver,6);
            rod(pin-Y*.081f,pin-Y*.089f-spoke*.041f,.012f,rim,6);
        }
        // One mallet for the return, the other for the final chord.
        float cue=OrchestraCadence::kettleStrokes[arm],t=b.time-cue;
        float rise=bell(-.47f,-.191f,-.15f,0.f,t);
        float strike=bell(-.149f,0.f,.012f,.147f,t);
        float rebound=bell(.006f,.127f,.176f,.667f,t);
        V at=h-r.l*(side*.079f)-r.f*.011f;
        V frog=r(.237f*side,1.112f+.033f*arm+.077f*rise-.062f*strike+.049f*rebound,.217f);
        V head=at+Y*(.206f+.168f*rise+.106f*rebound-.174f*strike);
        V along=unit(head-frog),butt=frog-along*.125f;
        rod(butt,head,.0086f,.0069f,amber,7);
        rod(butt,butt+along*.02f,.0095f,brass,7);
        egg(head,{.028f,.033f,.028f},cuff,r.l,Y,10,5);
        glove(a,p,arm,{frog+Y*.011f,along+Y*.09f,r.l,.97f});
    }
}
inline void cymbals(const Member& a,const Player& p,const Beat& b) {
    Basis r=a.seat;
    float t=b.time-float(OrchestraCadence::cymbalClash);
    float held=bell(-.65f,-.213f,.14f,.72f,t),hit=bell(-.198f,.0f,.022f,.482f,t);
    float open=(.193f+.096f*held)*(1-hit)+.009f*hit;
    constexpr Turn lathe[]={{0,.063f},{.039f,.058f},{.063f,.046f},{.078f,.029f},{.105f,.022f},
                            {.167f,.009f},{.209f,.003f},{.238f,0.f}};
    for(int arm=0;arm<2;++arm) {
        float side=arm?1.f:-1.f;
        V centre=r(open*side,1.187f+.168f*held+.042f*side*(1-hit),.388f+.074f*hit);
        V axis=unit(r.l*side+r.f*((1-hit)*.303f)+Y*(.124f-.207f*side)*(1-hit));
        V e=orth(Y,axis),f=unit(cross(axis,e));
        M alloy(177,108,39,BRASS);
        spun(centre,axis,e,lathe,alloy,24);
        loop(centre,e*.238f,f*.238f,.0029f,foil,25,0,tau,true);
        for(int j=0;j<4;++j) {
            float w=.132f+j*.023f;
            loop(centre+axis*(.019f-j*.004f),e*w,f*w,.001f,brassDark,24);
        }
        V base=centre+axis*.059f;
        ribbon(base-e*.029f,base+axis*.144f,base+e*.032f,.013f,.013f,shoe,7);
        rod(base-axis*.003f,base+axis*.012f,.017f,nut,10);
        glove(a,p,arm,{base+axis*.066f+r.f*.008f,-axis*.73f+e*.37f+r.f*.29f,e,.94f});
    }
}
inline void gallery(const Member& a,const Player& p,const Beat& b) {
    if(a.job==Harp)harp(a,p,b);
    else if(a.job==Timpani)drum(a,p,b);
    else cymbals(a,p,b);
}
} }
