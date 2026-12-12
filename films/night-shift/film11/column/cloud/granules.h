#pragma once
#include "air.h"
namespace vesuvio {
struct alignas(16) Quartet {
    float x=0,y=0,z=0,w=0;
    inline Quartet operator*(float v)const{return {x*v,y*v,z*v,w*v};}
    inline Quartet operator+(Quartet v)const{return {x+v.x,y+v.y,z+v.z,w+v.w};}
    inline Quartet operator-(Quartet v)const{return {x-v.x,y-v.y,z-v.z,w-v.w};}
    inline V xyz()const{return V(x,y,z);}
};
template<class T>
inline T lerpCube(const T* q,int ys,int zs,float a,float b,float c){
    return mix(mix(mix(q[0],q[1],a),mix(q[ys],q[ys+1],a),b),
               mix(mix(q[zs],q[zs+1],a),mix(q[zs+ys],q[zs+ys+1],a),b),c);
}
// Three displacement components, one turbulent scalar. A periodic 3D
// lattice makes it possible to track the same fold at several scales
// and sample it coherently from either side of an advancing billow.
struct alignas(8) Lift {
    float rough,light;
    inline Lift operator*(float m)const{return {rough*m,light*m};}
    inline Lift operator+(Lift q)const{return {rough+q.rough,light+q.light};}
    inline Lift operator-(Lift q)const{return {rough-q.rough,light-q.light};}
};
struct Silt{
    static constexpr int n=128,pitch=n+1,slab=pitch*pitch;
    vector<Quartet> f;
    vector<Lift> mote;
    static constexpr int span=65,plane=span*span;
    inline Lift powder(V p)const{
        int x=int(floorf(p.x)),y=int(floorf(p.y)),z=int(floorf(p.z));
        return lerpCube(mote.data()+(x&63)+(y&63)*span+(z&63)*plane,span,plane,p.x-x,p.y-y,p.z-z);
    }
    inline Quartet curl(V p)const{
        int u=int(floorf(p.x)),v=int(floorf(p.y)),w=int(floorf(p.z));
        return lerpCube(f.data()+(u&127)+pitch*(v&127)+slab*(w&127),pitch,slab,p.x-u,p.y-v,p.z-w);
    }
    Silt():f(slab*pitch){
        RNG gen(1391131);
        for(int n0:{8,16,32,64}){
            int s=n0+1,n2=s*s;
            vector<Quartet> table(n2*s);
            for(int z=0;z<n0;z++)for(int y=0;y<n0;y++)for(int x=0;x<n0;x++)
                table[x+y*s+z*n2]={gen(-1,1),gen(-1,1),gen(-1,1),gen(-1,1)};
            for(int z=0;z<=n0;z++)for(int y=0;y<=n0;y++)for(int x=0;x<=n0;x++)
                if(x==n0||y==n0||z==n0)table[x+y*s+z*n2]=table[x%n0+(y%n0)*s+(z%n0)*n2];
            const float step=float(n0)/n;
            float k=n0==8?.71f:n0==16?.383f:n0==32?.215f:.118f;
            for(int z=0;z<n;z++){
                float w=z*step;int c=int(w);
                for(int y=0;y<n;y++){
                    float v=y*step;int b=int(v);
                    for(int x=0;x<n;x++){
                        float u=x*step;int a=int(u),i=x+y*pitch+z*slab;
                        Quartet local=lerpCube(table.data()+a+b*s+c*n2,s,n2,sm(u-a),sm(v-b),sm(w-c));
                        f[i]=f[i]+local*k;
                    }
                }
            }
        }
        // Close packing of distinct convective cells. Both nearest
        // neighbours matter near the furrow separating adjacent cells.
        constexpr int order=8;
        V cells[order*order*order];
        for(V& q:cells)q={gen(.09f,.91f),gen(.09f,.91f),gen(.09f,.91f)};
        for(int z=0;z<n;z++)for(int y=0;y<n;y++)for(int x=0;x<n;x++){
            int i=x+y*pitch+z*slab;
            V p=V(x,y,z)*(float(order)/n)+f[i].xyz()*.234f;
            int a=floorf(p.x),b=floorf(p.y),c=floorf(p.z);
            float m=10.f,k=10.f;
            for(int dz=c-1;dz<=c+1;dz++)for(int dy=b-1;dy<=b+1;dy++)for(int dx=a-1;dx<=a+1;dx++){
                V centre=V(dx,dy,dz)+cells[(dx&7)+(dy&7)*8+(dz&7)*64];
                float u=len2(centre-p);
                k=min(k,max(m,u));m=min(m,u);
            }
            float ridge=sqrtf(k)-sqrtf(m);
            f[i].w=.689f*f[i].w+(.487f-sqrtf(m))*.879f+(ridge-.179f)*.586f;
        }
        for(int z=0;z<=n;z++)for(int y=0;y<=n;y++)for(int x=0;x<=n;x++)
            if(x==n||y==n||z==n)f[x+y*pitch+z*slab]=f[(x&127)+(y&127)*pitch+(z&127)*slab];
        // Integrate the two smallest bands once. A near sample needs
        // only the local erosion of the boundary and its light response.
        mote.resize(plane*span);
        for(int z=0;z<span;z++)for(int y=0;y<span;y++)for(int x=0;x<span;x++){
            V p=V(x,y,z)*2.f;
            Quartet g=curl(p);
            Quartet r=curl(V(-p.y*2.f,p.z*2.f,-p.x*2.f)+g.xyz()*3.8f+V(17,0,13));
            float erosion=.356f*g.w+.191f*r.w;
            float relief=1.017f-.266f*r.w-.208f*g.w+.138f*(g.x+.42f*r.z);
            mote[x+y*span+z*plane]={erosion,relief};
        }
    }
};
inline const Silt& dust(){static Silt s;return s;}
inline V rotateCloud(V p){
    return {-.7675f*p.x+.2981f*p.y+.5671f*p.z,.5279f*p.x+.794f*p.y+.302f*p.z,
            -.3557f*p.x+.525f*p.y-.772f*p.z};
}
}
