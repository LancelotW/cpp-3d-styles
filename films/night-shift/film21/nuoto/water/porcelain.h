#pragma once
#include "sun.h"
namespace water::pool {
// The two flat landings and the single sloping course between them are
// continuous at x = -1 and x = 8. The end marks are laid in cobalt tiles,
// so their joints keep going through the blue. No paint on top of the water.
struct Hit {
    float t;
    V n;
    int wall; // zero is the pavement, one a short end, two a long side
};
inline Hit masonry(V p,V d) {
    float a=(end-copysignf(1.f,d.x)*p.x)/(fabsf(d.x)+1.e-10f);
    float b=(side-copysignf(1.f,d.z)*p.z)/(fabsf(d.z)+1.e-10f);
    Hit hit=a<b?Hit{a,V{-copysignf(1.f,d.x),0,0},1}:Hit{b,V{0,0,-copysignf(1.f,d.z)},2};
    if(d.y<-.000001f) {
        float t=(-5.f-p.y)/d.y;
        if(t<hit.t&&t>=0&&p.x+t*d.x<=-1.f-rampHalfSpan)hit={t,Y,0};
        t=(-1.4f-p.y)/d.y;
        if(t<hit.t&&t>=0&&p.x+t*d.x>=8.f+rampHalfSpan)hit={t,Y,0};
    }
    float den=d.y-.40f*d.x;
    if(den<-.000001f) {
        float t=(.40f*p.x-4.6f-p.y)/den;
        float x=p.x+t*d.x;
        if(t<hit.t&&t>=0&&x>=-1.f+rampHalfSpan&&x<=8.f-rampHalfSpan)hit={t,V{-.37139068f,.9284767f,0},0};
    }
    // Shallow parabolic knuckles under the mosaic. Their slopes agree
    // with both adjacent courses. Select the entering root even for a
    // ray that could emerge again beyond the top of the ramp.
    auto curve=[&](float x0,float y0,float sign){
        float mid=x0+sign*rampHalfSpan;
        float reach=p.x+hit.t*d.x;
        if(mid+rampHalfSpan<std::min(p.x,reach)||mid-rampHalfSpan>std::max(p.x,reach))return;
        float k=sign*.10f/rampHalfSpan,h=p.x-x0;
        float a=-k*d.x*d.x,b=d.y-2.f*k*h*d.x,c=p.y-y0-k*h*h;
        float det=b*b-4.f*a*c;
        if(det<0)return;
        float v=sqrtf(det),t;
        if(fabsf(a)<1.e-13f){if(b>=0.f)return;t=-c/b;}
        else t=b<0.f?2.f*c/(-b+v):(-b-v)/(2.f*a);
        if(t<0||t>=hit.t)return;
        float x=h+t*d.x;
        if(sign*x<-.00015f||sign*x>2.f*rampHalfSpan+.00015f)return;
        hit={t,unit(V(-2.f*k*x,1.f,0.f)),0};
    };
    curve(-1.f-rampHalfSpan,-5.f,1.f);
    curve(8.f+rampHalfSpan,-1.4f,-1.f);
    return hit;
}
inline float edge(float x,float blur){return ramp(blur,-blur,x);}
inline float strip(float u,float half,float blur){return edge(fabsf(u)-half,blur);}
inline float joint(float t,float half,float blur) {
    float d=fabsf(t-roundf(t));
    return std::min(1.f,(std::max(0.f,std::min(d+blur,half)-std::max(d-blur,-half)))/(2.f*blur));
}
inline float through(V p) {
    // A ray going underneath the raised coping is in shade even when
    // there is no above-water mesh in the shot.
    float v=std::min(end-fabsf(p.x),side-fabsf(p.z));
    return ramp(-.019f,.038f,v)*stage::solar(V{p.x,.009f,p.z});
}
inline C glaze(V p,V n,int wall,float footprint,V ray,float light) {
    float u=wall==1?p.z+side:p.x+end;
    float v=wall?-p.y:p.z+side;
    float x=u*8.f,y=v*8.f;
    int i=int(floorf(x)),j=int(floorf(y));
    float au=frac(x),av=frac(y);
    float h=cell(i,j,7+wall*137);
    float skew=h-.5f;
    float pitch=.5f*std::clamp(footprint*8.f,.012f,1.f);
    float f=std::max(.001f,footprint*.61f);
    float definition=ramp(.18f,.031f,footprint);
    float du=joint(x,.0161f,pitch),dv=joint(y,.0157f,pitch);
    float grout=du+dv-du*dv;
    float seam=std::min(std::min(au,1.f-au),std::min(av,1.f-av));
    float bead=definition*ramp(.080f,.019f,seam)*(1-grout);
    float q=sqr(2.f*au-1.f)+sqr(2.f*av-1.f);
    float edgeLoss=definition*std::max(q-.85f,0.f)*.055f;
    float lane=fabsf(p.z-2.5f*roundf(p.z*.4f));
    float blue=0;
    if(wall==0){
        float along=fabsf(p.x);
        float axis=std::max(lane-.125f,along-10.625f);
        float stop=std::max(lane-.5f,fabsf(along-10.50f)-.125f);
        blue=edge(std::min(axis,stop),f);
    }else if(wall==1){
        float axis=std::max(lane-.125f,.125f-v);
        float stop=std::max(lane-.5f,fabsf(v-.375f)-.125f);
        blue=edge(std::min(axis,stop),f);
    }
    C c=wall?C{.560f,.802f,.864f}:C{.595f,.852f,.859f};
    C navy{.0122f,.062f,.127f};
    c=mix(c,navy,blue);
    if(wall==2 && v<.46f) {
        // A course of half-diamonds cut from two shades of peacock
        // glass, separated by a single slender honey-coloured fillet.
        float pale=strip(v-.188f,.188f,f);
        float z=(u-.25f)*2.f;
        float centre=fabsf(z-roundf(z))*.5f;
        float len=centre*.55f+fabsf(v-.1875f);
        C ornament{.782f,.847f,.773f};
        ornament=mix(ornament,C{.040f,.278f,.361f},edge(len-.123f,f));
        ornament=mix(ornament,navy,edge(len-.084f,f)*(.82f+.16f*ramp(-.08f,.07f,v-.188f)));
        ornament=mix(ornament,C{.696f,.799f,.673f},edge(len-.035f,f));
        ornament=mix(ornament,navy,strip(v-.032f,.030f,f));
        ornament=mix(ornament,C{.826f,.425f,.103f},strip(v-.332f,.012f,f));
        ornament=mix(ornament,navy,strip(v-.363f,.011f,f));
        c=mix(c,ornament,pale);
    }
    // Each square takes the glaze slightly differently in the kiln.
    c=c*(1.f+definition*(.081f*skew+.022f*(cell(i,j,31)-.5f))-edgeLoss-.112f*bead);
    c.x*=1.f+.127f*skew*definition;
    C groutColour=mix(C{.281f,.429f,.459f},C{.052f,.159f,.216f},blue);
    c=mix(c,groutColour,.83f*grout);
    if(footprint<.07f) {
        // Small circular return inlets in the side course, with a metal
        // chamfer and the two screws bedded in the white porcelain.
        float dx=wall==2?p.x-5.f*roundf((p.x-2.5f)*.2f)-2.5f:0.f;
        if(wall==2&&fabsf(dx)<.145f&&fabsf(v-.9375f)<.145f) {
            float dy=v-.9375f,r=sqrtf(sqr(dx)+sqr(dy));
            C inlet=mix(C{.07f,.11f,.124f},C{.65f,.758f,.775f},edge(r-.113f,f));
            inlet=mix(inlet,C{.343f,.476f,.514f},edge(r-.097f,f));
            inlet+=V(.29f,.33f,.37f)*(strip(r-.104f,.004f,f)*ramp(.04f,-.065f,dx+dy));
            float slots=edge(r-.070f,f)*strip(dy-.015f*roundf(dy/.015f),.0048f,std::min(.005f,f));
            inlet=mix(inlet,C{.015f,.060f,.078f},slots);
            inlet=mix(inlet,C{.099f,.173f,.206f},edge(sqrtf(sqr(fabsf(dx)-.085f)+dy*dy)-.007f,f));
            c=mix(c,inlet,edge(r-.117f,f));
        }
    }
    float gleam=clip(dot(n,unit(sun-ray)));
    float shine=fourth(fourth(gleam));
    shine=shine*shine*shine*shine;
    c+=C(.068f,.065f,.049f)*((1-grout)*shine*light*(.58f+.79f*h));
    return c;
}
inline C porcelain(const Daylight& day,V p,V ray,const Hit& hit,float footprint,float occlusion=1.f){
    V n=hit.n;
    V source=p-plumb*p.y;
    float incidence=std::max(0.f,dot(n,sun));
    float cast=incidence>0?through(source)*occlusion:0;
    C irradiance=day.spectrum(p);
    // The coarse spot size of the lens and the size of the sun each
    // remove a little contrast before the caustic reaches a ceramic face.
    float amt=ramp(.31f,.029f,footprint);
    auto shoulder=[&](float value){
        return std::max(.19f,1.f+amt*1.069f*(value-1.f)/(1.f+.181f*fabsf(value-1.f)));
    };
    C beam{shoulder(irradiance.x),shoulder(irradiance.y),shoulder(irradiance.z)};
    C direct=beam*(cast*incidence);
    C a=glaze(p,n,hit.wall,footprint,ray,direct.y);
    float wallX=end-fabsf(p.x),wallZ=side-fabsf(p.z);
    float corner=hit.wall==1?wallZ:hit.wall==2?wallX:std::min(wallX,wallZ);
    if(hit.wall)corner=std::min(corner,p.y+depth(p.x));
    float contact=.67f+.205f*ramp(.0f,.147f,corner)+.125f*ramp(.0f,.73f,corner);
    float hanging=hit.wall?ramp(-.009f,.21f,-p.y):1.f;
    float lightWell=ramp(-.35f,2.8f,-p.y);
    C diffuse=mix(C{.154f,.295f,.382f},C{.053f,.151f,.253f},lightWell);
    // Sky and lit masonry still illuminate a face in shade. Secondary
    // caustics retain only a little of the original beam's contrast.
    diffuse*=.96f+.137f*(beam.y-1.f)*(1.f-.71f*cast);
    C key=C{1.092f,.995f,.869f}*extinction({.282f,.062f,.039f},-p.y/sun.y);
    C radiance=a*(diffuse+key*direct);
    radiance*=contact*(.67f+.33f*hanging);
    return radiance;
}
inline void railings() {
    // Match the full-diameter polished steel where it leaves SUMMER's
    // open mouth of the pool. The last bend is let into the masonry.
    M chrome{166,187,184,BRASS},lip{206,209,191,BRASS},steel{86,115,120,BRASS};
    for(float s:{-1.f,1.f}) {
        float x=10.f+s*.414f;
        V a{x,.001f,6.10f},b{x,-1.126f,6.10f};
        rod(a,b,.031f,chrome,14,false);
        V q=b;
        for(int j=1;j<=8;j++){
            float t=.25f*turn*j/8.f;
            V p{x,-1.126f-.095f*sinf(t),6.195f-.095f*cosf(t)};
            rod(q,p,.03099f,chrome,12,false);q=p;
        }
        rod(q,V(x,q.y,6.257f),.031f,chrome,12,false);
        rod(V(x,q.y,6.231f),V(x,q.y,6.251f),.061f,lip,16);
    }
    for(int i=0;i<4;i++) {
        float y=-.196f-i*.2775f;
        box(V(10,y,6.102f),X*.398f,Y*.017f,Z*.048f,chrome);
        rod(V(9.60f,y,6.053f),V(10.40f,y,6.053f),.017f,lip,12);
        for(int k=-1;k<=1;k++)box(V(10,y+.0171f,6.102f+k*.023f),X*.357f,Y*.0038f,Z*.0054f,steel);
        for(float s:{-1.f,1.f}) {
            V l{10.f+s*.414f,y,6.10f};
            rod(l-Y*.026f,l+Y*.026f,.039f,lip,14);
        }
    }
}
} // namespace water::pool
