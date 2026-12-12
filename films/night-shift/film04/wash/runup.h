#pragma once
#include "honey.h"
// Beach wash in centimetres, 116.87 fps photography presented at 24.
// Finite volume balance of a sheet with a wetting and drying front. Each
// face transfers water, both horizontal momenta and its aerated fraction.
// Hydrostatic reconstruction preserves a level horizon on the sloping bed.
namespace littoral {
struct Film {
    float h=0,u=0,v=0,f=0;
    Film operator+(Film b)const{return {h+b.h,u+b.u,v+b.v,f+b.f};}
    Film operator-(Film b)const{return {h-b.h,u-b.u,v-b.v,f-b.f};}
    Film operator*(float a)const{return {h*a,u*a,v*a,f*a};}
    Film&operator-=(Film q){return *this=*this-q;}
    Film&operator+=(Film q){return *this=*this+q;}
    float speed2()const{return u*u+v*v;}
};
using Field=Image<Film>;
struct Sheet{
    static constexpr int W=237,H=180,steps=12;
    static constexpr float delta=.249f,ox=-20.34f,oz=-14.85f;
    static constexpr float gravity=981.0f,rate=4.869429f,dt=1.f/(24*rate*steps),ratio=dt/delta;
    Field bed{W,H},a{W,H},du{W,H}, labels{W,H}, corrected{W,H};
    float alpha=0;
    Mask full{W,H},wet{W,H},depth{W,H},top{W,H};
    static constexpr int Samples=25;
    array<Field,Samples> atlas;
    int frame=-1;
    float clock=0;
    static constexpr float xAt(int i){return ox+i*delta;}
    static constexpr float zAt(int j){return oz+j*delta;}
    static constexpr float xOf(float x){return (x-ox)/delta;}
    static constexpr float zOf(float z){return (z-oz)/delta;}
    inline Film operator()(float x,float z)const{return a.sample(xOf(x),zOf(z));}
    float edge(float x)const{
        float e=8.51f+.53f*sinf(x*.31f+.57f)+1.32f*(fb(x*.139f,3.78f,173)-.48f);
        return e;
    }
    // The relief is measured under the apparent beach plane. In particular
    // the exposed lip on the left is a little higher, and catches the wash
    // before it can reach the crab.
    float profile(float x,float z)const{
        float shore=8.37f-.32f*sinf(.36f*x-.71f);
        float slope=.053f+.065f*ss(13.2f,4.65f,z)+.025f*ss(1.6f,-5.f,z);
        float sill=1.63f*ss(6.51f,-2.2f,x)*ss(6.33f,-1.f,z);
        float rill=.074f*(noise(.51f*x,.28f*z,602)-.5f)+.12f*(noise(.127f*x,.15f*z,701)-.5f);
        return slope*(shore-z)+sill+(.86f*ground(x,z)+.01892f*max(0.f,z-4.f))+rill;
    }
    float contactTime(int f)const{return f/(24.f*rate);}
    void start(){
        frame=0;clock=0;alpha=0;
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            float x=xAt(i),z=zAt(j);int k=i+W*j;
            float b=profile(x,z);
            labels[k]={x,z,x,z};
            auto&soil=bed[k];
            float n=fb(x*.547f+.112f*z,.413f*z,151)-.5f;
            float m=fb(x*.084f,z*.073f,835)-.5f;
            soil={b,.0141f+.0109f*n+.0084f*m,.029f+.178f*ss(10.f,.6f,z)+.16f*n+.14f*m,0};
            float base=max(0.f,-b);
            float band=gaussian((x-14.76f)*.064f);
            float toe=edge(x)-1.75f*band+1.51f*n;
            float broad=.273f+.727f*band;
            float pos=z-15.14f-.162f*(x-11.f)-.85f*sinf(.487f*x)+2.41f*m+.75f*n;
            float crest=gaussian(pos/(pos<0?4.79f:3.54f));
            float advance=ss(-.21f,1.46f,z-toe)*ss(24.f,14.06f,z);
            float boost=advance*broad*(.91f+.33f*n+.44f*m);
            float hp=advance*(.16f+1.51f*crest)*broad*(1.08f+.3f*n+.37f*m);
            float u=(-6.7f+8.4f*n-4.2f*m)*(1+.75f*crest)*boost;
            float v=-(26.83f+6.54f*crest+7.46f*n)*boost;
            float froth=sat(advance*(.57f+.47f*crest+.39f*n+.76f*m));
            a[k]={base+hp,u,v,froth};
            wet[k]=ss(.009f,.048f,base+hp);full[k]=base+hp;
        }
        atlas[0]=a;
    }
    // Rusanov flux after clipping each water column to the higher bed.
    // The upwind mass flux is also the flux used to carry froth.
    template<bool across> inline void flux(int left,int right){
        Film A=a[left],B=a[right];
        if(A.h<=0&&B.h<=0)return;
        float dh=bed[right].h-bed[left].h;
        float hA=max(0.f,A.h-max(0.f,dh)),hB=max(0.f,B.h+min(0.f,dh));
        if(hA+hB<.000001f)return;
        float u=across?A.u:A.v,v=across?B.u:B.v;
        float speed=max(abs(u)+sqrtf(gravity*hA),abs(v)+sqrtf(gravity*hB));
        float pos=.5f*ratio*(u+speed)*hA,neg=.5f*ratio*(v-speed)*hB;
        float mass=pos+neg;
        Film q={mass,pos*A.u+neg*B.u,pos*A.v+neg*B.v,mass*(mass>0?A.f:B.f)};
        float dp=.25f*gravity*ratio*(hB*hB-hA*hA);
        du[left]-=q;du[right]+=q;
        // Equal pressure on each side of a level-surface interface.
        if constexpr(across){du[left].u-=dp;du[right].u-=dp;}
        else {du[left].v-=dp;du[right].v-=dp;}
    }
    void incoming(){
        // A lower shoulder breaks obliquely on the back of the first wash.
        float tau=clock-.237f;
        float wave=gaussian(tau/.089f),drop=ss(.257f,.509f,clock)*ss(1.04f,.88f,clock);
        for(int j=H-19;j<H;j++)for(int i=0;i<W;i++){
            int k=j*W+i;float x=xAt(i),z=zAt(j);
            float lobe=gaussian((x-23.33f)*.122f);
            float crest=lobe*wave*(.87f+.24f*sinf(.713f*x+.79f)+.16f*sinf(2.15f*x));
            float calm=.028f*sinf(.31f*x+12.4f*clock)+.042f*sinf(.63f*x+7.7f*clock-.11f*z);
            float h=max(.008f,-bed[k].h+1.21f*crest+calm-.33f*drop);
            Film source={h,(-20.21f+4.23f*sinf(1.35f*x))*crest-.56f,(-32.4f+2.33f*sinf(.763f*x))*crest+5.5f*drop,.16f+.78f*crest};
            float w=ss(H-19,H-1,j);
            a[k]=mix(a[k],source,.16f*w);
        }
    }
    void obstacle(float s){
        // Immersed-boundary slip velocity of the stone turning through the
        // run. Only the part below the local surface can drive water aside.
        if(s<14.78f||s>19.88f)return;
        auto state=honey::ride().drop(s);
        V p=state.p;
        float length=2.92f;
        int i0=int(xOf(p.x)),j0=int(zOf(p.z));
        for(int y=max(1,j0-15);y<min(H-1,j0+16);y++)for(int x=max(1,i0-15);x<min(W-1,i0+16);x++){
            auto& q=a(x,y);if(q.h<.012f)continue;
            V d(xAt(x)-p.x,0,zAt(y)-p.z);
            float rr=len2(d);
            if(rr>12.2f)continue;
            float r=sqrtf(rr+.001f);
            float below=ss(.006f,1.14f,q.h);
            float extent=min(3.15f,.83f+2.17f*sqrtf(sat(.578f*q.h))+.24f*(p.y-2.23f));
            float body=ss(extent+.24f,extent-.53f,r);
            if(body<=0)continue;
            V n=d/r;
            V rel=d+Y*(q.h*.38f-p.y);
            V whorl=state.v+cross(state.w,rel)*.36f;
            V diff=whorl-V(q.u,0,q.v);
            float normal=dot(n,diff);
            float outward=max(0.f,normal);
            float dtw=body*dt*(144+68*below);
            V change=(n*outward*.89f+diff*(.22f+.22f*ss(extent*.9f,0,r)))*dtw;
            q.u+=change.x;q.v+=change.z;
            q.f=sat(q.f+dtw*ss(4.f,29.f,outward)*.63f);
        }
    }
    void advance(){
        float s=14+rate*clock;
        incoming();
        obstacle(s);
        std::fill(du.a.begin(),du.a.end(),Film{});
        for(int k=0;k<W*H-W;k++){
            flux<true>(k,k+1);flux<false>(k,k+W);
        }
        float sinking=ss(.216f,.554f,clock);
        for(int j=1;j<H-1;j++){
            for(int i=1;i<W-1;++i){
                int k=i+j*W;
                Film q=a[k],d=du[k],b=bed[k];
                float depth=q.h+d.h;
                if(depth<=.00072f){a[k]={};continue;}
                float inv=1.f/depth;
                float u=(q.h*q.u+d.u)*inv,v=(q.h*q.v+d.v)*inv+dt*51.5f*ss(.267f,.551f,clock)*ss(1.146f,.85f,clock);
                float aeration=(q.h*q.f+d.f)*inv;
                float velocity=sqrtf(u*u+v*v);
                // Skin friction and loss into the sand thin the tongues as
                // they climb. Deposited water stays dark after they run out.
                float ad=dt*b.u*velocity/max(depth,.016f);
                float fade=min(1.f/(1+ad),113.f/(velocity+.0001f));
                float seep=dt*max(.003f,b.v)*(.77f+.99f*sinking)*ss(.003f,.029f,depth);
                depth=max(0.f,depth-seep);
                float wake=ss(4.f,35.f,velocity)*ss(.071f,.017f,q.h)*ss(.004f,.085f,depth);
                float churn=ss(.005f,.07f,d.h)*ss(8.f,52.f,velocity);
                float foam=sat(aeration*(1-dt*(1.031f+.47f*sinking))+.137f*wake+.058f*churn);
                a[k]={depth,u*fade,v*fade,foam};
                full[k]=max(full[k],depth);
                wet[k]=max(wet[k],ss(.006f,.041f,depth));
            }
            a(0,j)=a(1,j);a(W-1,j)=a(W-2,j);
        }
        for(int i=0;i<W;i++)a(i,0)=a(i,1);
    }
    // Two time-offset maps follow points on the surface. Reset them in
    // alternation after one tenth of a second, never while they're exposed.
    Film drift(float x,float z)const{return labels.sample(xOf(x),zOf(z));}
    void trace(){
        int n=frame%16;
        float clock=TAU*n/16.f;
        alpha=.5f-.5f*cosf(clock);
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            int k=i+W*j;
            Film q=a[k];float x=xAt(i),z=zAt(j),u=q.u,v=q.v;
            float travel=ratio*steps*ss(.0005f,.041f,q.h);
            auto half=a.sample(i-u*travel*.5f,j-v*travel*.5f);
            Film p=labels.sample(i-half.u*travel,j-half.v*travel);
            if(n==0||i+j==0||q.h<.0005f){p.h=x;p.u=z;}
            if(n==8||i+j==0||q.h<.0005f){p.v=x;p.f=z;}
            corrected[k]=p;
        }
        swap(corrected,labels);
    }
    Film sample(float s,V p)const{
        float f=clip((s-14)*24,max(.0f,float(frame-Samples+1)),float(frame));
        int i=int(f),j=min(frame,i+1);
        float x=xOf(p.x),z=zOf(p.z);
        return mix(atlas[i%Samples].sample(x,z),atlas[j%Samples].sample(x,z),f-i);
    }
    void seek(int n){
        if(frame<0||n<frame)start();
        while(frame<n){
            for(int j=0;j<steps;j++){
                clock=(frame*steps+j)*dt;
                advance();
            }
            ++frame;clock=frame/(24*rate);trace();atlas[frame%Samples]=a;
        }
    }
};
inline Sheet water;
}
