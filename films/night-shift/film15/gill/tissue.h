#pragma once
#include "framing.h"
namespace gill {
struct Medium{
    V colour{.4f},bleed{1},shine{1},filter{1};
    float opacity=1,wrap=.13f,back=0,gloss=.025f,hard=40,edge=.008f,occlusion=1;
};
inline float distanceWrap(float a,float b){return fabsf(frac(a-b+.5f)-.5f);}
inline float vein(float x,float centre,float width){return bell(distanceWrap(x,centre)/width);}
inline float detail(const Hit& h,float mul){return noise(h.u*mul+h.seed()*43.2f,h.v*mul);}
inline Medium calcite(const Hit& h,V p,V& n,float ppm){
    float ore=h.u,veil=h.v;
    float s=noise(p,3.4f),t=noise(p,14.7f),g=noise(p,47.f);
    float pock=ss(.16f,.023f,ore*.42f+t*.52f);
    V ivory=mix(rgb(82,76,61),rgb(212,201,171),sat(.29f+ore*.78f));
    ivory=mix(ivory,rgb(205,205,180),veil*.77f);
    float v=.847f+.18f*s+.109f*t+.091f*(g-.43f);
    Medium m;
    m.colour=ivory*(v*(1-.74f*pock));
    m.wrap=.08f;m.gloss=.009f;m.edge=.0017f;m.hard=9.f;
    if(ppm>14.f){
        float crust=noise(p,96.f);
        n=unit(n+V(s-t,.31f*(t-.42f),g-t)*.24f+V(t-.5f,g-.5f,crust-.5f)*(.12f+.12f*veil));
        m.colour*=1+.133f*(crust-.5f)+.064f*(g-.5f);
    }
    m.occlusion=.27f+.73f*ss(.0f,.47f,ore);
    return m;
}
inline Medium trunkSurface(const Hit& h,V& n,float ndotv){
    float u=h.u,v=h.v,seed=h.seed(),a=seed*6.26f;
    float cord=vein(v,.287f+.018f*sinf(9.2f*u+a),.058f)+vein(v,.738f-.017f*sinf(11.69f*u+a),.067f);
    float longitudinal=vein(v,.184f+.021f*sinf(8.2f*u+a),.024f);
    float bands=noise(v*42.8f+u*1.62f,u*4.7f+14.7f*seed);
    float beads=noise(v*113.72f+seed,u*174.7f+12.7f*seed);
    float tissue=.33f*bands+.44f*noise(v*17.7f,u*14.2f+21.7f*seed)+.23f*beads;
    float tip=ss(.706f,1.03f,u+.048f*sinf(v*19.22f+a)+.043f*sinf(v*31.41f-a));
    Medium m;
    if(h.skin()==SHEATH){
        float scar=ss(.62f,.90f,beads)*ss(.43f,.87f,bands);
        float ridge=ss(.89f,.993f,u);
        m.colour=mix(rgb(157,184,166),rgb(234,215,161),.23f+.62f*scar);
        m.opacity=sat(.106f+.51f*scar+.191f*ridge+.27f*sq(1-ndotv)+.064f*bands);
        m.gloss=.041f;m.hard=133;m.wrap=.39f;m.edge=.029f;m.back=.41f;
        m.filter=V(.966f,.991f,.979f);
        n=unit(n+.117f*V(bands-.5f,beads-.5f,tissue-.47f));
        return m;
    }
    m.colour=mix(rgb(153,145,119),rgb(233,224,209),.40f+.59f*tissue);
    m.colour=mix(m.colour,rgb(190,92,61),cord*(.26f+.17f*tip));
    m.colour=mix(m.colour,rgb(229,192,114),longitudinal*.42f);
    m.colour=mix(m.colour,rgb(196,85,64),tip*(.42f+.31f*bands));
    float w=v+.019f*sinf(a+u*7)+.006f*sinf(31*u-a);
    float red=(vein(w,.031f,.011f)+vein(w,.551f,.019f))*(.39f+.36f*tip);
    float fineRed=vein(w+.071f*sq(u),.025f,.0057f)+vein(w-.037f*sq(u),.552f,.009f);
    m.colour=mix(m.colour,rgb(176,68,39),sat(.58f*red+.39f*fineRed*tip));
    m.colour=mix(m.colour,rgb(210,224,216),(.089f+.16f*bands)*(1-.81f*tip));
    m.colour*=.90f+.129f*tissue+.051f*sw(u*182+v*12+2*tissue);
    m.occlusion=.33f+.67f*ss(.014f,.193f,u);
    m.opacity=.92f-.17f*sq(1-ndotv)+.07f*tissue;
    m.wrap=.38f;m.back=.52f;m.hard=67;m.edge=.047f;m.gloss=.105f;
    m.bleed=V(1.f,.83f,.63f);
    m.filter=V(.99f,.907f,.737f);
    n=unit(n+.073f*V(beads-.5f,bands-.5f,tissue-.51f));
    return m;
}
inline Medium palpSurface(const Hit& h,V& n,float incidence,float ppm){
    float age=h.tone(),seed=h.seed(),u=h.u,v=h.v,phase=seed*TAU;
    Medium m;
    // Iron red blood is viewed through a pale wet epidermis. The exposed
    // margins are much less dense than the two long arcs of the blood loop.
    float capillary,highlight,tissue;
    float spot=noise(seed*190+u*41.6f,v*11.8f+seed);
    if(h.skin()==SPINE){
        float va=v+.009f*sinf(u*18.7f+phase)+.005f*sinf(u*37.1f-phase);
        capillary=vein(va,.229f,.086f)+vein(va,.79f,.083f);
        highlight=vein(va,.00f,.028f)+.32f*vein(va,.482f,.036f);
        tissue=noise(u*10.69f+seed*24.1f,v*11.63f);
        V dense=mix(rgb(122,20,35),rgb(208,73,32),age);
        V clear=mix(rgb(212,62,64),rgb(241,138,73),age);
        m.colour=mix(dense,clear,.31f+.27f*tissue+.11f*spot+.079f*ss(.63f,.97f,u));
        m.colour=mix(m.colour,mix(rgb(124,20,49),rgb(173,27,17),age),capillary*.61f);
        float line=vein(va,.065f+.007f*sinf(u*23.6f+phase),.011f)+vein(va,.932f+.008f*sinf(u*17.4f+phase),.012f);
        float ghost=vein(va,.498f,.117f);
        m.colour=mix(m.colour,rgb(126,21,18),.353f*line);
        m.colour=mix(m.colour,rgb(214,136,113),(.16f+.113f*spot)*ghost);
        V pearl=mix(rgb(190,177,177),rgb(245,217,162),ss(.11f,.85f,age+.24f*tissue));
        m.colour=mix(m.colour,pearl,highlight*(.54f+.215f*tissue));
        float delta=noise(167.f*u+12.71f*seed,25.8f*v-.621f*u);
        float stipple=ss(.76f,.94f,delta);
        m.colour=mix(m.colour,rgb(249,199,158),.184f*stipple);
        m.colour*=.953f+.091f*delta;
        m.colour*=.75f+.228f*ss(0,.17f,u)+.069f*(spot-.4f);
        m.occlusion=.56f+.44f*ss(.001f,.18f,u);
        m.opacity=.94f-.119f*sq(1-incidence);
        m.hard=101;m.gloss=.159f;m.wrap=.351f;m.back=.829f;
        m.filter=V(1.f,.42f,.25f);
    }else{
        float lateral=v-.067f*sinf(7.48f*u+phase)-.032f*sinf(19.7f*u-phase);
        float radius=.369f+.041f*sinf(u*8.04f+phase);
        float loop=sqrtf(sq(lateral)+sq(max(0.f,u-.856f)*4.53f));
        capillary=bell((loop-radius)/.219f);
        float far=ss(.48f,.972f,fabsf(v));
        float lobe=ss(.873f,.98f,u);
        float distal=ss(.44f,.937f,u);
        tissue=noise(17.9f*seed+u*5.3f,v*1.54f);
        highlight=far*.64f+.36f*ss(.85f,.999f,u);
        V thin=mix(rgb(196,63,71),rgb(251,157,85),age);
        V blood=mix(rgb(138,18,36),rgb(219,59,27),age);
        V base=mix(blood,thin,.19f+.46f*tissue+.16f*distal);
        base=mix(base,blood,.77f*capillary);
        base=mix(base,rgb(252,188,143),highlight*(.28f+.13f*spot));
        float stipple=.85f+.154f*tissue+.102f*spot+.071f*distal;
        m.colour=base*stipple;
        m.occlusion=.54f+.46f*ss(-.10f,.374f,u);
        m.opacity=sat(.755f+.155f*capillary+.084f*tissue-.162f*far-.058f*lobe);
        m.filter=V(.99f,.51f+.21f*far,.31f+.22f*far);
        m.hard=82.f;m.gloss=.036f;m.wrap=.47f;m.back=.91f;
    }
    float fine=detail(h,137.1f);
    m.edge=.049f;m.bleed=V(1.4f,.75f,.47f);m.shine=V(.99f,.925f,.777f);
    n=unit(n+V(spot-.48f,fine-.49f,tissue-.47f)*(.067f+.059f*ss(40,220,ppm)));
    return m;
}
inline Medium membrane(const Hit& h,V& n,float view){
    // Hemoglobin in the paired vessels supplies most of the colour. In a
    // nearly transparent pinnule a pale line separates the two filaments;
    // their distal return arc is visible beneath one unbroken epithelium.
    float u=h.u,v=cosf(h.v*TAU),seed=h.seed(),phase=6.283f*seed;
    float fine=noise(u*78.3f+seed*187.f,v*9.37f+94.7f*seed);
    float b=noise(u*7.1f+seed*12.37f,v*1.62f);
    float age=sat(h.tone()+.212f*(b-.5f)+.09f*sinf(phase*2.78f));
    float cell=noise(u*37.1f+seed*41.6f,v*4.98f+seed*31.27f);
    float x=v+.048f*sinf(10.7f*u+phase)+.031f*sinf(u*23.2f-phase*1.83f);
    float dist=sqrtf(sq(x)+sq(max(0.f,u-.873f)*4.79f));
    float width=.358f+.038f*sinf(13.f*u-phase)+.035f*(cell-.5f);
    float core=bell((dist-width)/.168f);
    float wall=bell((dist-width)/.32f);
    float channel=bell((x-.025f)/.138f)*(1-ss(.83f,.965f,u));
    float fringe=ss(.547f,.996f,fabsf(v));
    float terminal=ss(.817f,1,u);
    float shadow=1-.35f*ss(0,.31f,.25f-u);
    // The blood loop darkens to wine where the two sides coincide.
    // The seam between them is almost colourless near the moving tip.
    float tint=ss(.091f,.886f,age+.136f*(cell-.44f)+.081f*(u-.5f));
    V blood=mix(rgb(89,8,34),rgb(196,34,17),tint);
    V blush=mix(rgb(194,46,72),rgb(247,144,62),tint);
    V membrane=mix(rgb(238,129,126),rgb(253,208,144),sat(tint*.33f+cell*.31f+fringe*.47f));
    V under=mix(blush,blood,.639f*core+.313f*wall);
    float thickness=powf(max(.0001f,view),.58f);
    float collagen=.109f+.25f*fringe+.142f*channel+.147f*terminal-.085f*core+.15f*(b-.5f);
    Medium m;
    m.colour=mix(under,membrane,collagen);
    V margin=mix(rgb(159,169,200),rgb(255,212,144),sat(.14f+.58f*tint+.26f*sw(.67f*phase+.44f*u)));
    m.colour=mix(m.colour,margin,.48f*fringe*ss(.31f,.854f,b+.41f*cell));
    float thread=bell((x-.031f)/.068f)*(1-ss(.877f,.96f,u));
    m.colour=mix(m.colour,mix(rgb(178,161,176),rgb(246,186,113),tint),thread*(.27f+.13f*fine));
    m.colour=mix(m.colour,rgb(133,36,48),.133f*core*cell);
    m.colour*=shadow*(.799f+.217f*b+.136f*cell+.090f*(fine-.5f));
    // Pinprick nucleated cells in the seam between the two blood vessels.
    float dots=ss(.765f,.96f,noise(u*95.f+16*seed,h.v*31.61f+3*seed));
    m.colour=mix(m.colour,rgb(243,197,144),.331f*dots*(.4f+.6f*channel));
    m.occlusion=.54f+.46f*ss(-.10f,.279f,u);
    m.opacity=sat(.317f+.33f*thickness+.116f*wall+.239f*core-.114f*fringe+.082f*cell);
    m.filter=V(.979f,.57f+.21f*fringe,.41f+.27f*fringe);
    m.hard=109;m.gloss=.287f;m.wrap=.306f;m.back=1.17f;m.edge=.139f;
    m.bleed=V(1.44f,.861f,.76f);m.shine=mix(V(1.07f,.98f,.766f),V(.59f,.975f,1.46f),sat(.295f+.72f*fringe));
    n=unit(n+.071f*V(fine-.5f,cell-.5f,b-.5f));
    return m;
}
inline Medium chitin(const Hit& h,V& n,float face){
    float u=h.u,v=h.v,x=h.tone(),s=h.seed();
    float silk=noise(9.13f*u+21.7f*s,32.6f*v+161*s);
    float flake=noise(62.71f*u+191.3f*s,141.9f*v+47.4f*s);
    float pin=ss(.739f,.963f,flake)*ss(.35f,.73f,silk);
    float lip=ss(.742f,1,u)+ss(.135f,.006f,u);
    float rim=sq(1-face);
    Medium m;
    m.wrap=.45f;m.back=.67f;m.edge=.063f;m.hard=110;m.gloss=.157f;
    m.shine=V(.79f,.947f,1.04f);m.bleed=V(1.12f,.921f,.768f);
    m.filter=V(.943f,.974f,.931f);
    switch(h.skin()){
    case EYE:{
        // A curved shoulder of amber under a dark corneal window. The
        // ommatidia are prosaically small even on the hero’s front eye.
        float q=frac(v*71+floorf(u*33)*.5f)-.5f,w=frac(u*33)-.5f;
        float honey=ss(.29f,.584f,sqrtf(q*q+w*w));
        float patch=ss(.516f,.904f,u+.081f*silk);
        m.colour=mix(rgb(9,15,14),rgb(96,56,32),.13f*silk+.791f*patch);
        m.colour+=rgb(13,24,26)*(honey*.22f+.48f*rim);
        m.gloss=1.27f;m.hard=276;m.wrap=.141f;m.edge=.124f;m.back=.017f;
        m.shine=V(1.1f,1.22f,1.28f);m.opacity=1;
        n=unit(n+V(flake-.5f,honey-.39f,silk-.5f)*.0117f);break;
    }
    case IRIS:
        m.colour=mix(rgb(67,42,22),rgb(194,139,76),silk);
        m.opacity=.96f;m.gloss=.24f;m.back=.28f;m.hard=48;break;
    case CHITIN:{
        float veil=.21f*silk+.29f*rim+.153f*lip;
        m.colour=mix(rgb(101,151,157),rgb(249,223,183),sat(.12f+.38f*x+veil));
        m.colour=mix(m.colour,rgb(142,76,42),pin*.541f);
        m.colour*=.811f+.14f*silk+.101f*flake;
        m.opacity=sat(.106f+.068f*x+.132f*silk+.37f*rim+.43f*pin+.142f*lip);
        m.edge=.132f;m.gloss=.325f;m.hard=134;m.wrap=.236f;m.back=.98f;
        m.filter=V(.947f,.98f,.961f);break;
    }
    case BRANCHIA:{
        float clear=.056f+.227f*silk+.031f*flake;
        m.colour=mix(rgb(102,132,123),rgb(230,204,150),sat(.153f+clear+.54f*x));
        m.opacity=.196f+.093f*x+.159f*ss(.63f,.991f,u);
        m.gloss=.049f;m.edge=.022f;m.hard=47;m.wrap=.39f;m.back=.87f;
        m.filter=V(.968f,.979f,.917f);break;
    }
    case GUT:
        m.colour=mix(rgb(88,31,15),rgb(223,121,43),sat(.33f+.409f*x+.261f*silk+.12f*flake));
        m.colour*=.76f+.29f*silk+.09f*flake;
        m.opacity=.746f+.12f*rim;m.gloss=.025f;m.wrap=.31f;m.back=.32f;m.edge=.008f;break;
    case VENTRAL:
        m.colour=mix(rgb(82,113,108),rgb(222,226,214),.123f+.54f*x+.269f*silk);
        m.opacity=.606f;m.hard=44;m.gloss=.061f;m.edge=.049f;m.back=.53f;break;
    case STRIPE:
        m.colour=mix(rgb(167,155,123),rgb(244,237,210),x);
        m.opacity=.59f+.19f*x;m.hard=123;m.gloss=.193f;break;
    case JOINT:
        m.colour=mix(rgb(135,93,51),rgb(249,216,164),x);
        m.opacity=.622f+.155f*lip;m.gloss=.138f;m.hard=79;break;
    case REDFIBRE:
        m.colour=mix(rgb(66,33,19),rgb(193,92,43),x);
        m.opacity=.70f+.22f*silk;m.edge=.0162f;m.gloss=.031f;m.back=.24f;break;
    case LEG:{
        float edge=ss(.51f,.94f,fabsf(v));
        float thread=bell(v*4.78f);
        m.colour=mix(rgb(149,156,128),rgb(239,226,191),sat(.31f+.32f*x+.37f*edge));
        m.colour=mix(m.colour,rgb(173,93,46),.516f*thread+.23f*lip);
        m.opacity=.438f+.171f*edge+.217f*thread+.089f*x;
        m.gloss=.14f;m.hard=145;m.edge=.049f;m.back=.64f;break;
    }
    case ANTENNA:
        m.colour=mix(rgb(122,74,41),rgb(248,231,181),sat(x*.99f+.16f*silk));
        m.opacity=.74f;m.gloss=.21f;m.hard=71;m.edge=.075f;break;
    case BRISTLE:
        m.colour=mix(rgb(153,131,93),rgb(245,243,219),x);
        m.opacity=.434f+.29f*silk;m.gloss=.188f;m.hard=109;break;
    case TELSON:case PLEOPOD:case GLASS:{
        float outer=ss(.31f,.5f,fabsf(v-.5f));
        m.colour=mix(rgb(153,174,163),rgb(239,208,150),.114f+.51f*x+.297f*outer);
        m.colour=mix(m.colour,rgb(148,76,46),.34f*pin+.29f*lip);
        m.opacity=.254f+.114f*silk+.217f*outer+.161f*lip+.14f*pin;
        m.gloss=.116f;m.hard=97;m.edge=.058f;break;
    }
    default:m.colour=rgb(214,192,159);m.opacity=.89f;
    }
    return m;
}
inline Medium surface(const Hit& h,V p,V& n,V eye,float ppm){
    float age=h.tone(),u=h.u,v=h.v,a=h.seed(),nv=sat(dot(n,eye));
    Medium m;
    switch(h.skin()){
    case BONE:return calcite(h,p,n,ppm);
    case CRUST:
        m.colour=mix(rgb(115,107,83),rgb(237,225,182),age);
        m.wrap=.26f;m.back=.22f;m.gloss=.036f;m.hard=54;m.occlusion=.91f;break;
    case COLLAR:{
        float b=noise(u*8.33f+a*18.7f,v*11.34f),veins=vein(v+.018f*sinf(7.16f*u+a*12.78f),.17f,.062f)+vein(v,.79f,.069f);
        float p=ss(.16f,.81f,u+.14f*(b-.5f));
        m.colour=mix(rgb(198,168,141),mix(rgb(154,36,23),rgb(219,89,59),age),p);
        m.colour=mix(m.colour,rgb(164,46,28),veins*.35f);
        m.opacity=.838f;m.wrap=.41f;m.gloss=.082f;m.hard=98;m.edge=.032f;m.back=.83f;
        m.filter=V(1,.73f,.63f);break;
    }
    case CLEARMARGIN:
        m.colour=mix(rgb(151,169,167),rgb(239,236,211),age);
        m.opacity=.041f+.097f*age;m.wrap=.31f;m.gloss=.038f;m.hard=130;m.edge=.016f;m.back=.53f;break;
    case CHALK:case SILT:
        m.colour=h.skin()==SILT?mix(rgb(61,48,36),rgb(141,123,99),age):mix(rgb(159,145,114),rgb(222,218,191),age);
        m.wrap=.21f;m.gloss=.026f;m.occlusion=.687f;m.back=.09f;break;
    case DIATOM:case HAIR:
        m.colour=mix(rgb(114,122,91),rgb(238,229,197),age);
        m.opacity=.388f+.27f*age;m.wrap=.51f;m.back=.65f;m.gloss=.057f;break;
    case SHEATH:case STEM:return trunkSurface(h,n,nv);
    case SPINE:case PINNA:return palpSurface(h,n,nv,ppm);
    case LAMELLA:return membrane(h,n,nv);
    case EGGDUCT:
        m.colour=mix(rgb(176,80,53),rgb(252,215,176),age+.092f*sinf(u*21+.41f*sinf(17*v)));m.opacity=.67f;
        m.gloss=.046f;m.back=.72f;m.wrap=.51f;m.filter=V(1,.84f,.68f);break;
    case DUST:{
        float r=age*age;
        m.colour=mix(rgb(135,144,132),rgb(243,237,203),r);
        m.opacity=.22f+.521f*r;
        m.wrap=.68f;m.back=.88f;m.hard=35;m.gloss=.43f*r;
        m.edge=.024f+.04f*r;m.bleed=V(.86f,.963f,1);
        break;
    }
    case CILIUM:
        m.colour=mix(rgb(209,102,91),rgb(231,220,184),age);m.opacity=.277f+.28f*age;
        m.gloss=.143f;m.hard=78.f;m.back=.78f;m.wrap=.58f;break;
    default:return chitin(h,n,nv);
    }
    return m;
}

struct Flux{
    V own,pass;
    V through(V behind)const{return own+pass*behind;}
};
struct Exposure{
    const Glass& g;
    V halfkey,halffill;
    float sway,scale;
    Exposure(const Glass& canvas):g(canvas){
        halfkey=unit(g.lamp.f-g.c.f);halffill=unit(g.lamp.fill-g.c.f);
        sway=.073f*sinf(g.q.s*.85f)+.041f*sinf(g.q.s*1.26f);
        scale=g.q.shot==BREATHE?1.14f:1.f;
    }
    V voidColour(V ray)const{
        float h=ss(-.71f,.44f,dot(ray,g.c.u));return mix(rgb(5,11,13),rgb(10,19,23),h);
    }
    Flux lit(Hit hit,V ray,V eye)const{
        V n=unpack(hit.n);if(dot(n,eye)<0)n=-n;
        V p=g.c.eye+ray*hit.z;
        float ppm=g.c.flen/hit.z;
        Medium m=surface(hit,p,n,eye,ppm);
        float alpha=m.opacity*hit.alpha();
        float face=sat(dot(n,eye)),nkey=dot(n,g.lamp.f),nfill=dot(n,g.lamp.fill);
        float occl=m.occlusion;
        float v=1-face;
        V delta=p-g.c.look;
        float radius=max(12.6f,g.c.field*.68f),iv=1/radius;
        float x=(dot(delta,g.c.r)*iv+.14f+sway),y=dot(delta,g.c.u)*iv-.135f;
        float dist=dot(delta,g.c.f),dz=dist/max(16.f,g.c.field*.75f);
        float reach=.036f+.964f*expf(-(.61f*(x*x+1.14f*y*y)+.88f*dz*dz));
        float shade=g.lamp.shadow(p,m.back);
        if(hit.skin()==SPINE||hit.skin()==LAMELLA||hit.skin()==PINNA)shade=.168f+.832f*shade;
        if(hit.skin()==GUT||hit.skin()==BRANCHIA)shade=.217f+.631f*shade;
        float d=sat((nkey+m.wrap)/(1+m.wrap));
        float fill=sat((nfill+m.wrap)/(1+m.wrap));
        float forward=ss(.08f,-.88f,nkey);
        V key=V(1,.968f,.903f)*(1.316f*reach);
        V cold=V(.41f,.78f,1.11f)*(.379f*reach);
        V ambient=V(.033f,.061f,.073f)*(.174f+.826f*reach);
        V diffuse=key*((.083f+.917f*shade)*d)+cold*(fill*.96f)+ambient;
        V sss=(key*((.16f+.70f*shade)*forward)+cold*ss(.27f,-.8f,nfill))*(m.back)*m.bleed;
        V colour=(diffuse+sss)*m.colour*(occl*scale);
        // The same patch seen from the preceding broad shot on the rib.
        // A little of the warm light passes through each crown to the bone.
        if(g.lamp.entrance>0){
            if(hit.skin()==PINNA||hit.skin()==SPINE||hit.skin()==COLLAR)
                colour*=1.f-.159f*g.lamp.entrance;
            if(hit.skin()==BONE)
                colour+=m.colour*key*V(.071f,.029f,.015f)*((1-shade)*d*g.lamp.entrance*occl);
        }
        float k=sat(dot(n,halfkey)),j=sat(dot(n,halffill));
        float gloss=m.gloss*(.82f+.88f*sq(v));
        V shiny=key*(powf(k,m.hard)*gloss*shade)+cold*(powf(j,m.hard*1.37f)*gloss*2.4f);
        if(m.gloss>.083f){
            V reflection=n*(2*face)-eye;
            float d=dot(reflection,g.lamp.fill);
            if(d>.825f){
                float across=dot(reflection,cross(g.lamp.fill,g.c.u)),up=dot(reflection,cross(g.lamp.fill,g.c.r));
                float glint=bell(across*5.1f)*bell(up*16.9f)+.56f*bell(across*13.1f-1.75f)*bell(up*20.8f-.21f);
                shiny+=V(.61f,.849f,1.17f)*(gloss*glint*1.39f*reach);
            }
        }
        V edge=V(.67f,.898f,1.142f)*(m.edge*fourth(v)*(.49f+.71f*max(0.f,nfill)+.63f*shade)*reach);
        if(hit.skin()==LAMELLA){
            // A broad reflection of cold water in the transparent, curved
            // side of a pinnule. Quickly disappears as it turns face on.
            float edgeView=ss(.49f,.075f,face);
            float reflection=reach*edgeView*sq(.37f+.59f*sat(.08f+nfill));
            edge+=V(.04f,.094f,.178f)*reflection;
        }
        colour+=(shiny+edge)*m.shine;
        // The lens is centimetres from its subject. Only a narrow twilight
        // veil remains in the lit volume, falling quickly to black beyond it.
        float veil=sat(.013f+max(0.f,dist)*(.004f+.003f*ss(39.f,11.f,g.c.field))+.92f*ss(14.f,34.f,dist)*(g.q.shot==BREATHE));
        V fog=voidColour(ray);
        colour=mix(colour,fog,veil);
        V pass=mix(V(1),m.filter*(1-m.opacity),hit.alpha());
        return {colour*alpha+(shiny+edge)*m.shine*((hit.alpha()-alpha)*.67f),pass};
    }
};
} // gill
