#pragma once
#include "aqueous.h"
namespace vigil {

struct Port {
    const Casting& body;
    const Exposure& e;
    const Camera& cam;
    int w,h;
    Port(const Casting& body):body(body),e(body.e),cam(e.cam),w(body.w),h(body.h){}
    inline float coc(float d)const{
        return cam.f*cam.aperture*abs(1/d-1/cam.focus);
    }
    Grid<V> shutter(const Grid<V>&raw)const{
        Grid<V> image(w,h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            const auto& k=body.image(i,j);
            // The opening iris and the skin pass one another. Approximate a
            // half-frame exposure by integrating along the projected motion.
            float a=k.mx,b=k.my,d2=a*a+b*b;
            if(d2<.131f){image(i,j)=raw(i,j);continue;}
            float speed=sqrtf(d2);
            float width=min(.489f,10.3f/max(.1f,speed));
            int count=std::clamp(int(.67f*speed+.93f),1,8);
            float ww=1.f;
            V sum=raw(i,j);
            for(int m=1;m<=count;m++){
                float q=m/(count+.46f),u=width*q,weight=1.027f-.162f*sq(q);
                sum+=(raw.get(i+a*u,j+b*u)+raw.get(i-a*u,j-b*u))*weight;
                ww+=2*weight;
            }
            image(i,j)=sum/ww;
        }
        return image;
    }
    static Grid<V> reduce(const Grid<V>&src){
        Grid<V> dst((src.w+1)/2,(src.h+1)/2);
        for(int y=0;y<dst.h;y++)for(int x=0;x<dst.w;x++)
            dst(x,y)=(src.edge(2*x,2*y)+src.edge(2*x+1,2*y)+src.edge(2*x,2*y+1)+src.edge(2*x+1,2*y+1))*.25f;
        return dst;
    }
    Grid<V> photograph(const Grid<V>&src)const{
        Grid<V> out(w,h);
        auto b=reduce(src);auto c=reduce(b);auto d=reduce(c);
        // Three concentric rings from equal areas of the lens. A bounded
        // prefilter avoids repeated images of a single sharp reflection.
        auto disc=[](const Grid<V>& pic,float x,float y,float r){
            V center=pic.get(x,y);
            V middle=pic.get(x+r*.504f,y+r*.258f)+pic.get(x-r*.258f,y+r*.504f)
                    +pic.get(x-r*.504f,y-r*.258f)+pic.get(x+r*.258f,y-r*.504f);
            V far=pic.get(x+.869f*r,y)+pic.get(x-.869f*r,y)+pic.get(x,y+.869f*r)+pic.get(x,y-.869f*r)
                 +pic.get(x+.619f*r,y+.619f*r)+pic.get(x-.619f*r,y+.619f*r)
                 +pic.get(x+.619f*r,y-.619f*r)+pic.get(x-.619f*r,y-.619f*r);
            return center*.132f+middle*.103f+far*.057f;
        };
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            auto& k=body.image(i,j);
            float u=(i+.5f-w*.5f)/w,v=(j+.5f-h*.5f)/w;
            float rr=u*u+v*v;
            // A small residual spherical aberration through the dome.
            float sx=i-u*rr*(.00369f*w),sy=j-v*rr*(.00369f*w);
            float blur=coc(k.z);
            V a;
            if(blur<1.42f){
                float r=.325f+.178f*rr+.483f*blur;
                V x1=src.get(sx+r,sy),x2=src.get(sx-r,sy);
                V y1=src.get(sx,sy+r),y2=src.get(sx,sy-r);
                V base=src.get(sx,sy);
                V deriv=(x1-x2)*u+(y1-y2)*v;
                float wd=.437f+.267f*cap(blur*.722f);
                a=lerp(base,(x1+x2+y1+y2)*.25f,wd);
                a.x+=.078f*deriv.x;a.z-=.079f*deriv.z;
            }else if(blur<2.95f){
                a=disc(src,sx,sy,blur*.89f);
            }else if(blur<6.33f){
                a=disc(b,(sx-.5f)*.5f,(sy-.5f)*.5f,blur*.448f);
            }else if(blur<12.1f){
                a=disc(c,(sx-1.5f)*.25f,(sy-1.5f)*.25f,blur*.221f);
            }else{
                a=disc(d,(sx-3.5f)*.125f,(sy-3.5f)*.125f,blur*.11f);
            }
            V near=c.get((sx-1.5f)*.25f,(sy-1.5f)*.25f);
            V wide=d.get((sx-3.5f)*.125f,(sy-3.5f)*.125f);
            out(i,j)=a*.957f+near*.028f+wide*.015f+wide*(step(.087f,.613f,lum(wide))*.052f);
        }
        return out;
    }

    // A moving frustum in the thin volume between the eye and the housing.
    // A soft disc here is a particle that is too close to the glass to focus.
    void drift(Grid<V>& image,const Caustics& sea)const{
        float fall=step(7.38f,10.63f,e.t);
        auto deposit=[&](V p,V old,float rad,float albedo,float shape,float phase,bool air){
            V a=cam.project(p);
            if(a.z<29.f||a.z>cam.focus+175.f)return;
            float radius=cam.f*rad/a.z;
            float aperture=coc(a.z);
            float width=sqrtf(.263f+radius*radius+aperture*aperture);
            if(width>w*.083f)return;
            V b=e.early.project(old);
            float mx=a.x-b.x,my=a.y-b.y;
            float sm=sqrtf(mx*mx+my*my);
            float limit=2.07f*width+.53f*sm+1.71f;
            if(a.x<-limit||a.x>w+limit||a.y<-limit||a.y>h+limit)return;
            int qx=std::clamp(int(a.x),0,w-1),qy=std::clamp(int(a.y),0,h-1);
            if(body.image(qx,qy).z<a.z)return;
            float thick=cap(sq(radius/width))*(1.f/(1+.49f*sm/width));
            float flux=sea.light(p);
            float strength=albedo*thick*(.094f+min(2.6f,flux)*.757f);
            float brightness=step(.007f,.051f,strength);
            if(strength<.000147f)return;
            int l=max(0,int(a.x-limit)),r=min(w-1,int(a.x+limit));
            int top=max(0,int(a.y-limit)),bottom=min(h-1,int(a.y+limit));
            V tint=lerp(V(.597f,.822f,.94f),V(.98f,.973f,.824f),shape);
            float near=step(.92f,.16f,aperture/max(.38f,radius));
            V centre=image(qx,qy);
            float th=phase+e.t*1.21f,ux=cosf(th),uy=sinf(th);
            for(int j=top;j<=bottom;j++)for(int i=l;i<=r;i++){
                float dx=i+.5f-a.x,dy=j+.5f-a.y;
                float along=cap((dx*mx+dy*my)/max(.01f,sm*sm),-.437f,.437f);
                float x=(dx-mx*along)/width,y=(dy-my*along)/width;
                float d=x*x+y*y;
                if(d>3.94f||body.image(i,j).z<a.z)continue;
                V& col=image(i,j);
                float lens=step(1.51f,.65f,d)*(.73f+.34f*bell((d-.844f)/.34f));
                if(air){
                    float edge=bell((d-.696f)/.331f);
                    float glint=bell((x-.29f)/.215f)*bell((y+.52f)/.193f);
                    float low=bell((d-.47f)/.179f)*step(.05f,.72f,y);
                    float film=step(1.13f,.573f,d);
                    col=lerp(col,centre*.68f,near*film*.571f*thick);
                    float rim=near*(edge*.288f+glint*3.63f+low*.93f);
                    col+=tint*((rim+(.102f-.056f*near)*lens)*strength);
                }else{
                    float f=ux*x+uy*y,g=uy*x-ux*y;
                    float flake=expf(-1.53f*f*f-(1.74f+3.f*shape)*g*g);
                    col+=tint*(strength*lerp(lens*.553f,flake,near)*(.79f+.21f*brightness));
                    col=lerp(col,tint*.016f,.077f*near*thick*flake);
                }
            }
        };
        Dice r(6823771);
        for(int i=0;i<1450;i++){
            V p(r(-291.f,246.f),r(-244.f,195.f),r(43.f,535.f));
            float phase=r(-pi,pi),d=r(),w=r();
            float radius=.046f+.317f*eighth(d)+.072f*fourth(w);
            float glint=.35f+.65f*sq(sinf(e.t*(1.09f+2.86f*w)+phase));
            float albedo=(.038f+.79f*fourth(r()))*glint;
            auto place=[&](float t){
                float angle=phase+.991f*t+p.x*.003f;
                return p+V(t*(4.13f+5.1f*w)+5.89f*sinf(angle)+2.94f*sinf(1.73f*angle),
                    (-3.84f+6.23f*d)*t+6.43f*sinf(angle*1.27f+.91f)+28.9f*step(7.38f,10.63f,t),
                    6.4f*cosf(.8f*t+phase)-.772f*t);
            };
            deposit(place(e.t),place(e.t-1.f/48),radius,albedo,w,phase,false);
        }
        // A few slow flecks are caught in the thin, illuminated boundary
        // layer. Their motion separates from the whale when it starts to sink.
        auto fleck=[&](float x,float y,float z,float speed,float rise,float radius,float dry,float phase){
            auto path=[&](float t){
                float a=.773f*t+phase;
                return V(x+speed*t+4.15f*sinf(a)+.731f*sinf(2.86f*t+phase),
                    y+rise*t+2.61f*sinf(1.234f*a)+39.4f*step(7.35f,10.68f,t),
                    z+3.31f*cosf(.761f*t+phase)+1.1f*sinf(1.543f*t+phase));
            };
            float shimmer=.27f+.73f*sq(sinf(e.t*1.731f+phase));
            deposit(path(e.t),path(e.t-1.f/48),radius,dry*shimmer,.31f,phase,false);
        };
        fleck(-131.3f,28.1f,53.3f,13.4f,4.3f,.269f,.64f,.81f);
        fleck(-134.8f,26.3f,54.6f,13.4f,4.1f,.116f,.35f,.62f);
        fleck(41.2f,-86.1f,63.5f,11.3f,8.3f,.361f,.56f,2.63f);
        fleck(-135.f,-23.4f,47.6f,8.49f,-2.18f,.194f,.53f,-.613f);
        fleck(57.5f,-15.6f,72.7f,6.24f,8.1f,.458f,.74f,4.74f);
        fleck(-90.38f,80.4f,68.6f,10.23f,-6.14f,.34f,.79f,1.931f);
        fleck(-45.8f,-77.3f,52.2f,10.43f,3.63f,.173f,.58f,3.74f);
        fleck(-111.7f,-58.48f,57.4f,5.26f,6.86f,.231f,.694f,-1.62f);
        fleck(-87.5f,-44.81f,94.8f,6.1f,3.39f,.491f,.517f,2.07f);
        fleck(-64.11f,37.4f,111.2f,16.1f,-.72f,.588f,.588f,.421f);
        auto ascent=[&](float at,float x,float z,float radius,float speed,float phase){
            auto path=[&](float t){
                float u=t-at;
                return V(x+5.71f*u+1.73f*sinf(3.57f*u+phase),
                    u*speed+33.2f*step(7.4f,10.76f,t)+1.2f*sinf(2.84f*u+phase),
                    z+2.18f*u+1.31f*cosf(1.92f*u+phase));
            };
            deposit(path(e.t),path(e.t-1.f/48),radius,.83f,.139f,phase,true);
        };
        ascent(.81f,-105.4f,53.f,.516f,69.3f,.78f);
        ascent(.975f,-110.3f,55.6f,.204f,55.7f,1.18f);
        ascent(8.85f,63.7f,54.8f,.296f,55.1f,-.563f);
        // Remnants from the disturbed ceiling, ascending across opposite
        // edges. They do not come from the eye.
        for(int i=0;i<9;i++){
            float at=r(-.13f,10.66f);
            float x=(i%2?1:-1)*r(48.f,139.f);
            float phase=r(0,tau),z=r(51.4f,146.f),size=r(.16f,.626f);
            auto rise=[&](float t){
                float u=t-at;
                return V(x+4.18f*sinf(t*1.2f+phase)+6.1f*u,
                    u*(33.1f+48.4f*size)+2.2f*sin(phase+3.413f*t)+27.4f*fall,z+4.26f*cosf(t+phase)+2.11f*u);
            };
            deposit(rise(e.t),rise(e.t-1.f/48),size,.61f,.21f,phase,true);
        }
    }
};
} // namespace vigil
