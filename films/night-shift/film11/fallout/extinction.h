#pragma once
#include "current.h"
namespace pompeii { namespace fallout {

// Collect optical thickness from the particles in flight. This grid is
// only an optical instrument. It adds neither a cloud shape nor a force
// to the trajectories. Its coordinate frame rides the board.
struct Suspended {
    const Current& current;
    const Beat& cue;
    static constexpr int W=166,H=68,D=146,S=W*H,N=S*D;
    static constexpr float edge=.803f, inv=1.f/edge;
    static constexpr V bottom{-65.44f,-9.514f,-54.27f};
    struct E {
        float k,b,r,w;
        E operator+(E v)const{return {k+v.k,b+v.b,r+v.r,w+v.w};}
        E operator-(E v)const{return {k-v.k,b-v.b,r-v.r,w-v.w};}
        E operator*(float x)const{return {k*x,b*x,r*x,w*x};}
    };
    vector<float> rho;
    vector<E> optical;
    V source,viewer;
    float t,attenuation,exposure;
    static V at(V p){return (p-bottom)*inv;}
    static V cell(int x,int y,int z){return bottom+V(x,y,z)*edge;}
    static float transmit(float tau){
        return 1.f/(1.f+tau*(1.f+tau*(.5f+.179f*tau)));
    }
    static bool inside(int i,int j,int k){
        return unsigned(i)<W-1&&unsigned(j)<H-1&&unsigned(k)<D-1;
    }
    static E pair(E a,E b,float x){return a+(b-a)*x;}
    float density(V p)const{
        V q=at(p);int i=int(q.x),j=int(q.y),k=int(q.z);
        if(!inside(i,j,k))return 0;
        float u=q.x-i,v=q.y-j,w=q.z-k;
        const float*c=rho.data()+i+j*W+k*S;
        auto plane=[&](const float*b){return lerp(lerp(b[0],b[1],u),lerp(b[W],b[W+1],u),v);};
        return lerp(plane(c),plane(c+S),w);
    }
    E sample(V q)const{
        int i=int(q.x),j=int(q.y),k=int(q.z);
        if(!inside(i,j,k))return {};
        float u=q.x-i,v=q.y-j,w=q.z-k;
        auto*c=optical.data()+i+j*W+k*S;
        auto plane=[&](const E*b){return pair(pair(b[0],b[1],u),pair(b[W],b[W+1],u),v);};
        return pair(plane(c),plane(c+S),w);
    }
    void deposit(V p,float kappa){
        V q=at(p);int i=int(q.x),j=int(q.y),k=int(q.z);
        if(i<1||i>W-3||j<1||j>H-3||k<1||k>D-3)return;
        float u=q.x-i,v=q.y-j,w=q.z-k;
        float* c=rho.data()+i+j*W+k*S;
        auto put=[&](float*a,float amount){
            float left=amount*(1-u),right=amount*u;
            a[0]+=left*(1-v);a[1]+=right*(1-v);
            a[W]+=left*v;a[W+1]+=right*v;
        };
        put(c,kappa*(1-w));put(c+S,kappa*w);
    }
    void shade(){
        // Traverse from the high right side of the room. The scattered
        // light in a given cell depends on the material between it and
        // the skylight, on the sill and on the moving flame itself.
        vector<float> sun(H*D,1.f),next(H*D,1.f);
        float grey=.52f+.137f*pulse(t,81.491f,.159f);
        for(int x=W-1;x>=0;x--){
            for(int z=0;z<D;z++)for(int y=0;y<H;y++){
                int n=y+H*z,i=x+W*y+S*z;
                float behind=z&&y<H-1?sun[n-H+1]:1;
                float up=y<H-1?sun[n+1]:1;
                float side=z?sun[n-H]:1;
                float incoming=.185f*sun[n]+.124f*up+.401f*side+.29f*behind;
                float k=rho[i];
                V p=cell(x,y,z);
                if(y<38&&p.y>=-.1f&&p.y<current.bed.top(p.x,p.z)-.114f)incoming*=.163f;
                float through=transmit(k*1.052f);
                next[n]=incoming*through;
                if(k<.000002f)continue;
                float grazing=.5f*(1+through)*incoming;
                float broken=.316f+.684f*smooth(-18.f,-8.f,p.z+.613f*p.x-2.1f*p.y);
                float wash=(.176f+.539f*grazing)*(.718f+.282f*broken);
                float ambient=exposure*(.0087f+.0097f*wash)*grey;
                float ycut=p.y+.613f*p.z-.417f*p.x;
                float drift=4.947f*sinf(3.13f*(t-81.4f));
                float bar=fall(ycut-(10.1f+drift),8.45f)+.527f*fall(ycut-19.f-drift,2.122f);
                float shaft=exposure*grazing*(.0081f+.0716f*bar)*(.631f+.369f*broken);
                float lamp=0.f;
                if(cue.fire>0.f){
                    V d=source-p;
                    float r2=dot(d,d);
                    if(r2<3147.f){
                        float length=sqrtf(r2+.015f);
                        int count=min(15,4+int(length*.33f));
                        V step=d*(1.f/count);
                        V v=p+step*.5f;
                        float tau=0;
                        for(int j=0;j<count;j++,v+=step){
                            if(v.y<8.6f&&current.bed.top(v.x,v.z)>v.y+.17f){
                                tau+=35.f;break;
                            }
                            tau+=density(v);
                        }
                        float beam=transmit(.934f*tau*length/count);
                        float mu=dot(-d,norm(viewer-p))/length;
                        float phase=.857f/max(.379f,1.117f-.637f*mu);
                        float incident=cue.fire*(.079f+.921f*beam)*phase;
                        lamp=incident*(19.74f/(25.671f+r2));
                    }
                }
                optical[i]={k,k*ambient,k*shaft,k*lamp};
            }
            sun.swap(next);
        }
    }
    Suspended(const Beat&beat,const Current&f):
        current(f),cue(beat),rho(N),optical(N),t(float(beat.t)){
        source=beat.desk.local(beat.lampTip+V(.563f,.872f,.242f));
        viewer=beat.desk.local(beat.cam.eye);
        attenuation=.66f+.47f*smooth(82.342f,82.822f,t)+4.91f*smooth(82.668f,83.174f,t);
        exposure=(.706f+.362f*smooth(81.494f,82.116f,t))*
                 (1-.294f*smooth(82.04f,82.471f,t))*(1-.936f*smooth(82.521f,83.308f,t));
        float coeff=attenuation*inv*inv*inv;
        for(const auto&g:current.flying){
            if(g.type==PUMICE||g.type==SPLINTER)continue;
            float sigma=g.type==DRIFT?(.0061f+g.m*.0471f):(.0131f+g.m*.146f);
            if(g.type==SPATTER)sigma*=.547f;
            if(g.type==SALT)sigma=.062f;
            if(g.type==DRAIN)sigma=.032f+g.m*.087f;
            if(g.type==VEIL)sigma=.0524f+g.m*.173f;
            float grain=1.f+.311f*(float(g.key)*(2.f/4294967296.f)-1);
            float k=sigma*coeff*grain;
            // Motion-integrated collection of a pencil of ash. Most
            // parcels project to a flat stroke over the 220th-second
            // exposure rather than to a glowing ball.
            V stretch=g.v*.00177f;
            deposit(g.p-stretch,k*.252f);
            deposit(g.p,k*.496f);
            deposit(g.p+stretch,k*.252f);
        }
        // The aggregate appears thicker in compression and thins on
        // overturning. Slight diffusion is limited to one cell.
        vector<float>pass(N);
        auto blend=[&](int n,float w){
            for(int i=n;i<N-n;i++)pass[i]=(1-2*w)*rho[i]+w*(rho[i-n]+rho[i+n]);
            rho.swap(pass);
        };
        blend(1,.214f);blend(W,.169f);blend(S,.271f);
        shade();
    }
    struct Beam {
        V source{};
        float pass=1.f;
        float stop=150;
    };
    // A small prefix table per ray lets each pebble pass in front of,
    // behind and *through* the material. The nearest flecks remain sharp
    // after the more distant scene can no longer be seen.
    static constexpr int count=14;
    static constexpr float gap=8.f;
    struct Prefix { float k[count]; };
    Beam trace(V d,float stop,Prefix*table,float jitter)const{
        V start=at(viewer);
        V dir=cue.desk.localDir(d)*inv;
        float range=min(stop,120.f);
        float stride=.861f;
        float path=stride*sqrtf(dot(d,d));
        V col;
        float T=1;
        int j=0;
        float s=.521f+jitter*stride;
        float next=gap;
        for(;s<range&&T>.00137f;s+=stride){
            if(table&&s>next&&j<count){
                table->k[j++]=T;next+=gap;
            }
            V q=start+dir*s;
            E e=sample(q);
            if(e.k<.000001f)continue;
            float a=e.k*path;
            float pass=transmit(a);
            float ds=T*(1-pass)/e.k;
            col+=V(e.b,e.r,e.w)*ds;
            T*=pass;
        }
        if(table)while(j<count)table->k[j++]=T;
        return {V(.831,.877,.937)*col.x+V(.816,.821,.873)*col.y+V(1,.419,.111)*col.z,T,stop};
    }
};

struct Negative {
    const Suspended&air;
    int w,h;
    float step,rev;
    vector<Suspended::Beam> film;
    vector<Suspended::Prefix> prefix;
    Negative(const Suspended&a,const Image&b,int coarse):air(a),w((b.w-1)/coarse+2),h((b.h-1)/coarse+2),
      step(coarse),rev(1.f/coarse),film(w*h),prefix(w*h){}
    float clear(V v,float z)const{
        int x=std::clamp(int(v.x*rev+.5f),0,w-1),y=std::clamp(int(v.y*rev+.5f),0,h-1);
        const auto&p=prefix[x+y*w];
        float q=z*(1.f/Suspended::gap);int k=int(q);
        if(k>=Suspended::count)return p.k[Suspended::count-1];
        return lerp(k?p.k[k-1]:1,p.k[k],q-k);
    }
    void expose(Image&b,const Lens&c,const vector<float>&back){
        for(int y=0,j=0;y<h;y++)for(int x=0;x<w;x++,j++){
            int u=min(b.w-1,int(step*x)),v=min(b.h-1,int(step*y)),k=u+v*b.w;
            float z=b.z[k]>0?1/b.z[k]:151.f;
            film[j]=air.trace(c.ray(u,v),z,&prefix[j],.417f+.161f*h2(x,y,7143));
        }
        auto blend=[](const Suspended::Beam&x,const Suspended::Beam&y,float t){
            return Suspended::Beam{mix(x.source,y.source,t),lerp(x.pass,y.pass,t),lerp(x.stop,y.stop,t)};
        };
        for(int y=0,k=0;y<b.h;y++)for(int x=0;x<b.w;x++,k++){
            float u=x*rev,v=y*rev;
            int i=int(u),j=int(v);
            auto* s=film.data()+i+j*w;
            auto value=blend(blend(s[0],s[1],u-i),blend(s[w],s[w+1],u-i),v-j);
            float stop=b.z[k]>0?1.f/b.z[k]:151.f;
            if(value.pass>.0021f&&abs(value.stop-stop)>1.617f)
                value=air.trace(c.ray(x,y),stop,nullptr,.503f);
            if(!back.empty()&&back[k]<b.z[k]&&value.pass>.001f){
                float end=back[k]>0?1/back[k]:151.f;
                value.source=air.trace(c.ray(x,y),end,nullptr,.503f).source;
            }
            b.l[k]=b.l[k]*value.pass+value.source;
        }
    }
};
} }
