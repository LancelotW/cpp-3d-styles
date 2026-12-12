#pragma once
#include "stage.h"

// Pigment, pores and abrasion live in the cuticle's material coordinates.
// No world-space camouflage swimming across the joints as the animal walks.
namespace coenobita {
enum Coat { RUSSET, JOINT, NAIL, SHIELD, PINCER, SOCKET, GLASS, VENTRAL, MEMBRANE, LASH };
struct Ink {
    V red, flame, purple, edge, dark, bone, horn, joint, sensor, rust;
    Ink(int id) {
        constexpr int red5[][3]={{172,57,29},{136,43,40},{183,79,40},{121,52,36},{139,40,29}};
        constexpr int purple5[][3]={{115,40,84},{97,39,83},{159,62,67},{97,56,80},{87,43,77}};
        constexpr int flame5[][3]={{215,95,36},{183,71,47},{206,129,59},{170,73,42},{176,52,34}};
        auto color=[&](const int a[][3]){return rgb(a[id][0],a[id][1],a[id][2]);};
        red=color(red5);flame=color(flame5);purple=color(purple5);
        edge=mix(purple,rgb(213,127,153),.33f);
        dark=rgb(59,19,29);bone=rgb(223,179,126);horn=rgb(44,19,27);
        joint=rgb(108,55,43);sensor=rgb(197,95,29);rust=rgb(126,46,22);
    }
};
// A tiny dimple, nodule or freckle lives inside a jittered cell. Coordinates
// wrap at the circumference. This avoids both a seam and a nine-cell search.
inline float suture(float v) {
    float a=fr(v*6.36f+.231f);
    return gaussian((a-.686f)*9.8f)*ss(.018f,.19f,v)*ss(.989f,.80f,v);
}
struct Spot{float d,r,k;};
inline Spot cell(float u,float v,int n,float rows,int seed) {
    float x=u*n,y=v*rows;
    int i=floorf(x), j=floorf(y);
    U z=mixhash(key(i==n?0:i,j,seed));
    float dx=fr(x)-(.129f+.742f*((z>>8)&255)/255.f),dy=fr(y)-(.139f+.722f*((z>>16)&255)/255.f);
    return {dx*dx+dy*dy,.05f+.92f*(z&255)/255.f,((z>>24)&255)/255.f};
}
inline void cuticle(Texel& t) {
    const int seed=t.m.seed&65535,coat=t.m.seed>>16;
    float u=t.u,v=t.v;
    // a = distance around the part, b = meridional distance, in hundredths
    // of a carapace diameter. Use a periodic domain for the irregular stains.
    float a=max(1.8f,t.m.a),b=max(1.8f,t.m.b);
    const float an=u*TAU,c=cosf(an),s=sinf(an);
    float x=(c*.135f+s*.099f)*a + v*b*.338f;
    float y=(s*.138f-c*.12f)*a - v*b*.74f;
    float bloom=noise(x*.44f,y*.37f,seed),grit=noise(x*2.32f,y*2.52f,seed+7);
    float cloud=noise(x*1.08f,y*1.29f,seed-3);
    V col=t.c;
    float shear=.78f+(bloom-.45f)*.62f+cloud*.27f;
    if(coat==GLASS){
        // Convex, very dark limbal cap over a copper-green retinal layer.
        // Preserve the deep black patch. The live environment supplies eye light.
        float rim=ss(.24f,.04f,v),light=sq(sat(t.n.y*.85f+.25f));
        float d=dot(t.n,t.view);
        col=rgb(10,7,6)*(1+1.2f*cloud);
        col+=rgb(16,19,17)*(light*(.45f+grit*.63f));
        col=mix(col,rgb(74,40,20)*(.38f+cloud*.49f),rim*.68f);
        col+=rgb(24,28,22)*q4(sat(1-d));
        auto omni=cell(u,v,57,28,seed);
        col*=1-.27f*ss(.040f,.21f,omni.d);
        col+=rgb(36,19,10)*ss(.38f,.041f,v)*(.45f+.74f*omni.k);
        float facets=.00086f*ss(.009f,.002f,t.pixel);
        t.n=un(t.n+V(omni.k-.5f,omni.r-.5f,grit-.5f)*facets);
        // A broken reflection of surf and one bright gap in the cloud.
        // This follows the corneal normal, even while the stalk swivels.
        V r=t.n*(2*dot(t.n,t.view))-t.view;
        float horizon=.095f+.021f*sin(7.1f*r.x)+.011f*sin(11.6f*r.z);
        float fleck=1.f-dot(r,un(V(-.87f,.542f,.119f)));
        float arc=ss(.14f,.009f,abs(r.y-horizon))*(.34f+.66f*ss(-.68f,.81f,r.x));
        float edge=ss(.89f,.11f,d)*ss(-.03f,.62f,r.y);
        float reflection=1.f/(1.f+max(.0f,fleck)*527.f);
        float swell=ss(63.7f,64.5f,t.s)*ss(80.3f,78.6f,t.s);
        t.m.e+=V(.79f,.975f,1.14f)*((.010f+.014f*swell)*arc+(.023f+.012f*swell)*edge+
                        (1.91f+1.89f*swell)*sq(reflection));
        t.c=col;t.m.rough=.061f+.038f*grit;return;
    }
    if(coat==MEMBRANE){
        float seam=suture(v+.0045f*s+.004f*(cloud-.5f));
        float near=suture(v+.024f+.004f*s);
        float dorsal=ss(-.17f,-.94f,s+.17f*(bloom-.5f));
        float zone=fr(v*6.36f+.231f);
        float plate=ss(.06f,.33f,zone)*ss(.71f,.57f,zone)*dorsal;
        float capillary=ss(.052f,.002f,abs(noise(x*.73f+2*bloom,y*.79f,seed+11)-.46f));
        float fine=ss(.031f,.007f,t.pixel);
        col*=V(.84f+.18f*cloud,.75f+.28f*grit,.69f+.28f*bloom);
        col*=V(1-.27f*plate,1-.48f*plate,1-.41f*plate);
        col*=V(1-.12f*capillary*fine,1-.24f*capillary*fine,1-.23f*capillary*fine);
        col*=1-.72f*seam+.30f*near;
        col*=.81f+.34f*bloom+.19f*(grit-.5f);
        t.c=col;
        t.m.rough+=.09f*seam+.06f*(grit-.5f);
        t.m.wet*=1-.46f*seam;
        return;
    }
    if(coat==LASH){
        float band=ss(.28f,.075f,abs(fr(v*b*.77f)-.13f));
        t.c=col*(1.f-.52f*band)*shear;
        return;
    }
    if(coat==SHIELD||coat==PINCER){
        // Red vasculature under a bruised violet shell, paling on high ground.
        float blush=ss(.36f,.83f,bloom+.18f*cloud);
        col=mix(col,rgb(160,59,56),.36f*blush);
        col=mix(col,rgb(128,79,120),.32f*ss(.64f,.19f,cloud+.12f*grit));
        col*=.87f+.21f*ss(-.6f,.35f,t.n.y);
        if(coat==PINCER){
            float end=v+.058f*(cloud-.56f)+.048f*s;
            col=mix(col,rgb(76,30,31),ss(.50f,.75f,end)*.81f);
            col=mix(col,rgb(34,17,24),ss(.70f,.89f,end));
            col=mix(col,rgb(128,75,53),ss(.93f,1.06f,end)*.58f);
        }
    } else if(coat==NAIL) {
        float end=v+.065f*(cloud-.5f)+.057f*s;
        col=mix(col,rgb(207,131,66),ss(.13f,.40f,end)*.47f);
        col=mix(col,rgb(51,22,27),ss(.47f,.71f,end));
        col=mix(col,rgb(23,14,18),ss(.69f,.96f,end)*.85f);
    } else if(coat==JOINT||coat==RUSSET||coat==SOCKET) {
        // Narrow semitransparent cuffs and a broken band at the articulations.
        float j=v+.065f*(bloom-.5f)+.022f*(grit-.44f)+.028f*s;
        float cuff=ss(.80f,.92f,j)*(1-ss(.953f,1.02f,j));
        float base=ss(.17f,.04f,j);
        col=mix(col,rgb(232,169,107),(.24f*cuff+.13f*base)*(.71f+.48f*cloud));
        col*=1.f-.45f*(ss(.938f,1.f,j)+ss(.08f,-.018f,j));
        if(coat==SOCKET)col=mix(col,rgb(239,178,92),.25f*ss(.62f,.94f,j));
        if(coat==RUSSET){
            float wash=.26f*ss(.55f,.88f,cloud+.11f*grit);
            col=mix(col,rgb(209,109,41),wash);
        }
    }
    // Two populations of scales. The pale apex and a crescent of maroon
    // at its root survive in close focus, subpixel detail fades on retreat.
    float twistU=fr(u+(.58f*(cloud-.5f)+.22f*(bloom-.5f))/a);
    float twistV=v+(.29f*(grit-.5f)+.54f*(cloud-.5f))/b;
    int count=max(3,int(a*.69f+.5f));
    auto dot1=cell(twistU,twistV,count,b*.72f,seed+121);
    float d=dot1.d/(.16f+.79f*dot1.r);
    float root=ss(.13f,.04f,d)*ss(.1f,.45f,dot1.k);
    float summit=ss(.046f,.004f,d)*ss(.42f,.79f,dot1.k)*(.43f+.74f*cloud);
    float gain=coat==VENTRAL?.45f:(coat==SHIELD?.86f:1.f);
    float fine=ss(.048f,.008f,t.pixel);
    col*=shear*(1.f-.46f*root*gain*fine);
    V chalk=coat==SHIELD||coat==PINCER?rgb(230,161,158):rgb(245,186,116);
    col=mix(col,chalk,.39f*summit*gain*fine);
    auto dot2=cell(twistU,twistV,count*3,b*2.23f,seed-7);
    float pore=ss(.033f,.007f,dot2.d)*dot2.k;
    float bump=ss(.135f,.024f,dot2.d)*dot2.r;
    col*=1.f+fine*(.23f*(grit-.5f)+.17f*bump-.48f*pore);
    // Old inter-moult abrasion and minute chalky pits, missing from the
    // newer tender sleeves. The cloudy marks break the scale rows.
    float scuff=noise(x*3.71f+y*1.09f+cloud*1.7f,y*5.18f-x*1.62f,seed+93);
    float halo=ss(.48f,.82f,bloom+.24f*(cloud-.5f));
    float rose=ss(.60f,.91f,grit+.42f*(cloud-.47f)+.24f*(bloom-.55f));
    float bark=ss(.12f,.39f,(grit-.6f)*.69f+.39f*(scuff-.49f)+.25f*halo);
    float blush=ss(.21f,.82f,cloud-.31f*(grit-.5f));
    V rust=coat==SHIELD||coat==PINCER?rgb(73,30,61):rgb(117,37,25);
    if(coat!=NAIL||v<.6f){
        col=mix(col,rust,.16f*(1-blush)*(.28f+.84f*bloom));
        col=mix(col,chalk,(.057f*rose+.082f*bark)*fine*gain);
    }
    float salt=ss(.040f,.014f,dot2.d)*ss(.68f,.95f,dot2.r)*dot2.k;
    col=mix(col,chalk,.36f*salt*gain*fine);
    col*=1.f+fine*(.22f*(scuff-.48f)-.124f*bark-.097f*rose);
    float dimple=(grit-.50f)*.13f+(bump-pore)*.104f+(scuff-.5f)*.047f;
    t.n=un(t.n+V(2*scuff-1,2*dot2.k-1,2*dot2.r-1)*(fine*dimple));
    t.m.rough=clip(t.m.rough+(cloud-.52f)*.13f+(grit-.55f)*.077f-.05f*summit,.085f,.58f);
    t.c=col;
}
inline void lenslet(Texel& t) {
    V n=un(t.n),v=t.view;
    V r=n*(2.f*dot(n,v))-v;
    float sky=ss(-.36f,.28f,r.y);
    float line=ss(.19f,.017f,abs(r.y+.08f));
    float glint=1.f/(1.f+max(.0f,1.f-dot(r,un(V(-.66f,.65f,-.40f))))*69.f);
    t.c=mix(t.c*.74f,rgb(104,165,184),.29f*sky);
    t.m.e+=V(.83f,.98f,1.02f)*(.064f*line+1.84f*sq(glint));
}
inline M coat(V color,Coat type,int seed,float rough=.31f,float wet=.29f) {
    M m(color,type==GLASS?EYE:CHITIN,(int(type)<<16)|(seed&65535),rough,wet,cuticle);
    m.a=12.f;m.b=8.f;return m;
}
} // namespace coenobita
