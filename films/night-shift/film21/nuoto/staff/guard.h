#pragma once
#include "headgear.h"
#include "hands.h"
#include "enamel.h"

namespace staff {
struct Vigil {
    const Cue& c;Carve k;
    float attention,blow,raise,stretch,knock,glance;
    Frame vest;
    Head head;
    Frame whistle;
    Hands hands;
    explicit Vigil(const Cue& cue,Carve quality):c(cue),k(quality),head{quality,Frame(),{},{}},hands{quality,{}}{
        float t=c.pose,eye=c.t;
        // First call to attention. Then, almost a minute later, a
        // less ceremonial employment of exactly the same whistle.
        attention=span(59.646f,60.03f,64.02f,65.71f,t);
        float discover=span(59.68f,59.96f,63.93f,65.71f,t);
        float stop=span(59.83f,60.19f,61.58f,61.96f,t);
        float start=span(4.79f,5.14f,5.58f,5.99f,t);
        blow=max(stop,start);
        float liveBlow=max(span(60.13f,60.28f,60.83f,61.24f,eye),span(5.10f,5.27f,5.49f,5.71f,eye));
        glance=span(61.73f,62.10f,62.44f,62.82f,t);
        float dart=span(61.66f,61.82f,62.375f,62.51f,eye);
        raise=span(61.69f,62.166667f,64.03f,64.62f,t);
        stretch=span(61.71f,62.04f,63.97f,64.54f,t);
        // The second admonition is almost entirely a movement of the wrist.
        knock=curve(eye,{{61.90f,0},{62.056f,.037f},{62.166667f,0},
                  {62.267f,.020f},{62.365f,.033f},{62.5f,0},{62.61f,.007f},{62.89f,.011f}});
        float follow=sstep(63.49f,65.28f,t);
        float watching=span(5.09f,5.48f,8.5f,10.13f,t)+span(17.29f,17.79f,18.63f,20.26f,t)
                     +span(29.5f,33.25f,53.16f,57.17f,t);
        float breath=.003f*sinf(2.73f*t-.427f)+.0046f*liveBlow;
        float roll=.8f+raise*1.36f-.47f*blow;
        float vYaw=4.f+11.f*discover-3.2f*glance-12.f*follow-9.f*watching;
        vest=Frame({3.85f,1.104f,9.244f},vYaw,-1.39f*attention,roll);
        V neck=vest(.007f,.622f+breath,.061f+.013f*discover);
        float yaw=lerp(-12.f-29.f*watching,30.f+5.f*blow,attention)-57.f*glance;
        yaw-=11.f*sstep(63.63f,64.30f,t)+17.f*follow;
        float tilt=1.73f+20.f*watching-2.05f*blow-8.43f*glance+2.84f*sstep(62.76f,63.11f,t);
        float headRoll=-1.82f*attention+glance*4.81f+2.36f*follow;
        Frame neckTurn(neck,yaw,tilt,headRoll);
        head.q=neckTurn.at(neckTurn(.001f,.103f,.015f));
        float squint=max({bell(eye,4.81f,.046f),bell(eye,8.23f,.048f),bell(eye,59.824f,.044f),
                    bell(eye,61.777f,.051f),bell(eye,62.576f,.046f),bell(eye,65.13f,.057f)});
        float survey=-.16f-.19f*watching+.28f*span(58.43f,58.88f,59.61f,59.83f,eye);
        float look=lerp(survey,.67f,span(59.59f,59.76f,63.72f,64.80f,eye))-1.60f*dart-.58f*follow;
        head.p.hair=M(62,47,36,HAIR);
        head.p.base=M(197,124,80,SKIN);head.p.blush=M(185,78,48,SKIN);
        head.p.pale=M(227,166,112,SKIN);head.p.dark=M(113,55,38,SKIN);
        head.p.hook=1.04f;head.p.jaw=.992f;head.p.cheeks=.98f;head.p.breadth=.993f;
        float brow=.063f+.18f*discover+.68f*span(62.665f,62.967f,63.86f,64.56f,eye)-.20f*liveBlow;
        head.e={sat(look,-1,1),-.16f+.49f*watching-.60f*dart-.28f*follow,squint,brow,
                .31f+.45f*attention+.17f*raise,blow,.14f*blow+.91f*liveBlow,0};
        hands.skin=head.p;
        // Until the player releases his lips the instrument is clamped to
        // the actual mouth, including pitch, yaw and the puckering of the lip.
        float arc=sinf(pi*blow);
        V rest=vest(.058f,.339f,.219f);
        V origin=mix(rest,head.lips()-head.q.z*.0059f,blow)+vest.dir({.032f*arc,.012f*arc,.104f*arc});
        whistle=Frame(origin,lerp(17.f+vYaw*.7f,yaw-5.f,blow),lerp(-47.f,tilt-9.f,blow),lerp(12.f,headRoll+3.f,blow));
    }
    // Breast, waist, scapula and the forward edge of a broad collarbone.
    // A fine tailored binding follows the same spatial pattern as the vest.
    V body(float a,float y,float offset=0)const{
        static constexpr V measure[]={
            {.155f,.119f,.114f},{.162f,.125f,.118f},{.151f,.122f,.115f},
            {.147f,.121f,.112f},{.151f,.127f,.110f},{.160f,.130f,.111f},
            {.169f,.134f,.116f},{.183f,.141f,.120f},{.196f,.148f,.125f},
            {.205f,.151f,.124f},{.213f,.148f,.120f},{.222f,.136f,.112f},
            {.220f,.118f,.105f},{.194f,.102f,.097f},{.128f,.085f,.082f},{.049f,.063f,.058f}
        };
        float s=sinf(a),b=cosf(a);
        V m=through(measure,16,(y+.055f)/.597f);
        float shoulder=sstep(.26f,.54f,y)*sstep(.017f,.17f,abs(m.x*s));
        float tension=s<0?raise:blow;
        float breath=(.0037f*sinf(c.t*2.73f-.427f)+.0049f*blow)*sstep(.15f,.44f,y);
        float swell=.0097f*bell(abs(s),.47f,.26f)*bell(y,.342f,.063f)*sstep(.18f,.86f,b);
        float relief=.0011f*sinf(26*a+6.f*y)+.0014f*cosf(11*a-7*y);
        relief+=.0063f*sinf(94*y-3.4f*s-.81f)*bell(y,.064f,.052f);
        relief+=.0038f*cosf(116*y+6.4f*s)*bell(y,.158f,.084f);
        relief+=.0037f*sinf(147*y+10.47f*s)*bell(y,.318f,.074f)*bell(abs(s),.89f,.148f)*tension;
        float margin=offset+swell+relief;
        return vest((m.x+margin)*s,y+shoulder*tension*.0121f+breath,
                    ((b>0?m.y:m.z)+margin)*b+.021f*sstep(.10f,.47f,y));
    }
    float armhole(float a)const{
        float b=cosf(a),s=abs(sinf(a)),edge=powf(s,14.4f);
        return .526f-(b>0?.156f:.074f)*powf(abs(b),8.7f)-.231f*edge+.008f*sinf(a);
    }
    void shirt()const{
        M tan=head.p.base;
        k.field(k.n(12,20,32,66),k.n(9,13,17,38),[&](float u,float v){
            float a=tau*u,y=lerp(.267f,.539f,v);
            return body(a,y,-.0016f);
        },[&](float u,float v,int i,int j){return dye(tan,head.p.blush,.139f*(1-v))*(.962f+.066f*speck(i,j,221));},.184f,true);
        V base=vest(0,.454f,.016f),jaw=head.q(.001f,-.083f,-.020f);
        k.tube({{base,.090f,.082f},{mix(base,jaw,.20f),.078f,.082f},
                {mix(base,jaw,.45f),.069f,.076f},{mix(base,jaw,.62f),.067f,.071f},
                {mix(base,jaw,.79f),.073f,.076f},{jaw,.082f,.088f}},
               vest.x,dye(tan,head.p.dark,.13f),29,3,.019f,.15f);
        if(k.level>=2){
            for(float s:{-1.f,1.f}){
                V tip=head.q(.053f*s,-.081f,-.018f),root=vest(.017f*s,.446f,.094f);
                k.tube({{root,.002f},{mix(root,tip,.30f)+vest.z*.007f,.005f,.004f},
                        {mix(root,tip,.61f)+vest.z*.003f,.007f,.004f},{tip,.0024f}},
                       vest.x,dye(tan,head.p.dark,.105f),11,3,.016f,.21f);
            }
        }
        // Rib-knit scarlet singlet. The edge of each arm opening has a
        // separate turned seam and a double run of cream thread.
        auto shirtPoint=[&](float a,float u,float off=0.f){
            float y=lerp(.008f,armhole(a),u);
            return body(a,y,.0034f+off);
        };
        k.field(k.n(14,20,36,77),k.n(9,13,21,43),[&](float u,float v){return shirtPoint(u*tau,v);},
        [&](float u,float v,int i,int j){
            return M(195,46,33,WOOL)*(.976f+.043f*speck(i,j,193)+.022f*cosf(u*tau*19+v*4.f));
        },.131f,true);
        auto trim=[&](float u,float v,float extra=0.f){
            float a=u*tau,y=armhole(a)-.021f+.024f*v;
            return body(a,y,.0059f+.0016f*sinf(pi*v)+extra);
        };
        k.plane(k.n(18,27,53,109),k.n(2,3,4,7),[&](float u,float v){return trim(u,v);},snow,.06f,true,.037f);
        for(float j:{.034f,.987f}){
            k.seam([&](float u){return trim(u,j,.0007f);},k.n(20,27,54,119),.00131f,snow*.82f);
            if(k.level==3)k.seam([&](float u){return trim(u,lerp(j,.5f,.27f),.0015f);},224,.00049f,cream*.90f,true);
        }
        if(k.level>=2){
            for(float s:{-1.f,1.f}){
                auto side=[&](float u){return body(s*(1.48f+.041f*sinf(pi*u)),.247f*u+.024f,.0058f);};
                k.seam(side,24,.0015f,poppy*.69f);
                k.seam([&](float u){return side(u)+vest.z*.0036f;},45,.00058f,poppy*1.17f,true);
            }
        }
        for(float j:{.064f,.078f}){
            k.plane(k.n(14,24,33,65),2,[&](float u,float v){return body(tau*u,j+.006f*v,.0057f);},snow,.055f,true);
        }
        uniformPatch();
        if(k.level==3){
            Roller t(628);
            for(int i=0;i<77;i++){
                float a=t(-.40f,.40f),v=t(.376f,.465f);
                if(v<armhole(a)+.004f)continue;
                V p=body(a,v,0.f),q=p+vest.x*t(-.008f,.008f)+vest.y*t(.003f,.0109f);
                k.braid(p,p+vest.z*.0031f,q+vest.z*.0022f,q,t(.0002f,.00053f),.00013f,dye(head.p.hair,head.p.pale,t()),4);
            }
        }
    }
    void uniformPatch()const{
        auto f=[&](float x,float y,float depth=.007f){return body(-.478f+x/.183f,.285f+y,depth);};
        auto edge=[&](float t,float r,float dz){return f(r*cosf(t*tau),r*sinf(t*tau),dz);};
        auto disk=[&](float r,float z,M m){
            k.plane(k.n(10,14,23,47),k.n(2,3,5,8),[&](float u,float v){return edge(u,r*v,z+.0015f*(1-v*v));},m,.085f,true,.03f);
        };
        disk(.063f,.009f,navy);disk(.0579f,.0104f,snow);
        k.seam([&](float u){return edge(u,.0541f,.0113f);},k.n(10,14,25,53),.0016f,poppy);
        for(int i:{0,1}){
            k.plane(k.n(2,3,5,9),k.n(2,3,5,9),[&](float u,float v){
                return f((u-.5f)*(i?.027f:.079f),(v-.5f)*(i?.079f:.027f),.0138f+.00021f*i);
            },poppy,.064f);
        }
        if(k.level==3)k.seam([&](float u){return edge(u,.0606f,.0107f);},103,.00051f,cream,true);
    }
    void shorts(const Frame& root,M cloth)const{
        // A trouser block, cut in two continuous pieces. Above the fork
        // they share the centre seams. Below it each turns a full circuit
        // of the thigh, with a return to the inside of the cuff.
        for(float s:{-1.f,1.f}){
            auto panel=[&](float t,float y,float out=0.f){
                float a=t*pi;
                float divide=sstep(.013f,-.112f,y);
                float hem=sstep(-.101f,-.210f,y);
                float knee=sat((.009f-y)/.398f);
                float radius=.172f+.028f*sstep(.145f,.021f,y);
                float depth=.135f+.005f*sstep(.138f,.023f,y);
                float legR=.106f-.005f*hem;
                float legF=.111f-.009f*hem;
                float slant=(.023f+.028f*s)*knee*sstep(-.093f,-.152f,y);
                float raised=.0026f*bell(t,.173f+.059f*divide,.026f);
                float fold=raised-.0037f*bell(t,.138f+.054f*divide,.019f);
                float pull=bell(y,.09f-.379f*t,.021f)*.0033f*bell(t,.16f,.12f);
                float wrinkle=(.0018f*sinf(tau*(t*5.37f+y*.51f)+1.25f*s)
                             +.0012f*cosf(tau*(t*8.2f-y*.77f)))*sinf(a);
                float margin=out+(fold+pull+wrinkle)*sstep(.108f,.043f,y);
                float x0=(radius+margin)*sinf(a);
                float z0=(depth+margin)*cosf(a);
                float x1=.106f+.0107f*hem-(legR+margin)*cosf(2*a);
                float z1=(legF+margin)*sinf(2*a)+slant;
                return root(s*lerp(x0,x1,divide),y,lerp(z0,z1,divide));
            };
            auto linen=[&](float u,float v){return panel(u,lerp(.145f,-.213f,v));};
            k.field(k.n(8,12,19,34),k.n(7,10,15,23),linen,
                [&](float u,float v,int i,int j){
                    return cloth*(.979f+.038f*speck(i,j,int(s))+sinf(31*u+7*v)*.015f);
                },.096f);
            k.plane(k.n(8,12,19,34),3,[&](float u,float v){
                return panel(u,-.199f-.016f*v,.0023f+.0014f*sinf(pi*v));
            },cloth*.961f,.089f,true);
            k.plane(k.n(8,12,19,34),1,[&](float u,float v){
                return panel(u,-.215f+.007f*v,.0023f-.016f*v);
            },cloth*.79f,.078f,true);
            k.seam([&](float u){return panel(u,-.198f,.0029f);},k.n(10,16,26,42),.0028f,poppy);
            if(k.level<1)continue;
            auto pocket=[&](float u,float dx){
                float angle=.234f+.147f*u+.011f*sinf(pi*u)+dx;
                return panel(angle,.099f-.132f*u,.0024f);
            };
            k.seam([&](float u){return pocket(u,0);},k.n(6,8,12,23),.0029f,cloth*.65f);
            k.seam([&](float u){return pocket(u,.009f);},k.n(6,8,12,23),.0021f,cloth*1.16f);
            k.seam([&](float u){
                float y=.090f-.272f*u;
                return panel(.174f+.059f*sstep(.013f,-.112f,y),y,.0018f);
            },k.n(6,9,15,25),.0013f,cloth*1.14f);
            if(s>0){
                k.seam([&](float u){return panel(.0038f,.101f-.16f*u,.0016f);},
                       k.n(7,11,17,24),.0017f,cloth*.71f);
                if(k.level>=2)
                    k.seam([&](float u){
                        return panel(.031f*(1-sstep(.61f,1.f,u))+.0041f,.092f-.14f*u,.0021f);
                    },k.n(8,11,24,53),.00081f,cloth*.78f,true);
            }
        }
    }
    void lower()const{
        M cloth{241,222,183,LINEN};Frame root({3.85f,.994f,9.244f},5);
        shorts(root,cloth);
        k.plane(k.n(12,20,32,56),3,[&](float u,float v){
            float a=tau*u;return root((.184f-.010f*v)*sinf(a),.097f+.039f*v,(.145f-.003f*v)*cosf(a));
        },M(50,65,70,WOOL),.08f,true);
        for(float a:{-.61f,.61f,-1.81f,1.81f}){
            V r=root.x*cosf(a)-root.z*sinf(a),f=root.x*sinf(a)+root.z*cosf(a);
            box(root(.181f*sinf(a),.118f,.146f*cosf(a)),r*.0103f,root.y*.026f,f*.0048f,cloth);
        }
        box(root(.004f,.119f,.151f),root.x*.035f,root.y*.022f,root.z*.004f,brass);
        box(root(.004f,.119f,.156f),root.x*.027f,root.y*.015f,root.z*.003f,navy);
        line(root(.003f,.119f,.160f),root(.037f,.119f,.160f),.0024f,gild);

        for(float s:{-1.f,1.f}){
            V hip=root(s*.089f,.009f,0),knee=root(s*.141f,-.389f,.028f*s+.023f),
              ankle=root(.161f*s,-.726f,s*.029f-.016f);
            V x=root.x;auto thigh=[&](float t){return mix(hip,knee,t);};
            k.tube({{hip,.085f,.100f},{thigh(.25f),.091f,.091f},{thigh(.55f),.071f,.077f},
                    {thigh(.82f),.059f,.063f},{knee,.052f,.054f},{knee-Y*.052f,.045f,.049f}},
                   x,head.p.base,16,2,.023f,.14f);
            auto calf=[&](float t){return mix(knee,ankle,t);};
            k.tube({{knee+Y*.041f,.039f,.041f},{knee,.051f,.054f},
                    {calf(.24f)-root.z*.010f,.056f,.065f},{calf(.44f)-root.z*.009f,.048f,.059f},
                    {calf(.73f),.031f,.039f},{ankle,.032f,.035f},{ankle-Y*.056f,.036f,.034f}},
                   x,head.p.base,15,2,.021f,.15f);
            Frame shoe({ankle.x,.16f,ankle.z},6.f+16*s);
            M leather{115,69,44,LEATHER};
            k.marble(shoe(0,.022f,.059f),{.055f,.018f,.133f},shoe.x,shoe.y,leather,15,8);
            k.marble(shoe(0,.051f,.059f),{.051f,.032f,.121f},shoe.x,shoe.y,head.p.base,15,9);
            k.marble(shoe(0,.069f,.003f),{.041f,.043f,.063f},shoe.x,shoe.y,head.p.base,13,8);
            for(float w:{.047f,.107f}){
                k.plane(k.n(6,9,12,19),2,[&](float u,float v){
                    return shoe(.052f*cosf(pi*u),.032f+.055f*sinf(pi*u),w+.023f*v);
                },leather,.117f);
            }
            if(k.level>=1)for(int i=0;i<5;i++)
                k.marble(shoe(s*(-.034f+.017f*i),.048f,.167f-i*.003f),{.011f,.013f,.021f},shoe.x,shoe.y,head.p.base,9,6);
        }
    }
    void pea()const{
        auto P=[&](float x,float y,float z){return whistle(x,y,z);};
        V x=whistle.x,y=whistle.y,z=whistle.z;
        int n=k.n(7,10,18,29);
        M metal{207,185,131,BRASS},deep{74,52,32,PAINT};
        // Rolled brass on a leather mouthpiece. The pea, the aperture and
        // the wire eyelet all travel on the same frame as the finger grip.
        box(P(0,-.001f,.015f),x*.0121f,y*.0069f,z*.0197f,metal);
        box(P(0,-.0006f,.005f),x*.0123f,y*.007f,z*.0083f,M(60,39,29,LEATHER));
        box(P(0,.0034f,.031f),x*.0122f,y*.0049f,z*.0075f,metal);
        V centre=P(0,-.0073f,.050f);
        rod(centre-x*.0138f,centre+x*.0138f,.0177f,metal,n,true);
        for(float s:{-1.f,1.f}){
            V end=centre+x*(s*.0139f);
            rod(end,end+x*(.0011f*s),.0158f,metal*.84f,n,true);
            k.ring(end+x*(.0013f*s),y*.0141f,z*.0141f,.00104f,metal,n);
        }
        rect(P(0,.00912f,.042f),x*.0093f,z*.0041f+y*.00187f,deep);
        line(P(-.0098f,.01094f,.046f),P(.0098f,.01094f,.046f),.00096f,nickel);
        box(P(0,-.008f,.069f),x*.005f,y*.0056f,z*.005f,metal);
        V eye=P(0,-.008f,.077f);
        k.ring(eye,x*.0089f,z*.007f,.00161f,nickel,k.n(7,10,14,21),k.level==3?5:0);
        k.ring(P(.003f,-.011f,.085f),y*.0091f,z*.0092f,.00131f,nickel,k.n(7,10,15,23),k.level==3?5:0);
        V link=P(.003f,-.014f,.092f);
        for(float s:{-1.f,1.f}){
            V root=vest(.064f*s,.531f,-.019f),front=vest(.078f*s,.456f,.145f);
            // Unspool the same two lengths of plaited cord whether the
            // whistle is between his lips or resting below his breastbone.
            // A light twist in the braid keeps the two returns distinct.
            V fall=vest.z*(.033f+.018f*sinf(pi*blow))+vest.x*(s<0?.018f:.022f+.013f*(1-blow));
            V twist=vest.x*(s<0?-.038f:-.087f)+vest.z*.019f;
            auto hang=[&](float u,float sag){
                return mix(front,link,u)+(fall+twist*(.5f-u)-Y*sag)*(4*u*(1-u));
            };
            float a=0,b=.32f,cut=s<0?.471f:.423f;
            for(int i=0;i<12;i++){
                float sag=.5f*(a+b),run=0;V prior=front;
                for(int j=1;j<=20;j++){
                    V next=hang(j*.05f,sag);
                    run+=len(next-prior);prior=next;
                }
                if(run<cut)a=sag;else b=sag;
            }
            auto rope=[&](float t){
                if(t<.21f)return cubic(root,root+vest.z*.088f+vest.x*(s*.029f),
                        front+vest.y*.050f-vest.z*.021f,front,t/.21f);
                return hang((t-.21f)/.79f,.5f*(a+b));
            };
            int count=k.n(8,12,20,37);
            k.seam(rope,count,.00317f,navy*.77f);
            k.seam([&](float t){return rope(t)+vest.z*.0025f-vest.x*.00047f;},count,.00134f,M(43,85,102,WOOL));
            if(k.level==3)k.seam([&](float t){return rope(t)+vest.z*.0034f;},117,.00064f,cream*.82f,true);
        }
        rod(link-Y*.013f,link+Y*.0015f,.00428f,nickel,k.n(5,7,9,12),true);
    }
    void limbs()const{
        V rightRoot=vest(-.201f,.420f+raise*.010f,.006f);
        V leftRoot=vest(.201f,.420f+.009f*blow,.005f);
        V w=hands.gripWrist(whistle);
        V leftElbow=joint(leftRoot,w,vest.x*(.934f-.31f*blow)-vest.y-.242f*vest.z,.293f,.265f);
        hands.bicep(leftRoot,leftElbow,w,vest.x,whistle(.074f,-.065f,.067f)-w);
        hands.grip(whistle,w-leftElbow);
        V indexPad=V(3.326f,1.657f,9.11426f)+V(.35f,.035f,-1.f)*knock;
        auto p=hands.pointerFrame(vest(-.177f,.011f,.176f),indexPad,raise,stretch);
        V pole=mix(-vest.x*.72f-Y-vest.z*.91f,vest.x*.51f-Y+vest.z*.32f,raise);
        V elbow=joint(rightRoot,p.wrist,pole,.290f,.263f);
        hands.bicep(rightRoot,elbow,p.wrist,vest.x,p.f);
        hands.point(p,p.wrist-elbow);hands.watch(elbow,p.wrist,c.t);
    }
    void draw()const{
        lower();shirt();
        head.face();Cap{head}.draw();
        limbs();pea();
    }
};
} // namespace staff
