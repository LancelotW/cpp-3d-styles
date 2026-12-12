#include "chips.h"
#include "little.h"
#pragma once
#include "image.h"
#include "peel.h"
#include "insect.h"
namespace pompeii {
// A 133 degree shutter. Each visible point is taken back into the moving
// object's frame and projected through both ends of the exposure. A sharp
// subject can ride through a streaked background, notably on the peel.
struct Shutter{
    Beat before,after;
    struct Pair {T a,b;};
    static constexpr double half=.5*133./(24.*360.);
    Shutter(const Beat&mid,const Scene&s):before(cues(mid.shot,mid.t-half)),after(cues(mid.shot,mid.t+half)){
        if(mid.shot==HEARTH){seat(before,*s.loaves[0].mesh);seat(after,*s.loaves[0].mesh);}
    }
    static T camera(const Lens&l){return {l.eye,l.side,l.up,l.forward};}
    static T follow(const Beat&mid,const Beat&end,const Group&g){
        auto moving=[](const T&from,const T&to){return to*relative(from,{});};
        if(g.object==0)return moving(mid.loaf,end.loaf);
        if(g.object==-4518)return moving(mid.tray*sprigPose(mid),end.tray*sprigPose(end));
        if(g.object<=-8000&&g.object>=-8288){
            int k=-8000-g.object;
            V v{20.f*((k%17)-8),0,20.f*((k/17)-8)};
            float step=float(end.t-mid.t)*.151f;
            return moving(mid.desk,end.desk*at(v*step));
        }
        if(cornice::owns(g.object)){
            cornice::Flight stone(cornice::first-g.object);
            return moving(stone.atTime(mid),stone.atTime(end));
        }
        if(g.object==plaything::sign)return moving(plaything::fixture(mid),plaything::fixture(end));
        if(g.object>0)return {};
        if(mid.shot==HEARTH&&length(mid.paddle.p-g.f.p)<.013f)return moving(mid.paddle,end.paddle);
        if(mid.shot==STAMP&&length(mid.press.p-g.f.p)<.013f)return moving(mid.press,end.press);
        if(meal(mid.shot)){
            if(mid.shot==TABLE&&mid.t>=44.286&&mid.t<=46.938){
                T fly=visitor(mid);
                if(length(fly.p-g.f.p)<.001f)return moving(fly,visitor(end));
            }
            if(length(mid.cup.p-g.f.p)<.013f)return moving(mid.cup,end.cup);
            if(length(mid.lamp.p-g.f.p)<12.f)return moving(mid.lamp,end.lamp);
            if(length(mid.tray.p-g.f.p)<9.f)return moving(mid.tray,end.tray);
            if(length(mid.desk.p-g.f.p)<.001f)return moving(mid.desk,end.desk);
        }
        return {};
    }
    void integrate(Image&film,const Lens&mid,const Beat&a,const Scene&s){
        int w=film.w,h=film.h;
        Lens ca(before.cam,w,h),cb(after.cam,w,h);
        vector<Pair> frames;
        T eye=camera(mid);
        for(const auto&g:s.groups)frames.push_back({relative(camera(ca),follow(a,before,g)*eye),relative(camera(cb),follow(a,after,g)*eye)});
        frames.push_back({relative(camera(ca),eye),relative(camera(cb),eye)});
        vector<V> negative(film.l.size());
        float cap=std::max(3.51f,w*.0094f);
        for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++){
            auto&g=film.id[k]>=0?frames[s.faces[film.id[k]].part]:frames.back();
            float z=film.z[k]>0?1/film.z[k]:170.f;
            V p{(x-mid.cx)*z/mid.f,(mid.cy-y)*z/mid.f,z};
            V m=cb.project(g.b(p))-ca.project(g.a(p));
            float r2=m.x*m.x+m.y*m.y;
            V pixel=film.l[k];
            if(r2>.64f){
                float r=sqrtf(r2);m*=min(1.f,cap/r);
                int taps=min(7,1+int(.394f*min(r,cap)));
                V delta=m/(2*taps+1.f);
                V sum=pixel;
                for(int i=1;i<=taps;i++)sum+=film.sample(x+delta.x*i,y+delta.y*i)+film.sample(x-delta.x*i,y-delta.y*i);
                pixel=mix(pixel,sum/float(taps*2+1),smooth(.8f,2.213f,r));
            }
            negative[k]=pixel;
        }
        film.l.swap(negative);
    }
};
inline void exposureTime(Image&film,const Lens&mid,const Beat&a,const Scene&s){
    if(gallery(a.shot)||a.t>=83.19)return;
    if(a.shot==STAMP&&(a.t<1.217||a.t>5.463))return;
    Shutter shutter(a,s);shutter.integrate(film,mid,a,s);
}
}
