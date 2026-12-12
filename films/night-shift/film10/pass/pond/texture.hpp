#pragma once
#include "hide.hpp"
#include "maple.hpp"
#include "glaze.hpp"
namespace pond {
inline V shiftNormal(V n,V slope) {return norm(n-(slope-n*dot(n,slope)));}
inline V canopy(V reflection,float breeze) {
    V r=reflection;
    float top=pulse(-.08f,.15f,r.y);
    float roof=field(r*V(3,2,5)+V(18.5f));
    float twig=field(r*V(8,6,11)+V(breeze,.41f,.41f));
    float open=pulse(.42f,.57f,.17f*r.y+.49f*roof+.51f*twig-.07f);
    return (V(.018f,.031f,.047f)+V(.058f,.118f,.19f)*open)*top;
}
inline void cornea(const Scene& scene,const Life& a,int part,const Hit& h,V p,Mat& m,V& n) {
    Socket socket(a,part==OrbitL?-1:1);
    V v=norm(p-socket.c);
    float x=dot(v,socket.H),y=dot(v,socket.U),z=dot(v,socket.F);
    float span=h.pixel*1000.f/(8.91f*a.size);
    n=norm(a.rotate(v));
    V look=h.view;
    if(dot(n,look)<0)n=-n;
    V reflected=n*(2.f*dot(n,look))-look;
    float dither=.019f*std::sin(a.t*3.1f+.23f)+a.turn;
    x=x+.018f-.67f*dither-.043f*dot(look,a.rotate(socket.H));
    y=y-.062f+.007f*std::sin(a.t*4.19f)-.078f*dot(look,a.rotate(socket.U))-a.eyeLift;
    float radius=std::sqrt(x*x+y*y);
    if(a.identity>=2 && span>.105f) {
        float aperture=std::sqrt(sq(x*.804f)+sq(y*1.70f));
        float ring=pulse(.314f,.614f,aperture)*pulse(.89f,.656f,radius);
        m.base=mix(V(.0041f,.0036f,.0031f),rgb(0x8e5c31),ring)*a.value;
        m.rough=.16f;m.metal=0;m.coat=.88f;
        m.emit=V(.007f,.011f,.014f)*pulse(.1f,.57f,y);
        return;
    }
    float phase=std::atan2(y,x);
    float angle=phase+.051f*sinf(radius*14.f+phase*3.f)+.026f*sinf(radius*31.f+phase*7.f);
    V polar=V(cosf(angle),sinf(angle),radius);
    float broad=field(polar*V(14,14,7)+V(.26f));
    float ray=field(polar*V(41,41,6)+V(1.01f));
    float embers=field(V(x,y,1.f)*V(23,22,5));
    float silk=mix(.5f,field(polar*V(89,89,17)),pulse(.043f,.012f,span));
    float fleck=.24f*broad+.28f*ray+.22f*embers+.26f*silk;
    float grain=field(v*V(16,19,16)+V(.26f,2.21f,.091f));
    float cell=field(v*V(8,11,9)+V(9.16f,1.2f,5.6f));
    fleck=.48f*fleck+.31f*grain+.21f*cell;
    float scorch=pulse(.36f,.62f,fleck);
    V iris=mix(rgb(0x392315),rgb(0x9d632e),scorch);
    iris=mix(iris,rgb(0xd2af6a),.86f*pulse(.54f,.68f,fleck));
    iris*=.83f+.24f*sinf(phase*1.4f+.42f)+.18f*y;
    float strands=field(v*V(17,20,23)+V(.41f,2.61f,.14f));
    iris*=.79f+.48f*strands;
    iris=mix(iris,rgb(0x281a10),.66f*pulse(.36f,.19f,strands));
    float surround=pulse(.592f,.632f,radius+.034f*(broad-.5f))*pulse(.756f,.693f,radius-.08f*(embers-.5f));
    iris+=V(.064f,.042f,.018f)*surround*(.3f+.85f*ray);
    float encircle=pulse(.87f+.46f*span,.694f-.46f*span,radius+.034f*(ray-.5f));
    float occluded=.46f+.54f*pulse(.696f,.36f,y+.063f*ray);
    V brown=rgb(0x100e0b);
    V base=mix(brown,iris*occluded,encircle);
    float xp=fabsf(x+.0065f*sinf(50*y)),yp=fabsf(y+.017f*x+.014f*sinf(6*x+1.1f));
    float slit=std::pow(xp/.587f,2.41f)+sq(yp/.246f)+.145f*(ray-.5f);
    float pupil=pulse(1.06f+span*5.5f,.94f-span*5.5f,slit);
    V pitch=V(.0011f,.00133f,.00118f);
    base=mix(base,pitch,pupil);
    m.base=base*(.89f+.12f*a.value);
    m.rough=.094f+.053f*pulse(.4f,.85f,radius);m.metal=0;m.coat=.86f;
    float fresnel=.097f+.43f*std::pow(1-sat(dot(n,look)),3.2f);
    m.emit=canopy(reflected,.5f*sinf(a.t*.43f))*fresnel+
          iris*(.16f*encircle*(1-pupil)*occluded);
    // A cool fleck in the corneal film where sky is visible between the trees.
    V sky=norm(V(.64f,.61f,.79f));
    float soft=std::max(.013f,span*1.5f);
    float glint=std::exp(-dot(reflected-sky,reflected-sky)/(.0028f+soft*soft));
    V crease=reflected-norm(V(.49f,.59f,.93f));
    m.emit+=V(.75f,.91f,1.f)*(glint*2.9f+.82f*std::exp(-dot(crease,crease)/(.0018f+soft*soft)));
    // The eye carries two tiny surviving reflections of a car's lamps high in
    // the clear dome. Small enough that it can still be looked into.
    if (a.identity<2 && span<.12f){
        for (int j:{0,1}){
            const Car& c=scene.car[j];
            if(c.lights<.01f)continue;
            for (float sx:{-1.f,1.f}){
                V lamp=c.point(sx*.62f,.70f,1.77f), d=lamp-h.p;
                float width=(.093f/std::max(.45f,len(d)));
                V dn=norm(d),mismatch=reflected-dn;
                float l=dot(mismatch,mismatch);
                if(l>sq(4.6f*width+.1f))continue;
                float blur=std::max(.007f,span*2.2f);
                float dx=dot(mismatch,c.r),dy=dot(mismatch,norm(cross(c.r,dn)));
                float body=pulse(1.f+blur/width,.66f-blur/width,std::max(fabsf(dx),fabsf(dy)*1.52f)/width);
                float bloom=std::exp(-l/(width*width*2.55f));
                m.emit+=V(1.0f,.82f,.54f)*(3.2f*body+.54f*bloom)*c.lights;
            }
        }
    }
}
inline void pigment(const Life& a,int part,const Hit& h,V original,Mat& m,V& n){
    V p=original;
    float pixel=h.pixel*1000.f/a.size;
    float lateral=fabsf(p.z),sign=p.z>0?1.f:-1.f;
    float lip=p.y-mouth(p.x);
    float throat=pulse(26.7f,13.6f,p.y),back=pulse(25.f,45.f,p.y);
    float head=pulse(11,36,p.x),front=pulse(20,48,p.x);
    bool limb=part==Leg||part==Arm||part==Toe||part==DarkToe;
    bool fold=part==Brow||part==Lid;
    float face=(part==Hide||part==Snout)?head:0.f;
    // Pigment follows the animal's skin, in millimetres. The three scales of
    // breakup are independent, so an ochre blotch need not fall on a wart.
    V q=p+V(29.26f+.87f*a.identity,14.31f+5.4f*a.identity,-33.91f+3.12f*a.identity);
    float slow=field(q*V(.061f,.084f,.071f));
    float mott=field(q*V(.12f,.16f,.175f)+V(.2f,.89f,.42f));
    float local=field(q*.346f+V(1.4f,1.4f,.25f));
    V g0,g1,g2,g3,rough;
    float sub=pixel<1.72f?field(q*.814f,&g0):.5f;
    float grain=pixel<.95f?field(q*2.12f,&g1):.5f;
    float tiny=pixel<.37f?field(q*5.78f,&g2):.5f;
    float narrow=pulse(.34f,.067f,pixel);
    float pores=pulse(.75f,.16f,pixel);
    if(pixel>.31f){
        grain=mix(.5f,grain,pulse(.95f,.27f,pixel));
        sub=mix(.5f,sub,pulse(1.72f,.57f,pixel));
        local=mix(.5f,local,pulse(3.68f,.92f,pixel));
        mott=mix(.5f,mott,pulse(8.15f,2.45f,pixel));
    }
    float freckles=.38f*mott+.23f*slow+.25f*local+.14f*sub;
    float pigment=(.39f*slow+.31f*mott+.166f*local+.093f*sub+.039f*grain);
    float tint=clamp01(.31f+.62f*(slow-.29f)+.24f*(grain-.5f)+a.hue);
    V base=mix(rgb(0x665749),rgb(0x9a7553),tint);
    float dark=pulse(.481f,.381f,pigment-.032f*a.hue);
    float clay=pulse(.53f,.67f,pigment+.08f*(sub-.5f));
    base=mix(base,rgb(0x332820),dark*.87f);
    base=mix(base,rgb(0xb2956d),clay*.85f);
    base*=.82f+.28f*grain+.22f*(sub-.5f);
    V hidden=base;
    float lines=std::sin(.62f*p.x+.17f*p.y+3.3f*local+.63f*sub);
    if(limb) {
        float bar=pulse(.04f,.68f,lines+.60f*(slow-.5f));
        base=mix(base,rgb(0x3a3025),.38f*bar+.25f*dark);
        float under=pulse(17,0,p.y)*pulse(54,23,lateral);
        base=mix(base,rgb(0xbda17d),.43f*under);
    } else {
        float boundary=p.y-23.f-3.7f*head-3.1f*slow-2.5f*(mott-.5f)-.58f*grain;
        float belly=pulse(.6f,-3.1f,boundary);
        V ivory=mix(rgb(0x816d54),rgb(0xc6b38d),pulse(.26f,.58f,freckles));
        ivory=mix(ivory,rgb(0x594535),.69f*pulse(.39f,.285f,freckles+grain*.045f));
        base=mix(base,ivory,belly);
        // Canthal stripe meets a second long, broken brown bar behind the eye.
        float barLevel=39.8f+4.8f*pulse(24,47,p.x)-10.4f*pulse(25.f,-22.f,p.x)+1.87f*(local-.5f)+2.8f*(mott-.5f);
        float bar=7.f-.35f*front-2.2f*pulse(51.f,66.f,p.x);
        float band=pulse(bar+1.6f,bar-1.03f,fabsf(p.y-barLevel))*
                   pulse(8,24,lateral)*pulse(62,52,p.x);
        float pale=pulse(3.36f,.044f,fabsf(p.y-barLevel+bar+.91f))*pulse(12,22,lateral)*pulse(55,31,p.x);
        base=mix(base,rgb(0x9e8a66),pale*.68f);
        base=mix(base,rgb(0x30251f)*(.52f+.94f*grain),(.69f+.12f*local)*band);
        float bridge=pulse(9.4f,2.2f,lateral)*pulse(38.f,49.f,p.y)*pulse(47,17,p.x);
        base=mix(base,rgb(0xa88a62),bridge*.17f);
        if(face>0) {
            float cheek=pulse(20,29,p.x)*(.41f+.59f*pulse(1.4f,4.3f,lateral));
            float flecks=pulse(.30f,.48f,.44f*local+.26f*grain+.27f*sub);
            float stripe=pulse(3.55f,1.43f,fabsf(lip+.23f*(sub-.5f)-1.26f));
            base=mix(base,rgb(0xad8f6e),cheek*stripe*(.31f+.45f*flecks));
            float underline=pulse(-4.9f,-1.8f,lip)*pulse(.04f,-1.3f,lip);
            base=mix(base,rgb(0x524233),cheek*underline*(.44f+.45f*(1-flecks)));
            float gap=pulse(.99f+pixel,.24f,fabsf(lip+.11f*(grain-.5f)));
            base=mix(base,rgb(0x1d1512),cheek*gap);
        }
    }
    float mask=.33f+.51f*back+.12f*slow;
    if(limb)mask=part==Leg?.73f:part==Arm?.59f:.41f;
    if(fold) {
        base=mix(base,rgb(0x46372b),.36f+.16f*local);
        if(part==Lid)base=mix(base,rgb(0x292119),.51f);
        mask=.64f;
    }
    if(part==Gland){
        float margin=pulse(44.f,49.4f,p.y);
        V grainy=mix(hidden,rgb(0x946e4d),.19f+.19f*mott);
        base=mix(base,grainy,.21f+.71f*margin);
        base*=1-.32f*pulse(.22f,.105f,grain+.11f*sub);
        mask=1.096f;
    }
    if(part==Hide && face>.03f && lateral>21.f) {
        float r=sqrtf(sq((p.x-25.24f-.19f*(p.y-39.47f))/5.51f)+sq((p.y-39.47f)/4.88f));
        r+=.068f*(sub-.5f)+.039f*(grain-.5f);
        float k=pulse(1.08f,.87f,r);
        V drum=mix(rgb(0x352921),rgb(0x6c523a),.34f+.31f*sub);
        drum*=.64f+.64f*puff((r-.82f)*11.f)+.15f*puff((r-.14f)*5.f);
        base=mix(base,drum,k*.91f);mask*=1-.62f*k;
    }
    if(part==Drum) {
        V d=p-V(25.24f,39.47f,33.27f*sign);
        float r=sqrtf(sq((d.x-.23f*d.y)/5.36f)+sq((d.y-.32f*d.z*sign)/5.14f));
        base=mix(rgb(0x362a21),rgb(0x6e543c),.32f+.4f*sub);
        base*=.71f+.55f*puff((r-.74f)*15.f)+.18f*puff((r-.07f)*7.f);
        mask=.21f;
    }
    if(part==Toe||part==DarkToe){
        base=mix(base,rgb(0xa48462),.42f+.22f*slow);
        if(part==DarkToe)base=mix(base,rgb(0x533b2d),.75f);
    }
    if(part==Snout)base*=.84f;
    if(a.identity==1 && part==Hide) {
        // Identify the second traveller from behind. A worn, broken hairline
        // between the dorsal folds, and dark islands on the nearside shoulder.
        float line=p.z-.63f*sinf(.33f*p.x)-.67f*(local-.5f);
        float chalk=pulse(1.94f+.17f*pixel,.32f,fabsf(line))*pulse(41.f,49.f,p.y);
        float path=pulse(-63.f,-43.f,p.x)*pulse(40.f,18.f,p.x)*pulse(.264f,.618f,freckles);
        base=mix(base,rgb(0xbc9d6b),.64f*chalk*path);
        float r=sqrtf(sq((p.x+4.83f+.19f*(p.y-32.8f))/9.48f)+sq((p.y-32.8f)/5.3f));
        r+=.72f*(local-.5f)+.21f*(grain-.53f);
        float patch=pulse(24.f,33.f,lateral)*pulse(1.22f,.79f,r);
        base=mix(base,rgb(0x30261e),.59f*patch);
        base=mix(base,rgb(0x92765b),.25f*puff((r-1.03f)*5.22f));
    }
    if(a.identity>1&&part==Hide) {
        float stripe=puff((lateral-.47f*sinf(.32f*p.x))/(.81f+.68f*pixel));
        if(a.mottling>.74f)base=mix(base,rgb(0xad9670),.62f*stripe*back*pulse(51.f,24.f,p.x));
        if(a.mottling<.19f)base*=.67f+.56f*slow+.14f*mott;
    }
    if(part==Crease)base=rgb(0x372619);
    if(part==Naris)base=rgb(0x150f0b);
    float seed=0;
    float peb=pores>.002f?verruca(q*V(.74f,.86f,.76f),&g3,&seed):0.f;
    float small=narrow>.002f?verruca(q*V(1.62f,1.9f,1.88f)+V(7.04f),&rough):0.f;
    float spike=clamp01(1.6f*(sub-.32f));
    float k=pulse(.18f,.69f,peb)*pores;
    float rim=pulse(.18f,.36f,peb)*pulse(.74f,.29f,peb)*pores;
    float pepper=pulse(.28f,.107f,grain+.24f*(tiny-.51f));
    float punct=pulse(.63f,.89f,small)*narrow;
    base*=1+.14f*mask*k+.15f*seed*k-.18f*rim-.21f*pores*pepper-.16f*punct;
    base=mix(base,rgb(0x38281f),.35f*pulse(.81f,.94f,peb)*pores*spike*mask);
    float wet=clamp01(.43f+.24f*slow+.19f*grain+.31f*k+.13f*local);
    float crease=face*puff(lip*.95f);
    float reduction=1-.67f*crease;
    float relief=(.63f+.64f*mask)*reduction;
    V bump=(g0*(.147f*pulse(1.72f,.59f,pixel))+g1*(.178f*pores)+g2*(.137f*narrow)+
        g3*(.073f*peb*pores)+rough*(.046f*small*narrow))*relief;
    if(!limb && !fold && p.y<34.f){
        float glint=std::sin(2.41f*p.x+.52f*p.z+6.31f*slow+.76f*local+1.16f*a.breathe);
        bump+=V(.067f,.01f,.024f)*(glint*throat*pulse(14.f,39.f,p.x));
    }
    V lump,folds;
    float scales=pixel<1.8f?verruca(p*V(.249f,.318f,.293f)+V(2.27f),&lump):0.f;
    float second=pixel<1.8f?verruca(p*V(.448f,.534f,.527f),&folds):0.f;
    float warty=mask*reduction*pulse(1.8f,.38f,pixel);
    bump+=(lump*(.142f*scales)+folds*(.097f*second))*warty;
    V frecklesBrown=rgb(0x37271d);
    base*=1-.16f*scales*warty+.23f*scales*scales*warty;
    base=mix(base,frecklesBrown,.5f*pulse(.81f,.995f,scales)*warty);
    if(limb){
        // Damp the abrupt change of tangent where an upper limb joins the trunk.
        float rr=part==Arm?38.6f:36.1f;
        float hh=part==Arm?27.f:24.f;
        V dir=V((p.x+(part==Arm?-2.f:15.f))*(1.f/65.f),(p.y-hh)*(1.f/25.4f),p.z/rr);
        float d=(len(dir)-1.f)*rr;
        float join=pulse(9.6f,1.3f,d)*pulse(11.4f,22.f,p.y);
        V root=norm(a.rotate(dir*V(.42f,1,.77f)));
        n=norm(mix(n,root,join*.64f*sat(.65f+.72f*dot(n,root))));
        base=mix(base,hidden,.69f*join);
        if(part==Arm) {
            float fold=pulse(43.5f,33.4f,lateral)*pulse(1.f,19.f,p.x);
            V under=mix(rgb(0x836c59),rgb(0xb19878),freckles);
            base=mix(base,under,.61f*throat*fold);
            float armpit=puff((p.x-16.2f+.48f*(p.y-23.1f))/2.1f);
            base*=1-.24f*fold*armpit;
        }
    }
    n=shiftNormal(n,a.rotate(bump));
    m.base=base*V(1+.07f*a.hue,1+.06f*a.hue,1-.09f*a.hue)*a.value*a.dye;
    m.rough=.498f-.208f*wet+.111f*crease+.063f*pulse(1.45f,6.31f,pixel);m.coat=.28f+.49f*wet;
    if(part==Crease){m.coat=.59f;m.rough=.24f;}
    if(part==Naris){m.coat=.16f;m.rough=.57f;}
}
inline void film(const Scene& s,const Life& a,const Hit& h,V p,Mat& m,V& n){
    // The thin nictitating portion of the lower lid covers the iris first.
    // Its free edge is wet and smooth, with a last trace of colour beneath.
    int side=p.z>0?1:-1;
    Socket e(a,side);
    if(e.blink<.006f)return;
    V sphere=norm(p-e.c);
    float lon=std::asin(std::clamp(dot(sphere,e.H),-.999f,.999f));
    float lat=std::atan2(dot(sphere,e.U),dot(sphere,e.F));
    float lift=e.aperture(lon,-1)-lat;
    float thin=pulse(-.738f,-.398f,lat)*pulse(.98f,.67f,fabsf(lon))*pulse(.007f,.32f,e.blink);
    if(thin<.012f||lift<-.05f)return;
    Mat under=m;V normal=n;
    cornea(s,a,side>0?OrbitR:OrbitL,h,p,under,normal);
    float grain=field(p*1.32f);
    float fibre=field(p*V(1.8f,.32f,1.96f));
    float veil=.34f+.45f*pulse(-.2f,.61f,lift)+.13f*e.blink;
    V tissue=mix(rgb(0x59504b),rgb(0x9a8b71),.37f*grain+.35f*fibre+.28f*veil);
    V through=mix(under.base*.41f+tissue*.39f,tissue,veil);
    m.base=mix(m.base,through,thin*.86f);m.rough=mix(m.rough,.26f,thin);
    m.emit+=(V(.007f,.009f,.013f)+under.emit*.046f)*thin;
    n=norm(mix(n,normal,.52f*thin));
}
inline void surface(const Scene& s,const Hit& h,Mat& m,V& n){
    int part=m.tag%TAG,id=m.tag/TAG;
    bool tracked=Registration::tracked(m.tag);
    if(tracked)id=skinBinding.trackedID;
    if(id<0||id>=MaxPopulation)return;
    const Life& a=occupants[id];
    V p=a.local(h.p);
    if(part==OrbitL||part==OrbitR)cornea(s,a,part,h,p,m,n);
    else if(part==WaterBead)glaze::glass(a,h,p,m,n);
    else if(part==LeafBlade||part==LeafRib)maple::color(a,h,p,m,n);
    else if(part!=Simple) {
        float overlap=0;
        V v=tracked?skinBinding.at(m.tag,h.p,false,&overlap):p;
        V source=n;
        pigment(a,part,h,v,m,n);
        if(overlap>.02f) {
            Mat body=m;V normal=source;
            pigment(a,Hide,h,v,body,normal);
            m.base=mix(m.base,body.base,overlap*.86f);
            n=norm(mix(n,normal,.58f*overlap));
        }
        if(part==Lid)film(s,a,h,p,m,n);
    }
}
}
