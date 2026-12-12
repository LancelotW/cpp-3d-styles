#pragma once
#include "shark-face.h"
#include "shark-fins.h"
namespace animals::cow {
inline float stitch(float x,float y,float gap,float width,float aa,float seed){
    float d=fr(x/gap+seed)-.5f;
    float i=floorf(x/gap+seed);
    float jitter=h(int(i),int(seed*19.f),73)-.5f;
    float xx=d*gap+.0017f*jitter,yy=y-.0026f*jitter;
    return ss(width+aa,max(.0001f,width-.67f*aa),sqrtf(xx*xx+yy*yy));
}
// Rows of ampullary pores on the snout and paired, much finer mandibular canals.
inline float ampullae(V p,float aa){
    float y=p.y,z=abs(p.z),x=p.x;
    if(x>.46f||aa>.0038f)return 0;
    float upper=arc(x,.022f,.042f,.175f,.198f);
    float dy=y-.015f-.14f*x-.003f*sinf(37.29f*x+.71f);
    float irregular=.2f+.8f*noise(x*87.5f,z*186.71f,287);
    float spots=upper*(stitch(x,dy,.0091f,.00118f,aa,.2f)+
        stitch(x+.073f,dy-.0067f-.019f*x,.00746f,.00087f,aa,37.1f));
    float bridge=arc(z,.004f,.012f,.145f,.17f)*ss(.122f,.043f,x);
    float line=x-.0294f-2.4f*sq(z);
    spots+=bridge*ss(.008f,.019f,y)*(stitch(z,line,.008f,.00109f,aa,45.7f)
          +stitch(z+.427f,line-.006f,.007f,.00116f,aa,73.1f));
    float chin=arc(x,.119f,.148f,.331f,.387f);
    spots+=chin*stitch(x,dot(p,Y)+.028f+.042f*x+.004f*sinf(x*51.54f),.00967f,.00091f,aa,18.135f);
    return sat(irregular*spots)*ss(.0038f,.00092f,aa);
}
// Four old, incomplete rake marks. Their directions depend on the material
// coordinates, so the scars track the curvature and roll of the cheek.
inline float healed(V p,float texture,float irregular,float aa){
    float a=0;
    const float x=p.x,y=p.y,z=p.z;
    if(x>.235f&&x<.491f&&z<-.031f){
        float t=(x-.261f)*5.352f;
        float stroke=.0798f-.085f*t+.0138f*sinf(t*2.87f)+.004f*texture;
        float dy=y-stroke;
        float l=arc(t,.024f,.108f,.718f,.963f);
        a=.717f*l*ss(.00286f+aa,.00032f,abs(dy));
        a+=.29f*arc(t,.097f,.267f,.446f,.74f)*ss(.00152f+aa,.00013f,abs(dy+.0086f-.003f*t));
        float old=sqrtf(sq((x-.411f)*91.f)+sq((y+.013f)*127.f));
        a+=.351f*ss(.42f,.024f,abs(old-.78f+.419f*irregular))*ss(.006f,.00098f,aa);
    }
    if(x>.921f&&x<1.34f){
        float t=(y+.077f)*4.485f;
        float line=x-1.14f+.139f*t-.043f*t*t+.0038f*texture;
        a+=.618f*arc(t,.067f,.273f,.715f,.999f)*ss(.0037f+aa,.0004f,abs(line));
        a+=.329f*arc(t,.277f,.364f,.905f,1.073f)*ss(.0023f+aa,.0003f,abs(line-.026f+.009f*t));
    }
    if(x<.154f){
        float t=(x-.026f)*9.26f;
        a+=.47f*arc(t,.014f,.23f,.74f,.964f)*ss(.00266f+aa,.0002f,abs(z+.084f-.062f*t-.014f*t*t+.00148f*texture))*ss(.018f,.037f,y);
    }
    return sat(a*(.844f+.712f*irregular))*.842f;
}
// Spatial noise on the undeformed skin. Projecting two coordinates alone
// leaves conspicuous stretched lines where the rostrum turns towards camera.
inline float clump(V p,U seed){
    int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);
    float tx=sm(p.x-x),ty=sm(p.y-y),tz=sm(p.z-z);
    U i=key(x,y,z)+seed,dx=key(1),dy=key(0,1),dz=key(0,0,1);
    auto layer=[&](U j){
        return mix(mix(hash(j),hash(j+dx),tx),mix(hash(j+dy),hash(j+dy+dx),tx),ty);
    };
    return mix(layer(i),layer(i+dz),tz)-.5f;
}
inline void skinLight(const Hit&hit,Mat&m,V&n){
    V p=hit.uv;float x=p.x,y=p.y,z=p.z,aa=hit.pixel;
    float a=x+.392f*z,b=y-.577f*z;
    float broad=fb(5.09f*a,7.48f*b,559)-.5f;
    V vary=p+V(.017f,-.027f,.043f)*broad;
    float map=.661f*clump(vary*18.8f,4411)+.339f*clump(p*45.31f,881);
    float fleck=clump(p*93.64f+V(1.79f,-1.743f,.891f)*map,817);
    V dust=p*206.73f+V(.734f,.42f,-.317f)*fleck+V(.397f,-.512f,.139f)*map;
    float grain=.697f*clump(dust,73)+.303f*clump(dust*2.34f,542);
    float baseHeight=mix(.031f,.115f,ss(.03f,.949f,x))*mix(1.f,.299f,ss(1.366f,2.89f,x));
    float ventral=ss(.034f,-.046f,y+baseHeight+.041f*broad+.029f*map+.005f*fleck+.0012f*grain);
    float mouth=ss(.419f,.267f,x)*ss(.012f,-.058f,y);
    float light=max(ventral,mouth)*(.812f+.176f*ss(.298f,.872f,x));
    float side=ss(.065f,.18f,abs(z));
    float back=ss(.018f,.141f,y);
    V base=mix(m.base*V(.853f,.849f,.804f),m.base*V(.516f,.501f,.464f),back);
    base=mix(base,rgb(163,157,140),light);
    // A soft, broken pale canal, conspicuous on some sixgills.
    const float peak=.025f+.026f*sinf(3.053f*x-.642f);
    float lateral=arc(x,.372f,.926f,2.679f,2.97f);
    float line=y-.016f-peak*ss(2.528f,1.347f,x)+.0035f*map+.0015f*fleck;
    float trace=ss(.0038f+aa,.00042f,abs(line))+.27f*ss(.011f+aa,.002f,abs(line));
    float scar=healed(p,map,grain,aa)*(m.base.y<m.base.x?.14f:1.f);
    float pores=ampullae(p,aa);
    float fine=0.f,grainy=attenuation(205,aa);
    if(aa<.0041f){
        float f=attenuation(536,aa);
        fine=f*clump(p*761.4f+V(.781f,-.348f,.4f)*grain,4007);
    }
    // Dried-olive maculation lies under a finer, counter-coloured stipple.
    float patches=ss(.083f,.284f,map+.323f*broad+.172f*fleck);
    base*=V(1.002f+1.011f*broad+.416f*map,1.f+.828f*broad+.51f*map,1.f+.57f*broad+.537f*map);
    float mottle=ss(.111f,.323f,map+.401f*fleck+.169f*grain);
    base*=1.f+.207f*patches+.315f*fleck+.196f*grain*grainy+.274f*fine;
    base*=1.f-.247f*ss(.193f,.392f,-grain-.576f*map+.394f*fleck);
    base=mix(base,rgb(137,129,106),.195f*mottle*(.83f+.573f*broad));
    float glaze=ss(.18f,.424f,grain+.106f*fleck+.536f*map+.18f*fine);
    base=mix(base,rgb(148,144,124),.153f*glaze*grainy);
    base=mix(base,rgb(149,145,122),lateral*trace*(.287f+.51f*map+.133f*grain));
    base=mix(base,rgb(172,163,141),scar*(.716f+.164f*map+.187f*grain));
    base*=1.f-.75f*pores;
    // The orbit sits down in a cool pocket under the supraorbital ridge.
    if(x<.393f&&side>.05f){
        V r=eyeSpace(x,y);float q=len(r);float t=1.f/max(.0001f,q);
        float dist=q-aperture(r.x*t,r.y*t);
        float upper=ss(-.21f,.673f,r.y);
        float line=.524f*gaussian((dist-.015f)*12.78f)+.331f*ss(.37f,.01f,dist);
        float recess=ss(1.774f,.579f,q)*(.367f-.147f*upper);
        float cap=ss(1.943f,1.12f,q)*ss(.034f,.317f,dist);
        base*=max(.082f,(1.f-side*recess)*(1.f-line));
        base*=1.f+.109f*cap*(.35f+grain);
        float corner=y-.0356f+.169f*(x-.252f)-.00166f*sinf(148.2f*x);
        base*=1.f-.338f*arc(x,.246f,.258f,.286f,.318f)*gaussian(corner*699.f);
        base*=1.f-.213f*arc(x,.237f,.265f,.286f,.303f)*gaussian((corner+.0039f+.073f*(x-.25f))*458.f);
    }
    // A narrow, pale throat fold becomes apparent as the jaw separates.
    if(x<.471f&&y<0)base*=1.f-.095f*gaussian((y+.021f+x*.092f)*220.f)*ss(.107f,.28f,x);
    m.base=base;
    m.sheen=.381f+.113f*light+.134f*map+.089f*grain+.103f*scar;
    m.rough=.427f-.044f*patches+.092f*broad-.061f*light;
    float sx=.061f*map+.078f*fleck+.117f*grain*grainy+.132f*fine;
    float sy=.068f*broad+.053f*fleck-.078f*grain*grainy+.127f*fine;
    n=stipple(n,sx,sy);
}
inline void vitreous(const Hit&h,Mat&m,V&n){
    float x=h.uv.x,y=h.uv.y,r=h.uv.z;
    float a=atan2f(y,x),d=sqrtf(sq(x*1.137f)+sq(y*.914f));
    float mottled=fb(x*7.32f,y*6.75f,450);
    float sun=noise(21.31f*a+.354f*sinf(a*7.f)+d*1.173f,4.87f*d,754);
    float silk=noise(49.253f*a-.2f*cosf(a*32.f),2.727f*d,31);
    float near=ss(.184f,.873f,dot(n,h.view));
    float pupil=.536f+.012f*mottled+.009f*silk;
    float iris=ss(pupil-.013f,pupil+.027f,d);
    V ring=mix(rgb(42,63,54),rgb(111,139,119),.09f+.69f*sun+.299f*silk);
    ring*=.824f+.439f*mottled-.16f*y+.216f*sinf(41.31f*d+1.471f*sun);
    ring=mix(ring,rgb(24,32,27),ss(.666f,.837f,d));
    ring*=1.f-.717f*ss(.055f,.002f,abs(d-.555f-.009f*sun));
    // Low green eyeshine from the tapetum. The sharp white pin in the
    // pupil comes from a real reflection of the moving submersible lamps.
    float glimmer=near*ss(.746f,1.f,dot(n,h.view))*(.276f+.547f*mottled);
    V core=mix(rgb(5,9,10),rgb(26,55,49),glimmer*.763f);
    core*=.917f+.279f*noise(12.3f*x,10.8f*y,817);
    V result=mix(core,ring,iris);
    result=mix(result,rgb(27,35,31),ss(.788f,.945f,r));
    result*=1.f-.50f*ss(.227f,.693f,y)-.239f*ss(.689f,.945f,r);
    float edge=ss(.48f,.093f,dot(n,h.view))*ss(.432f,.819f,r);
    result+=rgb(61,78,72)*(edge*.267f);
    m.base=result;m.sheen=.999f;m.rough=.089f+.057f*ss(.74f,.984f,r);
}
inline void membrane(const Hit&hit,Mat&m,V&n){
    float u=hit.uv.x,v=hit.uv.y,z=hit.uv.z;
    float speck=fb(10.34f*u+1.83f*v,9.73f*v,37)-.5f;
    float stain=noise(28.5f*u-5.34f*v,37.7f*v,487)-.5f;
    float dust=noise(99.57f*u+2.153f*stain,77.43f*v-.713f*speck,854)-.5f;
    float dither=noise(204.7f*u+87.4f*v,143.5f*v-66.71f*u,832)-.5f;
    bool paired=m.tag==PECTORAL||m.tag==PELVIC;
    float edge=ss(.946f,.991f,v)+.5f*ss(.92f,.99f,u);
    float fan=paired?(v*69.4f-u*12.75f+u*u*14.16f+.491f*speck):
        (u*114.5f-1.841f*v+2.87f*sin01(.47f*u+v*3.31f));
    float ribs=noise(fan,5.436f*(paired?u:v),58)-.5f;
    float ray=ribs*ss(.163f,.718f,paired?u:v)*attenuation(265.f,hit.pixel);
    V c=m.base;
    if(paired)c=mix(c*.886f,rgb(136,135,123),ss(.58f,-.39f,z)*.77f);
    else if(m.tag==ANAL||m.tag==VENTRAL)c*=1.103f;
    c=mix(c,rgb(154,147,128),sat(edge*(.68f+.821f*stain)));
    c*=1.f+1.034f*speck+.463f*stain+.483f*ray+.246f*dust+.163f*dither;
    c*=.872f+.136f*ss(.12f,.73f,u);
    c=mix(c,rgb(165,159,140),.18f*ss(.251f,.479f,stain+.56f*dust+.3f*dither));
    m.base=c;m.rough=.449f+.096f*stain;
    m.trans=.051f+.151f*ss(.83f,1.f,v)+.087f*ss(.756f,1.f,u);
    n=stipple(n,ray*.147f+stain*.051f+.132f*dust,speck*.08f+.116f*dither);
}
inline void shade(const Hit&h,Mat&m,V&n){
    if(m.tag==HIDE){skinLight(h,m,n);return;}
    if(m.tag>=PECTORAL&&m.tag<=VENTRAL){membrane(h,m,n);return;}
    if(m.tag==IRIS){vitreous(h,m,n);return;}
    if(m.tag==GEODE){
        float u=h.uv.x,x=h.uv.y,y=h.uv.z;
        float fold=fb(x*7.f+u*3.f,y*7.6f,619);
        float t=.63f+.72f*fold;
        m.base=mix(rgb(47,42,37),rgb(111,111,96),ss(.001f,.713f,u))*t;
        m.base*=1.f-.57f*gaussian((u-.441f)*12.7f)-.53f*ss(.227f,.034f,u);
        n=stipple(n,(fold-.5f)*.091f,(t-1.f)*.024f);
    }else if(m.tag==GILL){
        float u=h.uv.x,t=h.uv.y,i=floorf(h.uv.z);
        float veil=fb(8.7f*t,3.101f*i+u*1.77f,715);
        float fleck=noise(t*81.739f,51.711f*i+4.74f*u,743);
        float fringe=ss(.48f,.019f,u+.166f*(veil-.5f)+.127f*(fleck-.5f));
        float g=ss(.713f,1.f,u)*(.7f+.17f*fleck);
        V hue=mix(rgb(40,29,32),rgb(95,93,80),fringe);
        hue=mix(hue,rgb(72,67,58),g);
        m.base=hue*(.508f+.702f*veil+.315f*fleck);
        m.rough=.421f-.112f*fleck;m.sheen=.206f+.204f*fringe;
        m.trans=.078f+.125f*fringe;
        n=stipple(n,(fleck-.5f)*.163f,(veil-.5f)*.156f);
    }else if(m.tag==WEB){
        V p=h.uv;float fleck=fb(p.x*184.f+p.z*52.6f,p.y*113.f,351);
        m.base*=.617f+.826f*fleck;m.rough=.52f-.142f*fleck;
    }else if(m.tag==SEAM){
        float tone=fb(h.uv.x*84.f,h.uv.z*6.1f,741);
        m.base*=.687f+.509f*tone;m.rough=.411f-.138f*tone;
    }
}
}
