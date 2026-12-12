#pragma once
#include "plate.h"
namespace dark {
// Obscurance over small and larger solid angles. The rays live in the
// image plane, but comparisons use three-dimensional separation and the
// local surface tangent. Only the neighbours above that tangent occlude.
struct Shelter {
    Mask raw,filtered,depth;
    int W,H;float scale=1;
    void gather(const Gate& s){
        W=(s.w+1)/2;H=(s.h+1)/2;
        raw=Mask(W,H);depth=Mask(W,H);filtered=Mask(W,H);
        const auto& c=s.cam;
        const auto& f=s.plate;
        float focalInv=1.f/c.F;
        // Equivalent physical support shrinks with close focus.
        float reach=min(.823f,.247f*s.lens.lit+.026f);
        int radii[4]={max(1,int(.0027f*s.w)),max(2,int(.0076f*s.w)),max(4,int(.021f*s.w)),max(6,int(.061f*s.w))};
        constexpr int count=8,phases=16;
        int ox[phases][count][4],oy[phases][count][4];
        for(int p=0;p<phases;p++)for(int j=0;j<count;j++)for(int k=0;k<4;k++){
            float u=((j+.924f*p/(phases-1))/count)*TAU;
            float r=radii[k]*(.77f+.482f*::h(p,j,k));
            ox[p][j][k]=int(roundf(r*cosf(u)));oy[p][j][k]=int(roundf(r*sinf(u)));
        }
        for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
            int i=2*x,j=2*y,t=i+j*s.w;
            float z=f.z[t];depth[k]=z;
            if(z>=FAR||z>=s.lens.lit*3.48f){raw[k]=1;continue;}
            float px=z*focalInv;
            V ray=c.ray(i+.5f,j+.5f);
            V n=un(f.n[t]);if(dot(ray,n)>0)n=-n;
            // Dot products are taken in the eye frame.
            float rx=(i+.5f-c.cx)*focalInv,ry=(j+.5f-c.cy)*focalInv;
            float nx=dot(n,c.r),ny=-dot(n,c.u),nz=dot(n,c.f);
            float R=min(reach,.463f*z);
            float r2=1.f/sq(R),occ=0;
            int phase=((x&3)+4*(y&3))*7%16;
            for(int a=0;a<count;a++){
                float q=0;
                for(int b=0;b<4;b++){
                    int dx=ox[phase][a][b],dy=oy[phase][a][b];
                    if(unsigned(i+dx)>=unsigned(s.w)||unsigned(j+dy)>=unsigned(s.h))continue;
                    float w=f.z[t+dx+dy*s.w],dz=w-z;if(abs(dz)>=R)continue;
                    float xg=w*(dx*focalInv)+rx*dz,yg=w*(dy*focalInv)+ry*dz;
                    float d2=xg*xg+yg*yg+dz*dz;
                    float facing=(xg*nx+yg*ny+dz*nz-.082f*px)/sqrtf(d2+1.e-9f);
                    float weight=max(0.f,1-d2*r2);
                    q=max(q,(facing-.053f)*weight);
                }
                occ+=q;
            }
            raw[k]=max(.14f,1.f-1.55f*occ/count);
        }
        for(int j=0,k=0;j<H;j++)for(int i=0;i<W;i++,k++){
            float z=depth[k],di=1.f/(z*.012f+.00041f);
            float total=0,weight=0;
            for(int v=max(0,j-1);v<=min(H-1,j+1);v++)
                for(int u=max(0,i-1);u<=min(W-1,i+1);u++){
                    int idx=u+v*W;
                    float w=1.f/(1.f+sq((depth[idx]-z)*di));
                    total+=w*raw[idx];weight+=w;
                }
            filtered[k]=total/weight;
        }
        raw.reset();
    }
    inline float read(int x,int y,float z)const{
        int i=x>>1,j=y>>1,k=i+j*W;
        if(!(x&1)&&!(y&1))return filtered[k];
        int dx=(x&1)&&i<W-1?1:0,dy=(y&1)&&j<H-1?W:0;
        float q=1.f/(.024f*z+.00024f),v=0,w=0;
        for(int l:{k,k+dx,k+dy,k+dx+dy}){
            float weight=1.f/(1.f+sq((depth[l]-z)*q));
            v+=filtered[l]*weight;w+=weight;
        }
        return (v+.003f)/(w+.003f);
    }
};
}
