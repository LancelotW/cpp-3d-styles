#pragma once
#include "spiralCoat.h"
namespace shellwork {
// A bead is smaller than a millimetre. The hemisphere reflects the bright shoreline,
// a refracted patch of the shell and a sharp second glint opposite the incident sun.
inline void caustic(Texel&x){
    V groundNormal=x.m.e;x.m.e=0;
    V n=x.n,view=x.view;
    V r=n*(2*dot(n,view))-view;
    float p=sat(dot(n,groundNormal));
    float v=sat(dot(n,view)),edge=sq(1-v);
    V tangentSun=un(sunlight-groundNormal*dot(sunlight,groundNormal));
    V offset=n-groundNormal*p;
    float focal=dot(offset,-tangentSun);
    float focus=ss(.14f,.69f,focal)*ss(.0f,.64f,p);
    float dark=ss(.66f,.0f,p)*(.88f-.23f*focal);
    float sky=ss(-.18f,.05f,r.y);
    float surf=gaussian((r.y-.13f)/.146f);
    float flash=ss(.91f,.997f,dot(r,un(V(-.56f,.42f,-.71f))));
    float glint=ss(.86f,.988f,dot(r,un(V(.51f,.75f,-.45f))));
    V water=mix(V(.17f,.106f,.067f),V(.30f,.59f,.80f),sky);
    float clear=.29f+.64f*p;
    x.c*=max(.08f,clear-.54f*dark+.22f*focus);
    x.m.e+=(V(.26f,.29f,.27f)+x.c)*(.072f+.27f*focus)*(1-.79f*dark);
    x.m.e+=water*(.079f+.61f*edge+.087f*surf)+V(1,.94f,.81f)*(1.47f*flash+.61f*glint);
    x.m.e+=V(.77f,.92f,1.f)*.59f*focus*focus;
    x.m.k=MATTE;x.m.rough=.142f;x.m.wet=.56f;
}
inline void refract(Texel&x){
    // The line of a pigment band is displaced in the little convex lens.
    M base(V(.4f),SHELL,x.m.seed,.31f,x.m.wet);
    base.b=nominal[x.m.seed];
    Texel pigment{x.p,x.m.e,x.view,base.c,x.u,x.v,x.pixel,x.s,base};
    paintShell(pigment);
    x.c=pigment.c;
    caustic(x);
}
inline M dropletInk(V base,V n,float wet){
    M q(base,DROP,706,.155f,wet,caustic);q.e=n;return q;
}
}
