#pragma once
#include "march.h"

namespace staff {
inline void Bandman::legs()const{
    for(float s:{-1.f,1.f}){
        V hip=body(.081f*s,-.057f,-.002f);
        float shift=(chair==MAJOR?.064f:chair==BASS?.055f:chair==SLIDE?.041f:.023f);
        float spread=chair==BASS?.186f:chair==REED?.112f:chair==SLIDE?.153f:.134f;
        V ankle=feet(spread*s+.022f*sinf(phase),.104f,s*shift*(chair%2?1.f:-1.f)-.021f);
        V knee=mix(hip,ankle,.508f)+feet.z*(.021f+.014f*(s>0?bar.beatLift:1-bar.beatLift)+.033f*(s>0?chair==BASS:chair==MAJOR));
        V x=feet.x,b=feet.z;
        auto leg=[&](float t){return mix(mix(hip,knee,t),mix(knee,ankle,t),t);};
        // Cut the stripe on the leg itself. An offset strip on the side
        // of a cylinder comes unstuck as one looks along the trouser seam.
        auto trousers=[&](float a,float t,float off=0.f){
            float width=curve(t,{{0,.078f},{.16f,.085f},{.33f,.078f},{.47f,.071f},
                                  {.53f,.069f},{.62f,.070f},{.79f,.065f},{.91f,.063f},{1,.061f}});
            float depth=curve(t,{{0,.086f},{.16f,.091f},{.33f,.084f},{.47f,.073f},
                                  {.53f,.078f},{.62f,.068f},{.79f,.063f},{.95f,.070f},{1,.066f}});
            float press=.0027f*bell(min(a,tau-a),0,.11f)*sstep(.41f,.78f,t);
            float pucker=.0016f*sinf(4*a+3.8f*t)+.0022f*cosf(70*t+2*a)*bell(t,.931f,.091f);
            V p=leg(t)+b*(.005f*bell(t,.910f,.039f));
            return p+x*((width*w+pucker+off)*sinf(a))+b*((depth+pucker+press+off)*cosf(a));
        };
        int sides=k.n(6,8,12,16),length=k.n(7,9,13,17);
        k.plane(sides,length,[&](float u,float v){return trousers(u*tau,v);},hem,.14f,true,.037f);
        float pole=s>0?.5f*pi:1.5f*pi;
        k.plane(length,2,[&](float t,float v){
            return trousers(pole+(v-.5f)*.248f,.074f+.923f*t,.0018f);
        },lapel,.122f);
        if(k.level>0)k.seam([&](float u){return trousers(pole,.074f+.923f*u,.002f);},length,.00172f,cord);
        if(k.level>=2){
            k.seam([&](float u){return trousers(tau*u,.96f,.00174f);},sides,.00181f,hem*.781f);
            k.seam([&](float u){return trousers(.014f,.155f+.784f*u,.0016f);},length,.00128f,hem*1.13f);
        }
        Frame foot({ankle.x,.16f,ankle.z},figure.yaw+13*s);
        V r=foot.x,u=foot.y,f=foot.z;
        M leather{41,34,31,LEATHER},sole{45,31,23,LEATHER};
        if(k.level>=2){
            // Spats over patent shoes. A shallow arch separates the heel
            // from the ball and the toes just tip clear of the paving.
            static constexpr V last[]={
                {.002f,.074f,.001f},{.036f,.113f,.001f},{.045f,.123f,.001f},
                {.046f,.126f,.001f},{.047f,.105f,.016f},{.048f,.090f,.019f},
                {.052f,.072f,.010f},{.054f,.068f,.001f},{.055f,.066f,.001f},
                {.051f,.063f,.002f},{.042f,.061f,.004f},{.026f,.054f,.008f},
                {.001f,.037f,.015f}
            };
            auto top=[&](float v,float t,float lift=0.f){
                V a=through(last,13,t);
                float angle=(v-.5f)*pi;
                float lower=.015f+max(0.f,a.z);
                float height=lerp(lower,a.y,powf(max(0.f,cosf(angle)),.73f));
                return foot((a.x+lift)*sinf(angle),height+lift,.269f*t-.067f);
            };
            auto edge=[&](float side,float t,float v){
                float raised=through(last,13,t).z;
                float soleY=max(.00012f,raised-.001f);
                return top(side,t,.001f)+u*((soleY-max(0.f,raised)-.016f)*v);
            };
            k.plane(8,12,[&](float v,float t){return top(v,t);},leather,.058f);
            for(float side:{0.f,1.f}){
                k.plane(12,1,[&](float t,float v){return edge(side,t,v);},sole,.14f);
                k.seam([&](float t){return edge(side,t,.06f);},12,.00174f,leather*1.43f);
            }
            k.plane(1,12,[&](float side,float t){return edge(side,t,1.f);},sole);
            k.plane(8,3,[&](float v,float t){
                return top(v,.267f+.224f*t+.026f*sinf(v*pi),.0027f);
            },M(228,216,179,LEATHER),.134f);
            k.seam([&](float v){return top(v,.711f+.06f*sinf(pi*v),.0015f);},9,.00161f,leather*.55f);
            for(int j=0;j<3;j++)
                k.marble(top(s>0?.841f:.159f,.331f+.064f*j,.0031f),V(.0051f,.0051f,.0041f),f,Y,brass,9,6);
            continue;
        }
        k.marble(foot(0,.018f,.067f),{.056f,.016f,.132f},r,u,sole,16,7);
        k.marble(foot(0,.044f,.078f),{.054f,.032f,.123f},r,u,leather,18,10);
        k.marble(foot(0,.071f,.009f),{.048f,.056f,.069f},r,u,leather,14,9);
        box(foot(0,.013f,-.028f),r*.042f,u*.012f,f*.032f,sole);
        if(k.level>0){
            k.plane(11,4,[&](float u,float v){
                return foot(.048f*cosf(u*pi),.036f+(.057f-.009f*v)*sinf(u*pi),.019f+v*.058f);
            },M(221,205,165,LEATHER),.14f);
            for(int i=0;i<3;i++)
                k.marble(foot(.047f*s,.074f-.010f*i,.025f+.011f*i),{.0047f,.0048f,.0042f},f,Y,brass,9,6);
        }
    }
}
inline void Bandman::tunic()const{
    bool major=chair==MAJOR;
    k.field(k.n(12,17,27,37),k.n(10,13,19,27),[&](float u,float v){
        return clothAt(u*tau,lerp(-.091f,.540f,v));
    },[&](float u,float v,int i,int j){
        return cloth*(.976f+.048f*speck(i,j,71)+.026f*cosf(7*tau*u+11*v));
    },.14f,true);
    k.tube({{body(0,.488f,.017f),.079f,.081f},{body(0,.553f,.026f),.073f,.076f},
               {head.q(0,-.103f*g,-.014f),.068f,.071f},{head.q(0,-.071f*g,-.019f),.069f,.070f}},
               suit.x,head.p.base*.9f,16,2,.021f,.19f);
    auto collar=[&](float u,float v){
        float a=lerp(.129f,tau-.129f,u),d=.104f-.014f*v;
        return body(d*sinf(a),.48f+.077f*v-.016f*cosf(a),d*cosf(a)+.013f);
    };
    k.plane(k.n(9,14,22,28),k.n(2,3,4,5),collar,lapel,.077f);
    for(float h:{.02f,.97f})k.seam([&](float u){return collar(u,h);},k.n(12,14,24,36),.0039f,cord);
    // The double braid on the conductor's shoulder is his only concession
    // to rank. The musicians have the same red stand collar and ivory belt.
    for(float s:{-1.f,1.f}){
        V p=body(.179f*s,.488f,.016f);
        V a=unit(suit.x*s-suit.y*.147f),b=suit.z;
        k.marble(p,{.084f*w,.053f,.019f},a,b,lapel,17,10);
        k.marble(p+suit.y*.009f,{.082f*w,.050f,.014f},a,b,major?cord:cloth*1.18f,16,9);
        k.ring(p+suit.y*.0097f,a*(.078f*w),b*.048f,.0046f,cord,k.n(9,12,19,24));
        k.marble(p-a*.052f+suit.y*.024f,{.0101f,.0098f,.006f},a,b,gild,10,6);
        if(major)for(int j=0;j<k.n(5,7,12,16);j++){
            float t=(j/float(k.n(5,7,12,16))-.5f)*2.66f;
            V r=p+a*(.076f*w*cosf(t))+b*(.050f*sinf(t));
            k.braid(r,r+a*.012f-suit.y*.003f,r+a*.018f-suit.y*.031f,
                   r+a*.019f-suit.y*(.047f+.005f*sinf(7*t)),.0048f,.0032f,j%2?cord:gild,4);
        }
    }
    for(float y:{.027f,.087f}){
        k.seam([&](float a){return clothAt(a*tau,y,.005f);},k.n(15,24,39,59),.0031f,cord);
    }
    k.plane(k.n(15,24,34,53),3,[&](float u,float v){return clothAt(u*tau,.026f+.061f*v,.0049f);},hem,.063f,true);
    V clip=front(0,.056f,.010f);
    box(clip,suit.x*.037f,suit.y*.026f,suit.z*.0051f,brass);
    k.marble(clip+suit.z*.0064f,{.022f,.018f,.0046f},suit.x,suit.y,gild,12,7);
    k.seam([&](float t){return clothAt(.005f,.102f+.364f*t,.005f);},k.n(6,10,17,22),.0032f,major?cord:lapel);
    int rows=major?5:4;
    for(int j=0;j<rows;j++){
        float y=.164f+.255f*j/(rows-1),a=.329f+.163f*j/(rows-1);
        for(float s:{-1.f,1.f}){
            V p=clothAt(s*a,y,.011f);
            k.marble(p,{.010f,.010f,.0068f},suit.x,suit.y,brass,11,7);
            if(k.level>=2)k.marble(p+suit.z*.0051f,{.0063f,.0063f,.0032f},suit.x,suit.y,gild,8,5);
        }
        if(major||j>=1){
            auto frog=[&](float u,float off){
                float angle=lerp(-a,a,u);
                return clothAt(angle,y-.018f*sinf(pi*u)+off,.0082f);
            };
            k.seam([&](float u){return frog(u,0);},k.n(5,7,13,18),major?.00392f:.00331f,cord);
            if(major)k.seam([&](float u){return frog(u,.008f);},k.n(5,7,13,18),.0021f,gild);
        }
    }
    if(chair==BASS||chair==HELICON){
        for(float s:{-1.f,1.f}){
            if(chair==HELICON&&s<0)continue;
            auto strap=[&](float u,float v){
                float a=lerp(.919f,-.322f,u)*s+.239f*(v-.5f);
                return clothAt(a,.5f-.388f*u,.016f);
            };
            k.plane(k.n(8,12,19,28),3,strap,hem,.09f);
            for(float j:{.12f,.93f})k.seam([&](float u){return strap(u,j)+suit.z*.0012f;},k.n(9,12,18,22),.00128f,cord);
            V q=strap(.47f,.5f)+suit.z*.006f;
            box(q,unit(suit.x-s*suit.y*.44f)*.027f,unit(suit.y+s*suit.x*.44f)*.014f,suit.z*.004f,brass);
        }
    }
}
inline void Bandman::portrait()const{
    head.face();
    bool major=chair==MAJOR;
    Cap{head,false,major,111+int(chair)}.draw();
    auto& q=head.q;
    float m=head.p.scale;
    if(chair==REED){
        // Soft curled hair beneath a tight hat, quite unlike the older
        // players' clipped sideburns.
        for(int side:{-1,1}){
            float s=side;
            for(int j=0;j<4;j++){
                float h=j*.24f;
                V a=head.place({s*(.114f-.033f*h),-.014f-.080f*h,-.067f-.041f*h});
                k.marble(a,V(.029f,.037f,.041f)*m,q.x,q.y,head.p.hair*(.90f+.10f*cosf(5*h)),16,12);
                if(k.level>0)k.ring(a+q.x*(.018f*s*m),q.z*(.031f*m),q.y*(.027f*m),.0034f*m,head.p.hair*1.31f,12);
            }
            k.marble(head.place({s*.124f,-.069f,-.006f}),V(.0077f,.0106f,.0063f)*m,q.x,q.y,gild,10,8);
        }
    }
    if(major||chair==BASS||chair==SLIDE){
        M tone=major?M(186,165,123,HAIR):head.p.hair;
        for(float s:{-1.f,1.f}){
            float L=major?.079f:chair==SLIDE?.046f:.065f;
            float R=chair==SLIDE?.0039f:chair==BASS?.0138f:.0116f;
            auto curl=[&](float t,float d){
                float x=(.0041f+L*t)*s;
                float y=-.075f-.0027f*t-.0049f*sinf(pi*t)+.0118f*sq(t)*(major?1.f:-.65f)+d;
                return head.at(x,y,.0087f*t+.0058f)+q.z*(.0079f*t*t*m);
            };
            k.tube({{curl(0,0),R*.55f},{curl(.14f,0),R},{curl(.4f,0),R*1.16f},
                    {curl(.64f,0),R},{curl(.87f,0),R*.50f},{curl(1,0),.0003f}},
                   q.y,tone,11,2,.048f,.15f);
            if(k.level>=2)for(int i=0;i<9;i++){
                float d=(i/8.f-.5f)*R*1.5f;
                k.braid(curl(.046f,d)+q.z*(R*.68f),curl(.28f,d)+q.z*R,
                    curl(.55f,d)+q.z*R,curl(.94f,.25f*d)+q.z*R*.2f,
                    .00081f,.00022f,tone*(.81f+.079f*i),5);
            }
        }
    }
    if(chair==BARITONE||chair==HELICON){
        // Fine half spectacles attached to the ears, with the rims
        // crossing the upper cheek when the euphonium player inhales.
        for(float s:{-1.f,1.f}){
            V o=head.place({.054f*s,-.0061f,.115f});
            V x=unit(q.x*.96f-s*q.z*.28f);
            k.ring(o,x*(.038f*m),q.y*(.027f*m),.0021f*head.p.scale,chair==HELICON?brass:coal,k.n(9,13,21,28));
            V a=o+x*(.037f*s*m);V b=head.place({s*.119f,.013f,-.023f});
            k.braid(a,a+q.x*.016f*s,b+q.z*.050f,b,.0027f,.002f,coal,k.n(3,4,6,9));
        }
        k.braid(head.place({-.018f,-.002f,.126f}),head.place({-.011f,.005f,.148f}),
               head.place({.011f,.005f,.148f}),head.place({.018f,-.002f,.126f}),.0022f,.0022f,brass,7);
    }
    // A feather in the bandmaster's badge. Kept short on the men in
    // middle rank where the big winding bell must remain the silhouette.
    if(major||chair==REED||chair==BARITONE){
        V a=head.place({-.122f,.121f,.06f});
        float length=major?.157f:.084f;
        V d=unit(q.y-q.z*.40f-q.x*.195f);
        V b=a+d*length-q.z*(.033f+.012f*bar.beatLift);
        M feather=major?M(174,38,29,VELVET):M(224,210,170,VELVET);
        k.tube({{a,.0067f},{mix(a,b,.28f)+q.z*.015f,.021f,.015f},
                {mix(a,b,.66f)+q.z*.020f,.026f,.016f},{mix(a,b,.89f)+q.z*.014f,.015f,.012f},
                {b,.00063f}},q.x,feather,13,2,.043f,.16f);
        if(k.level>=1)for(int j=0;j<k.n(0,5,13,22);j++){
            float t=j/float(k.n(1,5,13,22)),sign=j%2?1.f:-1.f;
            V p=mix(a,b,.061f+.803f*t)+q.z*(.018f*sinf(pi*t));
            k.braid(p,p+q.x*.021f*sign+q.y*.016f,p+d*.024f+q.x*.027f*sign,
                p+d*.038f+q.x*.020f*sign,.0041f,.00033f,feather*(.8f+.26f*speck(j,19)),4);
        }
        k.marble(a,{.012f,.014f,.010f},q.x,q.y,brass,10,7);
    }
}
inline void Bandman::sleeve(int side,V wrist,V pole)const{
    float s=side;
    V root=body(s*.201f,.424f,.002f),right=suit.x;
    if(dot(pole,pole)<.1f)pole=suit.x*(s*.56f)-suit.y-suit.z*.41f;
    V jointPoint=joint(root,wrist,pole,.29f*g,.266f*g);
    V u=unit(jointPoint-root),f=unit(wrist-jointPoint);
    V crease=jointPoint+(u-f)*.016f;
    k.tube({{root-u*.057f,.020f,.020f},{root-u*.039f,.057f*w,.072f},
             {root,.076f*w,.079f},{mix(root,jointPoint,.29f),.068f*w,.071f},
             {mix(root,jointPoint,.71f),.056f*w,.057f},{jointPoint-u*.025f,.057f,.058f},
             {crease,.051f,.052f},{jointPoint+u*.032f,.028f,.026f}},
             right,cloth,15,2,.045f,.117f);
    V lateral=flat(right,f);
    k.tube({{jointPoint-f*.030f,.034f,.036f},{jointPoint,.053f,.054f},
             {mix(jointPoint,wrist,.21f),.056f,.057f},{mix(jointPoint,wrist,.54f),.051f,.051f},
             {wrist-f*.066f,.044f,.048f},{wrist-f*.027f,.046f,.044f},
             {wrist-f*.013f,.043f,.044f}},lateral,cloth,15,2,.044f,.14f);
    int n=k.n(6,8,11,15);
    rod(wrist-f*.066f,wrist-f*.012f,.0461f,.0448f,lapel,n,true);
    rod(wrist-f*.020f,wrist+f*.0041f,.041f,.038f,hem,n,true);
    for(float t:{.025f,.061f})rod(wrist-f*t,wrist-f*(t+.0041f),.0477f,cord,n,false);
    if(k.level>0){
        V up=flat(suit.z,f);V p=wrist-f*.043f+up*.046f;
        k.marble(p,{.0067f,.0067f,.0051f},lateral,f,gild,8,5);
    }
}
inline void Bandman::grip(int side,V centre,V length,V normal,float radius,V elbow)const{
    float s=side;V axis=unit(length),n=flat(normal,axis),d=unit(cross(axis,n));
    // Choose the thumb side by the way each instrument is held. A baton
    // passes through horizontal on every beat, without reversing the wrist.
    if(chair==MAJOR||(chair==BASS&&side<0))d=-d;
    V palm=centre+n*(radius+.023f)-d*.003f;
    V wrist=palm-d*.046f+n*.010f-Y*.021f;
    sleeve(side,wrist,elbow);
    M skin=head.p.base;
    k.tube({{wrist-d*.015f,.027f,.020f},{wrist,.031f,.023f},
            {palm-d*.009f,.041f,.026f},{palm+d*.013f,.041f,.022f},
            {palm+d*.027f,.034f,.016f},{palm+d*.032f,.023f,.009f}},
          axis,skin,14,2,.019f,.17f);
    int count=k.level?4:2;
    for(int j=0;j<count;j++){
        float a=(j/(count-1.f)-.5f)*.057f;
        float r=k.level?.0103f-.00044f*j:.015f;
        V c=centre+axis*a;
        k.tube({{c+n*(radius+.014f)+d*.017f,r},
                {c+n*(radius*.65f+.009f)+d*(radius+.011f),r},
                {c-n*(radius*.32f)+d*(radius+.009f),r*.93f},
                {c-n*(radius+.007f)+d*(radius*.5f),r*.83f},
                {c-n*(radius+.009f)-d*.004f,r*.38f}},
              axis,dye(skin,head.p.blush,.089f),9,1,.027f,.18f);
    }
    k.tube({{palm+axis*(.023f*s)-d*.020f,.0142f},
            {centre+n*(radius+.008f)+axis*(.043f*s)-d*.017f,.014f},
            {centre+n*.002f+axis*(.037f*s)-d*(radius+.010f),.012f},
            {centre-n*.012f+axis*(.025f*s)-d*(radius+.009f),.0079f}},
             axis,skin,10,1,.031f,.12f);
}
inline void Bandman::keyboardHand(int side,V centre,V pitch,V down,V along,const V* keys,V elbow)const{
    V r=unit(pitch),d=unit(down),a=unit(along);
    V wrist=centre+r*.026f+d*.034f-a*.032f;
    sleeve(side,wrist,elbow);
    M skin=head.p.base;
    k.tube({{wrist+d*.024f,.024f,.019f},{wrist,.033f,.022f},
            {centre+d*.010f,.043f,.023f},{centre-d*.009f,.043f,.024f},
            {centre-d*.026f,.035f,.019f},{centre-d*.035f,.027f,.009f}},
            a,skin,14,2,.022f,.19f);
    for(int i=0;i<3;i++){
        V root=centre-d*.018f+a*((i-1)*.022f);
        V mid=mix(root,keys[i],.47f)-d*(.019f+.005f*(i==1));
        V last=keys[i]-d*.019f+r*.004f;
        k.tube({{root,.0121f},{mid,.011f},{last,.0098f},
                {keys[i]-d*.0069f,.0089f},{keys[i]-d*.0012f,.0047f}},a,skin,10,1,.021f,.13f);
        if(k.level>=2)k.marble(last-d*.005f+r*.008f,{.0056f,.0067f,.0014f},a,d,dye(head.p.pale,skin,.2f),7,5);
    }
    V p=centre+a*.030f;
    k.tube({{p,.0103f},{p-d*.023f-r*.007f,.0098f},{p-d*.024f-r*.021f,.0087f},
            {p-d*.013f-r*.030f,.0053f}},a,skin,9,1,.03f,.19f);
    k.tube({{centre-a*.009f+d*.019f,.0143f},{centre-a*.021f+d*.027f-r*.026f,.014f},
           {centre-a*.011f+d*.024f-r*.052f,.0111f},{centre+d*.016f-r*.062f,.0071f}},a,skin,10,1,.03f,.19f);
}
} // namespace staff
