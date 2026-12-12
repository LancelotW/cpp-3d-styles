#pragma once
#include "limbs.h"
namespace father {
// One knitted piece, two very narrow shoulder straps and the waistband
// that fitted him last summer in 1934. The ribs allow it a very small
// amount of give at the stomach. Each front hoop follows the body.
struct Singlet {
    const Frame& f;
    struct Girth {float y,w,front,back;};
    inline static constexpr Girth pattern[]={
        {-.144f,.121f,.066f,.089f},{-.138f,.158f,.109f,.119f},
        {-.109f,.177f,.131f,.142f},{-.041f,.185f,.145f,.155f},
        {.018f,.188f,.168f,.153f},{.057f,.185f,.177f,.144f},
        {.084f,.183f,.185f,.138f},{.108f,.180f,.183f,.132f},
        {.126f,.181f,.185f,.13f},{.138f,.184f,.192f,.128f},
        {.156f,.191f,.211f,.127f},{.197f,.197f,.228f,.128f},
        {.232f,.198f,.231f,.128f},{.273f,.194f,.220f,.127f},
        {.312f,.19f,.196f,.127f},{.359f,.193f,.178f,.133f},
        {.391f,.197f,.174f,.138f},{.429f,.204f,.166f,.136f},
        {.466f,.212f,.151f,.129f},{.498f,.217f,.137f,.117f},
        {.525f,.207f,.126f,.105f},{.548f,.191f,.116f,.096f},
        {.565f,.164f,.105f,.087f},{.573f,.143f,.098f,.082f},
        {.583f,.115f,.089f,.077f},{.594f,.094f,.081f,.073f},
        {.607f,.078f,.075f,.068f},{.619f,.066f,.069f,.065f}};
    Girth ring(float y)const{
        constexpr int n=sizeof(pattern)/sizeof(Girth);
        int i=0;while(i<n-2&&pattern[i+1].y<y)++i;
        auto a=pattern[max(0,i-1)],b=pattern[i],c=pattern[i+1],d=pattern[min(n-1,i+2)];
        float k=clamp((y-b.y)/(c.y-b.y));
        float held=f.inhale*g(y,.195f,.175f);
        float rib=f.puff*g(y,.395f,.166f);
        // Over the hard belt the knitted wool has had to give, most of all
        // just under the navel. This same pattern also fits the towel.
        float round=g(y,.210f,.089f)*step(.112f,.193f,y)*(1-.214f*f.inhale);
        return {y,spline(a.w,b.w,c.w,d.w,k)+.012f*round-.014f*held+.0037f*rib,
             spline(a.front,b.front,c.front,d.front,k)+.038f*round-.037f*held+.0074f*rigid(rib)+.0019f*sin(3.4f*f.t)*g(y,.224f,.137f),
             spline(a.back,b.back,c.back,d.back,k)-.0034f*held+.0021f*rib};
    }
    static float rigid(float x){return clamp(x,-.6f,1.f);}
    float high(float a)const{
        float c=cosf(a),s=sinf(a);
        return .358f+.041f*step(-.05f,.91f,c)+.021f*g(abs(s),.595f,.217f)
              +.024f*step(.05f,-.93f,c)-.017f*g(s,.0f,.36f)*step(.2f,1,c);
    }
    V body(float a,float y,float offset=0,bool cloth=false)const{
        auto p=ring(y);float sn=sinf(a),cs=cosf(a),side=sn>0?1.f:-1.f;
        float x=p.w*sn,d=abs(x);
        float z=(cs>0?p.front:p.back)*cs;
        float fw=step(-.12f,.43f,cs),bw=step(.12f,-.39f,cs);
        const Arm& arm=f.hand(side>0?1:-1);
        V drawArm=f.coat.rel(arm.shoulder);
        float lean=step(.336f,.529f,y)*step(.022f,.177f,d);
        float chest=.0107f*g(d,.089f,.074f)*g(y,.423f+.33f*arm.shrug,.052f)
            -.0051f*g(x,.0f,.013f)*g(y,.463f,.068f);
        chest-=.0032f*g(y,.394f+.084f*d,.0111f)*g(d,.089f,.049f);
        float line=.522f+.068f*d+.01041f*sinf(26.f*d-.816f);
        float clav=.0059f*g(y,line,.012f)*g(d,.088f,.087f);
        clav-=.0034f*g(y,line+.018f,.012f)*g(d,.081f,.077f);
        clav-=.0053f*g(y,.537f,.021f)*g(x,.003f,.020f);
        float draw=f.inhale;
        float scapula=(.0086f+.0057f*draw)*g(d,.089f-.0163f*draw,.061f-.008f*draw)*g(y,.44f+.0075f*draw,.078f);
        scapula-=(.0047f+.0023f*draw)*g(x,.001f,.013f)*g(y,.41f,.159f);
        scapula+=.00326f*draw*g(y,.497f-.39f*(d-.043f),.025f)*g(d,.088f,.073f);
        scapula-=.0021f*draw*g(d,.157f,.032f)*g(y,.46f,.052f);
        float nip=.006f*g(d,.114f,.063f)*g(y,.331f,.051f);
        float fold=.0021f*sinf(16*a+4.13f*y)*g(y,.151f,.041f)+.0023f*cosf(13*a-.17f*side)*g(y,.334f,.061f);
        fold+=.00093f*cosf(7*a+126.f*y+2.1f*sinf(a))*g(y,.19f,.063f);
        fold+=.00127f*sinf(28*a-33*y+.6f)*g(y,.057f,.072f);
        float navel=.0023f*g(y,.210f,.014f)*g(x,-.001f,.014f);
        z+=fw*(chest+clav-.34f*nip-navel)-bw*scapula;
        float skin=.00046f*sinf(5.37f*a+9.71f*y+.731f)*g(y,.406f,.21f);
        float seam=offset+skin+(cloth?fold:0.f);
        x+=seam*sn;z+=seam*cs;
        // The collar bone rolls with the shoulder blade. Do not anchor
        // either end of the straps to the camera-facing outline.
        z+=.55f*drawArm.z*lean;
        float arch=-.0054f*g(d,.178f,.059f)*g(y,.55f,.052f);
        arch+=arm.shrug*step(.279f,.529f,y)*step(.042f,.175f,d);
        arch+=f.breath*step(.104f,.531f,y);
        if(f.t>=73.25f&&f.t<106.52f){
            // The front of his too-tight costume moves fractionally later
            // than the ribs. The belt makes a hard stop to this excursion.
            float slack=step(.126f,.193f,y)*step(.382f,.232f,y)*fw;
            x+=f.bank*.0041f*slack;
            arch+=f.twist*.0086f*slack;
            z-=f.twist*.0052f*slack;
        }
        float down=step(.13f,-.091f,y);
        V point{x,y+arch,z};
        // Sit the bottom edge on the hips as the trunk pitches forward.
        return mix(f.coat(point),f.pelvis(point),down);
    }
    V front(float x,float y,float z=0)const{
        float a=asinf(clamp(x/ring(y).w,-.997f,.997f));
        return body(a,y,0,y<.414f)+f.coat.z*z;
    }
    float shoulder(float d)const{
        float a=.522f,b=.619f;
        for(int i=0;i<11;i++){float y=.5f*(a+b);if(ring(y).w>d)a=y;else b=y;}
        return .5f*(a+b);
    }
    V strapRaw(int side,float u,float v,float up=0)const{
        float s=side;
        float w=.0322f-.0061f*sinf(pi*v)+.0076f*g(v,.035f,.053f);
        float x=s*(.114f+.0147f*sinf(v*pi)+.012f*v)+w*(u-.5f);
        float h=shoulder(abs(x));
        float bottom=.366f-.017f*v;
        float y=bottom+(h-bottom)*sinf(pi*v);
        float angle=asinf(clamp(x/ring(y).w,-.999995f,.999995f));
        if(v>.5f)angle=s*pi-angle;
        V p=body(angle,y,.0041f+.0011f*sinf(pi*u)+.0013f*step(.133f,0.f,v));
        V n=unit(f.coat.y*sinf(pi*v)+f.coat.z*cosf(pi*v)+f.coat.x*(s*.16f));
        return p+n*(.0037f+up);
    }
    V strap(int side,float u,float v,float up=0)const{
        const Arm& h=f.hand(side);
        V p=strapRaw(side,u,v,up);
        if(side>0&&h.pinch>.00001f){
            V mask=strapRaw(side,.51f,.155f);
            float influence=step(.055f,.155f,v)*step(.479f,.155f,v);
            V pull=h.grip-mask;
            // A thumb can lift this loop, never draw it through the chest.
            float safe=step(-.007f,.004f,dot(pull,f.coat.z));
            p+=limit(pull,.148f)*(influence*h.pinch*safe*(1-.119f*sq(2*u-1)));
            p+=f.coat.x*(.0037f*f.strap*sinf(u*pi+v*23.4f)*influence);
        }
        return p;
    }
};
inline void Maker::torso()const{
    const auto& B=f.coat;Singlet s{f};
    M navy=wetKnit(knitNavy,f.wet),cream=wetKnit(knitCream,f.wet);
    auto upper=[&](float u,float v){return s.body((u-.5f)*tau,lerp(.325f,.574f,v));};
    surface(res(78,31),res(44,14),upper,[&](float u,float v,int i,int j){
        float a=(u-.5f)*tau,y=lerp(.325f,.574f,v),cs=cosf(a);
        float x=s.ring(y).w*sinf(a);
        C dye=mix(V(212,143,107),V(201,130,96),step(.37f,.56f,y));
        dye=mix(dye,V(181,93,69),.23f*g(abs(x),.171f,.048f)*g(y,.553f,.081f));
        dye=mix(dye,V(184,109,82),.41f*g(y,.547f,.021f)*g(x,0,.024f)*step(.41f,.91f,cs));
        return M(dye*(.987f+.024f*noise(i,j,1932)),SKIN);
    },.044f,true);
    // A broad insertion under the ears, two sternocleidomastoid ridges
    // and the small travelling prominence of a swallowed breath.
    V lower=B(0,.574f+f.breath,.005f);
    V jaw=f.head(.001f,-.039f,-.017f);
    bool portrait=stage::duetPortrait(f.shot);
    float gulp=wave(84.571f,84.912f,84.944f,85.311f,f.t)+wave(90.527f,90.686f,90.791f,91.097f,f.t);
    auto creases=[&](float a,float v){
        float k=cosf(a),s=sinf(a);
        float flow=.389f+.068f*s+.0327f*cosf(3*a+.19f)+.009f*sinf(7.1f*a);
        float fold=g(v,flow,.023f)+.63f*g(v,flow+.07f-.024f*s,.019f);
        return fold*step(.31f,.84f,k)*(.74f-.39f*gulp);
    };
    auto neck=[&](float u,float v){
        float a=(u-.5f)*tau,ca=cosf(a),sa=sinf(a);
        V base=s.body(a,.574f);
        V side=unit(mix(B.x,f.head.x,.55f)),front=unit(mix(B.z,f.head.z,.47f));
        V chin=jaw+side*(sa*.0601f)+front*(ca*.0614f);
        V ledge=s.body(a,.587f);
        V nape=mix(lower,jaw,.515f)+side*(sa*.0618f)+front*(ca*.0641f);
        // The nuchal muscles sweep backwards below the hairline, while
        // the two anterior tendons run from under each ear to the notch.
        V slope=ledge+(ledge-base)*(.64f-.169f*ca);
        slope+=B.y*(.0057f*step(.13f,-.826f,ca));
        V trace=bez(base,slope,nape,chin,v);
        float pull=dot(B.z,f.head.x)*sa;
        float band=.251f+.677f*v-.078f*pull;
        float muscle=(.0043f-.00161f*pull)*g(abs(sa),band,.139f)*step(.04f,.59f,ca);
        muscle-=.00174f*g(abs(sa),band+.211f,.158f)*step(.091f,.73f,ca);
        muscle+=.00261f*g(abs(sa),.75f,.246f)*g(v,.45f,.334f)*step(.11f,-.64f,ca);
        float apple=(.00571f+.00331f*gulp)*g(sa,-.013f,.214f)*g(v,.441f+.191f*gulp,.127f)*step(.23f,1,ca);
        float growing=step(0,.17f,v);
        if(portrait){
            // Sink the side of the column behind the jaw. The tendon
            // travels diagonally from the breastbone to behind the ear,
            // gathering on the inside of a turn. Keep both seams fixed.
            float waist=g(v,.437f,.312f)*growing*step(1,.75f,v);
            float angle=abs(a),lead=.31f+1.343f*step(-.18f,1.04f,v)-.203f*pull;
            float ridge=g(angle,lead,.193f+.104f*v)-.45f*g(angle,lead+.294f,.173f);
            trace-=side*(sa*.0107f*waist)+front*(ca*(.0102f+.0042f*step(.23f,-.69f,ca))*waist);
            trace+=B.y*(.0035f*waist*step(.01f,-.68f,ca));
            muscle+=(.0057f-.0019f*pull)*ridge*waist;
            muscle+=.0038f*g(angle,2.29f,.388f)*waist;
            apple+=.0027f*gulp*g(sa,0,.236f)*g(v,.493f+.17f*gulp,.16f)*step(.1f,.82f,ca);
        }
        return trace+(side*(sa*muscle)+front*(ca*(muscle+apple-.00069f*creases(a,v))))*growing;
    };
    surface(res(78,31),res(29,11),neck,[&](float u,float v,int i,int j){
        float a=(u-.5f)*tau,shadow=.53f*step(.402f,.91f,v);
        if(portrait){
            float jawline=step(.19f,.723f,v)*step(-.67f,.381f,cosf(a));
            shadow+=.79f*jawline+.34f*g(abs(a),.54f+1.38f*v,.198f)*g(v,.356f,.24f);
        }
        return M(mix(V(201,130,96),V(178,107,84),shadow)*(.989f+.021f*noise(i,j,184)-.048f*creases(a,v)),SKIN);
    },.037f,true);
    // The deltoid has a continuous insertion into breast and shoulder
    // blade. Its top lies low against the collar bone at rest and rotates
    // with the arm during the salute. The axilla follows a shorter curve.
    for(int side:{-1,1}){
        ArmShape arm(f,side);float sign=side;
        V outward=B.x*sign;
        V limb=unit(arm.h.elbow-arm.h.shoulder);
        auto join=[&](float u,float v){
            float phi=tau*u,top=cosf(phi),fore=sinf(phi);
            float height=.483f+.0877f*top-.0093f*max(0.f,fore)*max(0.f,-top);
            float a=sign*(.5f*pi-.718f*fore);
            float t=side>0?phi:pi-phi;
            V base=s.body(a,height,-.00087f);
            V end=arm.point(t,6.54f);
            float arch=step(-.57f,.961f,top);
            float inside=step(.137f,-.961f,top);
            float ahead=step(.39f,.99f,abs(fore));
            float raised=step(-.823f,-.02f,dot(limb,B.y));
            float along=dot(limb,B.z);
            // The scapular spine slopes to the acromion. The next curve
            // rounds over the deltoid, whose insertion follows the arm.
            // The actual tangent of the first arm section prevents a step
            // in the reflected sky as he sweeps the arm into the air.
            V ledge=base+outward*(.018f+.0418f*arch+.013f*raised)
                        +B.y*((-.0142f+.0257f*raised)*arch+.0067f*inside)
                        +B.z*(fore*(.003f+.0091f*arch)+.036f*along*arch);
            V tangent=unit(arm.point(t,6.697f)-end);
            float arc=.0351f+.076f*arch+.004f*ahead;
            V back=end-tangent*arc+outward*(.0061f*arch-.005f*inside);
            ledge+=B.y*(arm.h.shrug*.26f+.0041f*step(-.113f,.671f,dot(limb,B.y))*arch);
            float dl=.0047f*sin(v*pi)*ahead*g(v,.388f,.252f);
            float pull=.0037f*step(.214f,.977f,fore)*g(v,.344f+.144f*top,.183f);
            return bez(base,ledge,back,end,v)+outward*dl-B.z*pull;
        };
        surface(res(34,11),res(17,8),join,[&](float u,float v,int i,int j){
            float angle=tau*u,top=cosf(angle);
            V dye=mix(V(206,135,99),V(207,136,96),v);
            dye=mix(dye,V(186,115,84),.31f*g(v,.084f,.203f)*step(.01f,-.94f,top));
            return M(dye*(.991f+.017f*noise(i,j,296)),SKIN);
        },.039f,true,side<0);
    }
    if(lod){
        Random rng(1962);
        int fuzz=trim(f.shot==COURAGE?407:273);
        for(int i=0;i<fuzz;i++){
            float y=rng(.389f,.527f),maxX=.038f+.04f*g(y,.426f,.053f);
            float x=rng(-maxX,maxX);
            V a=s.front(x,y,.00051f);
            float bend=rng(-.0053f,.0067f),rise=rng(.004f,.013f);
            V b=s.front(x+bend,y+rise*.43f,.00241f),c=s.front(x+bend*1.43f,y+rise,.002f);
            V d=s.front(x+bend*.681f,y+rise,.00074f);
            cord(a,b,c,d,rng(.000083f,.000231f),.000041f,fade(umber,M(181,129,97,HAIR),rng(.21f,.897f)),5);
        }
    }
    // The knit hoops are cut along physical horizontal courses, each one
    // 31.8 mm high. On the belly they dip and go taut. The neckline cuts
    // through the last course under each arm.
    auto shelf=[&](float a,float t){
        float front=step(.13f,.911f,cosf(a));
        float sag=.0241f*g(t,.09f,.137f)*front+.0031f*sinf(3*a+.27f)+.0024f*cosf(4*a-7*t);
        float body=step(-.072f,.049f,t)*step(.301f,.178f,t);
        return min(s.high(a),.131f+t-sag*body);
    };
    auto course=[&](float u,float t,float pad=0){
        float a=(u-.5f)*tau;
        float y=shelf(a,t),x=cosf(a);
        float fold=.00121f*cosf(14*a+37.31f*t)*g(y,.154f,.029f);
        float grip=.00221f*g(y,.132f,.0117f)+.00279f*g(y,s.high(a),.012f);
        return s.body(a,y,.0037f+fold+grip+pad,true);
    };
    for(int k=0;k<10;k++){
        M colour=k%2?navy:cream;
        surface(res(81,33),res(6,3),[&](float u,float v){return course(u,(k+v)*.0318f-(k==0?.027f*(1-v):0));},
            [&](float u,float v,int i,int j){
                float ribs=.984f+.027f*noise(i,j,k)+.0091f*sinf(u*tau*43.f+v*.43f);
                return colour*ribs;
            },.051f,true);
        if(lod>=2&&k<9)seam([&](float u){return course(u,(k+.984f)*.0318f,.00046f);},98,.000391f,colour*.88f);
    }
    auto trimNeck=[&](float u,float v,float up=0.f){
        float a=(u-.5f)*tau;return s.body(a,s.high(a)+.015f*(v-.674f),.0084f+up+.001f*sinf(v*pi),true);
    };
    patch(res(88,26),res(6,3),[&](float u,float v){return trimNeck(u,v);},navy,.061f,true);
    seam([&](float u){return trimNeck(u,.792f,.00041f);},117,.00173f,cream);
    seam([&](float u){return trimNeck(u,.987f,.00041f);},119,.00141f,knitDark);
    // The cut of the very high-waisted trunks cuffs at mid-thigh. Its
    // lower join lies inside the knitted leg panels.
    auto seat=[&](float u,float v){
        float a=(u-.5f)*tau;
        float low=-.117f+.017f*sq(cosf(a))+.016f*g(sinf(a),.0f,.24f);
        float y=lerp(low,.124f-.013f*g(a,.01f,.896f),v);
        float ridge=.00297f*cosf(21*a+.41f)*g(y,.071f,.021f)+.0019f*sinf(7*a-14*y)*g(y,-.007f,.074f);
        return s.body(a,y,.00493f+ridge,true);
    };
    patch(res(67,27),res(23,11),seat,navy,.066f,true,false,.026f);
    patch(res(57),res(6),[&](float u,float v){return mix(seat(u,0),f.pelvis(0,-.111f,0),v);},navy,.081f,true);
    auto belt=[&](float u,float v,float extra=0.f){
        float a=(u-.5f)*tau;
        float y=.091f+.049f*v-.013f*g(a,.01f,.896f);
        return s.body(a,y,.009f+.00166f*sinf(pi*v)+extra,true);
    };
    patch(res(92,27),res(9,4),[&](float u,float v){return belt(u,v);},knitDark,.064f,true);
    for(float t:{.121f,.828f})seam([&](float u){return belt(u,t,.00089f);},117,.00173f,cream);
    seam([&](float u){return belt(u,.023f,.00061f);},117,.00186f,navy);
    seam([&](float u){return belt(u,.999f,.00061f);},117,.00186f,navy);
    if(lod)for(int k=0;k<9;k++){
        if(k==4)continue;
        float x=.5f+(k-4)*.0291f;
        V p=belt(x,.467f,.00187f),n=unit(p-B(0,.11f,0)),r=normalTo(B.x,n);
        stud(p,r,B.y,{.0042f,.0042f,.0017f},M(173,127,79,BRASS),10,6);
        stud(p+n*.00167f,r,B.y,{.0026f,.00271f,.0012f},knitDark,9,5);
    }
    auto buckle=[&](float x,float y){return belt(.501f+.0329f*x,.472f+.357f*y,.0051f);};
    for(int h:{-1,1}){
        rod(buckle(-1,h),buckle(1,h),.00276f,M(193,154,99,BRASS),res(9,5));
        rod(buckle(h,-1),buckle(h,1),.00276f,M(193,154,99,BRASS),res(9,5));
    }
    rod(buckle(-1,.02f),buckle(.49f,.023f)+B.z*.0017f,.00196f,M(211,175,125,BRASS),res(8,5));
    for(int side:{-1,1}){
        float sign=side;
        auto strap=[&](float u,float v,float out=0.f){return s.strap(side,u,v,out);};
        patch(res(13,5),res(66,29),[&](float u,float v){return strap(u,v);},navy,.047f);
        for(float u:{.072f,.926f}){
            seam([&](float v){return strap(u,v,.00091f);},71,.00191f,cream);
            seam([&](float v){return strap(.5f+(u-.5f)*1.174f,v,.00033f);},74,.00152f,knitDark);
        }
        if(lod>=2)for(int i=1;i<5;i++){
            float u=.063f+.171f*i;
            seam([&](float v){return strap(u,v,.00021f);},98,.00042f,M(42,63,90,WOOL),true);
        }
        // Cream ceramic buttons with indigo crossed thread.
        V button=strap(.5f,.059f,.0032f);
        V n=unit(button-B(0,.397f,0)),r=normalTo(B.x,n),v=cross(n,r);
        stud(button,r,v,{.0122f,.0122f,.0044f},cream,19,9);
        stud(button+n*.0037f,r,v,{.0093f,.0093f,.00159f},M(210,187,146,IVORY),16,8);
        for(int j:{-1,1})line(button+n*.0057f-r*.0036f+v*(j*.00276f),
                 button+n*.00576f+r*.0036f-v*(j*.00276f),.00091f,navy);
        auto flank=[&](float u,float h){
            float a=sign*(pi*.5f+h+.041f*sinf(6.41f*u+.31f));
            float y=lerp(-.043f,.357f,u);
            return s.body(a,y,.0077f,true);
        };
        seam([&](float u){return flank(u,0);},46,.00174f,knitDark);
        if(lod)seam([&](float u){return flank(u,.011f);},71,.00064f,M(121,139,159,WOOL),true);
    }
}
} // namespace father
