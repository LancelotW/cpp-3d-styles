#pragma once
#include "sarto.h"
#include "knuckles.h"
#include "limbs.h"

namespace father {
inline void Maker::hand(int side)const{
    auto& h=f.hand(side);
    auto p=[&](float x,float y,float z){return h.P(x,y,z);};
    V x=h.across,y=h.inner,z=h.forth,wrist=h.wrist;
    float grip=h.hold,relief=1-grip;
    M palm=fade(flesh,honey,.12f);
    // The heel is broad and a little square on the little-finger side.
    // Carry the hand into the cuff so that no bright sky enters the joint.
    if(f.swim){
        bool close=f.shot==FINGERS&&side<0;
        ArmShape forearm(f,side);
        auto last=forearm.at(19.f);
        float ax=dot(last.u,x)<0?-1.f:1.f,ay=dot(last.v,y)<0?-1.f:1.f;
        V back=unit(h.wrist-h.elbow);
        Slice bands[]={
            {last.p,last.u*ax,last.v*ay},
            ringAround(wrist-back*.017f,unit(back+z*.16f),x,.0306f,.0237f),
            {wrist,x*.0316f,y*.0231f},
            {p(-.003f,0,-.029f),x*.038f,y*.024f},
            {p(-.004f,-.0007f,-.010f),x*.044f,y*.023f},
            {p(0,-.0005f,.012f),x*.0449f,y*.0215f},
            {p(.001f,.002f,.029f),x*.0415f,y*.0186f},
            {p(.001f,.004f,.041f),x*.029f,y*.0127f},
            {p(0,.004f,.049f),x*.002f,y*.0025f}};
        if(dot(bands[1].v,y)<0)bands[1].v=-bands[1].v;
        // The palm folds are shallow grooves in the skin. Their depth
        // and colour recede when the smaller palm presses down on them.
        auto crease=[&](float a,float v){
            if(!close||a<.57f||a>2.46f||v<.256f||v>.715f)return 0.f;
            float skin=0;
            for(int j=0;j<3;j++){
                float start=j==0?.595f:j==1?.786f:1.278f;
                float end=j==0?2.133f:j==1?2.281f:2.436f;
                float u=(a-start)/(end-start);
                if(u<0||u>1)continue;
                float centre=(j==0?.664f:j==1?.487f:.287f)+u*(j==0?-.107f:j==1?.097f:.267f);
                centre+=.019f*sinf(5.39f*u+.417f*j)+.00627f*sinf(8.1f*u+.764f*j);
                float taper=step(0,.157f,u)*step(1.f,.873f,u);
                skin+=taper*g(v,centre,.00863f);
            }
            return skin*(1-.57f*h.wrap);
        };
        auto hand=[&](float u,float v){
            float angle=tau*u;
            auto r=interp(bands,9,v);
            V skin=r.at(angle);
            if(v<.125f){
                float a=atan2f(ay*sinf(angle),ax*cosf(angle));
                V seam=forearm.point(a,19.f);
                skin+=(seam-bands[0].at(angle))*step(.125f,0,v);
                if(close){
                    // Enter the hand with the forearm's actual tangent.
                    V onward=unit(seam-forearm.point(a,18.79574f));
                    skin=mix(seam+onward*dot(r.p-last.p,back),skin,step(.014f,.119f,v));
                }
            }
            float sn=sinf(angle),cs=cosf(angle);
            float d=dot(skin-h.centre,x),base=step(.23f,.817f,v);
            float back=step(-.29f,-.826f,sn),palm=step(.31f,.841f,sn);
            float relief=.000471f*sin(11*cs+1.2f*v)*g(v,.473f,.19f);
            constexpr float spacing[]={-.0304f,-.0092f,.0122f,.0321f};
            for(int j=0;j<4;j++){
                float centre=spacing[j]*(.467f+.536f*base)+.0014f*(1-base);
                float metacarpal=.688f+.021f*(1-abs(j-1));
                relief+=.00118f*g(d,centre,.0037f)*g(v,.515f,.199f);
                relief+=(.0027f+.00136f*h.wrap)*g(d,centre,.0075f)*g(v,metacarpal,.073f);
                relief-=.00073f*g(d,centre+.0082f,.005f)*g(v,metacarpal,.116f);
            }
            float pads=.00196f*g(v,.511f,.19f)*g(d,-.021f,.014f)+.0027f*g(v,.49f,.16f)*g(d,.026f,.014f);
            float heel=close?.0066f*g(v,.482f,.156f)*g(d,-.0297f,.0145f)*step(.14f,.573f,sn):0.f;
            float score=close?.000351f*crease(angle,v):0.f;
            return skin+y*((pads*palm-relief*back+heel-score)*step(0,.176f,v));
        };
        // Four samples across each patch under the sunlit palm lines.
        // Leave the back of the hand at the forearm's coarser spacing.
        auto palmU=[&](float u){
            if(!close)return u;
            float x=u*201.f;
            return (x<=8?x:x<140?8.f+(x-8.f)*.25f:x-99.f)/102.f;
        };
        auto palmV=[&](float v){
            if(!close)return v;
            float x=v*172.f;
            return (x<=19?x:x<148?19.f+(x-19.f)/3.f:x-86.f)/86.f;
        };
        surface(res(close?201:34,13),res(close?172:29,11),[&](float u,float v){return hand(palmU(u),palmV(v));},[&](float u,float v,int i,int j){
            u=palmU(u);v=palmV(v);
            float a=tau*u,back=step(-.07f,-.89f,sinf(a)),d=cosf(a);
            float flush=g(v,.681f+.017f*d,.083f)*(.63f+.24f*cosf(11.1f*d+.41f))*back;
            float bend=.041f*sinf(9.77f*v-.37f);
            float vein=g(d,-.08f-.53f*(v-.421f)+bend,.071f)*g(v,.47f,.178f)*back;
            M tone=fade(flesh,palm,step(.07f,.67f,v));
            if(close)tone=fade(tone,M(204,132,94,SKIN),step(.125f,.017f,v));
            tone=fade(tone,M(192,107,82,SKIN),.43f*flush);
            tone=fade(tone,M(129,125,101,SKIN),.207f*vein);
            if(close)tone=fade(tone,M(163,89,61,SKIN),.344f*crease(a,v));
            return tone*(.986f+.03f*noise(i,j,167));
        },.029f,true,side>0);
        if(close){
            // The tiny pale ridges between his knuckles are part of the
            // back of the hand. Follow the surface all the way into them.
            for(int j=0;j<4;j++)for(int k:{0,1}){
                float v=.682f+.016f*(1-abs(j-1))+.0091f*k;
                float a=4.7124f+asinf((j-1.49f)*.488f);
                seam([&](float t){
                    float u=(a+.431f*(t-.5f))/tau;
                    float w=v+.0143f*sinf(pi*t)+.0019f*sinf(9.5f*t+.61f*j);
                    return hand(u,w)-y*.000113f;
                },11,.000196f,k==0?M(163,91,69,SKIN):M(220,151,114,SKIN));
            }
        }
    }else{
        tube({{wrist-z*.031f,.028f,.021f},{wrist-z*.014f,.030f,.022f},
          {wrist,.032f,.023f},{p(-.003f,0,-.029f),.038f,.024f},
          {p(-.004f,-.0007f,-.010f),.044f,.023f},{p(0,-.0005f,.012f),.0449f,.0215f},
          {p(.001f,.002f,.029f),.0415f,.0186f},{p(.001f,.004f,.041f),.029f,.0127f},
          {p(0,.004f,.049f),.002f,.0025f}},x,palm,24,3,.016f,.041f);
    }
    if(f.shot!=FINGERS||side>0)stud(p(-.024f,.010f,-.009f),x,z,{.0207f,.0331f,.014f},fade(palm,rouge,.12f),14,9);
    if(lod && !f.swim){
        for(int i:{-1,1})cord(p(-.027f,.018f,-.031f),p(-.006f,.025f,-.020f+.003f*i),
             p(.003f,.022f,.002f),p(.009f,.019f,.014f),.00039f,.00019f,i<0?sienna:honey,7);
        cord(p(-.026f,.019f,.022f),p(-.011f,.024f,.011f),p(.018f,.022f,.008f),
             p(.037f,.013f,.016f),.00051f,.00017f,sienna,7);
    }
    auto digit=[&](int k,V a,V b,V c,V d,V across,V outside,float r){
        V i=unit(b-a),j=unit(c-b),l=unit(d-c);
        V normal=unit(cross(across,i));if(dot(normal,outside)<0)normal=-normal;
        V upper=normalTo(across,l);V out=unit(cross(upper,l));if(dot(out,outside)<0)out=-out;
        M stain=fade(flesh,rouge,k==4?.175f:.116f);
        V m1=mix(a,b,.48f)+normal*(.052f*r),m2=mix(b,c,.52f)+normal*(.049f*r);
        // A continuous hand-carved digit with a small swell on either side
        // of each fold. Its last joint carries a translucent nail plate.
        Tubing skin;
        if(f.shot==FINGERS&&side<0){
            // Sweep the skin over the three phalanges. Start each turn
            // before the joint, so the palm side gathers without a cusp.
            // The bone centres stay on the same marks under compression.
            V pos[]={a-i*(r*.77f),a,m1,b-i*(r*.579f),b,b+j*(r*.553f),m2,
                     c-j*(r*.491f),c,c+l*(r*.411f),mix(c,d,.57f),mix(c,d,.842f),d,d+l*(r*.077f)};
            V dir[]={i,i,i,unit(mix(i,j,.206f)),unit(i+j),unit(mix(i,j,.799f)),j,
                     unit(mix(j,l,.204f)),unit(j+l),unit(mix(j,l,.817f)),l,l,l,l};
            constexpr float width[]={.76f,1.06f,.961f,.987f,.982f,.913f,.838f,.86f,.857f,.789f,.849f,.73f,.34f,.041f};
            constexpr float depth[]={.84f,1.09f,.94f,.99f,.97f,.918f,.844f,.88f,.87f,.811f,.816f,.66f,.39f,.05f};
            Slice ranks[14]; V guide=normalTo(across,i);
            for(int n=0;n<14;n++){
                if(n)guide-=(dir[n-1]+dir[n])*(dot(guide,dir[n])/(1+dot(dir[n-1],dir[n])));
                guide=normalTo(guide,dir[n]);
                ranks[n]=ringAround(pos[n],dir[n],guide,width[n]*r,depth[n]*r);
            }
            skin.strips.reserve(40);
            for(int n=0;n<=39;n++)skin.strips.push_back(interp(ranks,14,n/39.f));
            surface(26,39,[&](float u,float v){return skin.strips[int(v*39+.5f)].at(tau*u);},
                [&](float u,float v,int a,int b){
                    float fold=g(v,.306f,.058f)+.81f*g(v,.613f,.035f);
                    return fade(stain,M(174,92,69,SKIN),.197f*fold)*(.989f+.023f*noise(a,b,k+87));
                },.026f,true);
            auto tip=skin.strips.back();
            for(int t=0;t<26;t++){
                V a=tip.at(tau*t/26),b=tip.at(tau*(t+1)/26);
                smooth(tip.p+l*.00002f,a,b,l,l,l,stain);
            }
        }else skin=tube({{a-i*r*.77f,r*.76f,r*.84f},{a,r*1.06f,r*1.09f},{m1,r*.961f,r*.94f},
              {b-i*r*.21f,r*.987f,r*.99f},{b,r*.982f,r*.97f},{b+j*r*.44f,r*.913f,r*.918f},
              {m2,r*.838f,r*.844f},{c-j*r*.217f,r*.86f,r*.88f},{c,r*.857f,r*.87f},
              {c+l*r*.297f,r*.789f,r*.811f},{mix(c,d,.57f),r*.849f,r*.816f},
              {mix(c,d,.842f),r*.73f,r*.66f},{d,r*.34f,r*.39f},{d+l*r*.077f,r*.041f,r*.05f}},
             across,stain,13,2,.014f,.041f);
        if(lod){
            auto shell=[&](float index,float a,V n,float off){
                float t=clamp(index/13.f)*(skin.strips.size()-1);
                int lo=min((int)skin.strips.size()-2,int(floorf(t)));
                float w=t-lo;
                Slice ring=skin.strips[lo]*(1-w)+skin.strips[lo+1]*w;
                float phi=atan2f(dot(unit(ring.v),n),dot(unit(ring.u),n))+a;
                V p=ring.at(phi);
                return p+unit(p-ring.p)*off;
            };
            auto nail=[&](float u,float v){
                float across=2*v-1;
                float w=lerp(9.152f+.397f*sq(across),11.141f-.207f*sq(across),u);
                float a=across*(.763f-.141f*sq(2*u-1));
                return shell(w,a,out,.00027f+.00049f*sinf(pi*u)*(1-across*across));
            };
            surface(res(9),res(8),nail,[&](float u,float v,int i,int j){
                float halfmoon=step(.296f,.04f,u+.13f*sq(2*v-1));
                return M(mix(V(208,143,109),V(233,181,143),.51f*halfmoon+.54f*step(.821f,1.f,u)),SKIN);
            },.037f);
            seam([&](float t){return nail(.937f,.087f+.826f*t)+out*.00012f;},9,.000291f,M(225,179,143,IVORY));
            seam([&](float t){return nail(.028f,.082f+.836f*t)+out*.00004f;},9,.000201f,M(175,104,81,SKIN));
            for(int joint:{0,1})for(int q:{-1,1}){
                float r=joint?8:4;
                if(h.wrap>.041f || k==4)continue;
                V guide=joint?normalTo(out,j):normalTo(normal,i);
                seam([&](float u){
                    float w=r+.072f*q+.093f*sinf(pi*u)+.038f*sinf(9.1f*u+.31f*k);
                    return shell(w,(u-.5f)*(joint?1.133f:1.41f),guide,.000186f);
                },9,.000227f,q==1?M(170,101,73,SKIN):M(222,148,113,SKIN));
            }
        }
        if(side<0&&k==2){
            V centre=mix(a,b,.447f);
            rod(centre-i*.00331f,centre+i*.00331f,r*1.048f,r*1.052f,brass,res(18,8),true);
            rod(centre+i*.0021f,centre+i*.00292f,r*1.071f,M(219,172,89,BRASS),res(18,8),false);
        }
    };
    auto fingers=bones(h);
    for(int k=0;k<5;k++){
        const Finger& r=fingers.finger[k];
        digit(k,r.a,r.b,r.c,r.tip,r.across,r.out,r.r);
        if(lod&&k<4&&!f.swim){
            constexpr float space[]={-.0304f,-.0092f,.0122f,.0321f};
            V u=p(space[k]*.82f,-.0185f,-.012f);
            cord(u,mix(u,r.a,.44f)-y*.0087f,r.a-y*.0194f-z*.013f,r.a-y*.0117f,.00081f,.00032f,
                 fade(honey,flesh,.29f),7);
        }
    }
}
inline void Maker::arm(int side)const{
    const Arm& h=f.hand(side);float s=side;
    V shoulder=h.shoulder,elbow=h.elbow,wrist=h.wrist;
    V a=unit(elbow-shoulder),b=unit(wrist-elbow);
    V axis=unit(cross(normalTo(f.coat.z,a),a))*s;
    V outside=normalTo(f.coat.x*s,b);
    V inside=unit(b-a);
    V gather=normalTo(inside,a),ruff=normalTo(inside,b);
    V u=mix(shoulder,elbow,.55f);
    float crook=clamp((1-dot(a,b))*.79f);
    // Natural padded shoulder, then a high armhole. The upper sleeve
    // gathers exactly where the tucked elbow pulls against its lining.
    auto upper=tube({{shoulder+a*.091f,.062f,.064f},
        {mix(shoulder,elbow,.366f)+axis*.0032f,.060f,.063f},
        {u-axis*.0029f,.057f,.058f},{mix(shoulder,elbow,.717f)-gather*.0041f,.055f,.056f},
        {elbow-a*.057f-gather*.004f,.052f,.056f},{elbow-a*.038f+gather*.003f,.057f,.056f},
        {elbow-a*.021f-gather*.005f,.050f,.051f},{elbow-a*.007f,.055f,.054f},
        {elbow+a*.015f,.047f,.048f},{elbow+a*.037f,.031f,.031f},{elbow+a*.049f,.003f,.004f}},
        axis,cloth,24,2,.038f,.124f,-2.4f*s);
    // The shoulder isn't a ball under a sleeve. Each point of the
    // armscye on the body is eased into the next section of sleeve, with
    // extra room for a fold on the underside of the lifting arm.
    Canvas cut{f};
    auto armscye=[&](float u,float v){
        float angle=u*tau,top=cosf(angle),front=sinf(angle);
        float alpha=s*(pi*.5f-.763f*front);
        float height=.468f+.094f*top;
        V begin=cut.shell(alpha,height,.00121f);
        V last=upper.point(0,s*angle);
        float ease=step(-.71f,.89f,top);
        V n=f.coat.x*s;
        V high=begin+n*(.0065f+.0435f*ease)+f.coat.z*(.007f*front)
                 +f.coat.y*(.015f-.0139f*ease);
        V low=last-a*(.032f+.040f*ease)+n*(.0079f*ease);
        float tuck=.0022f*(1-ease)*sinf(v*pi*3.57f-.36f*front)*sinf(v*pi);
        return bez(begin,high,low,last,v)+n*tuck;
    };
    patch(res(24,6),res(12,5),armscye,cloth,.121f,true);
    seam([&](float t){return armscye(t,.024f);},31,.00106f,M(199,180,146,LINEN));
    if(lod)seam([&](float t){return armscye(t,.067f);},49,.00057f,piping,true);
    stud(elbow,axis,a,{.054f,.051f,.053f},M(218,204,178,LINEN),18,11);
    V sleeve=wrist-b*.032f,wr=mix(elbow,sleeve,.382f);
    auto fore=tube({{elbow-b*.038f,.031f,.033f},{elbow-b*.014f,.052f,.052f},
          {elbow+b*.013f,.055f,.056f},{elbow+b*.033f-ruff*(.003f+.007f*crook),.057f,.055f},
          {elbow+b*.047f-ruff*.004f,.049f,.049f},{wr+ruff*.005f,.055f,.056f},
          {mix(elbow,sleeve,.54f),.050f,.052f},{mix(elbow,sleeve,.69f),.046f,.045f},
          {sleeve-b*.029f,.043f,.043f},{sleeve-b*.004f,.045f,.044f},
          {sleeve,.044f,.044f},{sleeve+b*.002f,.041f,.041f},{sleeve-b*.001f,.035f,.034f}},
          outside,M(225,213,188,LINEN),24,2,.041f,.135f,-7.4f*s);
    auto cuff=tube({{sleeve-b*.018f,.038f,.036f},{sleeve-b*.0047f,.037f,.038f},
                   {mix(sleeve,wrist,.64f),.036f,.035f},{wrist-b*.001f,.038f,.036f},
                   {wrist+b*.002f,.036f,.035f},{wrist+b*.0026f,.030f,.029f}},
                   outside,pearl,21,2,.017f,.117f);
    seam([&](float t){return fore.point(.815f,tau*t);},31,.00141f,piping);
    seam([&](float t){return fore.point(.754f,tau*t);},43,.00066f,stitch,true);
    seam([&](float t){return cuff.point(.52f,tau*t);},29,.00074f,M(182,161,130,LINEN));
    seam([&](float t){return upper.point(.17f+.699f*t,s*2.11f+.16f*sinf(t*5));},23,.00097f,stitch);
    seam([&](float t){return fore.point(.21f+.583f*t,s*2.019f+.13f*sinf(3.47f*t));},19,.00103f,stitch);
    if(lod>0){
        for(int k=0;k<3;k++){
            float v=.712f-.077f*k;
            V p=fore.point(v,-s*.191f),n=unit(p-fore.at(v).p);
            stud(p+n*.0019f,b,cross(n,b),{.0066f,.0066f,.0023f},M(130,86,53,LEATHER),11,6);
            line(p+n*.0041f-b*.0021f,p+n*.0044f+b*.0021f,.00054f,linen);
        }
        V p=cuff.point(.471f,-s*.13f),n=unit(p-cuff.at(.471f).p);
        stud(p+n*.0014f,b,cross(n,b),{.0069f,.0069f,.0029f},brass,13,7);
        stud(p+n*.0039f,b,cross(n,b),{.0049f,.0051f,.0023f},silk,10,6);

    }
    hand(side);
}
} // namespace father
