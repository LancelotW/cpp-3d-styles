#pragma once
#include "trails.h"
#include "erosion.h"
namespace dark {
// Integrate a small part of the same physical trajectory either side of
// the frame. The ocean floor and the rib cage use the camera displacement,
// fish supply local velocities, and the unsupported body has its own rig.
struct Drag {
    cetus::Pose a,b;
    V x,y,z,root,shoulder,fin,fluke;
    Drag(const Gate& s):a(s.pose),b(whale(s.s-s.lens.shutter)){
        x=b.axis(X)-a.axis(X);y=b.axis(Y)-a.axis(Y);z=b.axis(Z)-a.axis(Z);
        root=b.root-a.root;
        auto extra=[&](V p,V q){return q-p-rigid(a.local(p));};
        shoulder=extra(a.fin(-1,.3f),b.fin(-1,.3f));
        fin=extra(a.fin(-1,.98f),b.fin(-1,.98f));
        fluke=extra(a.fork(),b.fork());
    }
    inline V rigid(V q)const{return root+x*q.x+y*q.y+z*q.z;}
    inline V previous(V p)const{
        V q=a.local(p),offset=rigid(q);
        if(q.z< -1.f&&q.x<1.f)
            offset+=mix(shoulder,fin,ss(-1.31f,-4.63f,q.z))*ss(-.98f,-1.77f,q.z);
        if(q.x>1.37f)offset+=fluke*ss(1.37f,5.59f,q.x);
        return p+offset;
    }
};
struct Circle {
    V color=0;float weight=0;
    Circle operator+(const Circle& c)const{return {color+c.color,weight+c.weight};}
    Circle operator-(const Circle& c)const{return {color-c.color,weight-c.weight};}
    Circle operator*(float q)const{return {color*q,weight*q};}
    Circle&operator+=(Circle c){color+=c.color;weight+=c.weight;return *this;}
    Circle&operator-=(Circle c){color-=c.color;weight-=c.weight;return *this;}
};
// A signed circle of confusion and a two-dimensional shutter displacement
// fit the existing normal attachment once the lamps have been evaluated.
inline void movements(const Gate& s,Pic& movement){
    const auto& cam=s.cam;
    float maxWidth=s.w*.026f;
    Drag drag(s);WinterShutter winding;winding.bind(s);
    float rim=min(52.f,.036f*s.w+1.7f);
    for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.w;x++,k++){
        float depth=s.plate.z[k];
        float coc=clip(.5f*cam.F*cam.iris*(1.f/depth-1.f/cam.focus),-rim,rim);
        if(depth>=FAR){movement[k]=V(0,0,coc);continue;}
        V p=cam.p+cam.ray(x+.5f,y+.5f)*depth;
        V prev=p-s.data[k].velocity*s.lens.shutter;
        if(s.data[k].object==WHALE&&s.shot==TOUCH)prev=drag.previous(p);
        if(winding.active&&s.data[k].object!=ANIMAL)prev=winding.prior(prev,s.data[k]);
        V film=s.prior.project(prev);
        float dx=film.x-x-.5f,dy=film.y-y-.5f;
        if(film.z<.001f)dx=dy=0;
        float d2=dx*dx+dy*dy;
        if(d2>maxWidth*maxWidth){
            float r=maxWidth/sqrtf(d2);dx*=r;dy*=r;
        }
        movement[k]=V(dx,dy,coc);
    }
}
// The whole camera swings between mineral pillars. A crisp bright arch
// against a nearly black column of water needs the fraction of a pixel
// that it covers on the far side as well as light left on the near side.
inline V structure(const Gate& s,const Pic& film,Traces& wake,int k,int x,int y,V step,float length){
    const auto& z=s.plate.z;
    float depth=z[k],rate=ss(.94f,2.47f,length);
    float weight=(length>2.2f?.56f:1.f)*(1.f-.791f*rate);
    V integral=film[k]*weight;
    int n=std::clamp(1+int(.647f*length),3,32);
    float jitter=.266f+.468f*hash(69U+U(k));
    const float mult=rate/n,front=depth*.943f,back=depth*1.062f;
    const int w=s.w,h=s.h;
    for(int l=0;l<n;l++){
        float u=(l+jitter)/n-.5f;
        float px=x+u*step.x,py=y+u*step.y;
        int i=floorf(px),j=floorf(py);
        if(unsigned(i)>=unsigned(w-1)||unsigned(j)>=unsigned(h-1)){
            if(px>=-.5f&&py>=-.5f&&px<w-.5f&&py<h-.5f){
                int p=int(px+.5f)+w*int(py+.5f);
                float amount=z[p]<front?.036f:1.f;
                integral+=film[p]*amount;weight+=amount;
            }
            continue;
        }
        int q=i+j*w;
        float a=px-i,b=py-j;
        float w0=(1-a)*(1-b),w1=a*(1-b),w2=(1-a)*b,w3=a*b;
        float z0=z[q],z1=z[q+1],z2=z[q+w],z3=z[q+w+1];
        if(max(max(z0,z1),max(z2,z3))>back){
            auto deposit=[&](int x0,int y0,float part){
                auto& cell=wake.get(x0,y0);float amount=part*mult;
                cell.color+=film[k]*amount;cell.alpha+=amount;
            };
            if(z0>back)deposit(i,j,w0);
            if(z1>back)deposit(i+1,j,w1);
            if(z2>back)deposit(i,j+1,w2);
            if(z3>back)deposit(i+1,j+1,w3);
        }
        w0*=z0<front?.036f:1.f;w1*=z1<front?.036f:1.f;
        w2*=z2<front?.036f:1.f;w3*=z3<front?.036f:1.f;
        weight+=w0+w1+w2+w3;
        integral+=film[q]*w0+film[q+1]*w1+film[q+w]*w2+film[q+w+1]*w3;
    }
    return integral/weight;
}
inline void travel(const Gate& s,Pic& color,const Pic& movement){
    if(getenv("DARK_STILL"))return;
    Pic out(s.w,s.h);
    const auto& z=s.plate.z;
    auto& data=s.data;
    bool crossing=s.shot==MOUTH||s.shot==WINTER||s.shot==PULSE;
    bool reef=s.shot==PARISH||s.shot==VAULT;
    Traces wake(s.w,s.h);
    Image<Circle> overlay;
    if(crossing)overlay=Image<Circle>(s.w,s.h);
    for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.w;x++,k++){
        V v=movement[k];float mag2=sq(v.x)+sq(v.y);
        if(mag2<.76f){out[k]=color[k];continue;}
        float mag=sqrtf(mag2),depth=z[k];
        int obj=data[k].object;
        if(s.shot>=VAULT&&obj!=ANIMAL){
            out[k]=structure(s,color,wake,k,x,y,v,mag);
            continue;
        }
        bool fish=reef&&obj==ANIMAL&&mag>1.77f;
        float rate=fish?ss(1.77f,3.77f,mag):0.f;
        float d0=mag>2.2f?.56f:1;
        if(fish)d0*=1.f-.847f*rate;
        V value=color[k]*d0;float w=d0;
        int n=std::clamp(1+int(mag*1.022f),3,27);
        float jit=.11f+.78f*hash(69U+U(k));
        if(fish){
            n=std::clamp(1+int(mag*1.351f),5,38);
            jit=.309f+.382f*hash(69U+U(k));
        }
        bool actor=crossing&&(obj==ANIMAL||(s.shot==WINTER&&obj!=FLOOR))&&mag>2.f;
        for(int j=0;j<n;j++){
            float u=(j+jit)/n-.5f;
            float px=x+.5f+u*v.x,py=y+.5f+u*v.y;
            if(px<0||px>=s.w||py<0||py>=s.h)continue;
            int idx=int(px)+int(py)*s.w;
            float wt=1;
            if(data[idx].object!=obj||abs(z[idx]-depth)>.156f*depth){
                if(z[idx]<.964f*depth)wt=.061f;
                else if(z[idx]>depth*1.025f){
                    wt=.714f+.273f*rate;
                    if(actor){
                        float a=ss(1.95f,4.5f,mag)/n;
                        auto& t=overlay[idx];t.color+=color[k]*a;t.weight+=a;
                    }
                }
            }
            value+=color[idx]*wt;w+=wt;
            if(fish){
                int x0=floorf(px-.5f),y0=floorf(py-.5f);
                float rx=px-.5f-x0,ry=py-.5f-y0;
                for(int t=0;t<2;t++)for(int h=0;h<2;h++){
                    int i=x0+h,l=y0+t;
                    if(unsigned(i)>=unsigned(s.w)||unsigned(l)>=unsigned(s.h))continue;
                    int m=i+l*s.w;
                    if(z[m]<=1.025f*depth||(data[m].object==obj&&z[m]<=depth*1.156f))continue;
                    float alpha=rate/n*(h?rx:1-rx)*(t?ry:1-ry);
                    auto& fog=wake.get(i,l);fog.color+=color[k]*alpha;fog.alpha+=alpha;
                }
            }
        }
        out[k]=value/w;
    }
    if(crossing)for(int i=0;i<s.w*s.h;i++){
        const auto& p=overlay[i];if(p.weight>.00001f)out[i]=mix(out[i],p.color/p.weight,min(.946f,p.weight));
    }
    wake.each([&](int i,const Traces::Fragment& p){
        out[i]=mix(out[i],p.color/p.alpha,min(.946f,p.alpha));
    });
    color.a.swap(out.a);
}
inline void dump(Image<Circle>& table,float x,float y,float radius,float stretch,V rgb,float weight){
    int W=table.w,H=table.h;
    float f=weight/max(1.f,PI*sq(radius)*stretch);
    int minY=max(0,int(ceilf(y-radius))),maxY=min(H-1,int(floorf(y+radius)));
    Circle q{rgb*f,f};
    for(int j=minY;j<=maxY;j++){
        float chord=stretch*sqrtf(max(.0f,sq(radius)-sq(j-y)));
        float f=clip(x-chord+.5f,0.f,W-1.001f),g=clip(x+chord+.5f,0.f,W-1.001f);
        int a=int(f),b=int(g);float t=f-a,u=g-b;
        int off=j*W;
        table[off+a]+=q*(1-t);table[off+a+1]+=q*t;
        table[off+b]-=q*(1-u);table[off+b+1]-=q*u;
    }
}
// Disk scatter is separated into the near and far parts of the glass.
// The near integral has real coverage, and may eclipse a sharply focused
// point behind it. Scan-line integration also retains the highlight shape.
inline void focus(const Gate& s,Pic& film,const Pic& motion){
    if(getenv("DARK_PINHOLE"))return;
    int W=s.w,H=s.h,w=(W+1)/2,h=(H+1)/2;
    Image<Circle> near(w+2,h),far(w+2,h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int ul=2*y*W+2*x,dx=(2*x+1<W),dy=(2*y+1<H)*W;
        int taps[4]={ul,ul+dx,ul+dy,ul+dx+dy};
        float l=motion[ul].z,m=l;
        for(int j=1;j<4;j++){float q=motion[taps[j]].z;l=min(q,l);m=max(q,m);}
        if(m<=.505f&&l>=-.505f)continue;
        float u=(x+.5f)/w-.5f;
        float squeeze=.983f-.409f*u*u;
        if(m-l<.91f){
            float coc=(m+l)*.5f;
            float radius=.5f*abs(coc);
            V c=(film[ul]+film[ul+dx]+film[ul+dy]+film[ul+dx+dy])*.25f;
            float amount=ss(.557f,1.446f,abs(coc));
            dump(coc>0?near:far,x,y,max(.835f,radius),squeeze,c,amount);
        }else for(int j=0;j<4;j++){
            int k=taps[j];float coc=motion[k].z;
            float amount=.25f*ss(.557f,1.446f,abs(coc));
            if(amount<.001f)continue;
            dump(coc>0?near:far,x+(j&1?.25f:-.25f),y+(j>1?.25f:-.25f),
                 max(.835f,.5f*abs(coc)),squeeze,film[k],amount);
        }
    }
    for(int j=0;j<h;j++){
        Circle fore,back;
        for(int i=0;i<w;i++){
            fore+=near(i,j);back+=far(i,j);
            near(i,j)=fore;far(i,j)=back;
        }
        near(w,j)=near(w-1,j);far(w,j)=far(w-1,j);
    }
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
        float coc=motion[k].z;
        float u=x*.5f-.25f,v=y*.5f-.25f;
        V source=film[k];
        float amount=ss(.61f,2.18f,abs(coc));
        if(coc<-.61f){
            auto a=far.sample(u,v);
            if(a.weight>.015f)source=mix(source,a.color/a.weight,amount);
        }
        auto b=near.sample(u,v);
        if(b.weight>.012f){
            V pixel=b.color/b.weight;
            float coverage=min(1.f,b.weight);
            if(coc>.65f){
                if(coverage<.97f){
                    auto a=far.sample(u,v);
                    if(a.weight>.024f)pixel=mix(pixel,a.color/a.weight,ss(.146f,.543f,a.weight)*(1-coverage));
                }
                source=mix(source,pixel,amount);
            }else source=mix(source,pixel,ss(.034f,.913f,coverage));
        }
        film[k]=source;
    }
}
}
