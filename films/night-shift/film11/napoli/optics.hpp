#pragma once
#include "light.hpp"
namespace salone {
struct Motion {float dx=0,dy=0,blur=0;bool closer=false;};
struct Negative {
    int w=0,h=0;
    Layer image;
    std::vector<Motion> motion;
    std::vector<float> depth;
    std::vector<unsigned char> object;
    struct Silhouette {int at;V colour;float coverage,mix;};
    std::vector<Silhouette> silhouettes;
    Camera cam,previous;
    void setup(const Camera& c,const Camera& before){
        cam=c;previous=before;w=int(c.w);h=int(c.h);
        image.allocate(w,h);motion.resize(w*h);depth.resize(w*h);object.resize(w*h);
    }
};
inline Motion rate(const Lens& lens,const Negative& film,V p,V velocity,float iz,int x,int y){
    V prev=film.previous.project(p-velocity*exposure);
    float dx=(x+.5f-prev.x)*lens.shutter,dy=(y+.5f-prev.y)*lens.shutter;
    float top=film.w*.119f,m=std::max(std::abs(dx),std::abs(dy));
    if(m>top){dx*=top/m;dy*=top/m;}
    float radius=.5f*lens.iris*film.cam.focal;
    float inverse=lens.inverseFocus((x+.5f-film.w*.5f)/film.cam.focal);
    float coc=radius*std::abs(iz-inverse);
    return {dx,dy,std::min(.046f*film.w,coc),iz>inverse};
}
struct Scatter {
    V energy;
    float weight=0;
    Scatter& operator+=(const Scatter& b){energy+=b.energy;weight+=b.weight;return *this;}
    Scatter& operator-=(const Scatter& b){energy-=b.energy;weight-=b.weight;return *this;}
};
inline void shutter(Negative& film){
    int w=film.w,h=film.h;
    const auto& src=film.image.a;std::vector<V> dest(w*h);
    bool fast=false;
    // First expose the set and the visible interior of the moving forms.
    // Moving silhouettes get a separate exposure below so a bright tip can
    // actually paint against a dark background beyond its instantaneous edge.
    for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++){
        const auto& m=film.motion[k];float d2=sq(m.dx)+sq(m.dy);
        if(d2<.64f){dest[k]=src[k];continue;}
        int id=film.object[k];bool actor=id>=1&&id<=41;
        if(actor&&d2>12.25f)fast=true;
        float length=sqrtf(d2),z=film.depth[k];
        if(id>=51&&id<=54){
            // Keep the same shutter phase along every straight edge. A
            // sampler that jitters independently can fray the letterpress.
            int n=std::clamp(int(length*1.11f+1.5f),4,29);
            V sum{};float count=0;
            for(int j=0;j<n;j++){
                float t=(j+.5f)/n-.5f;
                float px=x+t*m.dx,py=y+t*m.dy;
                if(px<0||py<0||px>=w||py>=h)continue;
                int k0=std::min(w-1,int(px+.5f))+w*std::min(h-1,int(py+.5f));
                float wt=film.depth[k0]<z*.85f?.23f:1;
                sum+=film.image.sample(px,py)*wt;count+=wt;
            }
            dest[k]=count>0?sum/count:src[k];continue;
        }
        int taps=std::clamp(int(.83f*length)+1,3,24);
        float random=rnd(0x1939a9u*uint32_t(k)+6389);
        float phase=actor?.5f+(random-.5f)*(.11f+.69f*smooth(325,2030,d2)):.061f+.878f*random;
        V sum=src[k];float wt=1;
        for(int j=0;j<taps;j++){
            float t=(j+phase)/taps-.5f;
            int i=int(x+.5f+t*m.dx),v=int(y+.5f+t*m.dy);if(unsigned(i)>=unsigned(w)||unsigned(v)>=unsigned(h))continue;
            int q=v*w+i;float weight=1;
            if(actor){
                if(film.object[q]!=id){
                    float r=film.depth[q];weight=r<z*.94f?.066f:r>z*1.041f?.75f:.69f;
                }
            }else if(film.depth[q]<z*.79f)weight=.128f;
            if(actor)sum+=film.image.sample(x+t*m.dx,y+t*m.dy)*weight;
            else sum+=src[q]*weight;
            wt+=weight;
        }
        dest[k]=sum/wt;
    }
    if(fast){
        int W=(w+1)/2,H=(h+1)/2;
        std::vector<Scatter> over(W*H);
        for(int y=0;y<h;y+=2)for(int x=0;x<w;x+=2){
            int k=y*w+x;int id=film.object[k];if(id<1||id>41)continue;
            auto& m=film.motion[k];float d2=sq(m.dx)+sq(m.dy);if(d2<12.25f)continue;
            int n=std::clamp(int(.47f*sqrtf(d2))+1,4,30);
            float z=film.depth[k],norm=smooth(12,65,d2)/n;
            float phase=.104f+.782f*rnd(uint32_t(k)*82389u);
            V e=src[k]*norm;
            if(x+1<w&&y+1<h&&film.object[k+1]==id&&film.object[k+w]==id&&film.object[k+w+1]==id)
                e=(src[k]+src[k+1]+src[k+w]+src[k+w+1])*(norm*.25f);
            for(int j=0;j<n;j++){
                float t=.5f*((j+phase)/n-.5f);
                int x0=int(x*.5f+.5f+m.dx*t),y0=int(y*.5f+.5f+m.dy*t);
                if(unsigned(x0)>=unsigned(W)||unsigned(y0)>=unsigned(H))continue;
                int b=2*y0*w+2*x0;
                if(film.depth[b]+6<z||film.object[b]==id)continue;
                over[y0*W+x0]+={e,norm};
            }
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float u=std::clamp((x-.5f)*.5f,0.f,W-1.001f),v=std::clamp((y-.5f)*.5f,0.f,H-1.001f);
            int i=int(v)*W+int(u);float a=u-int(u),b=v-int(v);
            float z=mix(mix(over[i].weight,over[i+1].weight,a),mix(over[i+W].weight,over[i+W+1].weight,a),b);
            if(z<.004f)continue;
            V L=mix(mix(over[i].energy,over[i+1].energy,a),mix(over[i+W].energy,over[i+W+1].energy,a),b);
            int k=y*w+x;dest[k]=mix(dest[k],L/z,std::min(.73f,z*.834f));
        }
    }
    film.image.a.swap(dest);
}
inline void defocus(Negative& f){
    // Scatter the defocused region onto two half-scale strips using
    // horizontal span differences. The iris closes to a rounded octagon.
    int w=f.w,h=f.h,W=(w+1)/2,H=(h+1)/2;
    auto& src=f.image.a;
    std::vector<Scatter> front(W*H),rear(W*H);
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        int k=2*y*w+2*x,rx=2*x+1<w,ry=2*y+1<h?w:0;
        float r=.5f*f.motion[k].blur;if(r<.222f)continue;
        r=std::max(.58f,r);
        V c=(src[k]+src[k+rx]+src[k+ry]+src[k+ry+rx])*.25f;
        float fx=float(x)/W-.5f,flat=.972f-.58f*fx*fx;
        float inv=1/std::max(1.f,3.126f*r*r*flat);
        Scatter value{c*inv,inv};
        auto& dst=f.motion[k].closer?front:rear;
        int n=int(r);
        for(int j=-n;j<=n;j++){
            int row=y+j;if(unsigned(row)>=unsigned(H))continue;
            float q=std::min(sqrtf(std::max(0.f,r*r-j*j)),1.374f*r-std::abs(j)*.999f);
            int d=int(q*flat+.15f),l=std::max(0,x-d),u=x+d+1;
            dst[row*W+l]+=value;if(u<W)dst[row*W+u]-=value;
        }
    }
    Layer a,b;Field coverage;a.allocate(W,H);b.allocate(W,H);coverage.allocate(W,H);
    for(int y=0;y<H;y++){
        Scatter near,far;
        for(int x=0;x<W;x++){
            int k=y*W+x;near+=front[k];far+=rear[k];
            V own=src[2*y*w+2*x];
            a.a[k]=far.weight>.003f?positive(far.energy/far.weight):own;
            b.a[k]=near.weight>.003f?positive(near.energy/near.weight):own;
            coverage.a[k]=sat(near.weight);
        }
    }
    for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++){
        float u=x*.5f-.25f,v=y*.5f-.25f,t=smooth(.50f,2.62f,f.motion[k].blur);
        V c=src[k];
        if(!f.motion[k].closer){
            if(t>0)c=mix(c,a.sample(u,v),t);
            float near=coverage.sample(u,v);
            if(near>.025f)c=mix(c,b.sample(u,v),smooth(.036f,.966f,near));
        }else if(t>0)c=mix(c,b.sample(u,v),t);
        src[k]=c;
    }
    // A sharp silhouette covers only part of a pixel, and the light
    // seen around it still comes from the far focal plane. Use that
    // defocused radiance rather than a raw pinhole sample of the room.
    for(const auto& e:f.silhouettes){
        int i=e.at;
        V far=a.sample((i%w)*.5f-.25f,(i/w)*.5f-.25f);
        src[i]=mix(src[i],mix(far,e.colour,e.coverage),e.mix);
    }
}
inline void lights(const Scene& s,Negative& f){
    int w=f.w,h=f.h;
    for(auto& b:s.glows){
        V p=f.cam.project(b.p);if(p.z<1||p.x<0||p.y<0||p.x>=w||p.y>=h)continue;
        float radius=b.radius*f.cam.focal/p.z;
        int x=bound(int(p.x),w-1),y=bound(int(p.y),h-1);
        float z=p.z-1.7f*b.radius-1;
        int k=y*w+x;
        auto open=[&](int i){return float(f.depth[i]>=z);};
        float visible=mix(mix(open(k),open(k+1),sat(p.x-x)),mix(open(k+w),open(k+w+1),sat(p.x-x)),sat(p.y-y));
        if(visible<=.002f)continue;
        float sigma=std::clamp(radius*.698f,.45f,w*.042f);
        float r=3.46f*sigma;
        V energy=b.radiance*(visible*std::min(1.f,sq(radius/sigma)*.67f));
        float inv=.5f/sq(sigma);
        for(int j=std::max(0,int(p.y-r));j<std::min(h,int(p.y+r+1));j++)for(int i=std::max(0,int(p.x-r));i<std::min(w,int(p.x+r+1));i++){
            float g=inv*(sq(i+.5f-p.x)+sq(j+.5f-p.y));
            if(g<=5.7f)f.image.a[j*w+i]+=energy*expf(-g);
        }
    }
}
// Print cool light on a warm base. Preserve a little toe density in
// the unlit stone and compress the glare from the high windows.
inline float record(float x){
    x=std::max(0.f,x-.00072f);
    return sqrtf(sat(x*(x+.0751f)/(x*(x+.515f)+.058f)));
}
inline V dyes(V c){
    c=maxV(V(),c);
    V value{record(c.x),record(c.y),record(c.z)};
    float l=lum(value);
    value=mix(V(l),value,1.052f);
    V shadow=V(.024f,.020f,.017f);
    return shadow+(V(.996f)-shadow)*value;
}
inline void print(const Scene& s,Negative& f,const Lens& lens){
    auto& image=f.image;Layer bank[6];bank[0].shrink(image);
    for(auto& a:bank[0].a){
        float m=peak(a);a*=(.048f+.952f*smooth(.11f,1.07f,m))/(1+.089f*m);
    }
    for(int j=0;j<6;j++){if(j)bank[j].shrink(bank[j-1]);bank[j].blur();}
    constexpr float gains[]={.013f,.012f,.012f,.011f,.008f,.005f};
    for(auto& p:bank[5].a)p*=gains[5];
    for(int j=4;j>=0;j--){
        auto& light=bank[j];auto& parent=bank[j+1];
        float rx=float(parent.w)/light.w,ry=float(parent.h)/light.h;
        for(int y=0,k=0;y<light.h;y++)for(int x=0;x<light.w;x++,k++)
            light.a[k]=light.a[k]*gains[j]+parent.sample((x+.5f)*rx-.5f,(y+.5f)*ry-.5f);
    }
    int w=s.w,h=s.h,W=s.outW,H=s.outH;float scale=float(w)/W;
    std::vector<unsigned char> out(size_t(W)*H*3);
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
        float a=(x+.5f)*scale,b=(y+.5f)*float(h)/H;
        float dx=a-.5f*w,dy=b-.5f*h,r=(dx*dx+dy*dy)/float(w*w);
        float u=a-.5f,v=b-.5f;
        V base;
        if(scale>1.004f){
            float span=.258f*scale;
            base=(image.sample(u-span,v-span)+image.sample(u+span,v-span)+image.sample(u-span,v+span)+image.sample(u+span,v+span))*.25f;
        }else{
            base=image.sample(u,v);
            // Keep the fine pits of the charred crust inside
            // the frequency response of a glass lens and a contact print.
            if(w>=1200&&f.object[k]!=52){
                V low=image.sample(u-.61f,v)+image.sample(u+.61f,v)
                     +image.sample(u,v-.61f)+image.sample(u,v+.61f);
                base=base*.80f+low*.05f;
            }
        }
        auto& layer=bank[0];
        V halo=layer.sample((u+.5f)*layer.w/w-.5f,(v+.5f)*layer.h/h-.5f);
        V value=(base+halo*V(1.17f,.93f,.88f)*(f.object[k]==52?.24f:1.f))*((1-.79f*r)*lens.exposure);
        V c=dyes(value);
        float dither=rnd(uint32_t(k)*4031u+523u);
        for(int i=0;i<3;i++)out[k*3+i]=static_cast<unsigned char>(std::clamp(int(c[i]*255+dither),0,255));
    }
    fwrite(out.data(),1,out.size(),stdout);
}
}
