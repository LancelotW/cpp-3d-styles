#pragma once
#include "rig.h"

namespace littoral {

inline void homespun(Texel&t){
    float x=t.u,y=t.v;
    float thread=fb(x*8.3f,y*7.6f,t.m.seed);
    float stain=noise(x*4.3f,y*2.17f,t.m.seed);
    float drape=sinf(x*65.34f+y*7.1f+6.17f*thread);
    t.c*=.84f+.27f*thread+.16f*(stain-.431f)+.094f*drape;
    t.thin=.117f;t.rough=.826f;
    t.n+=V(drape,thread-.5f,stain-.5f)*.086f;
}

struct Clothes:Rigging{
    using Rigging::Rigging;

    template<class Shape>void drape(Shape shape,int n,int m,float width,float height,M cloth){
        int S=n+1;
        vector<PN> grid(S*(m+1));
        for(int j=0;j<=m;j++)for(int i=0;i<=n;i++){
            float a=i/float(n),v=j/float(m);
            grid[j*S+i]={P(shape(a,v)),0,width*a,height*v};
        }
        for(int j=0;j<=m;j++)for(int i=0;i<=n;i++){
            int k=j*S+i;
            V a=grid[j*S+(i<n?i+1:1)].p-grid[j*S+(i>0?i-1:n-1)].p;
            V b=grid[k+S*(j<m)].p-grid[k-S*(j>0)].p;
            grid[k].n=un(cross(a,b));
        }
        for(int j=0;j<m;j++)for(int i=0;i<n;i++){
            int k=j*S+i;
            g.facet(grid[k],grid[k+1],grid[k+S+1],cloth);
            g.facet(grid[k],grid[k+S+1],grid[k+S],cloth);
        }
    }
    // The crown always remains above the shoulders. The kerchief falls
    // down the nape as the back bends on the recovery. There is no opening
    // toward this camera, even at the end of the close passage.
    void wrap(V anchor,V side,V forward,int id,M cloth,M band){
        cloth.paint=homespun;band.paint=homespun;
        int n=quality==2?29:10,m=quality==2?13:6;
        float drift=.021f*sinf(2.91f*s+id);
        float lie=.287f+.117f*cosf(id*.894f+1.36f*s)+.193f*(id==2);
        V over=un(Y+forward*lie+side*(.123f*cosf(id*3.48f+.935f*s)));
        V f=un(cross(over,side));
        V e=cross(f,over);
        V base=anchor+Y*(.058f+drift*.41f)+forward*.044f;
        V head=base+Y*(.084f+.019f*(id==1))+forward*(.034f+.041f*(id==2));
        float wrapWidth=id==1?.944f:id==0?1.072f:1.f;
        auto point=[&](float u,float h,float out=0.f){
            float a=TAU*u,co=cosf(a),si=sinf(a);
            float cap=sat((h-.474f)/.526f);
            float radius=sqrtf(max(.0002f,1.f-cap*cap));
            float drape=1.f+.061f*sinf(4*a-h*6.4f+id)+.044f*sinf(8*a-2.7f*h+id*2.91f);
            float width=(.114f+.017f*(1-h))*radius*drape*wrapWidth+out;
            float depth=(.13f+.013f*(1-h))*radius*drape*wrapWidth+out;
            V q=head+over*(.297f*(h-.495f));
            float low=sq(1-h),tail=(id==0?.123f:id==1?.043f:.096f);
            float drop=.46f-.54f*si;
            float sag=low*(drop*tail+.028f*co+.019f*sinf(3*a+id));
            return q+e*(width*co)+f*(depth*si)+Y*(.01f*co-.013f*si*si)*low-
                   forward*(low*(.026f+.068f*drop))-Y*sag;

        };
        drape(point,n,m,.641f,.314f,cloth);
        for(int i=0;i<n;i++){
            float u=i/float(n),v=(i+1.f)/n;
            g.tri(P(point(u,1)),P(point(v,1)),P(head+over*.151f),cloth);
        }
        if(quality<2)return;
        if(id==1){
            // An unbleached binding and a clot of damp curls break the
            // outline of the middle back. The ends are in dark shade.
            RNG rng(key(id,497));
            for(int j=0;j<19;j++){
                float a=rng(.445f,.977f);
                V lock=point(a,rng(.46f,.83f));
                V size=V(rng(.019f,.033f),rng(.015f,.025f),rng(.019f,.031f));
                lump(lock,size,M(rgb(68,43,28)*rng(.63f,1.14f),MATTE,199+j),6);
            }
        }
        for(int i=0;i<n;i++){
            float u=i/float(n),v=(i+1.f)/n;
            auto seam=[&](float q,float off){
                return point(q,(id==0?.443f:.597f)+.088f*cosf(q*TAU+id)+off,.006f);
            };
            g.quadUV(P(seam(u,0)),P(seam(v,0)),P(seam(v,.101f)),P(seam(u,.101f)),band,
                   u*.61f,0,.61f/n,.028f);
        }
        V knot=point(.696f+.044f*sinf(id*1.71f),id==0?.438f:.552f);
        lump(knot,V(.042f,.035f,.039f),band,8);
        for(int sign:{-1,1}){
            auto tail=[&](float v,float w){
                float d=drift*3.61f+.029f*sinf(9.11f*v+4.82f*s+id);
                return knot-Y*((.157f+.041f*sign)*v)-forward*(v*(.137f+d))+
                        side*(.058f*sign*v+w*(.021f+.009f*v)+.017f*sinf(3.64f*s)*v);
            };
            for(int i=0;i<7;i++){
                float a=i/7.f,c=(i+1)/7.f;
                g.quad(P(tail(a,-1)),P(tail(c,-1)),P(tail(c,1)),P(tail(a,1)),band);
            }
        }
    }
    void smock(V seat,V shoulders,float angle,int id,M cloth,M cover,V left,V right){
        V axis=un(shoulders-seat);
        V across=un(X*cosf(angle)+Z*sinf(angle));
        V forward=un(cross(Y,across));
        V fore=un(cross(axis,across));
        V side=cross(fore,axis);
        int nu=quality==2?31:10,nv=quality==2?14:6;
        cloth.paint=homespun;
        float twist=.131f*sinf(3.55f*s+.5f*id);
        float wind=.016f*sinf(s*8.38f+id*1.64f);
        float tilt=.012f+.024f*cosf(4.71f*s+.68f*id);
        float loose=(id==2?1.13f:id==1?.925f:1.f);

        auto back=[&](float t,float v){
            float a=t*TAU+twist*(v-.51f);
            float fold=.013f*cosf(7*a+2.44f*v+id+1.16f*sinf(4.33f*v))+
                    .009f*cosf(5*a-v*3.41f+id*2.731f)+.004f*cosf(12*a-9.6f*v);
            float ripple=loose*(fold+.016f*sinf(17.27f*v-2.f*a+id)*ss(.84f,.51f,v));
            float shoulder=ss(.36f,.793f,v);
            float collar=ss(.771f,1.f,v);
            float breadth=(.186f+.058f*shoulder-.031f*sinf(PI*v)+ripple-.152f*collar)*loose;
            float thickness=.152f+.014f*cosf(4.32f*v)+ripple-.049f*collar;
            float height=1.039f+.038f*abs(sinf(a));
            float drape=(wind+.012f*cosf(3*a))*sin(PI*v);
            return mix(seat,shoulders,v*height)+side*(breadth*cosf(a)+drape)+
                fore*(thickness*sinf(a)-.019f*sinf(PI*v))+
                Y*(tilt*v*cosf(a)-(.13f+.056f*cosf(a*4))*sq(1-v));
        };
        M ribbon=cloth; ribbon.c*=V(.534f,.426f,.393f);
        drape(back,nu,nv,1.216f,.669f,cloth);
        for(int i=0;i<nu;i++){
            float u=i/float(nu),v=(i+1.f)/nu;
            g.tri(P(back(u,1)),P(back(v,1)),P(shoulders+axis*.057f),cloth);
            if(quality==2)for(auto pair:{std::make_pair(.213f,.042f),std::make_pair(.944f,.036f)}){
                float a=pair.first,c=a+pair.second;
                auto raised=[&](float v,float s){
                    return back(v,s)+(side*cosf(v*TAU)+fore*sinf(v*TAU))*.004f;
                };
                g.quad(P(raised(u,a)),P(raised(v,a)),P(raised(v,c)),P(raised(u,c)),ribbon);
            }
        }
        for(int sign:{-1,1}){
            V hand=sign<0?left:right;
            V root=shoulders+side*(.178f*sign)+Y*(sign*tilt-.041f);
            V delta=hand-root;
            float span=len(delta);
            V direction=un(delta);
            V bend=-Y*.792f+side*(.83f*sign)-fore*.441f;
            V norm=un(bend-direction*dot(direction,bend));
            V elbow=(root+hand)*.5f+norm*sqrtf(max(.001f,sq(.301f)-.25f*span*span));
            M skin(rgb(145,86,59),SKIN,1264+id);
            float cuff=id==0?.811f:id==1?.54f:.76f;
            V upper=mix(root,elbow,cuff);
            V ac=un(upper-root),radial=un(cross(ac,fore)),around=cross(ac,radial);
            auto sleeve=[&](float a,float v){
                float u=TAU*a;
                float r=(.103f-.022f*v+.009f*sinf(4*u+2.7f*v+id+sign))*
                        ss(-.09f,.242f,v);
                V axis=mix(root-ac*.079f-side*(.052f*sign),upper,v);
                V segment=radial*cosf(u)+around*sinf(u);
                float hang=.017f+.026f*sat(-segment.y);
                return axis+segment*r-Y*(hang*v*v)+ac*(v*.011f*cosf(5*u+id));
            };
            if(quality==2)drape(sleeve,17,9,.57f,.367f,cloth);
            else rod(root,upper,.093f,cloth,8,.076f);
            rod(upper,elbow,.062f,skin,8,.056f);
            rod(elbow,hand,.056f,skin,8,.034f);
            lump(elbow,{.051f,.055f,.052f},skin,8);
            if(quality==2)for(int i=0;i<17;i++){
                float a=i/17.f,u=(i+1.f)/17;
                V A=sleeve(a,1),B=sleeve(u,1);
                g.tri(P(A),P(B),P(upper),ribbon);
                g.quad(P(A),P(B),P(B-ac*.015f),P(A-ac*.015f),ribbon);
            }
            lump(hand,{.049f,.041f,.059f},skin,8);
        }
        M band=(id==1||id==21)?M(rgb(95,55,35),LINEN,876):M(rgb(188,139,83),LINEN,516);
        wrap(shoulders,across,forward,id,cover,band);
    }
};
}
