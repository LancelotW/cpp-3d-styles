#pragma once
#include "surface.h"
namespace water::pool {
// A splash is often transparent at its thinnest, richest edge. Several
// folds of film, a swimmer and any number of airborne droplets can all
// reach one pixel. Keep the folds in order, and insert the drops into
// that order just before the lens is exposed.
struct FilmLayer {
    C colour{};
    float opacity=0.f,depth=0.f;
    int next=-1;
};
struct FilmSample {
    V screen;
    C colour;
    float opacity,depth;
};
struct FilmStore {
    FilmPlane plane;
    std::vector<int> first;
    std::vector<FilmLayer> stack;
    int top=0,bottom=0;
    bool present=false;
    void begin(const Cue& c,bool invert,float scale){
        plane.aim(c,invert,scale);
        top=plane.h;bottom=-1;present=false;
        first.assign(size_t(plane.w)*plane.h,-1);stack.clear();
        if(stack.capacity()<first.size()/8)stack.reserve(first.size()/8);
    }
    inline static C lobe(V ray){
        float up=ray.y;
        C lower=mix(C{.006f,.109f,.204f},C{.138f,.558f,.711f},ramp(-.91f,-.071f,up));
        C rim=mix(C{.181f,.235f,.217f},C{.798f,.776f,.627f},ramp(.02f,.243f,ray.x+ray.z*.23f));
        C top=mix(C{1.31f,1.56f,1.57f},C{.265f,.709f,1.02f},ramp(.041f,.747f,up));
        C sky=mix(lower,rim,ramp(-.149f,.021f,up));
        sky=mix(sky,top,ramp(.008f,.129f,up));
        float v=std::max(0.f,dot(ray,sunlight));
        float h=fourth(fourth(v));
        return sky+C{1,1,.919f}*(1.96f*h*h+5.61f*fourth(fourth(h)));
    }
    inline FilmSample sample(V p,V n,float foam,float veil,float edge,float grain)const{
        V view=p-plane.eye;float distance=len(view);
        view=view/std::max(.01f,distance);
        if(dot(view,n)>0)n=-n;
        float mu=std::max(.001f,-dot(view,n));
        float trans=sqrtf(1.f-rior*rior*(1-mu*mu));
        V ray=view+n*(2.f*mu);
        C env=lobe(ray);
        float f=fresnel(mu,trans,rior);
        // Two interfaces of a draining sheet. Transmission is almost
        // neutral at normal incidence, silver at the rolled crest.
        float glass=2.f*f/(1+f);
        float path=clip(.38f+foam*.41f+grain*.31f+.47f*edge);
        float limb=.216f+.57f*path+.22f*edge;
        float gas=1.f-expf(-(.045f+foam*.87f+edge*.429f)/(.57f+.64f*mu));
        float angular=std::max(.0f,dot(n,sunlight));
        float light=.428f+.54f*angular+.342f*grain+.178f*n.y;
        C aerated=mix(C{.018f,.197f,.273f},C{1.08f,1.342f,1.381f},clip(.091f+foam*.811f+edge*.51f));
        C reflected=env*(.875f+.326f*edge);
        C scatter=mix(aerated*light,reflected,glass*(1-.574f*foam));
        float alpha=clip(gas+(1-gas)*(glass+.088f*limb))*clip(veil);
        float filament=clip(.157f*edge+.149f*foam+.161f*path);
        C colour=scatter+V{.005f,.064f,.089f}*(1.f-gas)+env*(filament*glass);
        return {plane.point(p),colour,alpha,distance};
    }
    inline void deposit(int address,V colour,float alpha,float depth){
        int prev=-1;
        int k=first[address];
        while(k>=0&&stack[k].depth>depth){
            prev=k;k=stack[k].next;
        }
        if(k>=0&&fabsf(stack[k].depth-depth)<.00034f){
            if(alpha>stack[k].opacity){stack[k].colour=colour;stack[k].opacity=alpha;}
            return;
        }
        int id=int(stack.size());stack.push_back({colour,alpha,depth,k});
        if(prev<0)first[address]=id;else stack[prev].next=id;
        present=true;
    }
    inline void face(const FilmSample&a,const FilmSample&b,const FilmSample&c){
        if(std::max({a.opacity,b.opacity,c.opacity})<.027f)return;
        plane.facet(a.screen,b.screen,c.screen,[&](int i,int j,float inv,float u,float v){
            float alpha=a.opacity+(b.opacity-a.opacity)*u+(c.opacity-a.opacity)*v;
            if(alpha<.023f)return;
            float depth=a.depth+(b.depth-a.depth)*u+(c.depth-a.depth)*v;
            C colour=a.colour+(b.colour-a.colour)*u+(c.colour-a.colour)*v;
            deposit(j*plane.w+i,colour,alpha,depth);
            top=std::min(top,j);bottom=std::max(bottom,j);
        });
    }
    inline int fragments(V ray)const{
        if(!present)return -1;
        V pixel=plane.sample(ray);
        int j=int(pixel.y);
        if(j<top||j>bottom||pixel.x<0||pixel.x>=plane.w)return -1;
        return first[j*plane.w+int(pixel.x)];
    }
    inline C over(int& i,C background,float far,float near,float& focus)const{
        while(i>=0&&stack[i].depth>=near){
            const auto& f=stack[i];i=f.next;
            if(f.depth<=far){
                if(f.opacity>.18f)focus=std::min(focus,f.depth);
                background=mix(background,f.colour,f.opacity);
            }
        }
        return background;
    }
};
struct Lamellae {
    FilmStore front,reflection;
    bool lit=false;
    void clear(){front.present=reflection.present=lit=false;}
    void begin(const Cue& c){
        front.begin(c,false,1.f);reflection.begin(c,true,.64f);
        lit=true;
    }
    inline C glint(V point,V ray,C sky)const{
        if(!reflection.present)return sky;
        V w=point-reflection.plane.eye;
        V sample=unit(unit(w)*.341f+ray*.659f);
        int i=reflection.fragments(sample);
        if(i<0)return sky;
        float ignore=1.e8f;
        C wet=reflection.over(i,sky,1.e8f,len(w)-.026f,ignore);
        return mix(sky,wet,.936f);
    }
};
} // namespace water::pool
