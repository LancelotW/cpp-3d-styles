#pragma once
#include "shoal.h"
namespace littoral {
using wash::Swell;
inline float seam(float x,float z,float s){
    return front.seam(x,z);
}
inline float wisp(float x,float z,float s){
    float a=noise(x*1.04f,z*.76f,617)-.5f;
    float b=noise(x*2.66f+.62f*a,z*2.13f+.61f*a,621)-.5f;
    float c=noise(x*4.35f+.74f*b,z*5.13f+1.36f*a,8)-.5f;
    float d=sinf(1.91f*x+6.64f*z+3.2f*a+2.4f*b+.73f*s);
    return a*1.15f+b*.59f+c*.24f+d*.167f;
}
inline Swell shore(float x,float z,float s){
    float edge=seam(x,z,s);
    Swell far={-.29f,-1,0};
    if(edge>.0004f)far=wash::elevation(x,z,wash::tide.row(x),s);
    if(edge>=.999f)return far;
    auto q=front.film(x,z);
    if(q.h<.002f&&edge<.005f)return {ground(x,z)-.014f,-1,0};
    float beach=ground(x,z),bottom=beach+honey::dent(x,z,s);
    float fill=ss(.012f,.17f,q.h),stir=ss(3.f,35.f,sqrtf(q.speed2()));
    Film uv=front.phase(x,z);
    float froth=ss(.02f,.82f,q.f);
    float wave=mix(wisp(uv.v,uv.f,s),wisp(uv.h,uv.u,s),water.alpha);
    float reach=ss(.04f,.6f,q.h);
    float ripple=(.046f+.064f*reach+.128f*stir*froth)*wave*fill;
    float lift=(.009f+.013f*stir)*ss(.003f,.036f,q.h)*ss(.27f,.035f,q.h);
    float displacement=ss(.045f,.0f,q.h)*(.015f*noise(5.11f*x,5.71f*z,117)-.006f);
    // Submillimetre wrinkles above the resolved moving wetting front.
    V contact=shoal.contact(V(x,0,z));
    float run=ss(.039f,.9f,q.h)*stir;
    auto crest=front.roller(x,z);
    float climb=crest.h*(1+wave*.083f);
    float y=bottom+q.h+ripple+lift+displacement+contact.x*(1+.36f*wave)*(1-.75f*ss(.21f,.77f,crest.u))+.081f*run*wave+climb;
    float toss=(.219f*crest.f+.076f*crest.u)*ss(2.2f,.71f,abs(crest.v));
    return {mix(y,far.y,edge),mix(max(0.f,q.f+.13f*wave+.67f*contact.y+.64f*crest.u),far.foam,edge),toss};
}
struct Surface: wash::Surface{
    void clipView(const Camera&cam){
        limits(cam);
        // The high-water zone may enter even at the lower corners of the
        // sensor. Start below the lens, omitting dry rows before projection.
        nearLimit=.06f;
        farLimit=max(farLimit,4.f);
    }
    void build(const Camera&cam,float s,Raster& buffer){
        float half=cam.w*.5f/cam.F;
        stride=int(142+273*half+min(273.f,cam.w*.152f))|1;
        v.reserve(stride*612);
        const int n=stride;
        int rows=0;
        for(float a=nearLimit;a<=farLimit;){
            V p0=cam.p+along*a;p0.y=0;
            float plane=a*axial-cam.f.y*cam.p.y;
            float step=max(.028f,abs(plane)*(.00214f+.01f*ss(28.f,106.f,a)));
            if(a>520.f)step=max(step,.019f*a);
            a+=step;
            float span=max(.09f,(plane+abs(cam.f.y)*3.42f+.29f)*half*1.053f);
            if(p0.z+abs(right.z)*span<-10.73f){
                if(rows==0)continue;
                if(along.z<-.6f)break;
            }
            rows++;
            for(int k=0;k<n;k++){
                float t=(k*2.f/(n-1)-1)*span;
                V p=p0+right*t;
                auto y=shore(p.x,p.z,s);
                p.y=y.y;p+=front.d*y.travel;
                v.push_back({p,Y,y.foam});
            }
        }
        if(rows<2)return;
        vector<ScreenVertex> last(n),current(n);
        for(int j=0;j<rows;j++){
            for(int k=0;k<n;k++){
                int i=j*n+k;auto&a=v[i];
                V dx=v[i+(k<n-1)].p-v[i-(k>0)].p,dz=v[i+(j<rows-1)*n].p-v[i-(j>0)*n].p;
                a.n=un(cross(dz,dx));
                V q=cam.project(a.p);current[k]={q.x,q.y,q.z>.04f?1.f/q.z:0.f,0,0};
            }
            if(j!=0){
                for(int k=0;k<n-1;k++){
                    int base=(j-1)*n+k,opp=base+n+1;
                    if(max(max(v[base].foam,v[opp].foam),max(v[base+n].foam,v[base+1].foam))<0.f)continue;
                    auto a=last[k],b=last[k+1],c=current[k],d=current[k+1];
                    if(min(min(a.z,b.z),min(c.z,d.z))<=0)continue;
                    if(max(max(a.y,b.y),max(c.y,d.y))<0||min(min(a.y,b.y),min(c.y,d.y))>cam.h)continue;
                    b.u=b.z;c.v=c.z;
                    buffer.triangle(a,b,c,base+1);
                    b.u=0;c.v=0;c.u=c.z;b.v=b.z;
                    buffer.triangle(d,c,b,-opp-1);
                }
            }
            swap(last,current);
        }
    }

};
}
