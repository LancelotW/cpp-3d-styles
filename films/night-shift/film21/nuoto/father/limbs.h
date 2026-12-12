#pragma once
#include "barefoot.h"

namespace father {
constexpr M knitNavy{23,52,85,WOOL},knitCream{245,225,185,WOOL},knitDark{10,31,59,WOOL};
inline M wetKnit(M m,bool wet){return wet?M(m.rgb*V(.80f,.833f,.862f),m.kind):m;}
inline Slice ringAround(V c,V dir,V guide,float w,float h){
    V x=normalTo(guide,dir);
    return {c,x*w,unit(cross(dir,x))*h};
}
// A continuous surface from the iliotibial band over the two condyles,
// the high lateral head of the calf and the Achilles tendon to the foot.
struct LegShape {
    const Frame& f;
    const Sole& l;
    int side;float s;
    V femur,tibia,across,anterior;float flex,charge;
    static constexpr int N=28;
    std::array<Slice,N> rings{};
    LegShape(const Frame& frame,int sign):f(frame),l(frame.foot(sign)),side(sign),s(sign){
        femur=unit(l.knee-l.hip);tibia=unit(l.ankle-l.knee);
        flex=step(.995f,-.31f,dot(femur,tibia));
        charge=(1-flex)*(1-step(.002f,.076f,l.air))*step(97.123f,96.94f,f.t);
        if(f.t>106.5f)charge=step(.009f,.001f,l.air)*(1-flex);
        across=normalTo(f.pelvis.x,unit(femur+tibia));
        anterior=unit(cross(unit(femur+tibia),across));
        V X0=normalTo(across,femur),X1=normalTo(across,tibia);
        V F0=unit(cross(femur,X0)),F1=unit(cross(tibia,X1));
        // Along, breadth, depth, and the shift of each centre from the
        // bone. The knee is broadest just above the tibial plateau.
        constexpr float upper[][5]={
            {-.055f,81,97,1,-10},{.035f,91,102,0,-7},{.147f,94,99,-1,-2},
            {.235f,91,95,-2,1},{.331f,84,91,-1,3},{.411f,78,86,0,3},
            {.468f,76,83,0,5},{.519f,74,80,0,5},{.619f,69,76,-1,5},
            {.742f,61,69,-2,3},{.839f,54,60,-3,2},{.923f,52.3f,55.6f,0,1},
            {.982f,52.6f,54.4f,.5f,2}};
        for(int i=0;i<13;i++){
            auto& h=upper[i];float m=step(.817f,1.17f,h[0]);
            V axis=unit(mix(femur,tibia,m)),x=normalTo(across,axis),z=unit(cross(axis,x));
            V p=mix(l.hip,l.knee,h[0])+x*(h[3]*s*.001f)+z*(h[4]*.001f);
            rings[i]=ringAround(p,axis,x,.001f*h[1],.001f*h[2]);
        }
        constexpr float lower[][5]={
            {.029f,51.4f,53.2f,0,2},{.074f,48.1f,50.4f,0,1},{.138f,48.6f,54,-1,-3},
            {.202f,53.7f,58,-1,-8},{.284f,58.7f,64,-3,-11},{.374f,58.2f,64,-2,-14},
            {.457f,55,58,-2,-15},{.561f,49,53,-1,-14},{.669f,41,48,0,-12},
            {.79f,34,41,0,-7},{.897f,31,38,1,-3},{.957f,33,37,1,-2},
            {1.f,34,38,0,-1},{1.041f,32,36,0,-1},{1.087f,24,29,0,-5}};
        for(int i=0;i<15;i++){
            auto& h=lower[i];float m=step(-.191f,.241f,h[0]);
            V axis=unit(mix(femur,tibia,m)),x=normalTo(across,axis),z=unit(cross(axis,x));
            V p=mix(l.knee,l.ankle,h[0])+x*(h[3]*s*.001f)+z*(h[4]*.001f);
            float heel=step(.953f,1.09f,h[0]);
            p=mix(p,l.boot(0,.048f,-.018f),heel);
            V heading=unit(mix(axis,-l.boot.y,.41f*heel));
            rings[13+i]=ringAround(p,heading,unit(mix(x,l.boot.x,.36f*heel)),.001f*h[1],.001f*h[2]);
        }
    }
    Slice section(float t)const{return interp(rings.data(),N,t/float(N-1));}
    V shank(float a,float t,float pad=0)const{
        auto ring=section(t);
        float ca=cosf(a),sa=sinf(a);
        V u=unit(ring.u),v=unit(ring.v);
        float lateral=ca*s,front=step(.06f,.93f,sa);
        float medial=step(.121f,-.926f,lateral),outer=step(.231f,.857f,lateral);
        // The long outside head ends high. The inner head hangs over
        // the joint like a teardrop. At extension it pulls the patella
        // up the groove, while a loaded bent knee stretches its ligament.
        float hollow=-(.0036f+.0017f*charge)*g(t,10.46f,.97f)*g(lateral,-.186f,.249f)*front;
        float vastus=(.00591f+.00361f*charge)*g(lateral,-.538f,.329f)*g(t,10.019f+.31f*charge,1.12f)
                      +(.00394f+.00347f*charge)*g(lateral,.691f,.339f)*g(t,8.8f,1.343f);
        vastus*=step(-.139f,.701f,sa);
        vastus-=.00227f*g(lateral,.559f,.19f)*g(t,10.86f,.717f)*front;
        float knee=12.037f+.351f*flex-.163f*charge+.064f*s;
        float center=.047f+.077f*flex;
        float h=(t-knee)/1.099f;
        float width=(.447f-.094f*clamp(h,-.711f,.844f));
        float x=(lateral-center)/width;
        float plate=1/(1+sq(sq(x)+sq(h)));
        float cap=(.0097f+.00187f*charge-.0007f*flex)*plate*front;
        cap-=.0023f*g(abs(x),1.243f,.356f)*g(h,.17f,.94f)*front;
        cap+=.00271f*g(t,11.891f-.286f*lateral,.718f)*(outer+.88f*medial)*step(-.77f,.071f,sa);
        cap+=.0024f*g(lateral,-.079f,.321f)*g(t,13.996f,1.176f)*front;
        cap-=(.00129f+.000719f*charge)*g(t,knee+1.314f-.289f*sq(lateral),.178f)*front;
        float ridge=.0049f*g(t,17.15f,3.5f)*g(lateral,-.19f,.193f)*front;
        ridge+=.00291f*g(t,16.91f,2.331f)*g(lateral,.393f,.227f)*front;
        ridge-=.00173f*g(t,17.54f,3.141f)*g(lateral,.041f,.162f)*front;
        float calf=(.0057f*g(t,17.64f,1.58f)*medial+.0037f*g(t,16.68f,1.41f)*outer)*
               step(.311f,-.712f,sa);
        float groove=-.0031f*g(t,21.11f,2.51f)*g(sa,-.51f,.291f);
        float tension=.00173f*g(t,8.4f,2.36f)*(.46f*cosf(5*a)+.7f*sinf(3*a+.81f));
        float tendon=.00413f*g(t,11.32f,1.741f)*g(abs(lateral),.63f,.202f)*step(-.18f,-.836f,sa);
        tendon-=.00277f*g(t,12.201f,.732f)*g(lateral,-.113f,.417f)*step(-.29f,-.816f,sa);
        float skin=hollow+vastus+cap+ridge+calf+groove+tension+tendon;
        float lift=pad+skin+.00033f*sinf(7*a+.67f*t)+.00019f*cosf(11*a-.311f*t);
        V n=unit(u*ca+v*sa);
        V p=ring.p+ring.u*ca+ring.v*sa+n*lift;
        if(side<0&&f.t>=107.61f){
            float d=p.y-.00011f;
            p.y=.00011f+.5f*(d+sqrtf(d*d+.0000011f));
        }
        if(f.shot==KNOCK&&t<16.51f){
            // The contact falls on the two inner femoral condyles.
            // The soft adductors displace upward and away at impact.
            float blow=knock(f.t);
            float shin=step(16.51f,13.f,t);
            float x=s*p.x-.000031f;
            float low=blow*(.0094f*g(t,8.04f,2.61f)-.0018f*g(t,12.29f,.739f))*medial;
            x+=low;
            p.x=s*(.000031f+lerp(x,.5f*(x+sqrtf(x*x+.00000116f)),shin));
        }
        return p;
    }
    V point(float a,float t,float pad=0)const{
        if(t<=22.f)return shank(a,t,pad);
        // The ankle opens directly into the foot. Trace a ring on the
        // heel and instep. Its edge rises over the two malleoli at quite
        // different heights, and the Achilles narrows towards the heel.
        const auto& q=l.boot;SoleForm sole{q,s};
        float h=clamp((t-22.f)*.2f);
        float sn=sinf(a),cs=cosf(a);
        float z=-.4f+64.6f*sn;
        float b=acosf(clamp(.978f*s*cs,-.99f,.99f));
        V top=shank(a,22.f,0);
        V tangent=unit(top-shank(a,21.81f,0));
        V anchor=sole.point(b,z,-.000893f);
        V hinge=q(cs*.0324f,.097f+.0036f*sn,-.0041f+.0426f*sn);
        V outward=unit(q.x*cs+q.z*sn);
        V muscle=top+tangent*(.033f+.0101f*step(.17f,-.71f,sn));
        V control=mix(hinge,anchor,.16f);
        float bony=.0041f*g(h,.746f+.051f*s*cs,.127f)*g(sn,-.109f*s*cs,.337f);
        float groove=.00261f*g(h,.552f,.297f)*step(-.351f,-.864f,sn)*(.77f-1.63f*g(abs(cs),.419f,.261f));
        float tendon=.00179f*g(cs,-.17f*s,.22f)*g(h,.611f,.153f)*step(.31f,.93f,sn);
        return bez(top,muscle,control,anchor,h)+outward*(bony+groove+tendon+pad);
    }
    V normal(float a,float t)const{
        return unit(cross(point(a+.041f,t)-point(a-.041f,t),point(a,t+.041f)-point(a,t-.041f)));
    }
    C tint(float a,float t)const{
        float front=step(-.33f,.97f,sinf(a));
        V c=mix(V(204,136,100),V(189,114,81),.46f*step(15.f,24.f,t));
        float e=cosf(a)*s;
        float flush=(.119f+.25f*g(e,.073f,.591f)*front)*g(t,12.091f+.249f*e,1.492f);
        flush+=.109f*g(t,11.291f,.936f)*g(e,-.69f,.326f)*front+.21f*g(t,24.83f,.94f);
        c=mix(c,V(176,82,60),flush);
        c=mix(c,V(222,157,122),.161f*g(t,11.61f,.67f)*g(e,-.186f,.344f)*front);
        c=mix(c,V(213,151,114),.286f*g(t,18.88f,4.43f)*front);
        c=mix(c,V(149,91,68),.33f*step(5.91f,4.91f,t));
        return c+V(3.7f,3.1f,2.9f)*sinf(8.7f*a+.776f*t+.41f*sinf(12.3f*a));
    }
};
inline void Maker::bareLeg(int side)const{
    const LegShape leg(f,side);float s=side;
    bool near=f.shot==KNOCK;
    auto at=[&](float v){
        if(!near)return lerp(4.3f,27.f,v);
        float q=v*102;
        return q<19?lerp(4.3f,9.76f,q/19):q<=68?lerp(9.76f,15.03f,(q-19)/49):lerp(15.03f,27.f,(q-68)/34);
    };
    auto ring=[&](float u,float v){return leg.point(tau*u,at(v));};
    surface(res(near?75:43,17),res(near?102:69,21),ring,[&](float u,float v,int i,int j){
        return M(leg.tint(tau*u,at(v))*(.986f+.028f*noise(i,j,1937)),SKIN);
    },.031f,true);
    auto trunks=[&](float u,float v,float out=0){
        float q=tau*u,cs=cosf(q),sn=sinf(q);
        float check=step(.1f,-.91f,s*cs);
        float k=5.781f+.18f*sinf(q-.51f*s)-.161f*check;
        float t=lerp(.024f,k,v);
        float wave=.00151f*sinf(5*q+3.71f*t)+.00164f*cosf(7*q-3.62f*t+.31f);
        float hem=.00321f*g(t,5.644f,.251f)-.00141f*g(t,5.07f,.141f);
        float crease=.0037f*sinf(3.8f*t-2.68f*cs+1.21f*sn)*g(t,2.73f,1.19f);
        float thickness=.0041f+out+wave*g(t,4.72f,1.57f)+hem+crease;
        return leg.point(q,t,max(.0024f+out*.71f,thickness));
    };
    M navy=wetKnit(knitNavy,f.wet),cream=wetKnit(knitCream,f.wet);
    surface(res(43,14),res(24,11),[&](float u,float v){return trunks(u,v);},
        [&](float u,float v,int i,int j){return navy*(.98f+.037f*noise(i,j,81));},.073f,true);
    auto trimBand=[&](float u,float v){return trunks(u,.91f+.048f*v,.0017f);};
    patch(res(42,17),res(4,2),trimBand,cream,.046f,true);
    seam([&](float u){return trunks(u,.994f,.00078f);},49,.00179f,knitDark);
    seam([&](float u){return trunks(u,.984f,.00152f);},48,.00074f,M(49,71,97,WOOL));
    seam([&](float u){return trunks(side>0?.018f:.481f,.181f+.72f*u,.00121f);},21,.00163f,knitDark);
    if(lod){
        for(int k=0;k<3;k++)seam([&](float u){
            float a=lerp(.731f,2.39f,u);
            float t=12.941f+.238f*k+.306f*sinf(pi*u)+.073f*sinf(7*u+.31f*k+.41f*s)+.191f*leg.flex;
            return leg.point(a,t,.00032f);
        },24,k?.000176f:.000261f,k==1?M(221,148,106,SKIN):M(173,103,77,SKIN));
        // A few darkening follicles at the kneecaps. The hairs point
        // down the shin and kick sideways in soft curls on the calf.
        Random rnd(1931+side);
        int hairs=trim(f.shot==RUNG||f.shot==COMPANY||f.shot==KNOCK?803:319);
        for(int i=0;i<hairs;i++){
            float q=rnd(-pi,pi),t=rnd(5.93f,24.71f);
            float r=rnd(.000102f,.000271f),length=rnd(.231f,.603f),da=rnd(-.161f,.196f);
            if(sinf(q)>.71f&&abs(t-12.66f)<1.43f&&i%3)continue;
            float rise=rnd(.00041f,.00284f)*(f.wet?.467f:1.f);
            V a=leg.point(q,t,.00026f),b=leg.point(q+da*.36f,t+length*.54f,rise*1.41f);
            V c=leg.point(q+da*.79f,t+length*.87f,rise*.94f);
            V d=leg.point(q+da,t+length,.00021f+rise*.17f);
            M pigment=fade(M(59,33,25,HAIR),M(179,124,91,HAIR),rnd(.19f,.891f));
            cord(a,b,c,d,r,.000061f,pigment,4);
            if(lod>=3&&i%4==0)line(a,leg.point(q+.016f,t,.00033f),r*1.4f,fade(sienna,flesh,.45f));
        }
    }
    bareFoot(side);
}
struct ArmShape {
    const Frame& f;const Arm& h;float s;
    V crease,axis1,axis2;float folded;
    static constexpr int count=22;
    std::array<Slice,count> stations{};
    ArmShape(const Frame& q,int side):f(q),h(q.hand(side)),s(side){
        V a=unit(h.elbow-h.shoulder),b=unit(h.wrist-h.elbow);
        axis1=a;axis2=b;
        folded=step(.996f,-.641f,dot(a,b));
        V bend=normalTo(b,a);
        crease=unit(b-a);
        V width=carried(f.coat.x,-f.coat.y,a);
        V outer=carried(width,a,unit(a+b));
        V guide=carried(width,a,b);
        V hand=carried(h.across,h.forth,b);
        if(dot(hand,guide)<0)hand=-hand;
        constexpr float shoulder[][4]={
            {-.196f,5,9,0},{-.172f,28,35,0},{-.114f,49,57,0},
            {-.021f,61.5f,69,0},{.094f,62.1f,69.4f,0},{.177f,59,66,0},
            {.281f,54.1f,59.7f,1},{.384f,51.8f,55.1f,2},{.531f,48.2f,54.6f,2},
            {.677f,44.2f,50.6f,2},{.814f,39.9f,44.8f,0},{.934f,37.8f,39.8f,0}};
        constexpr float fore[][4]={
            {.0f,38.4f,38.2f,0},{.083f,37.8f,39,0},{.199f,40.6f,43,0},
            {.297f,42.4f,44.5f,0},{.419f,39.9f,42,0},{.591f,33.8f,34.7f,0},
            {.764f,30.2f,27.8f,0},{.882f,29.1f,23.5f,0},{.97f,30.3f,22.8f,0},{1.053f,32.9f,23.2f,0}};
        for(int i=0;i<12;i++){
            auto& knot=shoulder[i];float t=knot[0],pivot=step(.719f,1.279f,t);
            V p=mix(h.shoulder,h.elbow,t)+bend*(knot[3]*.001f);
            p+=crease*(folded*.0127f*g(t,1.f,.15f));
            V axis=unit(mix(a,b,pivot));
            V x=normalTo(mix(width,outer,pivot),axis);
            stations[i]=ringAround(p,axis,x,knot[1]*.001f,knot[2]*.001f);
        }
        for(int i=0;i<10;i++){
            auto& knot=fore[i];float t=knot[0],pivot=step(-.281f,.288f,t);
            V p=mix(h.elbow,h.wrist,t)+bend*(knot[3]*.001f);
            p+=crease*(folded*.0127f*g(t,0,.171f));
            V axis=unit(mix(a,b,pivot));
            V x=unit(mix(outer,guide,pivot));
            x=normalTo(mix(x,hand,step(.179f,.858f,t)),axis);
            stations[i+12]=ringAround(p,axis,x,knot[1]*.001f,knot[2]*.001f);
        }
    }
    Slice at(float t)const{return interp(stations.data(),count,t/float(count-1));}
    V point(float a,float t,float extra=0)const{
        auto r=at(t);float ca=cosf(a),sn=sinf(a);
        V n=unit(r.u*ca+r.v*sn);
        // The biceps and triceps part at a shallow groove and the point
        // of the olecranon projects backwards from the crook. All three
        // follow the actual direction of flexion, including under water.
        float u=dot(n,crease),v=ca*s;
        float inner=step(.06f,.97f,u),back=step(-.18f,-.971f,u);
        float bicep=(.0049f+.0055f*folded)*g(t,8.83f-.34f*folded,1.37f)*inner;
        bicep+=.0028f*g(t,7.06f,.81f)*step(.08f,.91f,v);
        bicep-=.0021f*g(t,8.8f,1.59f)*g(u,.436f,.24f);
        float triceps=.0049f*g(t,8.2f,1.89f)*back+.0027f*g(t,9.711f,1.23f)*g(u,-.61f,.29f);
        float hinge=(.0049f+.0036f*folded)*g(t,12.06f,.718f)*back;
        hinge+=.0034f*g(t,11.471f,.649f)*g(u,-.208f,.36f);
        hinge-=.0033f*folded*g(t,11.916f,.319f)*inner;
        float ulna=.00227f*g(t,16.09f,3.19f)*g(ca,-.46f*s,.27f)*step(.13f,-.61f,sn);
        float tendon=(.00091f+.00047f*folded)*g(t,17.07f,2.61f)*sinf(4*a+.37f*t);
        tendon+=.0039f*g(t,14.457f,1.712f)*g(v,.51f,.46f)*step(-.19f,.86f,sn);
        float wrist=.00186f*g(t,18.802f,.57f)*g(ca,.87f*s,.34f);
        return r.p+r.u*ca+r.v*sn+n*(extra+bicep+triceps+ulna+tendon+wrist+hinge);
    }
};
inline void Maker::bareArm(int side)const{
    const ArmShape arm(f,side);
    bool close=f.shot==FINGERS&&side<0;
    surface(res(close?102:34,11),res(close?61:39,17),[&](float u,float v){return arm.point(tau*u,lerp(6.54f,19.f,v));},
        [&](float u,float v,int i,int j){
            float t=lerp(6.54f,19.f,v);
            C c=mix(V(211,143,107),V(199,127,89),step(5.27f,10.f,t));
            float hinge=dot(unit(arm.at(t).at(tau*u)-arm.at(t).p),arm.crease);
            c=mix(c,V(165,89,62),(.142f+.265f*step(.18f,-.86f,hinge))*g(t,12.f+.19f*hinge,.89f)
                                  +.086f*g(t,19.73f,.28f));
            c=mix(c,V(216,144,105),.32f*g(t,19,1.86f));
            return M(c*(.985f+.027f*noise(i,j,87)),SKIN);
        },.049f,true);
    if(lod){
        Random rnd(1948+side);
        for(int k=0;k<trim(f.shot==FINGERS?363:191);k++){
            float a=rnd(-pi,pi),t=rnd(8.1f,18.95f),h=rnd(.0005f,.00167f);
            if(t<12&&k%3)continue;
            V b=arm.point(a,t,.00018f),c=arm.point(a+.077f,t-.26f,h*1.77f),
              d=arm.point(a+.043f,t-.43f,h*.91f),e=arm.point(a-.079f,t-.47f,.00038f);
            cord(b,c,d,e,rnd(.000101f,.000202f),.00004f,
                 fade(umber,M(174,128,94,HAIR),rnd(.29f,.91f)),5);
        }
        if(!close)for(int k=0;k<3;k++){
            const auto ring=arm.at(18.797f);
            float angle=atan2f(dot(unit(ring.v),arm.h.inner),dot(unit(ring.u),arm.h.inner));
            seam([&](float u){
                float a=angle+lerp(-1.061f+.011f*k,.941f-.127f*k,u);
                float t=18.589f+.132f*k+.169f*sinf(4.9f*u+.616f*k)+.047f*sinf(10.6f*u);
                return arm.point(a,t,.00019f);
            },29,k==0?.000196f:.000158f,k==1?M(213,142,103,SKIN):M(185,114,85,SKIN));
        }
    }
    hand(side);
}
} // namespace father
