#pragma once
#include "aperture.h"
namespace littoral {
struct Strip {
    V p,v,n;
    float u,t,f,opacity;
    Strip step(float dt)const{
        Strip r=*this;
        r.p+=v*dt-Y*(490.5f*dt*dt);
        r.v-=Y*(981.f*dt);
        return r;
    }
};
struct Fans{
    struct Face{int x,y,z;};
    vector<Strip> strip;
    vector<Face> faces;
    const Camera &cam;
    Beads &spray;
    float s;
    Fans(const Camera&cam,Beads&m,float t):cam(cam),spray(m),s(t){}
    template<class Emitter> void sheet(int cols,int rows,float first,float last,float life,Emitter launch){
        int origin=strip.size();
        for(int j=0;j<=rows;j++){
            float dt=life*j/rows,t=s-dt*Sheet::rate;
            for(int i=0;i<=cols;i++){
                float u=mix(first,last,float(i)/cols);
                Strip x=launch(u,t,dt).step(dt);
                if(x.p.y<-.03f)x.opacity=0;
                strip.push_back(x);
            }
        }
        for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
            int k=origin+j*(cols+1)+i;
            auto &p=strip[k];
            V a=strip[k+(i<cols)].p-strip[k-(i>0)].p;
            V b=strip[k+(j<rows)*(cols+1)].p-strip[k-(j>0)*(cols+1)].p;
            p.n=un(cross(b,a));
            if(i==cols||j==rows)continue;
            int ab=k+1,ac=k+cols+1,ad=ac+1;
            if(max(max(p.opacity,strip[ab].opacity),max(strip[ac].opacity,strip[ad].opacity))<.013f)continue;
            if(len2(strip[k].p-strip[ad].p)>1.624f||len2(strip[ab].p-strip[ac].p)>1.624f)continue;
            faces.push_back({k,ab,ac});faces.push_back({ad,ac,ab});
        }
    }
    inline Strip breaker(float b,float t,float age)const{
        Swash wave;wave.clock(t);
        float u=.168f+.253f*b-.027f*b*b;
        float n0=noise(b*1.57f,3.86f*t,296);
        float n1=noise(b*4.16f+.37f*n0,7.37f*t,149);
        float n2=noise(b*2.34f+1.584f*n0,5.25f*t,413);
        float n3=noise(b*9.18f+2.64f*n1,11.65f*t,851);
        u+=.28f*(.5f-n0)-.4f*(noise(b*.581f,.721f*u+.487f*t,393)-.5f);
        V p=wave.C+wave.d*u+wave.l*b;
        auto crest=wave.roller(p.x,p.z);
        auto waterline=water.sample(t,p);
        float airborne=ss(.036f,.78f,crest.u);
        p.y=ground(p.x,p.z)+waterline.h+crest.h*(.91f+.079f*n1)-.094f;
        p+=wave.d*(.167f*airborne);
        float velocity=59.3f+13.19f*n0+21.72f*n2+6.32f*n1;
        float rise=(6.1f+17.51f*n0+12.17f*n2+4.67f*n3)*(.27f+.73f*airborne);
        V v=wave.d*velocity+wave.l*((n1-.5f)*8.41f+(n2-.5f)*9.96f)+Y*rise;
        float strength=ss(.114f,.59f,crest.u);
        float life=.026f+.042f*n0+.018f*n2+.009f*n3;
        float tail=ss(life+.015f,life-.012f,age);
        return {p,v,{},b,t*10.41f,.63f+.36f*n1,strength*tail};
    }
    inline Strip spout(float angle,float t,float age)const{
        auto a=honey::ride().drop(t);
        auto sh=a.pose();
        shellwork::Ring rim(5,.00001f);
        V p=sh.at(rim.point(angle,.013f,.019f)*6.7f);
        float depth=poolY(t,p,sh.p)-p.y;
        float noise1=noise(angle*4.7f,t*4.41f,674);
        float noise2=noise(angle*12.f+noise1,t*6.87f,109);
        float splash=ss(15.98f,16.26f,t)*ss(18.31f,17.89f,t);
        float film=ss(-.021f,.153f,depth+.031f*noise2)*splash;
        V velocity=a.v+cross(a.w,p-a.p);
        V n=un(V(sh.f().x,0,sh.f().z));
        float head=sqrtf(2.f*981.f*max(0.f,depth));
        float speed=head*(.42f+.219f*noise2);
        p+=sh.f()*.061f+Y*(.006f-.067f*noise2);
        V pour=n*(speed+1.48f)+Y*min(.216f*head,p.y*.84f);
        V transverse=cross(n,Y)*(noise1-.5f)*7.21f;
        V v=velocity+pour+transverse;
        float hyd=ss(.045f,.001f,age);
        float density=ss(.073f,.031f,age)*ss(.0f,.1f,depth);
        float glaze=ss(.083f+.037f*noise1,.066f*noise1+.018f,age);
        return {p,v,{},angle*2.37f,t*8.43f,.114f+.287f*noise1,film*(.43f+.54f*glaze)};
    }
    void waves(){
        if(s>15.25f&&s<17.66f){
            sheet(272,48,-7.84f,7.841f,.10f,
              [&](float b,float t,float age){return breaker(b,t,age);});
            for(int j=int((s-15.f)*24.f)-20;j<=int((s-15.f)*24.01f);j++){
                for(int i=0;i<121;i++){
                    RNG rng(key(j,i+421,346));
                    float b=rng(-6.74f,6.94f),time=15+(j+rng())/24;
                    float dt=(s-time)/Sheet::rate;if(dt<0||dt>.164f)continue;
                    Strip q=breaker(b,time,0);if(q.opacity<.14f)continue;
                    float heat=rng(.15f,1.f);
                    V v=q.v+(horizon(rng()*TAU)*rng(1.f,15.f)+Y*(rng(1.f,33.f)*heat));
                    q.p.y+=rng(.015f,.27f);
                    float radius=.009f+.072f*q.opacity*sq(rng())*(1-.36f*heat);
                    spray.toss(q.p,v,radius,dt,rng(.322f,.98f),rng,1+int(2*rng()),q.opacity);
                }
            }
        }
        if(s>=16.07f&&s<18.52f){
            sheet(71,31,3.13f,6.41f,.079f,[&](float a,float t,float age){return spout(a,t,age);});
            for(int i=int((s-16)*24)-17;i<=int((s-16)*24);i++){
                for(int k=0;k<13;k++){
                    RNG rand(key(i,k+253,283));
                    float t=16.f+(i+rand())/24,dt=(s-t)/Sheet::rate;
                    if(dt<0||dt>.131f)continue;
                    auto q=spout(rand(3.57f,5.87f),t,0);
                    if(q.opacity>.05f)spray.toss(q.p,q.v+horizon(rand()*TAU)*5.f+Y*6.f,rand(.009f,.043f),dt,.15f,rand,2,q.opacity);
                }
            }
        }
    }
    void expose(Frame&film,Current&motion,const SunMap&key)const{
        if(faces.empty())return;
        Raster buffer(cam);
        vector<ScreenVertex> sv;sv.reserve(strip.size());
        for(auto&q:strip)sv.push_back(buffer.proj(q.p,0,0));
        int l=cam.w,r=0,t=cam.h,b=0;
        for(int i=0;i<faces.size();i++){
            auto &h=faces[i];
            auto x=sv[h.x],y=sv[h.y],z=sv[h.z];
            if(min(x.z,min(y.z,z.z))<=.0f)continue;
            y.u=y.z;z.v=z.z;
            l=min(l,int(min(x.x,min(y.x,z.x))));r=max(r,int(max(x.x,max(y.x,z.x)))+1);
            t=min(t,int(min(x.y,min(y.y,z.y))));b=max(b,int(max(x.y,max(y.y,z.y)))+1);
            buffer.triangle(x,y,z,i+1);
        }
        if(l>cam.w||t>cam.h||r<=0||b<=0)return;
        Pic bg=film.color;
        for(int j=max(0,t);j<min(cam.h,b);j++)for(int i=max(0,l);i<min(cam.w,r);i++){
            int k=i+j*cam.w;auto hit=buffer.image[k];
            if(!hit.id)continue;
            float dep=1.f/hit.iz;
            if(film.z[k]>.01f&&dep>film.z[k])continue;
            auto h=faces[hit.id-1];
            auto &a=strip[h.x],&b=strip[h.y],&c=strip[h.z];
            float v=hit.u*dep,w=hit.v*dep,u=1-v-w;
            float x=a.u*u+b.u*v+c.u*w,y=a.t*u+b.t*v+c.t*w;
            float cover=a.opacity*u+b.opacity*v+c.opacity*w;
            float aerated=a.f*u+b.f*v+c.f*w;
            float fold=noise(2.31f*x,y*1.49f,289);
            auto d=wash::ripple(x*5.71f+fold,5.16f*y+.52f*fold,418);
            float airy=ss(.12f,.49f,fold+.27f*d.y+.18f*cover);
            float opacity=cover*(.46f+.54f*airy);
            if(opacity<.012f)continue;
            V p=cam.p+cam.ray(i+.5f,j+.5f)*dep;
            V E=un(cam.p-p);
            V n=un(a.n*u+b.n*v+c.n*w+V(d.x,.51f*d.z,d.z)*.224f);
            if(dot(n,E)<0)n=-n;
            float nv=sat(dot(n,E)),nd=abs(dot(n,sunlight));
            V R=n*(2*nv)-E;
            float fres=.036f+.964f*q4(1-nv);
            float sunny=.26f+.74f*key.cast(p,n,true)*surfShade(p,s);
            float glint=sat(dot(R,sunlight));
            V sky=wash::mirror(R,sat(-R.x),sq(glint));
            V below=bg.sample(i+cam.F/dep*(.133f*n.x+.032f*d.z),j-.122f*cam.F/dep*n.y);
            V water=mix(below*V(.768f,.982f,.947f),V(.044f,.359f,.327f),.109f+.22f*aerated);
            V ice=mix(water,sky,fres);
            float sparkle=(12.f/sq(1+248.f*(1-glint))+.092f*nd)*sunny;
            float foam=sat(aerated*(fold+.59f*d.y)*.933f);
            V white=V(.183f,.301f,.334f)+V(1.095f,1.013f,.894f)*sunny*(.38f+.713f*nd);
            V salt=wash::lace(ice,white,foam,x,y,dep/cam.F,d.y,nv,s);
            V col=mix(ice,salt,sat(foam*1.64f))+V(1,.93f,.81f)*sparkle;
            film.color[k]=mix(bg[k],col,opacity);
            if(opacity>.27f){
                film.z[k]=dep;
                motion.mark(k,p,a.v*u+b.v*v+c.v*w,opacity);
            }
        }
    }
};
}
