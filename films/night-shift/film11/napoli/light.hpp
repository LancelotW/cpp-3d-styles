#pragma once
#include "museum.hpp"
#include "shadow.hpp"
namespace salone {
inline V sky(const Scene&,V d){return V(.438f,.573f,.748f)*(.732f+.726f*sat(d.y));}
inline float pool(float a,float r){float q=a/r;return 1.f/sq(1+q*q);}
inline float pool2(float a,float b,float r){return 1.f/sq(1+(a*a+b*b)/sq(r));}
inline float gloss(V n,V v,V l,float roughness,float nl,float nv){
    if(nl<.0003f)return 0;
    V h=norm(v+l);float nh=sat(dot(n,h)),vh=sat(dot(v,h));
    float a=sq(roughness),b=a*a,k=.5f*a;
    float d=.318309886f*b/sq(1.f+nh*nh*(b-1));
    float g=nl/std::max(.0001f,4*mix(nv,1,k)*mix(nl,1,k));
    return d*g*std::min(5.f,1.f+20.08f*fifth(1-vh));
}
inline float surfaceWeave(V p,float pixel){
    float x=p.x+1.2f*p.y,y=p.z+.43f*p.y;
    float mottled=.079f*(grain(.164f*x,.211f*y,912)-.5f);
    if(pixel<.96f){
        float q=grain(4.921f*x,5.882f*y,2393);
        mottled+=smooth(.96f,.17f,pixel)*((q-.5f)*.292f+(.5f-grain(1.984f*x,28.1f*y,476))*.068f);
    }
    return 1+mottled;
}
inline V brightField(V r,float rough){
    // A black flag, two window banks, the ceiling wash and the long
    // fluorescent lip of the case appear in the small hardware.
    V a=V(.096f,.091f,.083f)+V(.077f,.084f,.108f)*sat(r.y+.32f);
    float blur=.021f+.063f*rough;
    float lamp=pool(r.y-.78f,blur)*smooth(.3f,.5f,-r.z)+.464f*pool(r.y-.94f,blur*.57f);
    float bar=smooth(.33f,.78f,std::abs(r.x))*smooth(.063f,.33f,r.y)*smooth(.896f,.62f,r.y);
    return a+V(1.33f,1.57f,1.74f)*bar+lamp*V(3.18f,2.24f,1.407f);
}
struct Windows {
    Beam tall,clerestory;
    void shutters(const Scene& s){
        tall.sundial({-64,-108,2150},V(-.661f,.437f,.711f),8118,s.w>=1200?2031:1115);
        // The opposite wardrobe, the floor and each low case share one
        // moving occlusion map. The sunlight is clipped by the masonry.
        for(int i=s.caseLast;i<int(s.tris.size());i++){
            auto& q=s.tris[i];
            if(q.object!=61&&q.shadow)tall.add(q,i);
        }
        tall.focus();
        clerestory.sundial({0,2,5480},V(.658f,.231f,-.699f),5755.f,s.w>1200?1336:803);
        for(int i=s.caseLast;i<int(s.tris.size());i++){
            auto& q=s.tris[i];
            if(q.object!=61&&q.shadow)clerestory.add(q,i);
        }
        clerestory.focus();
    }
    float leadwork(V p,V n)const{
        // The sun reaches the left jamb through the opposite casement.
        // Project every glazing bar from the real opening, and let the
        // edge crop the beam as the shoulders cross it.
        if(p.z<1250||p.z>9470)return 0;
        float nx=sat(dot(n,clerestory.dir));
        float x=3583-p.x;
        float u=p.z-x*(.699f/.658f)-2040.f;
        float v=p.y+x*(.231f/.658f)-970.f;
        if(std::abs(u)>1316||std::abs(v)>1984||nx<=0)return 0;
        float illum=smooth(1113.f,721.f,std::abs(u))*smooth(1833.f,1480.f,std::abs(v));
        float rail=1-.391f*pool(u,119.f)-.167f*pool(u-310,121.f)-.192f*pool(u+310,121.f);
        float sash=1-.283f*pool(v-917.f,114.f)-.13f*pool((fract(v*.00271084f)-.5f)*368.88f,116.f);
        float d=clerestory.sample(p,nx,true,n,.0647f);
        return illum*rail*sash*d*nx;
    }
    float visibility(V p,V n,float nl)const{return nl<.001f?0.f:tall.sample(p,nl,true,n,.127f);}
};
inline V hallLight(const Scene& s,const Plate& plate,const Hit& h,Mat m,const Windows& gate){
    const V p=h.p,n=h.n,v=h.view;
    if(m.kind==K_LAMP){
        if(m.tag==119){
            float y=smooth(-680.f,2130.f,p.y);
            float sky=.514f+1.164f*y;
            float shade=.189f*grain(p.x*.0036f,p.y*.0036f,299);
            float bounce=pool(p.y-137,487)*(.19f+.61f*grain(p.x*.0043f,p.y*.009f,19));
            return m.base*mix(V(1.04f,.98f,.822f),V(.847f,.971f,1.07f),y)*(sky-shade)+V(.188f,.122f,.064f)*bounce;
        }
        return m.base;
    }
    V lightDir=gate.tall.dir;
    V backDir=norm(V(.729f,.43f,.711f));
    float env=sat(n.y*.49f+.5f),self=h.reflected?.98f:ambientShadow(plate,h);
    float a=sat(dot(n,lightDir)),b=sat(dot(n,backDir));
    float nv=sat(dot(n,v)),rim=fifth(1-nv);
    V light=V(.224f,.211f,.187f)*(.63f+.78f*env);
    float leftZ=p.z+(p.x+3440)*1.0756f;
    float leftY=p.y+(p.x+3440)*.661f;
    float gateZ=leftZ-6030;
    float rake=pool(gateZ,1281)+.809f*pool(gateZ+7981,1461)+.82f*pool(gateZ-8020,2120);
    float over=.227f+.773f*smooth(4321,1843,leftY);
    float barred=1-.49f*pool(gateZ-513,143)-.21f*pool(gateZ+165,161)-.17f*pool(gateZ-78,181);
    float window=.186f+(.548f+1.63f*rake)*barred*over;
    float shade=(h.object<41||m.kind==K_FLOOR||h.object==63)&&p.z<7491?gate.visibility(p,n,a):1;
    V day=V(.927f,1.061f,1.173f)*(window*shade);
    V amber=V(1.134f,.832f,.543f)*(.671f+.572f*pool(p.z+p.x*.128f-1913,1063));
    light+=day*a+amber*b;
    float sheen=gloss(n,v,lightDir,m.rough,a,nv);
    V out;
    if(h.object<41){
        // The visitors cross two different pools of daylight. The brightest
        // one catches the fold of a sleeve and only the outer edge of a cheek.
        float key=1.544f*sat((dot(n,lightDir)+.089f)*.921f);
        float cool=1.214f*sat((dot(n,backDir)+.089f)*.921f);
        float reach=.818f+.327f*pool(p.z-1738,1482);
        V soft=V(.099f,.111f,.119f)*(.383f+.839f*env);
        float fall=pool(p.x-p.z*.201f+486,1268);
        soft+=V(.086f,.056f,.038f)*(1.071f-fall);
        V warm=amber*V(.97f,.932f,.888f)*(.49f+.324f*fall);
        V glints=(day*key+warm*cool);
        float scatter=0;
        if(m.kind==K_SKIN){
            soft*=V(.72f,.682f,.648f);
            m.base=mix(m.base,V(lum(m.base)),.208f);
            scatter=sat(.21f+.79f*dot(n,backDir))*(1-nv);
            m.base*=.815f;
        }
        if(m.kind==K_HAIR){
            float nap=grain(p.x*.129f+p.z*.069f,p.y*.024f,19);
            m.base*=.714f+.814f*nap;
            glints*=V(.87f,.922f,1);
        }
        if(m.kind==K_TEX||m.kind==K_LINEN){
            float fold=grain(p.x*.043f,p.y*.0271f+.0366f*p.z,8921);
            m.base*=.842f+.306f*fold;
        }
        // Cloth sheen is narrowly tangent and inherits the colour of the
        // fibre rather than becoming a white plastic crescent.
        V fibre=mix(V(.47f),m.base,.639f);
        float edge=m.kind==K_HAIR?.571f:m.kind==K_SKIN?.319f:.391f;
        float silk=.612f*sq(1-nv)*(.191f+.809f*rim);
        float backGloss=gloss(n,v,backDir,m.rough,b,nv);
        V surface=(day*sheen+warm*backGloss)*(m.kind==K_HAIR?.079f:.031f);
        out=m.base*(soft*1.135f+glints*reach)+fibre*glints*(silk*edge)
              +surface+V(.248f,.117f,.059f)*scatter;
        if(h.object==3){
            // The visitor clears the spill from the neighbouring cabinet.
            // Its near strip catches only the nap of her coat and the hair.
            float rim=sq(1-nv)*(.335f+.665f*sat(dot(n,norm(V(.63f,.826f,.21f)))));
            float time=smooth(94.289f,94.867f,s.time)*(1-smooth(95.54f,96.861f,s.time));
            float reach=pool2(p.y-165,p.z-433,232)*time;
            out+=V(.144f,.103f,.058f)*(rim*reach*(m.kind==K_HAIR?1.677f:.61f));
            // Light bounced by the pale card and adjacent lit display
            // grazes her face as it comes below the edge of the case.
            if(m.kind==K_SKIN){
                float wrap=sat(.22f+.78f*dot(n,norm(V(-.82f,.13f,-.75f))));
                out+=m.base*V(.191f,.152f,.133f)*wrap*reach;
            }
        }
        self=std::min(1.f,self*.986f);
    }else if(m.kind==K_FLOOR){
        float w=890.f;
        float u=fract((p.x+.09f*p.z)/w),v=fract((p.z-.09f*p.x)/w);
        float gap=std::min({u,1-u,v,1-v})*w;
        m.base*=.759f+.4f*grain(p.x*.0047f,p.z*.0082f)+.114f*grain(p.x*.092f,p.z*.092f,112);
        m.base*=.46f+.54f*smooth(0,h.pixel+3,gap);
        for(auto& q:s.contacts)self*=1-q.darkness/sq(1+sq((p.x-q.p.x)/q.rx)+sq((p.z-q.p.z)/q.rz));
        float wash=pool(p.z-p.x*.621f-3051,1092);
        float axial=pool((p.x-.038f*p.z),1315.f);
        float floorSpot=.279f+.511f*pool(p.x-p.z*.21f-1074,1530);
        V reflected=V(.187f,.233f,.26f)*wash+V(.114f,.142f,.163f)*axial;
        out=m.base*(V(.176f,.154f,.137f)+day*a*(.41f+.28f*floorSpot))+(reflected*.549f*shade);
    }else if(h.object==63){
        float y=p.y-floorY;
        float inside=smooth(984,1056,y)*smooth(2210,2000,y);
        float dish=m.kind==K_CLAY?.54f:.2f;
        light+=V(.89f,.822f,.59f)*((.526f+.992f*a+.586f*env)*inside*(.791f+dish));
        out=m.base*light*(m.kind==K_CLAY?.516f:.84f)+V(.037f*sheen+.0118f*rim)+m.metal*brightField(mirror(-v,n),m.rough)*m.base;
    }else{
        float x=p.x+.247f*p.z,y=p.y+.377f*p.z;
        float stain=.78f+.34f*grain(x*.0031f,y*.003f,291)+.128f*grain(x*.025f,y*.021f,1871)+.069f*grain(x*.152f,y*.196f,33);
        float spot=.436f+.881f*pool(p.x+p.y*.56f+2250,2232)+.736f*pool(p.z-p.x*.671f-6610,1264);
        float arch=pool(p.x-411,2748);
        float slide=.693f+.438f*pool(p.y+.62f*p.x-663,2251);
        out=m.base*stain*(light*(spot*.643f*slide)+V(.039f,.032f,.028f));
        out+=m.base*V(.145f,.171f,.192f)*(arch*pool(p.z-6861,982)*(.61f+.83f*env));
        if(m.metal>.01f)out+=m.metal*brightField(mirror(-v,n),m.rough)*m.base;
    }
    float sun=gate.leadwork(p,n);
    float absorb=h.object==63?.779f:h.object<41?1.245f:m.kind==K_FLOOR?.674f:1.709f;
    out+=m.base*V(1.071f,.873f,.694f)*(sun*absorb);
    float aerial=.126f*smooth(3800,16600,h.depth);
    return mix(out*self,V(.359f,.363f,.358f),aerial);
}
struct Electrics {
    Original art;
    Beam side,kicker;
    Windows gallery;
    V die;
    void rig(const Scene& s){
        die=convert(baker::mark(art.request).p)*10.f;
        bool fine=s.w>=1200;
        side.sundial({28,40,-20},V(-.84f,.573f,-.244f),551,fine?2410:1472);
        kicker.sundial({36,40,-30},V(.41f,.475f,.856f),595,fine?1592:1080);
        for(int i=0;i<s.caseLast;i++){
            auto& q=s.tris[i];
            if(q.shadow){side.add(q,i);kicker.add(q,i);}
        }
        side.focus();kicker.focus();
    }
    V carbonised(const Scene& s,const Plate& plate,const Hit& h,Mat m)const{
        const baker::Surface q=art.surface(h,m.tag);
        V base(q.color.x,q.color.y,q.color.z);
        V n=art.bed.dir(convert(q.n)),v=h.view;
        auto p=h.p;
        float nv=sat(dot(n,v)),a=sat(dot(n,side.dir)),b=sat(dot(n,kicker.dir));
        float av=0,bv=0;
        if(a>0)av=side.sample(p,a,false,h.n,.044f);
        if(b>0)bv=kicker.sample(p,b,false,h.n,.041f);
        float rough=std::max(.319f,q.rough*.915f);
        float hot=gloss(n,v,side.dir,rough,a,nv),cool=gloss(n,v,kicker.dir,rough,b,nv);
        float shelter=ambientShadow(plate,h);
        float ao=q.ao*shelter;
        V skylight=V(.166f,.192f,.223f)*(.79f+.291f*n.y);
        V key=V(1.684f,1.747f,1.804f)*av;
        V edge=V(1.334f,1.655f,1.883f)*bv;
        // Light returns first in the high points of the broken seal.
        // Its edge travels across the crust in object space.
        if(s.time<87.79f){
            float u=smooth(87.f,87.69f,s.time);
            V at=art.bed.local(p)-die;
            float sweep=at.x+26.13f+.53f*at.z-.89f*at.y;
            float line=mix(-11.4f,22.8f,u);
            float light=smooth(-4.f,5.f,line-sweep);
            light=mix(light,1,smooth(87.48f,87.77f,s.time));
            key*=light;
            skylight*=.014f+.986f*smooth(87.13f,87.74f,s.time);
            edge*=light*smooth(87.18f,87.59f,s.time);
        }
        if(s.time<90.21f){
            V mark=art.bed.local(p)-die;
            float onset=smooth(87.06f,87.37f,s.time),fade=1-smooth(88.48f,90.21f,s.time);
            float centre=mix(-33.f,22.f,smooth(87.03f,89.83f,s.time));
            float width=7.26f+26.9f*smooth(87.23f,89.9f,s.time);
            float poolLight=pool(mark.x+.53f*mark.z-centre,width);
            float glow=.589f*onset*fade*(.309f+.691f*poolLight);
            key*=V(1)+glow*V(.639f,.286f,-.064f);
            edge*=V(1)+glow*V(.318f,.134f,-.114f);
            skylight*=V(1)+glow*V(.117f,.035f,-.053f);
        }
        float fresnel=.016f*fifth(1-nv);
        return (base*(skylight*ao+(key*a+edge*b)*(.422f+.578f*ao))+
            (hot*key+cool*edge)*.036f+V(.76f,.796f,.878f)*fresnel*smooth(87.04f,87.61f,s.time))*(.318f+.682f*ao);
    }
    V develop(const Scene& s,const Plate& plate,const Hit& h,Mat m)const{
        if(h.object==51)return carbonised(s,plate,h,m);
        if(h.object<41||h.object>=60)return hallLight(s,plate,h,m,gallery);
        const V n=h.n,p=h.p,v=h.view;
        float nv=sat(dot(n,v));
        if(m.kind==K_LABEL){
            auto d=cardFace().local(p);
            float bright=1.218f+.223f*pool2(d.x+20,d.y-67,103.2f);
            float contact=1-.24f*pool(d.y+48.2f,.91f);
            return edition::stock().stock(p,h.pixel)*V(1.013f,1,.972f)*(bright*contact);
        }
        float a=sat(dot(n,side.dir)),b=sat(dot(n,kicker.dir));
        float av=a>.002f?side.sample(p,a,true,n,.134f):0,bv=b>.002f?kicker.sample(p,b,true,n,.102f):0;
        float ao=ambientShadow(plate,h);
        V light=V(.234f,.233f,.239f)*(.71f+.47f*sat(n.y+.148f));
        light+=V(1.061f,.861f,.718f)*(a*av)+V(.634f,.783f,.975f)*(b*bv);
        if(m.kind==K_SUEDE||m.kind==K_FELT||m.kind==K_BASALT){
            m.base*=surfaceWeave(p,h.pixel);
            float bed=pool2(p.x-93,p.z-6,105.18f);
            light*=(1-.688f*bed)*(1-.263f*pool(p.z+55,48)*smooth(98,78,std::abs(p.x+119)));
        }
        float fresnel=fifth(1-nv);
        auto r=mirror(-v,n);
        V spec=mix(V(.034f),m.base,m.metal);
        V bank=brightField(r,m.rough);
        V coat=spec*bank*(.265f+.673f*m.metal)+bank*fresnel*(.37f+.26f*m.metal)*(1-m.rough);
        coat+=spec*(gloss(n,v,side.dir,m.rough,a,nv)*av*V(1.02f,.809f,.668f)+gloss(n,v,kicker.dir,m.rough,b,nv)*bv*V(.667f,.819f,1.029f));
        return (m.base*light*(1-.349f*m.metal)+coat)*ao;
    }
};
}
