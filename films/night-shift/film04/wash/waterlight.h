#pragma once
#include "surface.h"
#include "tracer.h"
#include "salt.h"
#include "rafts.h"
#include "speculum.h"
#include "jets.h"
namespace littoral {
inline V driftRipple(float x,float z,float s){
    V a=wash::ripple(2.81f*x-.37f*z,2.53f*z,121),b=wash::ripple(7.36f*x+.69f*a.y,7.84f*z+.79f*a.y,371);
    return a*.68f+b*.32f;
}
inline float islands(float x,float z,float s){
    float cells=noise(.61f*x-.12f*z,.553f*z+.07f*x,582);
    float moire=noise(1.38f*x+1.53f*cells,1.15f*z+.84f*cells,719);
    float turbulent=noise(3.74f*x+1.49f*moire-.5f*cells,3.53f*z+2.26f*moire,991);
    float detail=noise(9.32f*x+.93f*turbulent,8.84f*z+.82f*cells,24);
    return cells*.42f+moire*.31f+turbulent*.175f+detail*.095f;
}
struct Basin{
    const Camera&cam;
    Frame& f;
    const Footing& shade;
    float s;
    V centre;
    const SunMap&key;
    Current&motion;
    const Mask&carried;
    V under(int i,int j,V p,float depth,V E,V n,float cosi,float h,float scale)const{
        const auto &bed=f.color;
        V a=-.7503f*E+n*(.7503f*cosi-sqrtf(.43705f+.56295f*cosi*cosi));
        float t=min(3.2f,h/max(.23f,-a.y));
        float d=f.z(i,j)-depth;
        if(d>0.f)t=min(t,d+.11f*h);
        V q=cam.project(p+a*t);
        float x=clip(q.x-.5f,.0f,cam.w-1.001f);
        float y=clip(q.y-.5f,.0f,cam.h-1.001f);
        int ix=int(x+.5f),iy=int(y+.5f);
        float test=f.z(ix,iy);
        float height=cam.p.y+test*cam.ray(x+.5f,y+.5f).y;
        bool ok=test>0&&height<p.y+.039f;
        float margin=min(min(q.x-.5f,q.y-.5f),min(cam.w-q.x-.5f,cam.h-q.y-.5f));
        V c=ok?mix(bed(i,j),bed.sample(x,y),ss(-.1f,4.5f,margin)):bed(i,j);
        float length=max(.012f,t);
        V absorb=exp3(V(-.869f,-.286f,-.337f)*length);
        V mist=V(.008f,.298f,.238f)*(.624f+.45f*scale);
        return c*absorb+mist*(V(1)-absorb);
    }
    V local(int i,int j,float depth,wash::WaterPoint point,Film q,Film uv)const{
        V p=point.p,E=un(cam.p-p);
        float px=depth/cam.F;
        float motion=ss(.61f,31.f,sqrtf(q.speed2()));
        float fill=ss(.011f,.254f,q.h);
        Film crested=front.roller(p.x,p.z);
        float foam=sat(point.foam);
        float rise=crested.u;
        float a=water.alpha;
        V r=mix(driftRipple(uv.v,uv.f,s),driftRipple(uv.h,uv.u,s),a);
        V n=un(point.n+V(r.x,0,r.z)*(.033f+.118f*fill+.063f*motion));
        float cosi=dot(E,n);
        if(cosi<0)n=-n;
        cosi=sat(abs(cosi));
        float fres=.02043f+.97957f*q4(1-cosi)*(1-cosi);
        V refl=n*(2*cosi)-E;
        float sun=sat(dot(refl,sunlight)),direct=sat(dot(sunlight,n));
        float groundLight=shade.shade(p),headroom=shoal.sky(p);
        float shadeSun=(.09f+.91f*surfShade(p,s))*key.cast(p,n,true);
        // The lower silhouette is a good horizon for a grain of sand, but
        // some of it is *below* the water spilling out of the opening. Let
        // the two parts of the common free surface exchange light there.
        float gap=f.z(i,j)-depth;
        float open=carried.w?carried(i,j)*ss(4.42f,1.48f,gap)*ss(.15f,.77f,p.y):0;
        float over=ss(.389f,1.411f,p.y)*ss(.046f,.918f,shadeSun);
        float entry=max(open*(.586f+.378f*shadeSun),.689f*over);
        headroom=max(entry,headroom);
        groundLight=max(entry,groundLight);
        float reach=min(groundLight,headroom);
        float contact=ss(.07f,1,reach);
        float vis=shadeSun*(.26f+.74f*contact);
        float highlight=1/sq(1+1587.f*(1-sun));
        float tissue=1/sq(1+65.f*(1-sun));
        float sparkle=(31.3f*highlight+1.87f*tissue)*vis;
        V sky=wash::mirror(refl,tissue,sat(-refl.x));
        V shell=0;
        float silver=moving.reflected(p,refl,key,px,shell);
        sky=mix(sky,shell,silver);
        V refract=under(i,j,p,depth,E,n,cosi,q.h+shoal.contact(p).x+crested.h,r.y);
        float scatter=fill*(.087f+.17f*foam+.173f*motion)*(1-direct);
        refract=mix(refract,V(.03f,.352f,.302f)*shadeSun,scatter);
        V c=mix(refract*(.56f+.44f*headroom),sky*max(.092f,reach),fres)+V(1,.858f,.626f)*sparkle;
        c+=V(.009f,.114f,.098f)*rise*(.458f+.752f*direct);
        V clear=c;
        if(foam>.01f&&q.h>.003f){
            V charge=shoal.contact(p);
            float cell=mix(islands(uv.v,uv.f,s),islands(uv.h,uv.u,s),a);
            float yarn=ss(.12f,.925f,foam+.058f*motion);
            float fold=ss(.004f,.018f,q.h)*ss(.23f,.034f,q.h);
            float lace=2.69f*(cell-.51f)+.471f*yarn+.242f*fold+.29f*charge.y+.391f*rise-.316f;
            float amount=ss(-.1f,.396f,lace)*ss(.005f,.035f,q.h);
            if(amount>.001f){
                V foamC=V(.154f,.256f,.309f)*(.31f+.69f*reach)+V(1.397f,1.294f,1.097f)*(.156f+.944f*direct)*vis;
                foamC*=.849f+.22f*r.y+.093f*cell;
                float detail=px*(.42f+.58f/max(.173f,cosi));
                float density=sat(.339f+.87f*lace);
                V w0=wash::lace(c,foamC,density,uv.h,uv.u,detail,r.y,cosi,s);
                V w1=wash::lace(c,foamC,density,uv.v,uv.f,detail,r.y,cosi,s);
                c=mix(c,mix(w1,w0,a),amount);
            }
        }
        Film pocket=rafts.colour(p.x,p.z);
        if(pocket.h+pocket.v>.0001f)c=rafts.apply(c,clear,pocket,vis*(.33f+.79f*direct),reach,.94f-.51f*rise);
        // No strip of white sky may sit between the two halves of the lip.
        // Hiding nearly the entire hemisphere also darkens the bubbles.
        c*=.067f+.933f*headroom*(.291f+.709f*headroom);
        if(open>.001f){
            float path=open*ss(3.207f,-.033f,gap)*(.909f+.059f*r.y);
            c=mix(c,f.color(i,j),path);
        }
        return c;
    }
    void expose(){
        Surface surf;surf.clipView(cam);
        Raster buffer(cam);
        Timer meter;
        surf.build(cam,s,buffer);meter.mark("surface");
        Pic out=f.color;Mask oz=f.z;
        for(int j=0;j<cam.h;j++)for(int i=0;i<cam.w;i++){
            int k=i+cam.w*j;
            auto&hit=buffer.image[k];if(!hit.id)continue;
            float z=1.f/hit.iz;
            if(f.z[k]>.0001f&&f.z[k]<z-.001f)continue;
            auto w=surf.sample(hit,z);
            V p=w.p;
            float alpha=seam(p.x,p.z,s);
            float coverage=0; V track=0;
            V c=0;
            if(alpha<.999f){
                Film q=front.film(p.x,p.z);
                if(q.h>.0035f){
                    Film uv=front.phase(p.x,p.z);
                    c=local(i,j,z,w,q,uv);
                    coverage=ss(.0035f,.023f,q.h);
                    float burst=ss(.0f,1.76f,front.roller(p.x,p.z).h);
                    track=mix(V(q.u,0,q.v),front.d*58.f,burst);
                }
            }
            if(alpha>.0002f){
                auto section=wash::tide.row(p.x);
                float d=p.z-section.edge;
                float t=ss(-.097f,.016f,d);
                if(t>0){
                    auto far=wash::waterPixel(cam,f.color,f.z,i,j,z,w,s,section,d);
                    c=mix(c,far,alpha*t/(alpha*t+(1-alpha)*coverage+.000001f));
                }
                coverage=mix(coverage,t,alpha);
            }
            if(coverage>.0001f){
                out[k]=mix(f.color[k],c,coverage);
                oz[k]=z;
                if(p.z<107.f)motion.mark(k,p,mix(track,V(-1,0,-13.f),alpha),coverage);
            }
        }
        swap(out,f.color);swap(oz,f.z);meter.mark("littoral");
    }
};
// Ambient light reaching the shell is also cut from below by a moving
// surface. Evaluate it on the exposed shell before water is refracted or
// reflected. This avoids a spurious bright line on the pressed wet lip.
inline void shelter(Frame&f,const Camera&cam,const coast::Exposure&shot,float s){
    float fade=ss(15.83f,16.69f,s)*ss(19.97f,19.58f,s);
    if(fade<.001f)return;
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        int k=y*cam.w+x;
        if(shot.part[k]!=11)continue;
        float z=f.z[k];
        V p=cam.p+cam.ray(x+.5f,y+.5f)*z;
        if(p.y>3.62f)continue;
        float gap=shoal.sky(p);
        if(gap>.982f)continue;
        auto a=front.film(p.x,p.z);
        float h=p.y-ground(p.x,p.z)-a.h-shoal.contact(p).x-front.roller(p.x,p.z).h;
        float near=ss(.573f,.026f,h);
        float sky=ss(.964f,.217f,gap);
        float edge=ss(.249f,.053f,h);
        float black=(.59f*near+.353f*edge)*(.324f+.676f*sky);
        f.color[k]*=1.f-black*fade;
    }
}
// The outermost streaks are smaller than the grain tops. They initially
// follow a shallow film, stop where it loses contact, and burst in situ
// while the true wetting trace remains in the sand.
inline void stranded(Frame&f,const Camera&cam,float s,const SunMap&key,const Footing&shade){
    if(s<15.07f||s>19.94f)return;
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        int k=x+y*cam.w;float d=f.z[k];
        if(d<.1f||d>37.f)continue;
        V p=cam.p+cam.ray(x+.5f,y+.5f)*d;
        if(p.y>.118f||p.y<-.246f)continue;
        Film beads=rafts.colour(p.x,p.z);
        if(beads.h+beads.v<.011f)continue;
        float lift=p.y-ground(p.x,p.z)-honey::dent(p.x,p.z,s);
        float coverage=ss(.062f,.021f,lift)*ss(.027f,.0001f,water(p.x,p.z).h);
        if(coverage<.02f)continue;
        float v=shade.shade(p);
        float beam=key.cast(p,Y,true)*surfShade(p,s);
        V base=f.color[k];
        float pick=ss(.146f,.76f,noise(p.x*2.776f,p.z*3.964f,72));
        f.color[k]=rafts.apply(base,base,beads,beam,v,coverage*(.21f+.672f*pick)*v);
    }
}
inline void paint(Frame&f,const Camera&cam,float s,const Blocking&b,const Footing&shade,const SunMap&key){
    wash::distantGrove(f,cam,s);
    rafts.prepare(s);
    Frame original=f;
    wash::skim(f,cam,s);
    coast::passLight(f,original,cam,shade);
    stranded(f,cam,s,key,shade);
    Current motion(cam,s);
    Mask opening=pearl(f,cam,s,b.shells[5],key,motion);
    Basin{cam,f,shade,s,b.shells[5].at(honey::massCentre),key,motion,opening}.expose();
    Beads mist(s);
    Fans breakup(cam,mist,s);
    breakup.waves();
    Jet{s,mist}.emit();
    if(s>15.31f&&s<20.f)residue.clinging(mist);
    breakup.expose(f,motion,key);
    motion.expose(f);
    mist.light(f,cam,key,motion);
}
}
