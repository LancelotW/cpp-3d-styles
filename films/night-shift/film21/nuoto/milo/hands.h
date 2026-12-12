#pragma once
#include "limbs.h"

namespace milo {
// All fingers are posed, even on the walk back. The same three phalanges
// that lightly touch in a dive curl round the steel and take the towel.
struct Fingers : PalmSkin {
    using PalmSkin::PalmSkin;
    // During the little rehearsal for the plunge only thumb and index
    // press the wings of his nose. Carry those marks with the hand on
    // the approach, so neither finger lengthens to catch the face.
    BoneTip nostril(bool big)const{
        const Basis &q=w.p.head;
        const Basis anchor=noseHand(q);
        const Basis hand{wrist,thumb,normal,down};
        auto H=[&](float x,float y,float z){return hand(anchor.local(q(x,y,z)));};
        auto D=[&](float x,float y,float z){return safe(H(x,y,z)-H(0,0,0));};
        V root=big?at(.0092f,.0164f,.0069f):at(.0216f,.0688f,.00014f);
        V tip=big?H(.01503f,-.0377f,.08217f):H(-.01453f,-.0363f,.08313f);
        V distal=big?D(-.1f,.93f,-.317f):D(.654f,-.612f,-.582f);
        V end=tip-distal*(big?.0179f:.01471f);
        V pole=big?D(.77f,-.22f,.69f):D(-.83f,.123f,.553f);
        V mid=hinge(root,end,pole,big?.0213f:.02291f,big?.0182f:.01639f);
        auto out=big?D(.937f,-.153f,.243f):D(-.91f,-.21f,.17f);
        return BoneTip{root,mid,end,tip,project(out,distal),big?.0098f:.00722f};
    }
    void nails(V end,V axis,V dorsal,float r,float len0,bool big=false)const{
        if(b.quality<=0)return;
        V up=safe(axis),out=project(dorsal,up),wide=unit(cross(up,out));
        V p=end-up*(len0*.652f)+out*r*.825f;
        auto shell=[&](float u,float v){
            float x=(2*u-1),e=sqrtf(max(0.f,1-x*x));
            float lift=.00071f*k-r*(.20f*x*x+.041f*sq(v-.38f));
            float y=(v-.514f)*len0*(.51f+.49f*e);
            return p+up*y+wide*(r*.715f*x)+out*lift;
        };
        b.grid(b.n(11,5),b.n(6,3),shell,[&](float u,float v,int x,int y){
            C colour=mix(C{222,139,117},C{245,193,158},.34f+.31f*sq(2*u-1)+.12f*step(.72f,.97f,v));
            colour=mix(colour,C{247,219,178},.67f*step(.82f,.947f,v)+.28f*gauss(v,.18f,.119f));
            return M{colour,w.skin.kind};
        },.055f);
        if(b.quality>=3)b.filament([&](float u){return shell(.086f+.828f*u,.065f);},
            .00023f*k,.00008f*k,M(192,109,84,w.skin.kind),13);
    }
    // At the closest lens a millimetre is five pixels. The little
    // crescents follow the actual curved nail beds, and the dorsal
    // creases widen as he curls the fingers round the bigger hand.
    void fingerSkin(int which,V low,V a1,V a2,V tip,V upper,float r)const{
        const bool big=which==4;
        V x=safe(a1-low),y=safe(a2-a1),z=safe(tip-a2);
        float under=sat(1.61f*(1-dot(x,y))),over=sat(1.73f*(1-dot(y,z)));
        float load=a.pressure+.14f*a.linked;
        float direction=milo::side(i);
        V near=big?low-down*.0094f*k:low-x*.93f*r;
        // Stations 1, 4 and 7 pass exactly through the knuckles.
        Cut mould[]={
            {near,r*(big?.72f:.71f),r*(big?.87f:.924f)},
            {low,r*(big?1.396f:.967f),r*(big?1.46f:1.154f)},
            {mix(low,a1,.361f),r*(big?1.389f:.974f),r*(big?1.411f:1.055f)},
            {mix(low,a1,.767f),r*(big?1.26f:.919f),r*(big?1.282f:.986f)},
            {a1,r*(big?1.173f:1.014f),r*(big?1.152f:1.034f)},
            {mix(a1,a2,.296f),r*(big?1.038f:.936f),r*(big?1.114f:.973f)},
            {mix(a1,a2,.691f),r*(big?.908f:.845f),r*(big?.979f:.928f)},
            {a2,r*(big?.945f:.885f),r*(big?.98f:.917f)},
            {mix(a2,tip,.339f),r*(big?.869f:.801f),r*(big?.901f:.84f)},
            {mix(a2,tip,.617f),r*(big?.849f:.807f),r*(big?.874f:.817f)},
            {mix(a2,tip,.811f),r*(big?.766f:.681f),r*(big?.724f:.719f)},
            {tip,r*(big?.451f:.353f),r*(big?.482f:.407f)},
            {tip+z*(r*(big?.174f:.126f)),r*.025f,r*.031f}
        };
        // Transport the ellipse toward the wrist from the nail. A turn
        // at the middle joint now cannot spin a fingernail sideways.
        int count=b.n(124,36);
        Skinning shell;shell.rings.resize(count+1);
        V above=project(upper,z),prior=z;
        for(int k=count;k>=0;k--){
            float u=k/float(count);
            Cut knot=interpolate(mould,u);
            V d=safe(interpolate(mould,u+.0037f).p-interpolate(mould,u-.0037f).p,prior);
            if(dot(prior,d)>-.982f)above-=(prior+d)*(dot(above,d)/(1+dot(prior,d)));
            above=project(above,d);prior=d;
            V axis=safe(cross(above,d));
            shell.rings[k]={knot.p,axis*max(.000028f,knot.w),above*max(.000028f,knot.d)};
        }
        auto furrow=[&](float t,float u){
            float a=cosf(u),back=step(.16f,.75f,sinf(u));
            float flute=.125f*sq(a)+.038f*sinf(3.41f*a+.64f*which)+.042f*a*direction;
            float score0=gauss(t,3.99f+flute,.083f)+.71f*gauss(t,4.216f-.431f*flute,.066f);
            float score1=gauss(t,6.968f+flute,.101f)+.48f*gauss(t,7.162f-.23f*flute,.072f);
            return back*(score0*(1-.49f*under)+score1*(1-.63f*over))+
                .57f*step(-.26f,-.72f,sinf(u))*(gauss(t,4.114f-.21f*a*a,.113f)+gauss(t,7.092f+.11f*a,.09f));
        };
        auto surface=[&](float q,float angle,float lift=0.f){
            auto h=shell.at(q/12.f);
            float c=cosf(angle),sn=sinf(angle),d=sat(sn),inside=sat(-sn);
            float crease=furrow(q,angle);
            float g=.019f*gauss(q,4.08f,.382f)*d+.028f*gauss(q,7.051f,.366f)*d;
            // A broad pad underneath the end joint, flatter under the nail.
            g+=.060f*inside*gauss(q,9.221f,1.37f)-.041f*d*d*gauss(q,9.48f,1.267f);
            g+=.017f*gauss(q,1.316f,.672f)*d+.012f*c*sinf(q*.49f+which);
            g-=.043f*crease+.013f*sq(c)*gauss(q,2.844f,.60f);
            V delta=h.w*c+h.d*sn;
            return h.p+delta*(1+g)+safe(delta)*lift;
        };
        b.grid(b.n(34,11),count,[&](float u,float v){return surface(12*v,tau*u);},
            [&](float u,float v,int x0,int y0){
                float a0=tau*u,t=12*v,back=step(.16f,.91f,sinf(a0));
                float pink=.132f*step(0,2,t)+.193f*gauss(t,4.f,.51f)+.203f*gauss(t,7.f,.441f)+.22f*gauss(t,10.5f,1.37f);
                C tone=mix(w.skin.rgb,C(213,113,80),pink);
                tone=mix(tone,C{165,88,69},.41f*furrow(t,a0));
                tone=mix(tone,C{246,192,143},.31f*load*back*gauss(t,4.01f,.57f));
                return M{tone*tintCut(x0,y0,74+which,.014f),w.skin.kind};
            },.034f,true);
        if(!big){
            // The extensor hood is continuous from the metacarpal to
            // the first phalanx. The web between two fingers falls away
            // before their separate outlines begin.
            float centres[]={.0216f,.00749f,-.00704f,-.0209f};
            float at=centres[which],span=which==3?.0068f:.00774f;
            auto hood=[&](float u,float v){
                float f=2*u-1,edge=sq(f),m=step(.11f,.929f,v);
                float angle=pi*.5f-f*1.429f;
                float raw=(at+span*f)*(.887f+.113f*step(0,.56f,v));
                float turn=-acosf(std::clamp((raw-.00061f)/.03062f,-.97f,.97f));
                float end=which==3?.831f:.911f;
                V root=outline(turn,blend(.51f,end,step(0,.734f,v)));
                float s=blend(.20f,2.44f,v)-.299f*edge;
                V endPoint=surface(max(.0f,s),angle);
                float slip=(.00021f+.00149f*sq(edge))*(1-step(.143f,.496f,v));
                float yield=which==2?.00156f*a.pressure:0;
                float tendon=(.00204f+.00017f*a.pressure-yield)*gauss(v,.518f,.238f)*(1-.44f*edge);
                float sink=.00147f*step(.66f,1.f,edge)+.00047f*step(.861f,1.f,v);
                return mix(root,endPoint,m)+normal*((slip-tendon+sink)*k);
            };
            b.grid(b.n(24,13),b.n(32,17),hood,[&](float u,float v,int x0,int y0){
                C tone=mix(w.skin.rgb,C{241,175,127},.31f*load*gauss(v,.565f,.296f));
                return M{tone*tintCut(x0,y0,183+which,.013f),w.skin.kind};
            },.048f);
        }
        auto plate=[&](float x0,float y0,float up=0.f){
            float h=1-.127f*sq(2*y0-1);
            float depth=(.000144f+.00034f*(1.f-sq(x0))*sinf(pi*y0)+up)*k;
            float base=7.782f+.304f*sq(x0)+.037f*direction*x0;
            float end=10.839f-.371f*sq(x0);
            float t=blend(base,end,y0);
            return surface(t,pi*.5f+(big?.808f:.841f)*x0*h,depth);
        };
        b.grid(b.n(21,6),b.n(12,4),[&](float u,float v){return plate(2*u-1,v);},
            [&](float u,float v,int x0,int y0){
                float x=2*u-1;
                float pale=step(.351f-.17f*x*x,.063f,v)+step(.816f,1.f,v);
                C hue=mix(C{223,143,108},C{236,167,127},.48f+.27f*sq(x));
                return M{mix(hue,C{247,204,162},.59f*sat(pale+.29f*load)),w.skin.kind};
            },.021f);
        b.filament([&](float u){return plate(1.87f*(u-.5f),.021f,.000051f);},
            .000167f*k,.000068f*k,M(163,91,66,w.skin.kind),14);
        b.filament([&](float u){return plate(1.77f*(u-.5f),.922f,.000087f);},
            .000202f*k,.000134f*k,M(244,209,171,w.skin.kind),14);
    }
    void digit(int j)const{
        static constexpr float xs[]={.0216f,.00749f,-.00704f,-.0209f};
        static constexpr float l0[]={.02291f,.026f,.02426f,.01981f};
        static constexpr float l1[]={.01639f,.01791f,.01674f,.01372f};
        static constexpr float l2[]={.01471f,.01609f,.01544f,.01261f};
        static constexpr float starts[]={.0688f,.071f,.0684f,.0624f};
        static constexpr float radii[]={.00722f,.00761f,.00715f,.00628f};
        float f=1.5f-j,x=xs[j],r=radii[j]*k,y=starts[j];
        float curl0=curl*(.88f+.113f*j)+.034f*j;
        float fan=(f*.123f+.038f*(j==0))*a.spread;
        fan+=a.brush*(f*(.071f-.032f*(j==3))+.019f);
        auto ray=[&](float flex){
            return unit(down*cosf(flex)+normal*sinf(flex)+thumb*fan);
        };
        V p0=pad(x,y,.00014f),p1=p0+ray(curl0*.69f)*l0[j]*k,
          p2=p1+ray(curl0*1.81f)*l1[j]*k,p3=p2+ray(curl0*2.54f)*l2[j]*k;
        if(a.brush>0){
            float w=a.brush;
            constexpr float a0[]={-.127f,-.058f,.067f,.158f};
            constexpr float a1[]={.026f,.164f,.368f,.532f};
            constexpr float a2[]={.104f,.321f,.593f,.771f};
            p1=p0+ray(blend(curl0*.69f,a0[j],w))*l0[j]*k;
            p2=p1+ray(blend(curl0*1.81f,a1[j],w))*l1[j]*k;
            p3=p2+ray(blend(curl0*2.54f,a2[j],w))*l2[j]*k;
        }
        V dorsal=project(-normal,safe(p3-p2));
        if(grip>0){
            // Extend the three phalanges out of the grip one by one.
            // A direct blend to the free fingertip would take a chord
            // through the steel on the first frame of the release.
            float open=a.open;
            float theta=.51f,phi=theta+l0[j]/.0317f-.292f*open;
            float chi=phi+l1[j]/.0317f-.496f*open,d=chi+l2[j]/.0317f-.604f*open;
            p0=mix(p0,cover(theta,x,.03371f),grip);
            p1=mix(p1,cover(phi,x,.03393f+open*.0147f),grip);
            p2=mix(p2,cover(chi,x,.03248f+open*.0294f),grip);
            p3=mix(p3,cover(d,x-.0004f*j,.03192f+open*.0437f),grip);
            dorsal=safe(mix(dorsal,down*sinf(d)-normal*cosf(d),grip));
        }
        if(pinch>0){
            V q=a.pinch;
            if(w.who!=2&&w.c.shot>=stage::SENTINELS){
                // The edge lies in the web, with the tips hooking back
                // under it. A short row of identical points at the hem
                // crushed the proximal phalanges into the palm. Set the
                // terminal pad, then solve back through both knuckles.
                V pad=q+(thumb*(xs[j]-.0177f)+down*(.0068f-.00282f*j)
                         -normal*(.0052f+.00103f*j))*k;
                V distal=safe(normal*(.631f+.064f*j)-down*.768f-thumb*(.144f-.067f*j));
                V joint=pad-distal*(l2[j]*k);
                V knuckle=hinge(p0,joint,-normal+thumb*(.247f-.132f*j),l0[j]*k,l1[j]*k);
                p1=mix(p1,knuckle,pinch);p2=mix(p2,joint,pinch);p3=mix(p3,pad,pinch);
                dorsal=safe(mix(dorsal,project(down,distal),pinch));
            }else if(j==0){
                p1=mix(p1,q+thumb*.0153f-down*.0143f-normal*.0212f,pinch);
                p2=mix(p2,q+thumb*.0048f-down*.0005f-normal*.0176f,pinch);
                p3=mix(p3,q-normal*.0065f,pinch);
                dorsal=safe(mix(dorsal,-normal+down*.59f,pinch));
            }else{
                float t=j-1;
                V support=q-thumb*(.011f+t*.0141f);
                p1=mix(p1,support-down*(.018f+.005f*t)-normal*.017f,pinch);
                p2=mix(p2,support-down*(.004f+.006f*t)-normal*.014f,pinch);
                p3=mix(p3,support-down*(.002f+.008f*t)-normal*.0016f,pinch);
                dorsal=safe(mix(dorsal,down*.75f-normal*.49f,pinch));
            }
        }
        if(a.linked>0){
            auto f=knuckles(a).digit[j];
            float close=a.linked;
            float w=close*(1-close);
            float u=sat(close+(.193f*j-.276f)*w);
            V low=p1-p0,mid=p2-p1,tip=p3-p2;
            p1=p0+safe(mix(low,f.b-f.a,u))*l0[j]*k;
            p2=p1+safe(mix(mid,f.c-f.b,sat(u-.122f*w)))*l1[j]*k;
            p3=p2+safe(mix(tip,f.tip-f.c,sat(u-.207f*w)))*l2[j]*k;
            dorsal=safe(mix(dorsal,f.out,u));
        }
        if(a.nose>0){
            if(j==0){
                auto f=nostril(false);
                p1=mix(p1,f.b,a.nose);p2=mix(p2,f.c,a.nose);p3=mix(p3,f.tip,a.nose);
                dorsal=safe(mix(dorsal,f.out,a.nose));
            }else{
                float d=1.04f+.049f*j;
                V x=p0+ray(d*.94f)*l0[j]*k;
                V y=x+ray(d*1.91f)*l1[j]*k;
                V z=y+ray(d*2.61f)*l2[j]*k;
                p1=mix(p1,x,a.nose);p2=mix(p2,y,a.nose);p3=mix(p3,z,a.nose);
                dorsal=safe(mix(dorsal,project(normal*1.03f+down*.28f,safe(z-y)),a.nose));
            }
        }
        if((w.c.shot==stage::FINGERS||w.c.shot==stage::TUCK)&&b.quality>=3){
            fingerSkin(j,p0,p1,p2,p3,dorsal,r);
            return;
        }
        V axis0=safe(p1-p0),axis2=safe(p3-p2);
        auto tube=b.pipe({{p0-axis0*r*.83f,r*.92f,r*1.07f},{p0,r*1.055f,r*1.193f},
            {mix(p0,p1,.58f),r*.944f,r*1.03f},{p1,r,r*1.06f},
            {mix(p1,p2,.52f),r*.891f,r*.941f},{p2,r*.871f,r*.915f},
            {mix(p2,p3,.55f),r*.821f,r*.85f},{p3-axis2*(r*.48f),r*.73f,r*.787f},
            {p3+axis2*(r*.026f),r*.38f,r*.468f},{p3+axis2*(r*.123f),r*.06f,r*.052f}},
            thumb,M(mix(w.skin.rgb,C{224,125,92},.23f),w.skin.kind),16,3,.06f);
        nails(p3,axis2,dorsal,r*.81f,r*1.14f);
        if(b.quality>=3){
            for(int n=0;n<2;n++){
                float v=n?.572f:.329f;
                b.filament([&](float u){return tube.P(v+.008f*sinf(u*pi),.78f+u*1.37f,1.004f);},
                    .00019f*k,.000072f*k,M(187,109,81,w.skin.kind),10);
            }
        }
    }
    void big()const{
        V a0=pad(.0092f,.0164f,.0069f);
        V a1=pad(.0245f,.0276f,.0129f),a2=at(.035f,.0412f,.022f),a3=at(.0372f,.0601f,.0248f);
        a2+=normal*(curl*.0086f*k)+thumb*(a.thumb*.006f*k);
        a3+=normal*(curl*.018f*k)-thumb*(curl*.011f*k);
        a3+=down*(.0037f*k*a.spread);
        V dorsal=unit(thumb-normal*.57f);
        if(grip>0){
            float e=max(a.pass,a.open);
            a1=mix(a1,cover(-.85f+.16f*e,.021f,.0373f+.0031f*e),grip);
            a2=mix(a2,cover(-1.32f+.35f*e,.0278f+.004f*e,.0353f+.008f*e),grip);
            a3=mix(a3,cover(-1.908f+.947f*e,.024f+.016f*e,.0332f+.0134f*e),grip);
            dorsal=safe(mix(dorsal,-down*.86f+Y*.41f,grip));
        }
        if(pinch>0){
            V q=a.pinch;
            if(w.who!=2&&w.c.shot>=stage::SENTINELS){
                V pad=q+(normal*.0062f+thumb*.0033f+down*.0021f)*k;
                V joint=pad-safe(down*.86f-thumb*.423f-normal*.264f)*(.0198f*k);
                V base=hinge(a0,joint,thumb*.76f+normal*.422f,.0283f*k,.0244f*k);
                a1=mix(a1,base,pinch);a2=mix(a2,joint,pinch);a3=mix(a3,pad,pinch);
            }else{
                a1=mix(a1,at(.024f,.040f,.023f),pinch);
                a2=mix(a2,q-down*.0302f+normal*.0121f+thumb*.010f,pinch);
                a3=mix(a3,q+normal*.00723f-thumb*.0004f,pinch);
            }
            dorsal=safe(mix(dorsal,normal*.83f+thumb*.53f,pinch));
        }
        if(a.brush>0){
            a1=mix(a1,at(.026f,.0248f,.012f),a.brush);
            a2=mix(a2,at(.0441f,.0307f,.0184f),a.brush);
            a3=mix(a3,at(.055f,.0449f,.02728f),a.brush);
        }
        if(a.palmFlat>0){
            a1=mix(a1,at(.0236f,.0301f,.007f),a.palmFlat);
            a2=mix(a2,at(.0334f,.0471f,.009f),a.palmFlat);
            a3=mix(a3,at(.0386f,.0681f,.0102f),a.palmFlat);
        }
        if(a.linked>0){
            auto f=knuckles(a).digit[4];
            float press=a.linked+.49f*a.linked*(1-a.linked);
            a1=mix(a1,f.b,press);a2=mix(a2,f.c,press);a3=mix(a3,f.tip,press);
            dorsal=safe(mix(dorsal,f.out,press));
        }
        if(a.nose>0){
            auto f=nostril(true);
            a1=mix(a1,f.b,a.nose);a2=mix(a2,f.c,a.nose);a3=mix(a3,f.tip,a.nose);
            dorsal=safe(mix(dorsal,f.out,a.nose));
        }
        if((w.c.shot==stage::FINGERS||w.c.shot==stage::TUCK)&&b.quality>=3){
            fingerSkin(4,a0,a1,a2,a3,dorsal,.0098f*k);
            return;
        }
        V axis=safe(a3-a2);
        M colour{mix(w.skin.rgb,C{211,116,79},.23f),w.skin.kind};
        b.pipe({{a0-down*(.0091f*k),.006f*k,.009f*k},
              {a0,.0128f*k,.0146f*k},{mix(a0,a1,.54f),.0129f*k,.0142f*k},
              {a1,.0119f*k,.0114f*k},{mix(a1,a2,.57f),.00926f*k,.0098f*k},
              {a2,.00912f*k,.00953f*k},{mix(a2,a3,.53f),.0087f*k,.00872f*k},
              {a3-axis*(.0039f*k),.00724f*k,.00718f*k},
              {a3,.0046f*k,.00472f*k},{a3+axis*(.00174f*k),.00049f*k}},
              normal,colour,14,3,.128f,.023f);
        nails(a3,axis,dorsal,.00823f*k,.010f*k,true);
    }
};
inline void Maker::palm(int i)const{
    PalmSkin(*this,i).hull();digits(i);
}
inline void Maker::digits(int i)const{
    Fingers f(*this,i);
    for(int j=0;j<4;j++)f.digit(j);
    f.big();
}
} // namespace milo
