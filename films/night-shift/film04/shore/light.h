#pragma once
#include "raster.h"
namespace coast {
inline float roughness(Kind k){
    switch(k){
        case EYE:return .124f;
        case HAIR:return .27f;
        case CHITIN:return .395f;
        case NACRE:return .231f;
        case SHELL:return .436f;
        case PLASTIC:return .337f;
        case DROP:return .086f;
        case WATER:return .119f;
        case LEAF:return .38f;
        case ROCK:return .626f;
        default:return .671f;
    }
}
inline float pow5(float v){return q4(v)*v;}
inline float lobe(float cosine,float w){
    float s=(1.f-cosine)*w;
    return 1.f/(1.f+s+s*s*.636f);
}
// For the last beat of the inspection the approaching animal blots out the sky.
inline float intercept(V p,float s){
    if(s<26.72f||s>28.36f)return 1;
    float t=ss(26.81f,27.92f,s);
    float l=ss(28.348f,27.97f,s)*ss(26.74f,27.14f,s);
    float edge=p.x*.896f+p.z*.205f+p.y*.263f;
    float wave=.23f*sinf(1.43f*p.z)+.26f*noise(p.x,p.z,371);
    return 1-l*ss(.376f,-.541f,edge+wave-mix(-1.37f,12.21f,t));
}
inline V radiance(Texel&t,const Illumination&light,float existingWet=-1){
    if(t.m.k==LUMINOUS)return t.m.e+t.c;
    if(t.m.rough<0)t.m.rough=roughness(t.m.k);
    if(t.m.paint)t.m.paint(t);
    V n=un(t.n),v=t.view,p=t.p;
    if(dot(n,v)<0&&t.m.k!=SAND)n=-n;
    if(t.m.k==SAND&&dot(n,v)<.052f)n=un(n+v*(.052f-dot(n,v)));
    float nv=sat(dot(n,v)),nl=dot(n,sunlight);
    float fr=pow5(1-nv);
    V mirror=n*(2*nv)-v;
    float wet=sat(t.m.wet);
    float rough=clip(t.m.rough*(1-.396f*wet),.055f,.96f);
    float direct=light.key.cast(p+n*.0019f,n,true);
    float shadow=surfShade(p,t.s)*intercept(p,t.s);
    float beam=direct*shadow;
    float occl=light.ao(p,n);
    float sky=sat(.495f+.492f*n.y);
    float front=.81f+.19f*sat(-n.z);
    V upper=V(.199f,.347f,.501f)*(.726f+.274f*shadow);
    V lower=V(.438f,.285f,.167f)*(.41f+.59f*shadow);
    float base=(.663f+.337f*ss(-.02f,.33f,p.y))*front;
    V indirect=mix(lower,upper,sky)*(base*occl*(.56f+.44f*occl));
    float wrap=.0f;
    switch(t.m.k){
        case CHITIN:wrap=.184f;break;
        case NACRE:case SHELL:wrap=.11f;break;
        case EYE:wrap=.017f;break;
        case HAIR:wrap=.333f;break;
        case PLASTIC:wrap=.077f;break;
        case LEAF:wrap=.228f;break;
        default:break;
    }
    float sun=sat((nl+wrap)/(1+wrap))*beam;
    V keyTint=V(1.548f,1.215f,.824f);
    V c=t.c*(indirect+keyTint*sun*(.904f+.096f*occl));
    float spec=rough*rough;
    float gloss=q4(rough);
    float nh=sat(dot(n,un(v+sunlight)));
    float b=max(.000013f,1.f+(gloss-1.f)*nh*nh);
    float fres=.027f+.282f*fr;
    float sunDisk=min(39.f,gloss*(.0069f+.074f*fres)/(b*b+.00000014f));
    c+=keyTint*sunDisk*beam*ss(-.07f,.21f,nl);
    float hor=ss(-.13f,.348f,mirror.y);
    float squall=lobe(dot(mirror,V(-.674f,.474f,-.566f)),8.4f);
    float window=lobe(dot(mirror,V(.527f,.44f,-.725f)),17.37f);
    float brightness=(.24f+.76f*hor)*(.47f+.53f*occl);
    float refl=(.011f+.079f*wet+.246f*fr)*(1-.67f*rough);
    V reflected=mix(V(.36f,.231f,.117f),V(.378f,.648f,.915f),hor);
    reflected+=V(.98f,1.03f,1.06f)*(squall*.873f+window*.56f);
    c+=reflected*refl*brightness*(t.m.k==EYE?.221f:1.f);
    if(t.m.k==HAIR){
        float lightness=sq(sat(dot(v,-sunlight)));
        c+=mix(t.c,V(1,.693f,.365f),.47f)*(.214f+1.171f*lightness)*shadow;
    }else if(t.m.k==EYE){
        // Wide reflection of the bright line of beach and two curved sky catchlights.
        float strip=ss(.134f,.018f,abs(mirror.y-.109f));
        float glint=lobe(dot(mirror,un(V(-.66f,.538f,-.532f))),277.f);
        float glint2=lobe(dot(mirror,un(V(.404f,.632f,-.581f))),412.f);
        c+=V(.578f,.871f,1.06f)*(glint*3.91f+glint2*.673f+.018f*strip)*(.39f+.61f*shadow);
        c+=V(.059f,.077f,.083f)*(hor*(.034f+.16f*fr));
    }else if(t.m.k==DROP){
        c=mix(c,t.c*(.27f+.695f*hor),.43f);
        c+=V(.81f,.962f,1.f)*(fr*.477f+window*.51f+squall*.43f);
    }else if(t.m.k==NACRE||t.m.k==SHELL){
        c+=V(.027f,.045f,.049f)*fr;
    }else if(t.m.k==CHITIN){
        c+=t.c*V(.214f,.176f,.13f)*(.54f+.46f*shadow)*(.24f+.76f*occl);
        c+=V(1,.163f,.035f)*(.107f*fabsf(min(0.f,nl))*fr*shadow*ss(.012f,.24f,t.c.x));
    }else if(t.m.k==LEAF)c+=t.c*(.46f*sat(-nl)*shadow);
    if(t.m.k==CHITIN||t.m.k==HAIR||t.m.k==EYE){
        float internal=light.chamber(p);
        c*=mix(V(.042f,.029f,.024f),V(1.f),internal);
    }
    if(t.m.k==SAND||t.m.k==ROCK||t.m.k==CORAL){
        float on=light.contact.shade(p);
        float bottom=t.m.k==SAND?1.f:ss(.153f,.0f,p.y-ground(p.x,p.z));
        c*=mix(1.f,on,bottom);
    }
    return c+t.m.e;
}
inline V opaque(const FilmTri&t,float u,float v,V p,V view,float pixel,float sec,const Illumination&light){
    float w=1-u-v;
    V n=t.a.n*w+t.b.n*u+t.c.n*v;
    if(dot(n,view)<0)n=-n;
    Texel tex{p,un(n),view,t.m.c,t.a.u*w+t.b.u*u+t.c.u*v,t.a.v*w+t.b.v*u+t.c.v*v,pixel,sec,t.m};
    V c=radiance(tex,light);
    return c;
}
}
