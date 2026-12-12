#pragma once
#include "tissue.h"
namespace gill {
// A continuous signed circle of confusion for a finite pupil. Horizontal
// strip integrals of the projected iris are deposited as differences. Large
// highlights use the same optical kernel on progressively coarser grids.
struct RGBA{
    float r=0,g=0,b=0,w=0;
    RGBA()=default;
    RGBA(V a,float alpha):r(a.x),g(a.y),b(a.z),w(alpha){}
    V colour()const{return V(r,g,b);}
    RGBA operator+(RGBA q)const{return {{r+q.r,g+q.g,b+q.b},w+q.w};}
    RGBA operator-(RGBA q)const{return {{r-q.r,g-q.g,b-q.b},w-q.w};}
    RGBA operator*(float v)const{return {{r*v,g*v,b*v},w*v};}
    RGBA& operator+=(RGBA v){return *this=*this+v;}
    RGBA& operator-=(RGBA v){return *this=*this-v;}
};
struct Plane{
    int w,h,stride,step;float ratio;
    vector<RGBA> delta;
    Plane(int W,int H,int scale):w((W+scale-1)/scale),h((H+scale-1)/scale),stride(w+3),step(scale),ratio(1.f/scale),delta((w+3)*h){}
    void pixel(int x,int y,RGBA q){
        RGBA* p=&delta[y*stride+x];p[0]+=q;p[1]-=q;
    }
    void disc(float x,float y,float rad,RGBA q){
        x*=ratio;y*=ratio;rad*=ratio;
        float r2=rad*rad;
        q=q*(ratio*ratio/(PI*r2+.124f));
        int a=max(0,(int)floorf(y-rad)),b=min(h-1,(int)floorf(y+rad));
        for(int j=a;j<=b;j++){
            float low=max(-rad,j-y),hi=min(rad,j+1.f-y);
            float r=sqrtf(max(.00001f,r2-sq(.5f*(low+hi))));
            float lo=max(0.f,x-r),up=min(float(w),x+r);
            int l=int(lo),h=int(up);float fr=lo-l,ft=up-h;
            RGBA f=q*(hi-low);
            RGBA* line=&delta[j*stride];
            line[l]+=f*(1-fr);line[l+1]+=f*fr;
            line[h]-=f*(1-ft);line[h+1]-=f*ft;
        }
    }
    void settle(){
        for(int j=0;j<h;j++){RGBA sum;for(int i=0;i<w;++i){auto& a=delta[i+j*stride];sum+=a;a=sum;}}
    }
    RGBA sample(int i,int j)const{
        if(step==1)return delta[j*stride+i];
        float x=max(0.f,(i+.5f)*ratio-.5f),y=max(0.f,(j+.5f)*ratio-.5f);
        int a=int(x),b=int(y);float fx=x-a,fy=y-b;int right=min(a+1,w-1),bot=min(b+1,h-1);
        return mix(mix(delta[b*stride+a],delta[b*stride+right],fx),mix(delta[bot*stride+a],delta[bot*stride+right],fx),fy);
    }
};
struct Field{
    Plane raw,med,wide,full;
    Field(int w,int h):raw(w,h,1),med(w,h,3),wide(w,h,9),full(w,h,22){}
    void emit(int i,int j,float radius,V rgb,float alpha){
        if(alpha<.0005f)return;
        RGBA colour(rgb*alpha,alpha);
        if(radius<.57f){raw.pixel(i,j,colour);return;}
        float x=i+.5f,y=j+.5f;
        if(radius<.96f){
            float t=ss(.57f,.96f,radius);
            raw.pixel(i,j,colour*(1-t));
            raw.disc(x,y,.96f,colour*t);
        }else if(radius<4)raw.disc(x,y,radius,colour);
        else if(radius<6){
            float r=ss(4,6,radius);
            raw.disc(x,y,radius,colour*(1-r));med.disc(x,y,radius,colour*r);
        }else if(radius<12.f)med.disc(x,y,radius,colour);
        else if(radius<17.f){
            float r=ss(12,17,radius);
            med.disc(x,y,radius,colour*(1-r));wide.disc(x,y,radius,colour*r);
        }else if(radius<34)wide.disc(x,y,radius,colour);
        else if(radius<45){
            float r=ss(34,45,radius);
            wide.disc(x,y,radius,colour*(1-r));full.disc(x,y,radius,colour*r);
        }else full.disc(x,y,radius,colour);
    }
    void settle(){raw.settle();med.settle();wide.settle();full.settle();}
    RGBA sample(int i,int j)const{return raw.sample(i,j)+med.sample(i,j)+wide.sample(i,j)+full.sample(i,j);}
};
struct Lens{
    Glass& g;Exposure e;int w,h;
    vector<V> photo;
    bool pinhole=false;
    Lens(Glass& glass):g(glass),e(glass),w(g.q.w),h(g.q.h),photo(w*h){
        pinhole=getenv("GILL_PINHOLE")!=nullptr;
    }
    void expose(){
        Field base(w,h),middle(w,h),fore(w,h);
        auto& c=g.c;
        float cap=std::max(24.f,.064f*w);
        struct Sample{Hit h;Flux flux;int row=-1;};
        vector<std::array<Sample,5>> cache((w+3)/4);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            int k=j*w+i;
            V ray=c.ray(i+.5f,j+.5f),eye=-unit(ray),voidCol=e.voidColour(ray);
            // Pupil integration has already set the resolving power in a
            // defocused layer. Reuse smooth radiance there across a few
            // adjacent photosites, preserving exact depth and coverage.
            auto light=[&](const Hit& h,float blur,int layer){
                if(pinhole||fabsf(blur)<5.4f||h.alpha()<.999f)return e.lit(h,ray,eye);
                Sample& t=cache[i>>2][layer];
                if(t.row==(j>>2)&&t.h.id==h.id&&t.h.alpha()>.999f&&fabsf(h.z-t.h.z)<.028f*h.z&&dot(unpack(t.h.n),unpack(h.n))>.968f)return t.flux;
                t.row=j>>2;t.h=h;t.flux=e.lit(h,ray,eye);return t.flux;
            };

            auto [a,b]=g.hits[k];Hit bed=g.bed[k];
            if(a.z>=bed.z){a=bed;b=Hit();}
            else if(b.z>=bed.z)b=bed;
            bool back=b.id&&b.z<infinity;
            if(!a.id){base.emit(i,j,cap,voidCol,1);photo[k]=voidCol;continue;}
            float c0=clip(c.blur(a.z),-cap,cap),r=fabsf(c0);
            float c1=back?clip(c.blur(b.z),-cap,cap):-cap;
            Flux top=light(a,c0,0);
            V below=voidCol;
            if(back&&(c0>-3.1f||top.pass.x+top.pass.y+top.pass.z>.031f)){
                auto mid=light(b,c1,1);
                if(b.z<bed.z&&(mid.pass.x+mid.pass.y+mid.pass.z)>.224f){
                    Hit next=g.inner[k].z<bed.z?g.inner[k]:bed;
                    if(next.id){
                        auto third=light(next,c.blur(next.z),2);
                        if(next.z<bed.z&&luminance(third.pass*mid.pass)>.047f){
                            Hit last=(!g.underneath.empty()&&g.underneath[k].z<bed.z)?g.underneath[k]:bed;
                            if(last.id){
                                auto fourth=light(last,c.blur(last.z),3);
                                if(last.z<bed.z&&bed.id&&luminance(fourth.pass)>.131f)
                                    below=light(bed,c.blur(bed.z),4).through(voidCol);
                                below=fourth.through(below);
                            }
                        }
                        below=third.through(below);
                    }
                }
                below=mid.through(below);
            }
            V own=top.through(below);
            photo[k]=own;
            if(pinhole)continue;
            // At an interface the transmitted light belongs to the lens
            // plane of the deeper surface. Blurring it with the membrane that
            // transmits it would make the distant garden appear engraved on
            // the transparent lobes. Merge only genuinely coincident planes.
            float nearGate=ss(.64f,2.46f,c0),sharpGate=ss(-3.08f,-.68f,c0);
            if(sharpGate<.0001f){base.emit(i,j,r,own,1);continue;}
            float distinct=ss(.13f,1.51f,c0-c1);
            float trans=sat(luminance(top.pass));
            float alpha=max(.00001f,1-trans*distinct);
            V lit=(own-top.pass*(distinct)*below)/alpha;
            float residual=1-nearGate;
            // The transmitted colour may be strongly biased by haemoglobin.
            // Keep this spectral bias when the background leaves the focal
            // plane. The scalar coverage is just the transmitted luminance.
            V support=trans>.0001f?below*(top.pass/trans):below;
            float rb=mix(r,fabsf(c1),distinct);
            if(nearGate>.0001f){
                fore.emit(i,j,r,lit,alpha*nearGate);
                // These are two samples of one aperture. Account for the
                // unoccluded share of the nearer image before depositing the
                // remainder, so the surface does not become a little clearer
                // merely because it crossed the threshold of the focus bin.
                float f=1-nearGate*alpha;
                float main=f>.0001f?residual*alpha/f:0;
                float second=1-main;
                if(main>.0001f)middle.emit(i,j,r,lit,main);
                if(second>.0001f){
                    float innerGate=ss(-3.08f,-.68f,c1);
                    if(innerGate>.0001f)middle.emit(i,j,rb,support,innerGate*second);
                    if(innerGate<.9999f)base.emit(i,j,rb,support,second*(1-innerGate));
                }
            }else{
                float cover=alpha*sharpGate;
                if(cover>.0001f)middle.emit(i,j,r,lit,cover);
                float through=1-cover;
                if(through>.0001f){
                    float ownWeight=(1-sharpGate)/through;
                    if(ownWeight>.0001f)base.emit(i,j,r,own,ownWeight);
                    if(ownWeight<.9999f)base.emit(i,j,rb,support,1-ownWeight);
                }
            }
        }
        if(pinhole)return;
        base.settle();middle.settle();fore.settle();
        for(int j=0;j<h;++j)for(int i=0;i<w;++i){
            RGBA bg=base.sample(i,j),fg=fore.sample(i,j),mid=middle.sample(i,j);
            V sharp=mid.w>.0002f?mid.colour()/mid.w:photo[j*w+i];
            V behind=bg.w>.0002f?bg.colour()/bg.w:sharp;
            V near=fg.w>.0002f?fg.colour()/fg.w:behind;
            float a=sat(fg.w*1.019f),b=sat(mid.w*1.015f);
            if(bg.w<.0002f&&mid.w<.0002f)behind=near;
            V back=mix(behind,sharp,b);
            photo[j*w+i]=maxV(V(0),mix(back,near,a));
        }
    }
    static float encode(float v){
        v=max(0.f,v);
        float shoulder=.485f;
        if(v>shoulder){float x=v-shoulder;v=shoulder+x/(1+x/(1-shoulder));}
        return sat(sqrtf(v));
    }
    // A modest point-spread function at the port glass. The fine pass
    // preserves detail in an eye or hair but softens single-sensel facets.
    // The second, broad lobe carries only scattered light from the lamps.
    void output(){
        vector<uint8_t> bytes(w*h*3);
        int tile=8,tw=(w+tile-1)/tile,th=(h+tile-1)/tile;
        vector<V> lift(tw*th),work(tw*th);
        for(int j=0;j<h;++j)for(int i=0;i<w;++i){
            V v=photo[i+j*w];float s=luminance(v);
            float m=max(0.f,s-.163f)/(.001f+s);
            lift[i/tile+(j/tile)*tw]+=v*(m*(1.f/64.f));
        }
        auto spread=[&](int i,int j,int dx,int dy){
            V sum;float weight=0;
            for(int k=-4;k<=4;++k){
                int x=std::clamp(i+dx*k,0,tw-1),y=std::clamp(j+dy*k,0,th-1);
                float q=1.f/(1+.386f*k*k);
                sum+=lift[y*tw+x]*q;weight+=q;
            }return sum/weight;
        };
        for(int j=0;j<th;j++)for(int i=0;i<tw;i++)work[j*tw+i]=spread(i,j,1,0);
        lift.swap(work);
        for(int j=0;j<th;j++)for(int i=0;i<tw;i++)work[j*tw+i]=spread(i,j,0,1);
        for(int j=0;j<h;++j)for(int i=0;i<w;++i){
            int k=j*w+i;
            float x=(i+.5f)/w-.5f,y=(j+.5f)/h-.5f;
            V centre=photo[k];
            V l=photo[k-(i>0)],r=photo[k+(i<w-1)],u=photo[k-w*(j>0)],d=photo[k+w*(j<h-1)];
            float edge=(sq(x)+.73f*sq(y));
            V value=centre+(l+r+u+d-centre*4.f)*.071f;
            V radial=(r-l)*x+(d-u)*y;
            value+=radial*V(.292f,0,-.394f)*edge;
            float a=max(0.f,(i+.5f)*.125f-.5f),b=max(0.f,(j+.5f)*.125f-.5f);
            int x0=int(a),y0=int(b),x1=min(tw-1,x0+1),y1=min(th-1,y0+1);
            V broad=mix(mix(work[y0*tw+x0],work[y0*tw+x1],a-x0),mix(work[y1*tw+x0],work[y1*tw+x1],a-x0),b-y0);
            V v=(value*.986f+broad*V(.046f,.039f,.043f))*(1-.552f*edge);
            float dither=rand01(k*116827u)-.5f;
            bytes[3*k]=uint8_t(encode(v.x)*255+.5f+dither);
            bytes[3*k+1]=uint8_t(encode(v.y)*255+.5f+dither);
            bytes[3*k+2]=uint8_t(encode(v.z)*255+.5f+dither);
        }
        if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())std::exit(3);
    }
};
} // gill
