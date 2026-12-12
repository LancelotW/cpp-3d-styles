#pragma once
#include "mesh.h"
namespace animals::driftwood {
// Measured in body lengths for thin antennae, in carapace lengths for
// crawling animals. Body frame: +x towards tail, +y towards carapace,
// +z out across the camera at broadside.
struct Space{
    Axes f;float L;
    V on(V p)const{return f.at(p.x*L,p.y*L,p.z*L);}
    V at(float x,float y=0,float z=0)const{return f.at(x*L,y*L,z*L);}
    V vec(V p)const{return f.dir(p.x,p.y,p.z)*L;}
    V dir(float x,float y=0,float z=0)const{return f.dir(x*L,y*L,z*L);}
    Space pitch(float t)const{
        return {{f.p,un(f.a*cosf(t)+f.b*sinf(t)),un(f.b*cosf(t)-f.a*sinf(t)),f.c},L};
    }
    Space yaw(float t)const{
        return {{f.p,un(f.a*cosf(t)+f.c*sinf(t)),f.b,un(f.c*cosf(t)-f.a*sinf(t))},L};
    }
    Space moved(V p)const{return {{on(p),f.a,f.b,f.c},L};}
};
inline Space local(V p,V aft,V up,float L){
    V a=un(aft),c=un(cross(a,up));return {{p,a,un(cross(c,a)),c},L};
}
struct Grade{
    float size;
    int q,sides,rings,steps;
    explicit Grade(float pixels,int minQ=0):size(pixels){
        q=max(minQ,pixels<16?0:pixels<40?1:pixels<103?2:pixels<225?3:4);
        constexpr int n[]={3,4,5,7,10},m[]={5,6,8,13,21},u[]={2,3,4,6,10};
        sides=n[q];rings=m[q];steps=u[q];
    }
};
struct Studio{
    Scene&s;
    Grade g;
    Studio(Scene&s,float size,int floor=0):s(s),g(size,floor){}
    void lens(Space a,V p,V r,const Mat&m,int sides=0,int n=0)const{
        int l=sides?sides:g.sides+1;
        s.ball(a.on(p),a.f.a*(r.x*a.L),a.f.b*(r.y*a.L),a.f.c*(r.z*a.L),m,l,n?n:max(3,l/2));
    }
    void spike(V base,V end,float r,float tip,const Mat&m,int sides=0)const{
        s.line(base,end,r,tip,m,sides?sides:g.sides);
    }
    // A tapered leg with a slight functional camber and a rounded joint.
    void shank(V a,V b,V bow,float r,float tip,const Mat&m,int steps=0)const{
        if(g.q<2){spike(a,b,r,tip,m,max(3,g.sides-1));return;}
        int n=steps?steps:(g.q>2?4:2);
        thread(s,n,max(3,g.sides-2),m,[&](float u){return mix(a,b,u)+bow*(4*u*(1-u));},
              [&](float u){return mix(r,tip,u)*(1.f+.09f*sinf(u*TAU)+.213f*ss(.751f,1.f,u));});
    }
    void stem(Space a,V root,V joint,V end,float r,float tip,const Mat&m,int steps=0)const{
        shank(a.on(root),a.on(end),a.vec((joint-.5f*(root+end))*.473f),r*a.L,tip*a.L,m,steps);
    }
    void endcap(V p,float r,const Mat&m)const{
        if(g.q>=2)s.ball(p,r,m,g.sides,max(g.sides/2,3));
    }
    // Arched foil with a rounded leading edge and a slight central rib.
    // The longitudinal fibres are individual strands on large animals.
    void petal(V from,V to,V width,V bow,const Mat&m,float scale,float taper=1.f)const{
        if(g.q<1){
            V middle=mix(from,to,.58f)+bow;
            s.quad(from,middle+width,to,middle-width,m);
            return;
        }
        net(s,g.steps,g.q+1,m,[&](float u,float v)->Point{
            float q=v*2-1;
            float w=sqrtf(sat(1.f-sq((u-.489f)*1.86f)))*(.39f+.61f*ss(.0f,.52f,u));
            w*=mix(1.f,taper,u);
            float thin=sin01(7.61f*q+u)*.13f;
            V p=mix(from,to,u)+width*(w*q)+bow*(4*u*(1-u)*(1-.511f*q*q+thin));
            return {p,{u,q,w}};
        },false);
    }
    void palpus(V a,V b,V c,V d,float r,float end,const Mat&m,int n=0)const{
        if(!g.q){s.line(a,d,r,end,m,3);return;}
        tendon(s,a,b,c,d,r,end,m,n?n:g.steps,max(3,g.sides-3));
    }
};
}
