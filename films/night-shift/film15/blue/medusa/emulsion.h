#pragma once
#include "animal.h"
#include "../suspension.h"

namespace blue::glass {
// The bell often puts a dozen translucent layers between our eye and the
// opposite rim. Keep the crossings in ray order, including those belonging
// to one animal. All radiance below is premultiplied by surface coverage.
struct Coat {
    V rgb;
    float a;
    Coat(V p=0,float opacity=0):rgb(p),a(opacity){}
    Coat operator+(Coat b)const{return {rgb+b.rgb,a+b.a};}
    Coat operator-(Coat b)const{return {rgb-b.rgb,a-b.a};}
    Coat operator*(float v)const{return {rgb*v,a*v};}
    void on(Coat b){rgb+=b.rgb*(1-a);a+=b.a*(1-a);}
};
struct Fragment {
    Coat dye;
    float z;
    int next;
    float dx,dy,mx,my;
};
struct Vertex {
    V p;
    Coat dye;
    float dx=0,dy=0,mx=0,my=0;
};
struct Emulsion {
    const Stage& g;
    const Camera& c;
    Frame& im;
    V base;
    Drift shutter;
    Image<int> first;
    vector<Fragment> layers;
    Emulsion(Frame& f,const Stage& g,V origin):g(g),c(g.cam),im(f),base(origin-c.p),shutter(g),first(g.w,g.h){
        std::fill(first.a.begin(),first.a.end(),-1);
        float r=c.F*radius/dot(base,c.f);
        layers.reserve(size_t(44621+r*r*13.2f));
    }
    V project(V point)const{
        V p=point+base;
        float z=dot(p,c.f),scale=c.F/max(z,.00015f);
        return {c.cx+scale*dot(p,c.r),c.cy-scale*dot(p,c.u),z};
    }
    V shift(V point,V velocity)const{
        return shutter.velocity(point+base+c.p,velocity)*.739f;
    }
    Vertex sample(V pos,V scatter,float alpha,V velocity)const{
        V d=shift(pos,velocity);
        return {project(pos),Coat(scatter,alpha),0,0,d.x,d.y};
    }
    void put(int k,float z,Coat dye,float dx=0,float dy=0,float mx=0,float my=0){
        if(z<.013f||z>=im.z[k])return;
        int at=int(layers.size());
        layers.push_back({dye,z,-1,dx,dy,mx,my});
        int* paper=&first[k];
        while(*paper>=0 && layers[*paper].z<z)paper=&layers[*paper].next;
        layers[at].next=*paper;*paper=at;
    }
    static float det(V a,V b){return a.x*b.y-b.x*a.y;}
    void triangle(const Vertex& a,const Vertex& b,const Vertex& d){
        V db=b.p-a.p,dd=d.p-a.p;
        float area=det(db,dd);
        if(abs(area)<1e-6f)return;
        int i0=max(0,int(ceilf(min({a.p.x,b.p.x,d.p.x})-.5f)));
        int j0=max(0,int(ceilf(min({a.p.y,b.p.y,d.p.y})-.5f)));
        int i1=min(g.w-1,int(floorf(max({a.p.x,b.p.x,d.p.x})-.5f)));
        int j1=min(g.h-1,int(floorf(max({a.p.y,b.p.y,d.p.y})-.5f)));
        if(i0>i1||j0>j1)return;
        float inverse=1/area;
        float xU=dd.y*inverse,xV=-db.y*inverse;
        Coat da=b.dye-a.dye,dirty=d.dye-a.dye;
        for(int j=j0;j<=j1;j++){
            V r=V(i0+.5f,j+.5f,0)-a.p;
            float u=det(r,dd)*inverse,v=det(db,r)*inverse;
            for(int i=i0;i<=i1;i++,u+=xU,v+=xV){
                if(u<0||v<0||u+v>=1)continue;
                float z=a.p.z+db.z*u+dd.z*v;
                float x=a.dx+(b.dx-a.dx)*u+(d.dx-a.dx)*v;
                float y=a.dy+(b.dy-a.dy)*u+(d.dy-a.dy)*v;
                float mx=a.mx+(b.mx-a.mx)*u+(d.mx-a.mx)*v;
                float my=a.my+(b.my-a.my)*u+(d.my-a.my)*v;
                put(j*g.w+i,z,a.dye+da*u+dirty*v,x,y,mx,my);
            }
        }
    }
    template<class F> void patch(int nx,int ny,F sample){
        vector<Vertex> edge(nx+1),next(nx+1);
        for(int j=0;j<=ny;j++){
            for(int i=0;i<=nx;i++){
                next[i]=sample(i/float(nx),j/float(ny));
                if(i&&j){
                    triangle(edge[i-1],edge[i],next[i]);
                    triangle(edge[i-1],next[i],next[i-1]);
                }
            }
            edge.swap(next);
        }
    }
    // A tapered cylinder with analytic subpixel coverage. A soft cutoff
    // at both ends makes the exposures of two neighbour knots add to one.
    void thread(const Vertex& a,const Vertex& b,float r0,float r1){
        if(min(a.p.z,b.p.z)<.014f)return;
        V d=b.p-a.p;
        float mag=sqrtf(d.x*d.x+d.y*d.y);
        if(mag<.002f)return;
        float rr0=c.F*r0/a.p.z,rr1=c.F*r1/b.p.z;
        float ext=max(rr0,rr1)+.918f;
        int i0=max(0,int(floorf(min(a.p.x,b.p.x)-ext)));
        int j0=max(0,int(floorf(min(a.p.y,b.p.y)-ext)));
        int i1=min(g.w-1,int(floorf(max(a.p.x,b.p.x)+ext)));
        int j1=min(g.h-1,int(floorf(max(a.p.y,b.p.y)+ext)));
        if(i0>i1||j0>j1)return;
        V e=d/mag;
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float x=i+.5f-a.p.x,y=j+.5f-a.p.y;
            float u=e.x*x+e.y*y;
            float along=min(u+.5f,mag)-max(u-.5f,0.f);
            if(along<=0)continue;
            float l=sat(u/mag),w=mix(rr0,rr1,l);
            float dist=x*e.y-y*e.x;
            float amount=sat(min(2*w,w+.598f-abs(dist)));
            if(amount<=0)continue;
            float rim=(dist+.26f*w)/(w+.476f);
            float pinch=.603f+.587f*gaussian(rim*1.673f)+.29f*gaussian((rim+.633f)*4);
            Coat color=mix(a.dye,b.dye,l);
            color.rgb*=pinch;
            put(i+j*g.w,mix(a.p.z,b.p.z,l),color*(amount*along),0,0,mix(a.mx,b.mx,l),mix(a.my,b.my,l));
        }
    }
    // A minute spheroid under the two off-axis lamps of the sub.
    void sphere(V p,float r,V dye,float opacity,float lustre,V velocity){
        V motion=shift(p,velocity);
        V pt=project(p);
        if(pt.z<.014f)return;
        float width=c.F*r/pt.z;
        float aw=width+.66f;
        float sub=sat(3.141593f*width*width);
        int i0=max(0,int(floorf(pt.x-aw))),i1=min(g.w-1,int(floorf(pt.x+aw)));
        int j0=max(0,int(floorf(pt.y-aw))),j1=min(g.h-1,int(floorf(pt.y+aw)));
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float x=i+.5f-pt.x,y=j+.5f-pt.y;
            float d2=x*x+y*y;
            if(d2>aw*aw)continue;
            float a=ss(width+.655f,width-.654f,sqrtf(d2))*sub;
            float den=1/max(.631f,width);
            float h=sqrtf(max(0.f,1-d2*den*den));
            float glint=gaussian(4.52f*sqrtf(sq(x*den-.361f)+sq(y*den+.417f)));
            float cloud=.41f+.54f*h+.54f*q4(1-h);
            V p=dye*cloud+V(.756f,.912f,1)*((.741f*glint+.067f*q4(1-h))*lustre);
            put(i+j*g.w,pt.z-h*r,Coat(p,opacity)*a,0,0,motion.x,motion.y);
        }
    }
    // The near lip, eight canals and far lip seen at the same pixel can
    // differ by several millimetres in depth. Give each its own pupil.
    // Splitting between adjacent focus ranges keeps this continuous when
    // the lens turns from the medusa to the descending fluke and back.
    struct Band {
        Coat exposure;
        V moment;
        float energy=0;
        void add(Coat incoming,float factor,V offset,float power){
            exposure=exposure+incoming*factor;
            moment+=offset*(factor*power);energy+=factor*power;
        }
    };
    struct Film {
        Band bands[7];
        float scale,focus;
        Film(const Camera& c):scale(.5f*c.iris*c.F),focus(1.f/c.focus){}
        void add(const Fragment& e,float factor){
            float signedRadius=scale*(1.f/e.z-focus);
            float r=abs(signedRadius);
            float lane=r<1.f?r:r<3.f?.5f+.5f*r:std::min(3.f,1.4f+.2f*r);
            int i=int(lane);int direction=signedRadius>=0?1:-1;
            V moment(e.mx,e.my,signedRadius);
            float contrast=abs(luma(e.dye.rgb))+.051f*e.dye.a;
            int k=3+direction*i;
            float u=lane-i;
            bands[k].add(e.dye,(1-u)*factor,moment,contrast);
            if(u>0)bands[k+direction].add(e.dye,u*factor,moment,contrast);
        }
    };
    void bend(Film& film,int i,int j,const Fragment& shell,float remainder)const{
        float x=clip(i+shell.dx,0,g.w-1.001f),y=clip(j+shell.dy,0,g.h-1.001f);
        int p=int(x),q=int(y);float u=x-p,v=y-q;
        int k=p+q*g.w;
        const float cutoff=shell.z+.000082f;
        V delta;
        auto transmit=[&](int at,float factor){
            float transmission=1;
            for(int ix=first[at];ix>=0&&transmission>.003f;ix=layers[ix].next){
                const auto& e=layers[ix];if(e.z<=cutoff)continue;
                float cover=ss(0,.000115f,e.z-cutoff);
                film.add(e,remainder*factor*transmission*cover);
                transmission*=1-e.dye.a*cover;
            }
            delta+=(im.color[at]-im.color(i,j))*(factor*transmission);
        };
        transmit(k,(1-u)*(1-v));transmit(k+1,u*(1-v));
        transmit(k+g.w,(1-u)*v);transmit(k+g.w+1,u*v);
        Fragment background=shell;
        background.dye=Coat(delta,0);
        film.add(background,remainder);
    }
    struct Stops {
        static constexpr int K=60;
        V box[K+1][K];
        Stops(){
            // Stratify time and aperture independently. Search the small
            // set of coprime strides for a pupil whose radius and centroid
            // stay steady as the virtual shutter passes over the exposure.
            for(int n=1;n<=K;n++){
                V mean;
                for(int j=0;j<n;j++){
                    float a=2.3999632f*j,r=sqrtf((j+.51f)/n);
                    box[n][j]=V(r*cosf(a),r*sinf(a),0);
                    mean+=box[n][j];
                }
                mean=mean/n;
                for(int j=0;j<n;j++)box[n][j]-=mean;
                int stride=1,shift=0;float score=FAR;
                for(int a=1;a<=n;a++){
                    int u=a,v=n;while(v){int q=u%v;u=v;v=q;}
                    if(u!=1)continue;
                    for(int b=0;b<n;b++){
                        V tilt;
                        for(int j=0;j<n;j++){
                            V x=box[n][j];x.z=len2(x)-.5f;
                            tilt+=x*(((a*j+b)%n+.5f)/n-.5f);
                        }
                        float q=len2(tilt);
                        if(q<score){score=q;stride=a;shift=b;}
                    }
                }
                for(int j=0;j<n;j++)box[n][j].z=((stride*j+shift)%n+.5f)/n-.5f;
            }
        }
    };
    void expose(){
        static const Stops stop;
        Image<Coat> print(g.w,g.h);
        for(int j=0;j<g.h;j++)for(int i=0;i<g.w;i++){
            int k=i+j*g.w;
            if(first[k]<0)continue;
            Film film(c);
            float transmission=1;
            for(int ix=first[k];ix>=0&&transmission>.003f;ix=layers[ix].next){
                const auto& e=layers[ix];
                film.add(e,transmission);transmission*=1-e.dye.a;
                if(abs(e.dx)+abs(e.dy)>.075f){
                    bend(film,i,j,e,transmission);
                    break;
                }
            }
            for(const auto& visible:film.bands){
                if(visible.energy<.000001f)continue;
                V offset=visible.moment/visible.energy;
                float blur=min(11.6f,abs(offset.z));offset.z=0;
                float movement=len(offset);
                if(movement>18.f){offset*=18.f/movement;movement=18.f;}
                float spread=sqrtf(.108f+blur*blur);
                int n=min(Stops::K,5+int(1.341f*movement+spread*(2.719f+.743f*spread)));
                Coat sample=visible.exposure*(1.f/n);
                for(int u=0;u<n;u++){
                    V d=stop.box[n][u];
                    float x=i+spread*d.x+offset.x*d.z,y=j+spread*d.y+offset.y*d.z;
                    int a=int(floorf(x)),b=int(floorf(y));
                    if(a<0||b<0||a+1>=g.w||b+1>=g.h)continue;
                    float h=x-a,v=y-b;int p=b*g.w+a;
                    auto fill=[&](int where,float amount){print[where]=print[where]+sample*amount;};
                    fill(p,(1-h)*(1-v));fill(p+1,h*(1-v));
                    fill(p+g.w,(1-h)*v);fill(p+g.w+1,h*v);
                }
            }
        }
        for(int i=0;i<g.w*g.h;i++){
            auto& e=print[i];if(e.a<=0)continue;
            im.color[i]=im.color[i]*(1-sat(e.a))+e.rgb/max(1.f,e.a);
        }
        if(getenv("BLUE_GLASS"))fprintf(stderr,"bell %zu layers  focus %.3f\n",layers.size(),c.focus);
    }
};
}
