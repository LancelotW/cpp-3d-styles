#pragma once
#include "../pass.hpp"
#include "paving.hpp"

namespace water {
inline V abs3(V a){return {std::abs(a.x),std::abs(a.y),std::abs(a.z)};}
inline float max3(V a){return std::max(a.x,std::max(a.y,a.z));}
inline float norm2(V a){return dot(a,a);}

inline float turbulence(V p,uint32_t seed){
    int i=int(std::floor(p.z));float k=p.z-i;k=k*k*(3-2*k);
    return mix(noise(p.x,p.y,seed+uint32_t(i)*0x9e3779b9u),noise(p.x,p.y,seed+uint32_t(i+1)*0x9e3779b9u),k);
}
// A small periodic density field. The texture travels with the individual
// parcel, before its optical depth is integrated with any neighbouring jets.
struct MistField {
    static constexpr int N=128;
    std::array<float,N*N> data{};
    MistField(){
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            float u=float(i)/N,v=float(j)/N;
            float a=noise(8*u,8*v,761,7),b=noise(16*u+a,16*v-.46f*a,1708,15);
            float c=noise(32*u+b,32*v+.52f*b,724,31),e=noise(64*u,64*v,548,63);
            data[j*N+i]=.63f+.78f*(.33f*a+.31f*b+.24f*c+.12f*e);
        }
    }
    float read(float u,float v)const{
        int i=int(std::floor(u)),j=int(std::floor(v));float a=u-i,b=v-j;
        int i0=i&(N-1),i1=(i+1)&(N-1),j0=(j&(N-1))*N,j1=((j+1)&(N-1))*N;
        return mix(mix(data[j0+i0],data[j0+i1],a),mix(data[j1+i0],data[j1+i1],a),b);
    }
};
struct Vapor {
    struct Cell {
        V source; float optical=0,depth=0;
        void add(V color,float opacity,float z){
            source+=color*opacity;optical+=opacity;depth+=z*opacity;
        }
        Cell operator*(float a)const{return {source*a,optical*a,depth*a};}
        Cell operator+(const Cell &b)const{return {source+b.source,optical+b.optical,depth+b.depth};}
    };
    Scene &s;
    int d,w,h;
    std::vector<Cell> field;
    std::vector<int> lo,hi;
    explicit Vapor(Scene &scene):s(scene),d(s.w>1450?4:3),w(s.w/d+2),h(s.h/d+2),field(w*h),lo(h,w),hi(h,-1){}
    void puff(V p,V axis,float r,V light,float density,float phase=-1,float breakup=0){
        if(density<.0002f||!s.visible(p,r+len(axis)))return;
        V c=s.cam.project(p);
        if(c.z<.025f||c.z<r*.42f)return;
        float k=s.cam.focal/(c.z*d);
        float dx=k*(dot(axis,s.cam.r)-dot(axis,s.cam.f)*(c.x-s.w*.5f)/s.cam.focal);
        float dy=k*(-dot(axis,s.cam.u)-dot(axis,s.cam.f)*(c.y-s.h*.5f)/s.cam.focal);
        float a=k*r,shortR=std::max(.85f,a);
        float longR=std::sqrt(sq(shortR)+dx*dx+dy*dy);
        float length=std::sqrt(dx*dx+dy*dy+1e-8f);
        if(length<.002f){dx=1;dy=0;}else {dx/=length;dy/=length;}
        float sx=std::abs(longR*dx)+std::abs(shortR*dy);
        float sy=std::abs(longR*dy)+std::abs(shortR*dx);
        float cx=c.x/d,cy=c.y/d;
        int x0=std::max(0,int(std::floor(cx-sx))),x1=std::min(w-1,int(std::ceil(cx+sx)));
        int y0=std::max(0,int(std::floor(cy-sy))),y1=std::min(h-1,int(std::ceil(cy+sy)));
        if(x1<x0||y1<y0)return;
        float scale=density*std::min(1.f,sq(a/shortR))*ramp(r*.48f,r*1.53f,c.z);
        float sideZ=std::abs(dot(s.cam.f,axis))+.86f*r;
        float iz=.5f/std::max(.002f,sideZ);
        float dxL=dx/longR,dyL=dy/longR,dxS=dx/shortR,dyS=dy/shortR;
        static const MistField texture;
        bool resolved=phase>=0&&shortR>2.6f;
        float shiftX=phase*128,shiftY=phase*293.f;
        for(int y=y0;y<=y1;y++){
            int row=std::min(s.h-1,y*d)*s.w;
            float A=(x0-cx)*dxL+(y-cy)*dyL,B=(y-cy)*dxS-(x0-cx)*dyS;
            Cell *f=&field[y*w+x0];
            for(int x=x0;x<=x1;x++,f++,A+=dxL,B-=dyS){
                float q=1-A*A-B*B;
                if(q<=0)continue;
                float depth=s.depth[row+std::min(s.w-1,x*d)];
                float attenuation=one(.5f+(depth-c.z)*iz);
                if(attenuation<=0)continue;
                float fines=1.f;
                if(resolved){
                    float u=17.f*A+3.6f*B+shiftX,v=41.f*B+shiftY;
                    fines=texture.read(u,v);
                    if(breakup>.004f){
                        // Dissolving wake seen end-on. Small filaments keep the
                        // downwind edge transparent and break up the core.
                        float micro=texture.read(3.21f*u,2.43f*v);
                        float structure=(fines-1.02f)*7.2f+(micro-1.02f)*3.4f;
                        fines=mix(fines,std::clamp(1.f+structure,.025f,3.f),breakup);
                    }
                }
                f->add(light,attenuation*scale*q*q*fines,c.z);
            }
            lo[y]=std::min(lo[y],x0);hi[y]=std::max(hi[y],x1);
        }
    }
    void finish(){
        // Exhaust leaves a single stationary nozzle pair. Carry a slowly
        // rising three-dimensional eddy through that coherent plume.
        if(s.shot=="again")for(int y=0;y<h;y++)for(int x=lo[y];x<=hi[y];x++){
            Cell &v=field[y*w+x];
            if(v.optical<.0002f)continue;
            float z=v.depth/v.optical;
            V p=s.cam.p+(s.cam.f+s.cam.r*((x*d-s.w*.5f)/s.cam.focal)+s.cam.u*((s.h*.5f-y*d)/s.cam.focal))*z;
            V q=s.car[1].local(p);
            float time=s.time-70;
            V r=V(q.x-.538f+.091f*time,q.y-.197f-.121f*time,(q.z+2.18f+time*.91f)*.50f)*9.1f;
            float curl=turbulence(r*.61f,138);
            V u=r+V(1.91f*curl,1.4f*turbulence(r*.47f,431),.53f*curl);
            float g=.51f*turbulence(u,183)+.31f*turbulence(u*2.16f,193)+.18f*turbulence(u*4.073f,709);
            float m=.101f+2.03f*ramp(.294f,.726f,g);
            v.optical*=m;v.source*=m;v.depth*=m;
        }
        for(int y=0;y<s.h;y++){
            int j=y/d;
            int L=std::max(0,(std::min(lo[j],lo[j+1])-1)*d);
            int R=std::min(s.w,(1+std::max(hi[j],hi[j+1]))*d);
            if(L>=R)continue;
            const Cell *row=field.data()+j*w;
            float b=float(y-j*d)/d;
            for(int x=L;x<R;x++){
                int i=x/d;
                float a=float(x-i*d)/d;
                Cell v=(row[i]*(1-a)+row[i+1]*a)*(1-b)+(row[w+i]*(1-a)+row[w+i+1]*a)*b;
                if(v.optical<.00017f)continue;
                int k=y*s.w+x;
                if((s.depth[k]+.08f)*v.optical<v.depth*.87f)continue;
                float alpha=1.f-1.f/(1.f+v.optical+.52f*sq(v.optical));
                s.image[k]=s.image[k]*(1-alpha)+v.source*(alpha/v.optical);
            }
        }
    }
};

struct Air {
    Scene &s;
    float unit,aperture;
    explicit Air(Scene &scene):s(scene),unit(s.w/2112.f){
        aperture=(s.shot=="rubber"?.00168f:s.shot=="inches"?.00186f:s.shot=="pines"?.0057f:.0031f);
    }
    float softness(float z)const{
        return std::min(unit*10.7f,aperture*s.cam.focal*std::abs(1/std::max(.024f,z)-1/s.cam.focus));
    }
    V scatter(V p,V view,bool mist=false)const{
        // Evaluate the directional phase, so that a pair of headlights behind
        // a wheel lights the cloud up without washing the car itself away.
        V c=V(.035f,.057f,.086f)*(mist?.95f:1.f);
        for(const Lamp &l:s.lamps){
            V d=p-l.p;
            float r2=norm2(d);
            if(r2>l.radius*l.radius)continue;
            float f=one(dot(d,view)/std::sqrt(.001f+r2));
            c+=l.power*((.22f+.93f*f*f*f*f)*sq(1-r2/sq(l.radius))/(2.4f+r2));
        }
        for(auto &car:s.car){
            V q=car.local(p);
            if(q.z>1.74f&&q.z<47.f&&car.lights>.001f){
                float z=q.z-1.81f;
                float x=std::abs(q.x)-.58f;
                float y=q.y-.665f+.033f*z;
                float u=x/(.234f+.33f*z),v=y/(.19f+.124f*z);
                float cone=1.f/(1+sq(u*u+v*v));
                float outer=1.f/(1+.44f*(u*u+v*v));
                float phase=one(dot(car.f,view));
                float back=.21f+.84f*sq(phase)*sq(phase);
                float scatter=(cone+.114f*outer)*back*car.lights*(2.44f/(1+sq(z*.099f)));
                c+=V(1,.926f,.788f)*scatter;
            }
            if(q.z< -1.91f&&q.z>-12.f){
                float z=-q.z-2.12f;
                float x=std::abs(q.x)-.581f,y=q.y-.61f;
                float phase=.49f+.52f*one(-dot(car.f,view));
                float glow=(car.red?.55f:.41f)*(1.f+2.6f*car.brake)*phase/(1+sq(1.25f*z)+sq(2.7f*x)+sq(2.9f*y));
                c+=(mist?V(.51f,.083f,.043f):V(.79f,.104f,.062f))*glow;
            }
        }
        return c;
    }

    void add(int x,int y,float z,V L,float opacity)const{
        if(unsigned(x)>=unsigned(s.w)||unsigned(y)>=unsigned(s.h))return;
        int k=y*s.w+x;
        if(z>s.depth[k]+.0017f)return;
        s.image[k]+=L*opacity;
    }
    void disc(V screen,float radius,V L,float sample=1)const{
        float r=std::max(.80f,radius),r2=r*r;
        int x0=std::max(0,int(std::floor(screen.x-r))),x1=std::min(s.w-1,int(std::ceil(screen.x+r)));
        int y0=std::max(0,int(std::floor(screen.y-r))),y1=std::min(s.h-1,int(std::ceil(screen.y+r)));
        for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
            float w=1-(sq(i+.5f-screen.x)+sq(j+.5f-screen.y))/r2;
            if(w>0)add(i,j,screen.z,L,w*w*sample);
        }
    }
    // Integrate a droplet path over the shutter. Colour is radiance. The flux
    // in an unresolved drop is conserved when it stretches over more pixels.
    void streak(V p,V velocity,float radius,V L,float exposure,float softness=0,float maxExtent=.117f)const{
        V m=s.cam.project(p);
        if(m.z<.034f)return;
        float scale=s.cam.focal/m.z;
        V old=s.prevCam.project(p-velocity*(1.f/48));
        if(old.z<.009f)return;
        V v=(m-old)*exposure;
        float length=std::sqrt(v.x*v.x+v.y*v.y+.000001f);
        float R=std::min(6.f*unit,radius*scale);
        float blur=std::min(11.f*unit,softness);
        float w=std::max(.75f,std::sqrt(sq(R+.51f)+sq(blur)));
        float energy=one((3.1f*R*R)/(1.1f*(length+1.18f*w)*w));
        if(energy*max3(L)<.00075f)return;
        float cap=std::max(9.f,s.w*maxExtent);
        if(length>cap){v*=cap/length;length=cap;}
        if(length<.69f){disc(m,std::max(1.03f,w),L,energy);return;}
        V a=m-v*.5f,b=m+v*.5f;
        if(std::max(a.x,b.x)<-w||std::min(a.x,b.x)>s.w+w||std::max(a.y,b.y)<-w||std::min(a.y,b.y)>s.h+w)return;
        bool vertical=std::abs(v.x)<std::abs(v.y);
        if(vertical){std::swap(a.x,a.y);std::swap(b.x,b.y);}
        if(a.x>b.x)std::swap(a,b);
        float inv=1.f/std::max(.001f,b.x-a.x),slope=(b.y-a.y)*inv;
        int j0=std::max(0,int(std::floor(a.x))),j1=std::min((vertical?s.h:s.w)-1,int(std::ceil(b.x)));
        float width=w*std::sqrt(1+slope*slope),iw=1.f/width;
        V light=L*energy;
        for(int j=j0;j<=j1;j++){
            float u=(j+.5f-a.x)*inv;
            float y=a.y+(b.y-a.y)*u-.5f,z=mix(a.z,b.z,u);
            float end=one(std::min(j+1.f-a.x,b.x-j))*(.127f+.99f*bell(1.99f*(u-.5f)));
            if(width<1.04f){
                int i=int(std::floor(y));
                float q=y-i;
                if(vertical){add(i,j,z,light,(1-q)*end);add(i+1,j,z,light,q*end);}
                else{add(j,i,z,light,(1-q)*end);add(j,i+1,z,light,q*end);}
            } else {
                int i0=int(std::ceil(y-width)),i1=int(std::floor(y+width));
                for(int i=i0;i<=i1;i++){
                    float q=1-sq((i-y)*iw);
                    if(vertical)add(i,j,z,light,q*q*end);
                    else add(j,i,z,light,q*q*end);
                }
            }
        }
    }
};
}
