#pragma once
#include "maker.h"
#include "moisture.h"

namespace milo {
// The wool suit is drawn over the same rotating rib cage as the exposed
// shoulders. The bust line, bottom of each stripe, straps and thread can
// therefore be cut on the flat and then fitted to a moving child.
struct Bodice {
    const Maker& w;
    const Pose&p;
    const Measure&m;
    float k,D,older,breath,raised[2];
    // Excursion of the shoulder blade in the rib-cage frame. Axes and
    // shoulders here, the sternum and trapezius below, all use the same
    // motion of the upper arm.
    struct Blade {
        V joint;
        float reach,lift,spread,compress,axilla;
    } blade[2];
    float fold,twist;
    struct Gauge {float y,width,depth,bow;};
    inline static constexpr Gauge pattern[]={
       {-.226f,.011f,.021f,-.007f},{-.211f,.045f,.046f,-.008f},
       {-.174f,.083f,.062f,-.009f},{-.111f,.111f,.079f,-.0065f},
       {-.048f,.119f,.083f,-.004f},{.017f,.122f,.082f,-.001f},
       {.124f,.119f,.0815f,.002f},{.234f,.109f,.082f,.005f},
       {.377f,.106f,.0813f,.0055f},{.478f,.108f,.0785f,.004f},
       {.606f,.112f,.0781f,.0007f},{.706f,.113f,.077f,-.00078f},
       {.817f,.109f,.071f,-.0034f},{.91f,.115f,.066f,-.004f},
       {.974f,.124f,.061f,-.0056f},{1.007f,.125f,.0574f,-.005f},
       {1.048f,.111f,.0506f,-.006f},{1.076f,.089f,.046f,-.0061f},
       {1.100f,.071f,.0429f,-.0068f},{1.128f,.056f,.0402f,-.0067f},
       {1.16f,.0478f,.0381f,-.0063f}};
    explicit Bodice(const Maker&w):w(w),p(w.p),m(p.m()),k(w.k),D(m.shoulder-m.hip),older(w.who==2?0:w.who==1?.66f:1.f),
        breath(p.act.breath+.63f*p.act.inhale){
        fold=std::clamp(-dot(p.hip.u,p.chest.f)*1.39f,-.7f,1.f);
        twist=std::clamp(dot(p.chest.f,p.hip.r)*1.53f,-1.f,1.f);
        for(int i=0;i<2;i++){
            float s=side(i);
            V d=unit(p.arm[i].elbow-p.arm[i].root);
            V joint=p.chest.local(p.arm[i].root)/k;
            joint.x=joint.x*s-m.halfArm/k;
            float cosine=dot(d,p.chest.u),out=s*dot(d,p.chest.r);
            raised[i]=step(-.4f,.98f,cosine);
            float arm=step(-.946f,.86f,cosine);
            float forward=dot(d,p.chest.f);
            float pressure=.484f*step(-.817f,-.994f,cosine)+.38f*p.act.tension;
            blade[i]={joint,forward,arm,out,pressure,step(-.871f,-.113f,cosine)};
        }
    }
    Gauge section(float y)const{
        constexpr int count=int(sizeof(pattern)/sizeof(Gauge));
        int id=0;while(id<count-2&&pattern[id+1].y<y)++id;
        auto&a=pattern[max(id-1,0)],&b=pattern[id],&c=pattern[id+1],&d=pattern[min(id+2,count-1)];
        float dt=c.y-b.y,u=sat((y-b.y)/dt);
        auto take=[&](float Gauge::*member){
            return herm(b.*member,c.*member,(c.*member-a.*member)*dt/(c.y-a.y),(d.*member-b.*member)*dt/(d.y-b.y),u);
        };
        float width=take(&Gauge::width);
        width*=1.f+older*(.027f*gauss(y,.015f,.152f)-.077f*gauss(y,.326f,.178f));
        float depth=take(&Gauge::depth)*(1-.064f*older*gauss(y,.29f,.26f))+.0034f*breath*gauss(y,.684f,.21f);
        return {y,width,depth,take(&Gauge::bow)};
    }
    Basis axis(float y)const{
        // The pelvis and upper back turn on different beats. A shallow
        // lumbar arc flattens when he folds at the waist. A shoulder
        // coming forward also glides round the ribs rather than shearing
        // the whole cylinder of the torso.
        float t=sat(y),s=1-t;
        Basis a=between(p.hip,p.chest,step(-.046f,.922f,y));
        V chord=p.chest.o-p.hip.o;
        V o=mix(p.hip.o,p.chest.o,y);
        V lower=limit(p.hip.u*D-chord,.106f*k);
        V upper=limit(p.chest.u*D-chord,.128f*k);
        o+=(lower*(.662f*s)-upper*t)*(s*t);
        if(y>1)o=p.chest.o+p.chest.u*((y-1)*D);
        if(y<0)o=p.hip.o+p.hip.u*(y*D);
        float lift=sinf(pi*t),curve=lift*(.0045f+.0021f*breath-.0043f*fold);
        curve-=(.00497f+.00273f*fold)*gauss(y,.72f,.222f)*step(1.f,.867f,y);
        float sway=.0046f*twist*lift*(1-2*t);
        a.o=o+a.v(sway*k,0,curve*k);
        return a;
    }
    // Angles measured from front. A paper pattern measurement of one
    // unit goes from greater trochanter to the tops of the shoulders.
    V surface(float a,float y,float extra=0,bool suit=false)const{
        const Gauge h=section(y);auto q=axis(y);
        float c=cosf(a),s=sinf(a),u=abs(s),front=sat(c),back=sat(-c);
        int i=s>0?1:0;float arm=raised[i];auto&g=blade[i];
        float lift=step(.56f,.987f,y)*sq(u)*arm*step(1.194f,1.031f,y);
        float offset=.00043f*sinf(4*a+.52f*y)*sinf(5.3f*y+.37f);
        float r=h.width-.0059f*lift,f=h.depth;
        float flesh=(.014f*gauss(y,.292f,.267f)*(1-.42f*older)+.0048f*breath*gauss(y,.667f,.19f))*sq(front);
        float shoulder=.0046f*gauss(y,.887f,.117f)*gauss(u,.58f,.25f);
        flesh+=front*(.0039f+.0056f*older)*gauss(y,.687f,.139f)*gauss(u,.45f,.34f);
        // The clavicle turns forward at its middle and away again at
        // the tip. The notch and two faint furrows rise on an inhale.
        float x0=abs(s*r);
        float collar=.982f+.068f*step(.009f,.104f,x0)-.017f*gauss(x0,.066f,.016f)
                          +.023f*arm*step(.013f,.09f,x0)+.008f*breath;
        float bone=gauss(y,collar,.022f)*step(.002f,.018f,x0)*step(.124f,.093f,x0);
        flesh+=front*((.0048f+.00071f*breath)*bone
             -.0022f*gauss(y,collar+.043f,.047f)*gauss(x0,.054f,.031f)
             -.0061f*gauss(y,.994f,.048f)*gauss(s,0,.131f)
             -.0015f*gauss(s,0,.070f)*gauss(y,.90f,.085f)
             +.00191f*gauss(x0,.010f+.064f*sat(y-1),.006f)*gauss(y,1.082f,.092f));
        // The sternum sits between the separate heads of the pectorals.
        // Below the clavicles the deltopectoral grooves lengthen as an
        // arm lifts. On the back the lower tips of the scapulae swing
        // outward and the inner borders move away from the spine.
        float muscle=gauss(y,.86f+.036f*g.lift,.111f);
        float fan=gauss(x0,.048f+.026f*g.lift,.044f);
        flesh+=front*((.0044f+.0016f*breath-.0022f*g.lift)*muscle*fan
                -.00236f*gauss(x0,.011f,.0063f)*gauss(y,.958f,.087f)
                -.00287f*gauss(x0,.094f-.021f*(1-y),.0127f)*gauss(y,.905f,.084f));
        float inner=.0235f+.0154f*g.reach+.0119f*g.lift;
        float wing=inner+.022f+.0174f*g.lift+.025f*(y-.704f);
        float edge=gauss(x0,wing-.014f,.0083f)*gauss(y,.854f-.022f*g.lift,.119f);
        float bladeBody=gauss(x0,wing+.012f,.033f)*gauss(y,.832f+.028f*g.lift,.126f);
        float ridge=gauss(y,.901f+.093f*step(.027f,.111f,x0)+.036f*g.lift,.025f);
        float rear=back*(.0078f*gauss(y,-.004f,.187f)+shoulder-.0053f*gauss(s,0,.089f)
              +(.00567f-.0015f*g.reach)*bladeBody+.00238f*edge+.00311f*ridge*gauss(x0,.068f,.047f)
              +.0025f*gauss(x0,.014f,.0098f)*gauss(y,.883f,.193f));
        float nape=step(.63f,1.102f,y)*gauss(y,1.101f,.132f);
        rear+=back*nape*(.0063f*gauss(u,.736f,.36f)+.0032f*gauss(s,0,.246f));
        // Lift the outer neck independently of the larynx, tapering
        // the trapezius around the acromion and away into the nape.
        float trap=gauss(y,1.076f,.091f)*sq(u);
        r+=.00559f*trap+.0026f*gauss(y,1.118f,.058f)*sat(-c);
        float root=gauss(y,.991f,.14f)*step(.041f,.121f,x0);
        r+=root*(std::clamp(g.joint.x,-.023f,.015f)*.68f+.00198f*g.spread);
        float bladeZ=root*std::clamp(.79f*g.joint.z+.0063f*g.reach,-.026f,.031f);
        float fabric=0;
        if(suit){
            float belly=gauss(y,.222f,.227f),side=gauss(u,1,.223f);
            fabric=.0028f+.00042f*sinf(29*a-12*y)*gauss(y,.437f,.62f);
            fabric+=.00138f*sinf(62*y+3.42f*sinf(4*a)+1.37f*s)*side*belly;
            fabric+=.0017f*gauss(y,.18f+.059f*sinf(3*a+.68f),.017f)*side;
            fabric+=.0011f*gauss(y,.522f+.048f*sinf(5*a),.028f)*side;
        }
        float thick=extra+fabric+offset;
        float x=s*(r+thick),z=c*(f+thick)+h.bow+flesh-rear+bladeZ;
        float high=gauss(y,1.032f,.125f)*step(.018f,.106f,x0);
        float loose=g.joint.y-.026f*arm;
        float dy=.0201f*lift+std::clamp(loose,-.019f,.023f)*high;
        dy+=.0042f*trap+.00334f*root+(.00287f+.00311f*breath)*bone*sat(c);
        if(stage::duetPortrait(this->w.c.shot)){
            // The top of the deltoid overlaps the lateral clavicle.
            // Carry the outline across the vest binding as he shrugs.
            float arch=gauss(y,1.064f,.074f)*gauss(x0,.09f,.038f)*sq(u);
            dy+=arch*(.0048f+.0028f*g.lift+.0035f*p.act.laugh);
            x+=s*(.0045f*arch);
        }
        dy+=(.0037f+g.joint.y*.21f)*g.axilla*step(.66f,.831f,y)*step(1.064f,.976f,y)*sq(u);
        dy+=.0013f*muscle*breath*front;
        return q(x*k,dy*k,z*k);
    }
    static constexpr float base=1.149f;
    // From the nape to the mastoid. The muscle on the side opposite a
    // turn is stretched. The other one gathers below the ear. The ring
    // at v=0 shares its points with the chest down to the last vertex.
    V throat(float a,float v)const{
        float c=cosf(a),s=sinf(a),front=sat(c),back=sat(-c);
        float turn=dot(p.head.f,p.chest.r),bow=-dot(p.head.f,p.chest.u);
        float tense=p.act.tension;
        float force=sat(.27f-.72f*turn*s+.24f*tense+.17f*p.act.inhale);
        float mid=gauss(v,.374f,.328f),headSize=m.cap.x/.077f;
        auto root=axis(base);
        V start=root(0,0,-.0063f*k);
        V end=p.head(0,-.035f*headSize,-.0152f*headSize);
        V a0=start+p.chest.v(0,.032f*k,.0017f*k);
        V a1=end-p.head.v(0,.026f*headSize,.002f*headSize);
        V origin=bez(start,a0,a1,end,v);
        // The chin turns at the atlas. The lower neck carries much less
        // rotation than the head, particularly in the look back at Papa.
        Basis q=between(p.chest,p.head,.694f*step(-.04f,.988f,v));
        float w=score(v,{{0,.0522f,-.019f},{.237f,.0431f,-.021f},
                  {.457f,.0397f},{.65f,.0419f,.026f},{1,.0524f,.007f}});
        float z=.03857f-.0031f*mid+.0123f*step(.384f,.956f,v);
        // Separate sternal and clavicular heads below each ear. Their
        // insertion travels back, past the angle of the jaw.
        float angle=abs(a);
        float track=.526f+1.256f*step(-.18f,.921f,v)+turn*side(s>0)*.157f*v;
        float over=gauss(v,.355f,.4f);
        float cord=(.00142f+.00304f*force)*gauss(angle,track,.151f+.061f*v)*over;
        float tendon=.00231f*gauss(angle,track+.383f*(1-v),.177f)*mid;
        float socket=.00134f*gauss(angle,track+.273f,.131f)*gauss(v,.23f,.171f);
        float voice=gauss(s,0,.253f)*front;
        float swallow=p.act.swallow*.0059f*gauss(v,.177f+.249f*p.act.swallow,.131f);
        float under=.0051f*gauss(v,.583f,.306f)*sq(front);
        under+=voice*(.0029f*gauss(v,.313f,.229f)+swallow+.00116f*p.act.breath);
        float occiput=back*(.0073f*gauss(v,.471f,.419f)-.00231f*gauss(s,0,.184f)
                            +.00318f*gauss(abs(s),.392f,.23f)*mid);
        float slope=.0049f*gauss(angle,1.94f,.622f)*gauss(v,.095f,.24f);
        float fat=.00216f*sat(bow)*front*gauss(v,.18f,.118f);
        float curve=cord+tendon-socket+slope+fat;
        if(stage::duetPortrait(this->w.c.shot)){
            // The larynx stands forward under the chin. Let the side
            // rise to the angle of the jaw and the back fill in where
            // the cap rolls towards the nape.
            float lifted=sat(-bow*1.43f);
            float shelf=gauss(v,.536f,.315f)*step(0,.225f,v)*step(1,.762f,v);
            under+=(.0043f+.0054f*lifted)*sq(front)*shelf;
            occiput+=.0031f*back*shelf;
            curve+=.0016f*gauss(angle,track,.209f)*shelf-.0016f*mid;
            w-=.00155f*mid;
        }
        float u=blend(k,headSize,step(.36f,.82f,v)*.82f);
        V vertex=origin+q.v(s*(w+curve)*u,0,c*(z+curve+occiput+under)*u);
        if(v>=.215f)return vertex;
        V cut=surface(a,base),prior=surface(a,base-.003f);
        V tangent=(cut-prior)*(.092f/(D*.003f));
        return mix(cut+limit(tangent,.143f*k)*v,vertex,step(0,.215f,v));
    }
    float neck(float a)const{
        float c=cosf(a),s=sinf(a);
        return .696f+.020f*c-.068f*sq(c)+.076f*gauss(abs(s),.638f,.281f)+
               .019f*gauss(c,.96f,.36f)+.015f*(s>0?raised[1]:raised[0])*sq(s);
    }
    V cloth(float a,float y,float out=0)const{return surface(a,y,out,true);}
    V top(float a,float dy=0,float out=0)const{return cloth(a,neck(a)+dy,out);}
    V hem(float a,float y,float rise=0)const{
        float warp=.0058f*sinf(3*a+1.28f*y)+.0042f*sinf(5*a-2*y+.48f);
        return cloth(a,y+warp,rise);
    }
    void damp()const{
        const auto&g=w.limb;
        float film=max(.84f*p.act.sweat,p.act.wet);
        if(g.quality<2||film<.18f)return;
        float time=p.t;
        Chisel ch(913+121*w.who);
        Moisture wet{g,w.c.eye};
        auto collar=[&](float a,float v){return surface(a,v);};
        auto skin=[&](float a,float v){return throat(a,v);};
        auto face=[&](float a){return p.chest.v(sinf(a),0,cosf(a));};
        int count=g.count(72);
        float slide=step(101.993f,103.127f,time);
        for(int j=0;j<count;j++){
            float a=ch(-.467f,.39f);
            if(j%4==1)a=ch(2.69f,3.54f);
            float h=ch(.793f,1.102f);
            float f=step(.13f,.894f,film+ch(-.214f,.18f));
            float radius=ch(.00048f,.001379f)*f;
            float shape=ch(.94f,1.86f),slope=ch(-.282f,.245f);
            float motion=.046f*slide*p.act.wet*ch(.21f,.91f);
            if(j%3==0){
                a=ch(-2.45f,2.45f);
                float level=ch(.143f,.691f)-motion;
                wet.on(skin,a,level,radius*.929f,shape,slope,face(a),w.skin.rgb,.742f);
            }else wet.on(collar,a,h-motion,radius,shape,slope,face(a),w.skin.rgb,.782f);
        }
        if(w.who==2&&time>39.7f&&time<54.25f){
            // The throat lifts against the second bead on the swallow.
            float touch=step(46.59f,49.36f,time);
            float v=.568f-.221f*step(49.29f,50.41f,time)-.241f*step(50.78f,53.19f,time);
            float a=-1.271f+.389f*(.49f-v);
            wet.on(skin,a,v,.00179f*touch,1.41f,-.23f,face(a),w.skin.rgb,.918f,true);
            wet.on(skin,a-.051f,v+.089f,.00069f*touch,1.13f,.14f,face(a),w.skin.rgb,.821f);
        }
    }
};
// A small table of the moving shoulder, from the two edges of the
// bib up to the base of the neck. Fit a strap by projecting onto this
// surface. The roll at the deltoid lifts the outside selvedge while the
// inside one remains in contact with the turning clavicle.
struct Shoulder {
    const Bodice& suit;
    int nu,nv;
    float s;
    std::vector<V> grid;
    Shoulder(const Bodice&body,float side):suit(body),s(side){
        const auto&g=suit.w.limb;
        nu=g.n(58,18);nv=g.n(52,17);
        grid.reserve((nu+1)*(nv+1));
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
            float a=(.121f+(pi-.242f)*i/nu)*s;
            float h=.687f+.508f*j/nv;
            V p=h<=Bodice::base?suit.surface(a,h):suit.throat(a,(h-Bodice::base)*suit.D/(.098f*suit.k));
            grid.push_back(p);
        }
    }
    V point(float u,float v)const{
        int a=std::clamp(int(u),0,nu-1),b=std::clamp(int(v),0,nv-1);
        auto r=grid.data()+b*(nu+1)+a;
        return mix(mix(r[0],r[1],u-a),mix(r[nu+1],r[nu+2],u-a),v-b);
    }
    V fit(V p,float weight,float distance,int i)const{
        if(weight<.0001f)return p;
        const auto&chest=suit.p.chest;
        V d=chest.local(p);
        float v=std::clamp((.313f+d.y/suit.D)*nv/.508f,0.f,float(nv));
        float phi=atan2f(abs(d.x)*.637f,d.z+.005f*suit.k);
        float u=std::clamp((phi-.121f)*nu/(pi-.242f),0.f,float(nu));
        V n{},delta{};
        for(int j=0;j<4;j++){
            V a=point(u+.51f,v)-point(u-.51f,v);
            V b=point(u,v+.51f)-point(u,v-.51f);
            delta=p-point(u,v);
            if(j==3){
                n=safe(cross(b,a)*s,chest.u);
                break;
            }
            float x=dot(a,a),y=dot(b,b),z=dot(a,b),det=max(1.e-16f,x*y-z*z);
            float c=dot(delta,a),d=dot(delta,b);
            u=std::clamp(u+std::clamp((c*y-d*z)/det,-3.5f,3.5f),0.f,float(nu));
            v=std::clamp(v+std::clamp((d*x-c*z)/det,-3.5f,3.5f),0.f,float(nv));
        }
        auto smooth=[](float x){return .5f*(x+sqrtf(x*x+.00000055f));};
        float collar=.00102f*gauss(d.y/suit.k,.0034f,.021f)*step(.073f,.039f,abs(d.x)/suit.k);
        // At a wider lens both clavicle and binding are coarser. Allow
        // the binding's chord to bow in between its sampled tangents.
        float ease=suit.w.limb.quality<3?.00126f:0.f;
        float h=smooth((.00464f+collar+distance+ease)*suit.k-dot(delta,n));
        V q=p+n*h;
        const auto&arm=suit.p.arm[i];
        V axis=unit(arm.elbow-arm.root);
        float along=dot(axis,q-arm.root);
        V contact=arm.root+axis*max(0.f,along);
        V away=q-contact;
        float apex=step(.018f,-.011f,along/suit.k);
        float required=(.0432f+.00692f*apex+.00184f*step(-.23f,.45f,dot(chest.u,axis))+distance)*suit.k;
        float amount=smooth(required-len(away));
        if(amount>.00007f){
            V r=safe(away,chest.u);
            V lift=safe(r-n*min(0.f,dot(n,r)),chest.u);
            // When a forearm crosses the bib the cloth stays underneath.
            // Throwing this binding out in front would put it over the arm.
            float front=step(.217f,.796f,dot(chest.f,axis));
            float across=step(.07f,-.334f,dot(chest.r,axis)*s);
            float swing=step(.013f,.056f,along/suit.k)*front*across;
            float attention=step(-.092f,-.014f,d.y/suit.k);
            q+=lift*(amount*(1-swing)*attention/max(.54f,dot(r,lift)));
        }
        return mix(p,q,weight);
    }
};
inline void Maker::torso()const{
    const auto&g=limb;Bodice suit(*this);
    suit.damp();
    int ring=g.n(91,24);constexpr float full=Bodice::base;
    auto az=[](float u){return (u-.5f)*tau;};
    g.grid(ring,g.n(53,14),[&](float u,float v){
        float a=az(u);return suit.surface(a,blend(suit.neck(a)-.061f,full,v));
    },[&](float u,float v,int i,int j){
        float a=az(u),s=sinf(a),c=cosf(a),h=blend(suit.neck(a)-.061f,full,v);
        C base=skin.rgb;
        base=mix(base,C{191,104,68},.23f*gauss(abs(s),.85f,.31f)*gauss(h,1,.15f));
        base=mix(base,C{159,78,50},.29f*gauss(s,0,.18f)*gauss(h,1,.107f)*sat(c));
        base=mix(base,C{235,164,112},.16f*gauss(h,.976f,.042f)*sat(c));
        base=mix(base,C{163,86,52},.127f*gauss(h,1.042f,.043f)*gauss(abs(s),.437f,.277f)*sat(c));
        base=mix(base,C{205,119,84},.119f*gauss(h,.806f,.187f)*sat(-c));
        base=mix(base,C{154,79,46},.21f*step(.17f,.03f,v));
        return M{base*tintCut(i,j,291,.017f),skin.kind};
    },.058f,true,true);
    g.grid(ring,g.n(32,10),[&](float u,float v){return suit.throat(az(u),v);},
      [&](float u,float v,int i,int j){
        float c=cosf(az(u)),s=sinf(az(u)),r=(.21f+.12f*sat(-c))*step(.016f,.68f,v);
        r+=.107f*gauss(abs(az(u)),.714f+1.358f*v,.214f)*gauss(v,.294f,.341f);
        r+=.042f*gauss(s,0.f,.222f)*sat(-c);
        if(stage::duetPortrait(this->c.shot)){
            r+=(.27f+.164f*sat(c))*step(.144f,.568f,v);
            r+=.072f*gauss(abs(az(u)),.694f+1.27f*v,.236f)*gauss(v,.312f,.249f);
        }
        C tint=mix(skin.rgb,C{159,89,66},r);
        return M{tint*tintCut(i,j,493,.021f),skin.kind};
    },.062f,true,true);
    // Lower edge to bib, cut along the courses of the knitting. Each
    // stripe gets its own pair of rows even when the camera pulls back.
    constexpr float levels[]={-.225f,.0225f,.108f,.226f,.343f,.459f,.574f,.678f,.816f};
    for(int band=0;band<8;band++){
        bool dark=band==0||band%2==1;
        auto pattern=[&](float a,float v){
            float h=blend(levels[band],levels[band+1],v);
            float warp=.008f*sinf(3*a+1.26f*h)+.0047f*sinf(5*a-.76f*h+.46f);
            return min(suit.neck(a),h+warp*step(-.188f,.071f,h));
        };
        int rows=g.n(band==0?12:8,band==0?5:3);
        g.grid(ring,rows,[&](float u,float v){float a=az(u);return suit.cloth(a,pattern(a,v));},
            [&](float u,float v,int i,int j){
                float a=az(u),y=pattern(a,v);
                float fold=gauss(abs(sinf(a)),.95f,.18f)*gauss(y,.18f,.24f);
                float darken=1-.063f*fold-.04f*sq(cosf(a-.87f))-.061f*p.act.wet;
                M thread=dark?knit:cream;
                return thread*(darken*tintCut(i,j,band+63,.053f));
            },.173f,true,true);
    }
    g.seam([&](float u){return suit.top(az(u),-.003f,.0014f);},87,.00471f*k,knit,true);
    g.seam([&](float u){return suit.top(az(u),-.019f,.0013f);},86,.00124f*k,cream,g.quality>=3);
    if(g.quality>=2)g.seam([&](float u){return suit.top(az(u),-.0287f,.0014f);},191,.00036f*k,M(knit.rgb*.63f,LINEN),false,true);
    for(int i=0;i<2;i++){
        float s=side(i);
        float a0=s*(.614f+.019f*s),a1=s*(pi-.532f),sideA=s*pi*.5f;
        auto seam=[&](float t,float d){
            float y=blend(-.07f,suit.neck(sideA)-.009f,t);
            float a=sideA+s*(.021f*sinf(5.4f*y)+.031f*gauss(y,.04f,.19f))+d;
            return suit.cloth(a,y,.00081f);
        };
        g.seam([&](float v){return seam(v,0);},57,.0023f*k,knit,true);
        g.seam([&](float v){return seam(v,.018f*s);},58,.00069f*k,M(mix(knit.rgb,milk,.47f),WOOL));
        if(g.quality>1)g.seam([&](float v){return seam(v,-.015f*s);},121,.00051f*k,M(mix(knit.rgb,milk,.33f),WOOL),false,true);
        // A real broad strap rolled over the shoulder. It rises off the
        // clavicle when the scapula swings up to streamline the dive.
        float shrug=dot(p.arm[i].root-p.chest.o,p.chest.u)/k;
        float lifted=.007f*suit.raised[i]+.78f*max(0.f,shrug);
        const Shoulder shoulder(suit,s);
        auto band=[&](float v,float w,float out=0.f){
            float x=(.0805f+.0176f*w)*s;
            float a=a0+s*w*.173f,b=a1-s*w*.190f;
            float rise=lifted*(.7f+.3f*w)+.00266f*suit.raised[i]*(1-.41f*w);
            V path[]={
                suit.top(a,-.078f,out+.004f),suit.top(a,-.015f,out+.004f),
                suit.surface(a,.803f,.005f+out),suit.surface(a,.906f,.0046f+out),
                suit.surface(a,1.01f,.004f+out)+p.chest.u*(rise*.67f*k),
                p.chest(x*k,(.0276f-.0077f*w+rise+out)*k,.024f*k),
                p.chest((x+.001f*s)*k,(.036f-.0087f*w+rise+out)*k,-.003f*k),
                p.chest((x-.002f*s)*k,(.0301f-.0081f*w+rise+out)*k,-.031f*k),
                suit.surface(b-s*.087f,1.014f,.0043f+out)+p.chest.u*(rise*.7f*k),
                suit.surface(b-s*.041f,.899f,.005f+out),suit.surface(b,.792f,.0049f+out),
                suit.top(b,.018f,out+.005f),suit.top(b,-.046f,out+.0041f)
            };
            V point=interpolate(path,v);
            // The arm's rounded head actually displaces the webbing.
            // At full extension the ear-side selvedge slides inward.
            float deltoid=ramp(.112f,.324f,.727f,.892f,v);
            float tuck=step(.21f,.8f,suit.blade[i].reach)*step(.16f,-.39f,suit.blade[i].spread);
            float pull=.0228f*tuck*ramp(.03f,.238f,.338f,.576f,v);
            point-=p.chest.r*(s*(deltoid*(.0054f+.0192f*suit.raised[i])+pull)*k);
            return shoulder.fit(point,ramp(.049f,.183f,.846f,.956f,v),out,i);
        };
        g.grid(g.n(15,6),g.n(54,21),[&](float u,float v){return band(v,u*2-1);},
            [&](float u,float v,int x,int y){
                return M{knit.rgb*tintCut(x,y,899,.105f),WOOL};
            },.107f,false,s>0);
        for(int d:{-1,1}){
            g.seam([&](float u){return band(u,d);},68,.00261f*k,M(knit.rgb*.84f,WOOL),true);
            g.seam([&](float u){return band(u,d*.753f,.00089f);},54,.00111f*k,cream,g.quality>=3);
            if(g.quality>1)g.seam([&](float u){return band(u,d*.601f,.00104f);},147,.00041f*k,M(mix(milk,knit.rgb,.56f),LINEN),false,true);
        }
        g.seam([&](float v){return band(.003f,2*v-1);},12,.00148f*k,knit,true);
        V centre=band(.047f,0,.0038f);
        V width=unit(band(.047f,.34f)-band(.047f,-.34f)),up=unit(band(.058f,0)-band(.036f,0));
        V normal=unit(cross(up,width))*s;
        if(dot(normal,p.chest.f)<0)normal=-normal;
        g.bead(centre,width,up,V{.0097f,.0097f,.0039f}*k,M(189,143,79,BRASS),18,8);
        g.bead(centre+normal*(.002f*k),width,up,V{.00777f,.00777f,.00267f}*k,M(240,216,168,IVORY),14,7);
        if(g.quality>=2)for(int j:{-1,1}){
            V pt=centre+normal*(.00451f*k)+width*(j*.00227f*k);
            g.bead(pt,width,up,V{.0011f,.00128f,.0005f}*k,M(95,65,41,WOOD),9,5);
            line(pt,pt-width*(j*.00241f*k)+normal*.00065f,.00044f*k,M(211,178,122,LINEN));
        }
    }
}
} // namespace milo
