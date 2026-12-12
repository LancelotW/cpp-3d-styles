#pragma once
#include "lowbrass.h"

namespace staff {
struct Drumhead {
    Carve k;V p,r,u,n;
    static constexpr M paint{28,61,76,PAINT}, scarlet{187,55,37,PAINT},
                       yellow{219,152,61,PAINT}, canvas{232,216,177,LINEN};
    V at(float x,float y,float d=0)const{return p+r*x+u*y+n*(.00081f+d);}
    void letters(bool top)const{
        // Bent on a pencil arc above the hand-painted sun.
        const char* word=top?"BANDA":"AURORA";
        int count=top?5:6;
        for(int i=0;i<count;i++){
            char c=word[i];float a=(i-.5f*(count-1))*(top?.334f:.303f),sign=top?1.f:-1.f;
            V rr=r*cosf(a)-u*(sign*sinf(a)),up=u*cosf(a)+r*(sign*sinf(a));
            V root=at(.270f*sinf(a),sign*.270f*cosf(a),.00009f);
            float width=top?.0561f:.055f,height=top?.076f:.070f,t=.0118f;
            auto z=[&](float x,float y){return root+rr*((x-.5f)*width)+up*((y-.5f)*height);};
            auto stroke=[&](float x,float y,float X,float Y,float thick=1.f){
                V b=z(x,y),e=z(X,Y),s=unit(cross(n,e-b))*(.50f*t*thick);
                quad(b-s,b+s,e+s,e-s,paint);
            };
            auto bowl=[&](float x,float y,float rx,float ry,float a,float b){
                int steps=k.n(5,7,10,14);
                V last;
                for(int j=0;j<=steps;j++){
                    float f=lerp(a,b,j/float(steps));
                    float cs=cosf(f),sn=sinf(f);
                    V tip=z(x+rx*cs,y+ry*sn);
                    if(j){
                        float prev=lerp(a,b,(j-1)/float(steps));
                        V v=(rr*cosf(prev)+up*sinf(prev))*(t*.50f);
                        V w=(rr*cs+up*sn)*(t*.5f);
                        quad(last+v,tip+w,tip-w,last-v,paint);
                    }
                    last=tip;
                }
            };
            if(c=='A'){
                stroke(.066f,0,.48f,.99f);stroke(.515f,.99f,.943f,0);
                stroke(.23f,.323f,.79f,.323f);
            }else if(c=='U'){
                stroke(.10f,1,.10f,.31f);stroke(.90f,.31f,.9f,1);
                bowl(.50f,.31f,.40f,.235f,pi,tau);
            }else if(c=='O')bowl(.50f,.50f,.413f,.426f,0,tau);
            else if(c=='N'){
                stroke(.10f,0,.10f,1);stroke(.90f,0,.90f,1);stroke(.121f,.947f,.881f,.046f);
            }else if(c=='D'){
                stroke(.10f,0,.10f,1);
                bowl(.10f,.50f,.796f,.415f,-pi*.5f,pi*.5f);
            }else if(c=='B'||c=='R'){
                stroke(.10f,0,.10f,1);
                stroke(.10f,.917f,.545f,.917f);
                bowl(.54f,.703f,.352f,.219f,-pi*.5f,pi*.5f);
                stroke(.13f,.483f,.55f,.483f);
                if(c=='R')stroke(.50f,.49f,.969f,0);
                else{
                    bowl(.54f,.28f,.389f,.21f,-pi*.5f,pi*.5f);
                    stroke(.10f,.07f,.55f,.07f);
                }
            }
        }
    }
    void draw()const{
        int arc=k.n(19,28,46,66);
        for(float d:{.349f,.338f,.211f})k.ring(p+n*.00081f,r*d,u*d,d<.34f?.0038f:.0062f,d<.33f?yellow:scarlet,arc);
        letters(true);letters(false);
        for(float s:{-1.f,1.f}){
            V c=at(.274f*s,0);
            for(int i=0;i<8;i++){
                float a=i*pi*.25f,b=a+pi*.25f;
                float ra=i%2?.023f:.064f,rb=i%2?.064f:.023f;
                tri(c,c+(r*cosf(a)+u*sinf(a))*ra,c+(r*cosf(b)+u*sinf(b))*rb,scarlet);
            }
        }
        int rays=13;float y=-.009f;
        for(int i=0;i<rays;i++){
            float a=pi*i/rays,b=pi*(i+1)/rays;
            auto z=[&](float angle,float radius){return at(radius*cosf(angle),y+radius*sinf(angle),.00036f);};
            tri(at(0,y,.00034f),z(a,.092f),z(b,.092f),scarlet);
            tri(z(a+.021f,.109f),z((a+b)*.5f,.179f),z(b-.021f,.109f),yellow);
        }
        for(int j=0;j<3;j++){
            float width=.172f-j*.024f;
            auto wave=[&](float t,float side){
                float x=width*(t*2-1),v=-.037f-j*.040f+.009f*sinf(6*pi*t+.61f*j)+side;
                return at(x,v,.00031f);
            };
            k.plane(k.n(9,14,25,34),1,[&](float u,float v){return wave(u,v*.0173f);},paint);
        }
    }
};
inline void Bandman::bassDrum()const{
    V n=unit(suit.x+suit.z*.001f+suit.y*.024f),r=unit(cross(n,suit.y)),u=unit(cross(r,n));
    V p=body(.016f,.286f,.536f)+Y*(.0041f*bar.beatLift);
    constexpr float radius=.408f,depth=.167f;
    V top=p+n*depth,bottom=p-n*depth;
    auto radial=[&](float a){return r*cosf(a)+u*sinf(a);};
    int count=k.n(16,25,43,57);
    M red{174,39,26,LACQUER},blue{23,61,75,LACQUER};
    rod(bottom,top,radius-.018f,red,count,false);
    for(float s:{-1.f,1.f}){
        V h=p+n*(s*depth);
        rod(h-n*(.005f*s),h,radius-.013f,Drumhead::canvas,count,true);
        k.ring(h+n*(.003f*s),r*(radius-.002f),u*(radius-.002f),.0141f,blue,count,k.n(0,4,7,9));
        k.ring(h+n*(.012f*s),r*(radius-.005f),u*(radius-.005f),.0044f,gild,count);
        for(float t:{.018f,.040f}){
            V a=h-n*s*t;
            rod(a,a-n*(.011f*s),radius-.0161f,gild,count,false);
        }
    }
    int lugs=k.n(9,11,14,16);
    for(int i=0;i<lugs;i++){
        float a=tau*(i+.28f)/lugs;
        V v=radial(a),x=radial(a+pi*.5f);
        V q=p+v*radius;
        rod(q-n*(depth-.021f),q+n*(depth-.021f),.0048f,nickel,k.n(4,5,7,9),false);
        for(float s:{-1.f,1.f}){
            V lug=q+n*(depth*s);
            box(lug-v*.002f,v*.0181f,x*.0111f,n*.0176f,brass);
            rod(lug+n*(s*.019f),lug+n*(s*.029f),.0081f,nickel,6,true);
        }
        if(k.level>=1){
            V a=q-n*.052f,b=q+n*.052f;
            rod(a,b,.011f,brass,7,true);
            box(q-v*.011f,x*.022f,n*.028f,v*.0092f,blue);
        }
    }
    for(float s:{-1.f,1.f}){
        V a=body(s*.099f,.463f,.144f),b=top+(bottom-top)*(.5f-.32f*s)+r*.269f+u*.303f;
        V side=flat(suit.x,unit(a-b));
        k.plane(4,2,[&](float v,float j){return mix(a,b,v)+side*((j-.5f)*.036f);},hem);
        k.marble(b,{.017f,.014f,.016f},side,Y,brass,11,7);
    }
    if(dot(n,c.eye-top)>0)Drumhead{k,top,r,u,n}.draw();
    // The mallet swings about the player's wrist. Its normal component
    // is exactly the compressed felt radius at the notated contact.
    V pivot=top+r*.323f-u*.052f+n*.183f;
    float rebound=bar.impact(),angle=asinf((.040f-.183f)/.324f)+.806f*rebound;
    V lateral=unit(-r+u*(.047f+.13f*rebound));
    V direction=lateral*cosf(angle)+n*sinf(angle);
    V beat=pivot+direction*.324f;
    rod(pivot-direction*.084f,beat,.013f,.0094f,M(149,84,43,WOOD),k.n(6,8,10,12),true);
    rod(pivot-direction*.045f,pivot+direction*.051f,.0145f,M(65,43,32,LEATHER),k.n(6,8,11,13),true);
    // The polar vertex is the striking surface, centred on the normal.
    egg(beat,{.044f,.040f+.004f*rebound,.042f},M(240,225,192,WOOL),
        r,n,k.n(6,8,12,18),k.n(4,5,8,12));
    k.ring(beat,r*.0415f,u*.0421f,.0019f,poppy,k.n(10,13,18,27));
    grip(1,pivot,direction,n*.89f+u*.21f,.013f);
    V back=bottom+r*.302f+u*.163f-n*.041f;
    grip(-1,back,u,-n+r*.45f,.021f);
}
inline void Bandman::conduct()const{
    float lift=bar.beatLift;
    float call=span(69.38f,69.91f,70.21f,70.62f,c.pose)+span(71.01f,71.44f,71.62f,71.96f,c.pose);
    V r=suit.x,u=suit.y,z=suit.z;
    V palm=body(.164f+.051f*bar.swing,.319f+.146f*lift,.333f+.046f*(1-lift));
    float pitch=(-14.f+lift*68.f)*deg;
    V stick=unit(z*cosf(pitch)+u*sinf(pitch)+r*(.034f+.203f*bar.swing));
    V foot=palm-stick*.101f,tip=palm+stick*.409f;
    rod(foot,palm+stick*.067f,.0131f,.0093f,M(63,42,31,WOOD),k.n(6,8,11,14),true);
    rod(palm+stick*.059f,tip,.0053f,.00167f,M(249,233,196,IVORY),k.n(5,7,9,13),true);
    rod(palm+stick*.052f,palm+stick*.074f,.0098f,.0071f,gild,k.n(6,8,10,12),true);
    k.marble(foot,{.0151f,.0152f,.0142f},r,u,brass,11,8);
    grip(1,palm,stick,r+u*.12f,.0142f);
    // On the answering bars he opens his other hand just a little. No
    // mirror-image conducting: the left arm belongs to the invitation.
    V hand=body(-.238f-.029f*call,.257f+.137f*call,.284f+.087f*call);
    V forward=unit(z+u*(.079f+.267f*call)),across=unit(r-u*.24f),normal=unit(cross(across,forward));
    V wrist=hand-forward*.043f;
    sleeve(-1,wrist,-r*.73f-u-z*.19f);
    k.tube({{wrist-forward*.022f,.027f,.020f},{wrist,.033f,.023f},
           {hand,.041f,.021f},{hand+forward*.038f,.037f,.017f},
           {hand+forward*.051f,.023f,.010f}},across,head.p.base,13,1,.021f,.12f);
    for(int i=0;i<4;i++){
        float j=(i-1.47f)*.0209f;
        V a=hand+across*j+forward*(.034f-.006f*abs(i-1.2f));
        V d=unit(forward+across*(j*(2+call*6.f)));
        V b=a+d*.033f+normal*(.019f-.012f*call);
        V c=b+d*.022f+normal*(.018f-.006f*call);
        V f=c+d*.010f+normal*(.017f-.006f*call);
        k.tube({{a,.0106f},{b,.0102f},{c,.0084f},{f,.0047f}},across,head.p.base,9,1,.031f,.15f);
    }
    k.tube({{hand+across*.029f,.014f},{hand+across*.052f+normal*.014f,.013f},
            {hand+across*.063f+forward*.023f+normal*.018f,.0112f},
            {hand+across*.059f+forward*.045f+normal*.025f,.0061f}},normal,head.p.base,11,1);
}
inline void Bandman::perform()const{
    legs();tunic();portrait();
    switch(chair){
        case MAJOR:conduct();break;
        case REED:clarinet();break;
        case CORNET:cornet();break;
        case BASS:bassDrum();break;
        case HELICON:helicon();break;
        case SLIDE:trombone();break;
        case BARITONE:euphonium();break;
    }
}
inline void parade(const Cue& c){
    if(!seen(c,{-8.46f,1.25f,6.67f},3.33f,.19f))return;
    for(int j=0;j<=BARITONE;j++){
        auto a=orchestra[j];
        V p(a.x,1.13f,a.z);
        float radius=j==HELICON?1.52f:1.17f;
        if(!seen(c,p,radius,.18f))continue;
        Carve k{c.shot==BAND?2:c.shot==PLAN?1:0};
        Bandman(c,k,Chair(j)).perform();
    }
}
} // namespace staff
