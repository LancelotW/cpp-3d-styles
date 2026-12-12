#pragma once
#include "chisel.h"
#include "portrait.h"

namespace staff {
struct Hands {
    Carve k; Paintbox skin;
    void finger(V a,V b,V c,V tip,V side,V outward,float r,int jointCount=3)const{
        V u=unit(b-a),v=unit(c-b),w=unit(tip-c);
        V x=flat(side,w),normal=unit(cross(x,w));
        if(dot(outward,normal)<0)normal=-normal;
        M base=dye(skin.base,skin.blush,.10f);
        if(k.level<2){
            k.tube({{a,r},{b,r*.94f},{c,.77f*r},{tip,.36f*r}},side,base,7,1,.0f);
            return;
        }
        // The three polished bone plugs are filed flatter next to the
        // inside of the hand. A single moving skin surrounds the hinges.
        k.tube({{a-u*r*.73f,r*.80f,r*.85f},{a,r*1.08f,r*1.11f},
            {mix(a,b,.53f),r*.94f,r*.96f},{b-u*r*.44f,r,r*1.02f},
            {b,r*.99f,r*1.07f},{b+v*r*.47f,r*.94f,r*.95f},
            {mix(b,c,.6f),r*.84f,r*.88f},{c,r*.87f,r*.88f},
            {mix(c,tip,.48f),r*.86f,r*.79f},{mix(c,tip,.79f),r*.77f,r*.67f},
            {tip,r*.29f,r*.34f},{tip+w*r*.067f,r*.042f,r*.063f}},
             side,base,12,2,.022f,.16f);
        V centre=mix(c,tip,.55f);
        auto nail=[&](float u,float v){
            float h=(u-.5f)*1.36f,d=(v-.5f)*1.30f;
            return centre+(x*(d*sqrtf(max(.2f,1-.57f*h*h)))+w*h+normal*(.798f-.43f*d*d-.15f*h*h))*r;
        };
        k.plane(k.face(7,3),k.face(6,3),nail,dye(skin.pale,skin.blush,.19f),.105f);
        k.seam([&](float t){return nail(.886f,.12f+.76f*t)+normal*r*.024f;},6,r*.054f,M(244,191,142,PAINT));
        if(k.level<3)return;
        for(int hinge=0;hinge<jointCount-1;hinge++){
            V d=hinge?unit(v+w):unit(u+v),f=flat(side,d),n=unit(cross(f,d));
            if(dot(outward,n)<0)n=-n;
            V o=hinge?c:b;
            for(int j=-1;j<=1;j+=2){
                V m=o+n*(r*(hinge?.842f:.994f))+d*(r*.18f*j);
                k.braid(m-f*r*.62f-n*r*.19f,m-f*r*.3f+n*r*.069f,m+f*r*.26f+n*r*.16f,
                  m+f*r*.65f-n*r*.18f,.00047f,.00021f,j==1?skin.pale:dye(skin.dark,skin.blush,.28f),5);
            }
        }
    }
    void bicep(V shoulder,V elbow,V wrist,V axis,V handDirection)const{
        V a=unit(elbow-shoulder),b=unit(wrist-elbow);
        float theta=acosf(sat(dot(a,b),-.996f,.999f));
        V axisArm=unit(cross(a,b));
        if(dot(axisArm,axisArm)<.81f)axisArm=flat(axis,a);
        V normalA=unit(cross(axisArm,a));
        float upper=len(shoulder-elbow),lower=len(wrist-elbow);
        float lead=sat(.059f*tanf(.5f*theta),.012f,.416f*min(upper,lower));
        float radius=lead/tanf(theta*.5f);
        V flex=elbow-a*lead+normalA*radius;
        float width=min(.0475f,radius*.899f);
        float side=dot(axis,shoulder-V(3.85f,shoulder.y,9.24f))>0?1.f:-1.f;
        M tan=dye(skin.base,skin.pale,.042f);
        // One skin from the head of the humerus to the heel of the hand.
        // The inside of the elbow compresses against the changing bend
        // radius while the outer contour rolls over the point of the bone.
        struct ArmRing {V p,x,inside;float w,outer,inner,flush;};
        auto section=[&](float v)->ArmRing{
            if(v<.396f){
                float t=v/.396f;
                float w=curve(t,{{0,.002f},{.065f,.043f},{.153f,.069f},
                    {.274f,.080f},{.420f,.075f},{.62f,.068f},{.80f,.060f},{1,.051f}});
                float d=curve(t,{{0,.002f},{.068f,.037f},{.145f,.060f},
                    {.281f,.074f},{.453f,.072f},{.679f,.067f},{.83f,.060f},{1,.050f}});
                V p=mix(shoulder-a*.077f,elbow-a*lead,t);
                p-=axis*(.016f*side*sstep(.37f,.0f,t));
                return {p,axisArm,normalA,w,d,lerp(d,width,sstep(.72f,1,t)),.01f};
            }
            if(v<.607f){
                float t=(v-.396f)/.211f;
                V n=normalA*cosf(theta*t)-a*sinf(theta*t);
                float arch=sinf(pi*t),point=arch*arch*arch;
                return {flex-n*radius,axisArm,n,.051f+.0027f*t-.0032f*arch,
                        .050f+.003f*t+.0092f*point,width-.0015f*point,.018f+.133f*point};
            }
            float t=(v-.607f)/.393f;
            V end=unit(handDirection);
            V p=cubic(elbow+b*lead,elbow+b*(lead+(lower-lead)*.36f),
                      wrist-b*.044f,wrist+end*.026f,t);
            V tangent=unit(mix(b,end,sstep(.752f,1.f,t)*.67f));
            V x=flat(axisArm,tangent),n=unit(cross(x,tangent));
            float w=curve(t,{{0,.0537f},{.126f,.056f},{.312f,.054f},{.50f,.0479f},
                         {.717f,.039f},{.833f,.0338f},{.924f,.0318f},{1,.022f}});
            float d=curve(t,{{0,.053f},{.15f,.054f},{.35f,.051f},{.61f,.041f},
                         {.747f,.034f},{.857f,.030f},{.931f,.028f},{1,.018f}});
            return {p,x,n,w,d,lerp(width,d,sstep(0,.16f,t)),.015f};
        };
        int count=k.n(13,21,33,68);
        std::vector<ArmRing> slices;
        for(int j=0;j<=count;j++)slices.push_back(section(j/float(count)));
        auto surface=[&](float u,const ArmRing& r,float off){
            float angle=tau*u,s=sinf(angle),c=cosf(angle);
            float radius=c<0?r.outer:r.inner;
            float wav=.00083f*(sinf(angle*3+.43f)+.46f*sinf(angle*5));
            return r.p+(r.x*(r.w+wav+off))*s+(r.inside*(radius+wav+off))*c;
        };
        k.field(k.n(7,11,18,31),count,[&](float u,float v){return surface(u,slices[int(v*count+.5f)],0.f);},
            [&](float u,float v,int i,int j){
                float hot=slices[j].flush*(.57f-.42f*cosf(u*tau));
                return dye(tan,skin.blush,hot)*(.984f+.035f*speck(i,j,28));
            },.101f,true);
        if(k.level<3)return;
        Roller rnd(5072+int(side>0));
        for(int i=0;i<91;i++){
            float v=rnd(.63f,.92f),u=rnd();
            V root=surface(u,section(v),.0003f);
            V tip=surface(u+rnd(-.013f,.013f),section(v-rnd(.006f,.021f)),rnd(.00071f,.0019f));
            V out=unit(root-section(v).p);
            k.braid(root,mix(root,tip,.32f)+out*.001f,mix(root,tip,.68f)+out*.00096f,tip,
                    .00031f,.0001f,dye(skin.dark,skin.pale,rnd()),3);
        }
        for(float j:{-.0081f,.007f}){
            k.seam([&](float q){
                return surface((q-.5f)*.21f,section(.503f+j+.015f*sq(q-.5f)),.00047f);
            },11,.00038f,dye(tan,skin.dark,.41f));
        }
    }
    void watch(V elbow,V wrist,float elapsed)const{
        V along=unit(wrist-elbow),out=flat(-Z+X*.15f,along),across=unit(cross(out,along));
        V p=wrist-along*.046f;
        M leather{54,44,36,LEATHER};
        k.plane(k.n(10,14,24,39),3,[&](float u,float v){
            float t=u*tau,r=.0019f*sinf(pi*v);
            return p+across*((.0431f+r+.0025f*(.5f-v))*cosf(t))+out*((.0415f+r+.0025f*(.5f-v))*sinf(t))+along*(.023f*(v-.5f));
        },leather,.084f,true);
        for(float j:{-1.f,1.f}){
            k.ring(p+along*(j*.0101f),across*(.0433f-.0013f*j),out*(.0416f-.0013f*j),.00119f,leather*.7f,k.n(8,14,19,35));
            box(p+across*.0205f*j+out*.0417f,along*.0111f,out*.0035f,across*.007f,nickel*.71f);
        }
        V a=p+out*.0432f;
        rod(a-out*.002f,a+out*.0062f,.022f,.0237f,nickel,k.n(8,10,17,37),true);
        rod(a+out*.0063f,a+out*.0072f,.0191f,M(28,42,46,PAINT),k.n(8,10,17,37),true);
        k.ring(a+out*.0072f,across*.0208f,along*.0208f,.00184f,nickel,k.n(9,12,19,37),k.level==3?5:0);
        if(k.level<2)return;
        for(int j=0;j<12;j++){
            float angle=j*pi/6;V d=across*sinf(angle)+along*cosf(angle),o=a+out*.0075f;
            line(o+d*(j%3?.0151f:.0133f),o+d*.0179f,j%3?.00051f:.00091f,cream);
        }
        V c=a+out*.008f;
        // The two terrace clocks and the watch are set together at 15:36.
        float seconds=15*3600+36*60+elapsed;
        auto hand=[&](float angle,float length,float width,float lift,M ink){
            V p=c+out*lift,d=across*cosf(angle)-along*sinf(angle);
            line(p-d*.0016f,p+d*length,width,ink);
        };
        hand(seconds*tau/43200.f,.0097f,.00108f,.00004f,snow);
        hand(seconds*tau/3600.f,.0142f,.00084f,.00016f,snow);
        hand(floorf(seconds)*tau/60.f,.0161f,.00041f,.00023f,poppy);
        k.marble(c+out*.0003f,{.0014f,.0014f,.0008f},across,along,gild,7,5);
        rod(a-along*.0224f,a-along*.0261f,.0031f,nickel,8,true);
    }
    // The palm is constructed backwards from the pad of the index
    // finger, so it can meet the painted red ring twice to the frame.
    struct Point{
        V wrist,f,d,n;float stretch;
        V P(float across,float into,float along)const{return wrist+d*across+n*into+f*along;}
    };
    Point pointerFrame(V restingWrist,V target,float up,float stretch)const{
        V f=unit(mix({.20f,-.93f,-.31f},{-.823f,.30f,.501f},up)+V(-.28f,.51f,-.64f)*sinf(pi*up));
        V d=flat(mix({-1,-.22f,.25f},{-.13f,-.95f,.04f},up),f);
        V n=unit(cross(f,d));
        V end=target-f*.1712f+d*.0308f-n*.0095f;
        V w=mix(restingWrist,end,up)+V(.013f,.026f,-.198f)*sinf(pi*up);
        return {w,f,d,n,stretch};
    }
    void point(Point j,V fromElbow)const{
        auto P=[&](float x,float y,float z){return j.P(x,y,z);};
        V f=j.f,d=j.d,n=j.n;float stretch=j.stretch;
        V in=unit(fromElbow);
        // Seat the carpal end in the forearm. Its axis is the incoming
        // ulna, while the knuckles follow the bend of the hand.
        k.tube({{j.wrist-in*.038f,.002f,.002f},{j.wrist-in*.025f,.023f,.020f},
            {j.wrist-in*.010f,.030f,.023f},{j.wrist,.032f,.024f},
            {P(0,0,.012f),.037f,.024f},{P(-.002f,.001f,.034f),.045f,.023f},
            {P(-.002f,.002f,.056f),.046f,.020f},{P(-.001f,.002f,.071f),.042f,.017f},
            {P(-.004f,.003f,.084f),.033f,.013f},{P(-.006f,.004f,.091f),.017f,.007f},
            {P(-.009f,.004f,.094f),.004f,.002f}},d,skin.base,21,2,.024f,.13f);
        k.marble(P(-.023f,.010f,.033f),{.023f,.035f,.015f},d,f,dye(skin.base,skin.blush,.14f),15,10);
        constexpr float baseX[]={-.0308f,-.0103f,.0101f,.0299f};
        constexpr float rise[]={.0834f,.0844f,.0806f,.0721f};
        constexpr float size[]={1.0f,1.035f,.96f,.80f};
        for(int i=0;i<4;i++){
            float s=size[i],x=baseX[i],r=(.0112f-i*.00042f);
            V root=P(x,.0015f+.0014f*abs(i-1),rise[i]);
            float bend=i==0?1-stretch:1;
            float a=i==0?lerp(2.f,36.f,bend):lerp(27.f+i*3.f,45.f+i*4.1f,stretch);
            float b=i==0?lerp(1.f,73.f,bend):lerp(58.f+i*4.f,115.f+i*4.f,stretch);
            float c=i==0?lerp(13.f,91.f,bend):lerp(76.f+i*5.f,173.f+i*4.f,stretch);
            auto dir=[&](float angle){return f*cosf(angle*deg)+n*sinf(angle*deg);};
            V first=root+dir(a)*(.0374f*s),second=first+dir(b)*(.0275f*s),tip=second+dir(c)*(.0234f*s);
            finger(root,first,second,tip,d,f*sinf(c*deg)-n*cosf(c*deg),r);
            if(k.level>=2&&i>0){
                V v=P(x*.47f,-.021f,.012f);
                k.braid(v,P(.63f*x,-.023f,.036f),P(.86f*x,-.0187f,.055f),root-n*.0101f,
                        .00019f,.00073f,dye(skin.pale,skin.base,.728f),8);
            }
        }
        V a=P(-.027f,.009f,.027f),b=P(-.049f,.011f,.050f),
          c=P(-.052f,.018f,.073f),t=P(-.035f,.025f,.086f);
        finger(a,b,c,t,unit(f-n*.22f),-d,.0143f);
    }
    V gripWrist(const Frame& w)const{return w(.095f,-.107f,.074f);}
    void grip(const Frame& w,V fromElbow)const{
        auto P=[&](float x,float y,float z){return w(x,y,z);};
        V wrist=gripWrist(w),axis=unit(w.z*.84f-w.x*.42f);
        V in=unit(fromElbow);
        k.tube({{wrist-in*.037f,.002f,.002f},{wrist-in*.023f,.021f,.017f},
            {wrist-in*.011f,.029f,.022f},{wrist,.032f,.024f},
            {P(.085f,-.086f,.071f),.038f,.025f},{P(.076f,-.061f,.067f),.045f,.024f},
            {P(.067f,-.041f,.062f),.045f,.023f},{P(.054f,-.027f,.057f),.036f,.020f},
            {P(.050f,-.020f,.056f),.023f,.013f},{P(.047f,-.017f,.055f),.005f,.003f}},
            axis,skin.base,23,2,.018f,.18f);
        k.marble(P(.058f,-.066f,.047f),{.023f,.035f,.017f},axis,unit(w.y-w.x*.43f),skin.base,16,11);
        // Index finger folds over the right cheek of the whistle. The
        // thumb opposes it underneath the stem, clear of the air slot.
        V span=unit(w.z*.94f+w.y*.31f);
        finger(P(.056f,-.033f,.050f),P(.040f,-.003f,.053f),P(.028f,.003f,.041f),
               P(.0174f,-.002f,.033f),span,w.y+w.x,.0111f);
        finger(P(.060f,-.061f,.043f),P(.034f,-.043f,.026f),P(.010f,-.025f,.023f),
               P(-.009f,-.0107f,.026f),w.z,-w.x-w.z*.33f,.0139f);
        for(int i=0;i<3;i++){
            float f=i/2.f;
            V x=w.x*.10f+w.z*.69f-w.y*.47f;
            V a=P(.062f+.007f*f,-.040f-.031f*f,.070f+.023f*f);
            V b=P(.037f+.011f*f,-.021f-.032f*f,.081f+.021f*f);
            V c=P(.016f+.013f*f,-.023f-.032f*f,.070f+.023f*f);
            V d=P(.010f+.014f*f,-.033f-.036f*f,.054f+.024f*f);
            finger(a,b,c,d,unit(x),w.z-w.x*.53f,.01099f-.0014f*f);
        }
    }
};
} // namespace staff
