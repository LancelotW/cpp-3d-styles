#pragma once
#include "image.hpp"
namespace salone::glazing {
// Rendering a second camera across a given plane preserves parallax,
// a moving silhouette and the proper focus for a virtual image. The
// projected edge has its own, much nearer, circle of confusion.
struct Return {
    Layer layer;
    float rx=1,ry=1;
    V axis;
    float d;
    Camera flip(const Camera& main,int w,int h)const{
        Camera c=main;
        c.focal*=float(w)/c.w;
        c.w=w;c.h=h;
        c.p-=axis*(2*(dot(main.p,axis)-d));
        c.f=mirror(c.f,axis);c.r=mirror(c.r,axis);c.u=mirror(c.u,axis);
        return c;
    }
    void exposeFrom(const Scene& s,const Lens& lens,const Electrics& rig,V n,float plane,float density,int first,float spread=0){
        int w=std::max(30,int(s.w*density+.5f));
        int h=std::max(16,int(s.h*density+.5f));
        axis=n;d=plane;
        auto eye=flip(s.cam,w,h);Camera previous=flip(s.prevCam,w,h);
        Plate m;m.start(eye,Pass::Pane);m.clipAxis=n;m.clipPlane=d+.071f;
        for(int i=first;i<int(s.tris.size());i++)m.raster<Pass::Pane>(s.tris[i],i);
        Negative b;b.setup(eye,previous);
        expose(s,lens,m,rig,b,true);
        if(spread>0)for(auto& q:b.motion)q.blur+=spread*density;
        shutter(b);defocus(b);
        layer=std::move(b.image);rx=float(w)/s.w;ry=float(h)/s.h;
        if(spread>1){layer.blur();layer.blur();}
    }
    V at(float x,float y)const{return layer.sample(x*rx-.5f,y*ry-.5f);}
};
struct Bottle {
    Return frontFace,side[2],deck,canopy;
    float use=0;
    void negative(const Scene& s,const Lens& lens,const Electrics& rig){
        use=smooth(89.09f,90.28f,s.time);
        frontFace.exposeFrom(s,lens,rig,-Z,-front,.286f,s.caseLast,1.72f);
        if(use>.002f){
            deck.exposeFrom(s,lens,rig,Y,.079f,.162f,0,34.72f);
            if(lens.project({0,lid,back}).y>-113.f)
                canopy.exposeFrom(s,lens,rig,-Y,-lid,.217f,0,2.63f);
            for(int j=0;j<2;j++){
                float x=j?wallR:wallL;
                V mid=lens.project({x,60,back});
                float padding=std::abs(x-lens.p.x)*.004f+31;
                if((j&&mid.x>s.w+padding)||(!j&&mid.x<-padding))continue;
                side[j].exposeFrom(s,lens,rig,j?-X:X,j?-x:x,.187f,0,4.83f);
            }
        }
    }
};
inline float stripe(float d,float width){
    float x=d / std::max(width,.0001f);
    return 1.0f/sq(1+x*x);
}
inline V bevelLight(V value,V reflected,float distance,float blur,float power,float tilt){
    // A laminated pane is seen through its polished 6 mm edge. Warm
    // ceiling and blue window are caught on opposite sides of the arris.
    float b=std::max(.118f,blur);
    float wash=smooth(3.4f+b,.05f,std::abs(distance))*std::min(1.f,3.8f/b);
    float core=power*stripe(distance+.23f,b+.463f)*std::min(1.f,.842f/b);
    float rim=power*stripe(distance-2.64f,b+.303f)*std::min(1.f,.65f/b);
    // A green-grey edge, an absorbing joint and a small moving
    // reflection on each polished arris. It darkens under the
    // fanlight and sparkles where it catches the casement.
    float daylight=smooth(.084f,.944f,lum(reflected));
    float range=smooth(6.44f+3.4f*b,4.37f+b,std::abs(distance));
    float bead=power*wash;
    float dark=power*stripe(distance-1.03f,b+.472f)*std::min(1.f,1.252f/b);
    V iron=mix(V(.188f,.386f,.337f),V(.693f,.793f,.729f),sat(tilt+.07f));
    V base=value*(V(1)-V(.318f,.164f,.228f)*bead);
    base*=1-.516f*dark;
    base+=V(.015f,.027f,.028f)*bead;
    V reflection=V(.133f,.128f,.119f)+reflected*(.684f+.457f*daylight);
    base+=iron*reflection*core;
    base+=V(.207f,.281f,.257f)*rim*(.368f+.579f*daylight);
    return mix(value,base,range);
}
inline void polish(const Scene& s,const Lens& lens,const Electrics& rig,Negative& film){
    if(s.time<90.00f)return;
    const auto& c=s.cam;float inv=1/c.focal;
    Return stone;
    for(int y=0,k=0;y<s.h;++y){
        V line=c.f+c.u*((s.h*.5f-y-.5f)*inv);
        for(int x=0;x<s.w;++x,++k){
            if(film.object[k]!=61)continue;
            V ray=line+c.r*((x+.5f-s.w*.5f)*inv);
            V point=c.p+ray*film.depth[k];
            if(std::abs(point.y-floorY)>1.f)continue;
            if(stone.layer.a.empty())
                stone.exposeFrom(s,lens,rig,Y,floorY+.12f,.18f,s.caseLast,9.63f);
            float u=x+.5f,v=y+.5f;
            float wave=grain(point.x*.0043f,.0009f*point.z,341)*3.6f-1.8f;
            float a=std::abs(ray.y)*.95f;
            float blur=s.w*.0084f;
            V sample=stone.at(u+wave,v)*.411f;
            sample+=(stone.at(u+wave,v-blur)+stone.at(u+wave,v+blur))*.214f;
            sample+=(stone.at(u+wave,v-2*blur)+stone.at(u+wave,v+2*blur))*.0805f;
            sample*=V(.681f,.668f,.631f);
            float gloss=.057f+.219f*fifth(1-sat(a));
            film.image.a[k]=mix(film.image.a[k],sample,gloss*smooth(90,91.23f,s.time));
        }
    }
}
inline void exposeCase(const Scene& s,const Lens& lens,const Electrics& rig,Negative& film){
    if(s.time<88.69f)return;
    Bottle bottle;bottle.negative(s,lens,rig);
    auto& c=s.cam;int w=s.w,h=s.h;float inv=1/c.focal;
    float show=smooth(88.69f,90.89f,s.time);
    float coated=.0298f;
    float aperture=.5f*lens.iris;
    float virtualDepth=front-c.p.z;
    for(int y=0,k=0;y<h;y++){
        float py=y+.5f;V line=c.f+c.u*((h*.5f-py)*inv);
        for(int x=0;x<w;x++,k++){
            float px=x+.5f;V r=line+c.r*((px-w*.5f)*inv);
            V out=film.image.a[k];
            float distance=film.depth[k];
            if(film.object[k]==54&&bottle.use>.002f){
                V p=c.p+r*distance;
                if(std::abs(p.y)<.093f){
                    V refl=bottle.deck.at(px,py);
                    float mu=sat(-r.y/sqrtf(norm2(r)));
                    float wet=(.037f+.152f*fifth(1-mu))*(.13f+.667f*smooth(.53f,0,mu));
                    out=mix(out,refl*V(.563f,.628f,.619f),wet*bottle.use);
                }
            }
            if(r.z<.001f){film.image.a[k]=out;continue;}
            float iz=1/r.z;
            float a=virtualDepth*iz;
            if(a>distance+.03f){film.image.a[k]=out;continue;}
            V entry=c.p+r*a;
            float e=std::min(entry.x-wallL,wallR-entry.x);
            float focus=lens.inverseFocus((px-w*.5f)*inv);
            float fc=aperture*std::abs(1.f-a*focus);
            float blur=std::max(.61f*a*inv,fc*.771f);
            float border=std::max(10.f,blur*2.57f);
            if(e<-border||entry.y<-13||entry.y>lid+border){film.image.a[k]=out;continue;}
            V reflected=bottle.frontFace.at(px,py);
            float active=smooth(-blur-.009f,blur+.009f,e)*smooth(lid+blur,lid-blur,entry.y)*smooth(-7- blur,-5+blur,entry.y);
            float path=1/sqrtf(norm2(r)),nz=path*r.z;
            float far=(back-c.p.z)*iz;
            V exit=c.p+r*far;
            float farBlur=std::max(.58f*far*inv,aperture*std::abs(1.f-far*focus)*.796f);
            // Four interior edges seen down the length of the case.
            if(distance>far-.045f&&exit.y>-4&&exit.y<lid+8+farBlur*2){
                float d=std::min(exit.x-wallL,wallR-exit.x),rise=lid-exit.y;
                if(d>-7-farBlur){
                    float cover=smooth(-farBlur,farBlur,d)*smooth(-farBlur,farBlur,rise);
                    out*=V(1)-V(.041f,.024f,.031f)*cover;
                    out+=reflected*(.013f*cover);
                    out=bevelLight(out,reflected,d,farBlur,.644f*smooth(-farBlur,farBlur,rise),.224f);
                    out=bevelLight(out,reflected,rise,farBlur,.604f*smooth(-farBlur,farBlur,d),.768f);
                }
            }
            if(r.y>.0001f&&!bottle.canopy.layer.a.empty()){
                float depth=(lid-c.p.y)/r.y;
                V p=c.p+r*depth;
                float e2=std::min(p.x-wallL,wallR-p.x);
                float slope=std::sqrt(1+sq(r.x/r.y));
                float radius=std::max(slope*depth*.62f*inv,aperture*std::abs(1.f-depth*focus)*.856f);
                if(depth<distance&&p.z>front-21&&p.z<back+21&&e2>-11){
                    float lit=smooth(-radius,radius,e2)*smooth(-radius,radius,p.z-front)*
                              smooth(-radius,radius,back-p.z);
                    V mirror=bottle.canopy.at(px,py);
                    float fresnel=.033f+.371f*fifth(1-r.y*path);
                    V cast=out*(1.f-fresnel)*V(.949f,.992f,.986f)+mirror*fresnel*V(.842f,.978f,.951f);
                    out=mix(out,cast,lit*bottle.use);
                    out=bevelLight(out,mirror,e2,radius,.622f*smooth(front-4,front+5,p.z)*smooth(back+4,back-3,p.z),.35f);
                }
            }
            if(bottle.use>.002f&&std::abs(r.x)>.00001f){
                int j=r.x>0;float xp=j?wallR:wallL;
                float depth=(xp-c.p.x)/r.x;
                if(depth<distance+.29f&&depth>0&&!bottle.side[j].layer.a.empty()){
                    V q=c.p+r*depth;
                    if(q.z>front-17&&q.z<back+17&&q.y>-7&&q.y<lid+7){
                        float d=std::min(std::min(q.z-front,back-q.z),lid-q.y);
                        float foot=std::max(.21f,depth*inv*.626f*std::sqrt(1+sq((lid-q.y<5?r.y:r.z)/r.x)));
                        float radius=std::max(foot,aperture*std::abs(1.f-depth*focus));
                        float coverage=smooth(-radius,radius,d)*smooth(-5.f,-.08f,q.y);
                        float fresnel=.025f+.689f*fifth(1-std::abs(r.x)*path);
                        V bounce=bottle.side[j].at(px,py);
                        V tint=V(.909f,.971f,.958f);
                        out=mix(out,(out*(1-fresnel)+bounce*fresnel)*tint,coverage*bottle.use);
                        out=bevelLight(out,bounce,d,radius,.379f,.686f);
                    }
                }
            }
            // Two close returns from the optically coated fire-polished
            // outer and inner surface. No texture displacement of the label.
            V second=bottle.frontFace.at(px+(px-w*.5f)*.0046f,py+(py-h*.5f)*.0046f);
            float F=coated+.48f*fifth(1-nz);
            // The matte flag at the camera side cuts glare on the left
            // half of the pane. Its penumbra covers every object equally.
            float flag=smooth(-24.f,-104.f,entry.x)*smooth(239.f,140.f,entry.y);
            float attenuation=.863f-.472f*flag;
            V frontLight=mix(reflected,second,.384f);
            V glass=out*V(.9801f,.993f,.9912f)*(1-F*attenuation)+frontLight*(F*attenuation);
            out=mix(out,glass,active*show);
            float tilt=sat(.312f+.006f*(entry.y-75)+r.x);
            out=bevelLight(out,reflected,e,blur,.841f*show*smooth(-blur,blur,lid-entry.y),tilt);
            if(lid-entry.y<border*1.6f)out=bevelLight(out,reflected,lid-entry.y,blur,.943f*show*smooth(-blur,blur,e),.686f);
            film.image.a[k]=out;
        }
    }
}
}
