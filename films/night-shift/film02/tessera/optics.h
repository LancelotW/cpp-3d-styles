#pragma once
#include "stage.h"
namespace solaire {
// Z buffer and parallel projection for the hard afternoon light use one
// scan converter. Store facet IDs and shade only once the room is built.
template<bool sunlight> inline void raster(vector<float>&z,int*ids,int w,int h,V a,V b,V c,int id){
    V lo=less(a,less(b,c)),hi=more(a,more(b,c));
    int x0=max(0,int(ceilf(lo.x-.0001f))),y0=max(0,int(ceilf(lo.y-.0001f)));
    int x1=min(w-1,int(floorf(hi.x+.0001f))),y1=min(h-1,int(floorf(hi.y+.0001f)));
    if(x0>x1||y0>y1)return;
    V e=b-a,f=c-a;float det=e.x*f.y-e.y*f.x;
    if(abs(det)<1e-9f)return;
    float inv=1/det;
    float dx=f.y*inv,dy=-f.x*inv,ex=-e.y*inv,ey=e.x*inv;
    float iz=e.z*dx+f.z*ex;
    float dx0=x0-a.x;
    float idx=abs(dx)>1e-10f?1.f/dx:0.f,iex=abs(ex)>1e-10f?1.f/ex:0.f,ifx=abs(dx+ex)>1e-10f?-1.f/(dx+ex):0.f;
    for(int y=y0;y<=y1;y++){
        float qy=y-a.y;
        float s=dx0*dx+qy*dy,t=dx0*ex+qy*ey;
        float dep=a.z+s*e.z+t*f.z;
        int row=x0+y*w;
        int left=0,right=x1-x0;
        if(right>14){
            float mn=0,mx=right;
            auto trim=[&](float a,float div){
                float p=(-.000003f-a)*div;
                if(div<0)mx=min(mx,p);else if(div>0)mn=max(mn,p);
            };
            trim(s,idx);trim(t,iex);trim(1-s-t,ifx);
            if(mx<mn-.0002f)continue;
            left=max(0,int(mn)-1);right=min(right,int(mx)+1);
        }
        for(int k=left;k<=right;k++){
            float u=s+k*dx,v=t+k*ex;
            if(u>=-1.6e-6f&&v>=-1.6e-6f&&u+v<=1.0000016f){
                int j=row+k;
                float d=dep+iz*k;
                if(sunlight)z[j]=max(z[j],d);
                else if(d>z[j]){ids[j]=id;z[j]=d;}
            }
        }
    }
}
enum View { DIRECT, FLOOR_VIEW, DOOR_VIEW, LIFT_VIEW };
inline void exposeFacets(Frame&b,const Scene&s,const Lens&l,View mode){
    float kx=(.501f*b.w)/l.f,ky=(.502f*b.h+abs(l.cy-b.h*.5f))/l.f;
    constexpr float near=.035f;
    for(int j=0;j<(int)s.faces.size();j++){
        const auto&t=s.faces[j];
        if(mode==FLOOR_VIEW&&(t.m.texture==FLOOR||max({t.a.y,t.b.y,t.c.y})<.00012f))continue;
        if(mode==DOOR_VIEW&&max({t.a.z,t.b.z,t.c.z})<.145f)continue;
        if(mode==LIFT_VIEW&&min({t.a.z,t.b.z,t.c.z})>8.793f)continue;
        V a=l.view(t.a),b0=l.view(t.b),c=l.view(t.c);
        if(max({a.z,b0.z,c.z})<near)continue;
        if((a.x>a.z*kx&&b0.x>b0.z*kx&&c.x>c.z*kx)||
            (a.x<-a.z*kx&&b0.x<-b0.z*kx&&c.x<-c.z*kx)||
            (a.y>a.z*ky&&b0.y>b0.z*ky&&c.y>c.z*ky)||
            (a.y<-a.z*ky&&b0.y<-b0.z*ky&&c.y<-c.z*ky))continue;
        if(min({a.z,b0.z,c.z})>=near){
            raster<false>(b.inv,b.id.data(),l.w,l.h,l.screen(a),l.screen(b0),l.screen(c),j);continue;
        }
        V p[4]={a,b0,c,a},v[5];int n=0;
        for(int i=0;i<3;i++){
            if(p[i].z>=near)v[n++]=l.screen(p[i]);
            if((p[i].z>=near)!=(p[i+1].z>=near)){
                V q=mix(p[i],p[i+1],(near-p[i].z)/(p[i+1].z-p[i].z));q.z=near;v[n++]=l.screen(q);
            }
        }
        for(int i=1;i+1<n;i++)raster<false>(b.inv,b.id.data(),l.w,l.h,v[0],v[i],v[i+1],j);
    }
}
struct Sunshine {
    V u,v,ctr;int w,h;float scale;
    vector<float>d;
    Sunshine(const Scene&s,const Stage&a){
        u=norm(cross(sun,Y));v=cross(u,sun);
        // Keep enough silver halide to hold the little shadows under
        // the individual teeth. A much tighter gate is used for the macro.
        w=min(4256,max(2056,int(s.width*1.91f)));h=int(.701f*w);
        ctr={0,.389,4.49};scale=w/8.39f;
        if(a.shot==0){
            ctr=a.machine+X*.468f+Y*.029f;
            w=min(3376,max(1640,int(s.width*1.37f)));h=int(.882f*w);
            scale=w/1.172f;
        }else if(a.shot==5){ctr={-.58,1.18,4.49};scale=w/13.88f;}
        d.assign(w*h,-100.f);
        for(const auto&t:s.faces){
            if(t.m.texture==FLOOR||t.m.texture==GLASS||t.m.emit>=1)continue;
            V a=coord(t.a),b=coord(t.b),c=coord(t.c);
            raster<true>(d,nullptr,w,h,a,b,c,0);
        }
    }
    V coord(V p)const{
        p-=ctr;
        return {w*.5f+scale*dot(p,u),h*.5f+scale*dot(p,v),dot(p,sun)};
    }
    float visibility(V p,float nl)const{
        V q=coord(p);int i=int(q.x),j=int(q.y);
        if(i<3||j<3||i>=w-4||j>=h-4){
            if(p.z>0){
                float y=p.y-p.z*sun.y/sun.z,x=p.x-p.z*sun.x/sun.z;
                return (abs(x)<5.80f&&y<3.78f)?1:0;
            }
            return 1;
        }
        float z=q.z+max(.00028f,min(5.6f,1.34f/max(.135f,abs(nl)))/scale);
        const float*r=d.data()+j*w+i;
        float a=q.x-i,b=q.y-j;
        float k0=(r[-w-1]<z)*(1-a)+(r[-w]<z)+(r[-w+1]<z)+(r[-w+2]<z)*a;
        float k1=(r[-1]<z)*(1-a)+(r[0]<z)+(r[1]<z)+(r[2]<z)*a;
        float k2=(r[w-1]<z)*(1-a)+(r[w]<z)+(r[w+1]<z)+(r[w+2]<z)*a;
        float k3=(r[w+w-1]<z)*(1-a)+(r[w+w]<z)+(r[w+w+1]<z)+(r[w+w+2]<z)*a;
        return ((1-b)*k0+k1+k2+b*k3)*(1.f/9);
    }
};
// Occlusion and polishing are deposited in floor space. Rebuild from the
// continuous trajectory for every seek, independent of the shot and process.
struct Ground {
    static constexpr int n=1792;
    static constexpr float m=n/12.f;
    vector<float> contact,polish;
    Ground(const Scene&s,const Stage&a):contact(n*n,1),polish(n*n,0){
        for(const auto&c:s.contacts){
            float x=(c.p.x+6)*m,y=(c.p.z+.4f)*m,r=max(1.f,c.rx*m),b=max(1.f,c.rz*m);
            int i0=max(0,int(x-r)),i1=min(n-1,int(x+r+1));
            int j0=max(0,int(y-b)),j1=min(n-1,int(y+b+1));
            for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
                float v=sq((i-x)/r)+sq((j-y)/b);
                contact[j*n+i]*=1-sat(c.strength)*sq(sat(1-v));
            }
        }
        auto stroke=[&](V a,V b){
            a={a.x+6,0,a.z+.4f};b={b.x+6,0,b.z+.4f};a*=m;b*=m;
            V d=b-a;float iv=1/max(.00002f,dot(d,d));float width=.176f*m;
            int i0=max(0,int(min(a.x,b.x)-width)),i1=min(n-1,int(max(a.x,b.x)+width+1));
            int j0=max(0,int(min(a.z,b.z)-width)),j1=min(n-1,int(max(a.z,b.z)+width+1));
            for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
                V e=V(i,0,j)-a;float dist=length(e-d*sat(dot(e,d)*iv))/m;
                float f=step(.175f,.145f,dist)*(.954f+.046f*cosf(dist*148.f));
                polish[j*n+i]=max(polish[j*n+i],f);
            }
        };
        if(!a.trail.empty())for(int wheel:{0,1}){
            V first=a.trail.front()[wheel];
            stroke(first+V(-.72,0,1.03),first);
            for(size_t i=1;i<a.trail.size();i++)stroke(a.trail[i-1][wheel],a.trail[i][wheel]);
        }
    }
    float sample(const vector<float>&p,V pt)const{
        float x=max(.0f,min(n-1.002f,(pt.x+6)*m)),z=max(.0f,min(n-1.002f,(pt.z+.4f)*m));
        int i=int(x),j=int(z);const float*q=p.data()+j*n+i;x-=i;z-=j;
        return lerp(lerp(q[0],q[1],x),lerp(q[n],q[n+1],x),z);
    }
};
inline V adjustedNormal(const Facet&t,V p,V ray){
    V n=t.na;
    if(t.na.x!=t.nb.x||t.na.y!=t.nb.y||t.na.z!=t.nb.z||t.na.x!=t.nc.x||t.na.y!=t.nc.y||t.na.z!=t.nc.z){
        V u=t.b-t.a,v=t.c-t.a,delta=p-t.a,f=cross(u,v);float iv=1.f/max(1e-25f,dot(f,f));
        float r=dot(cross(delta,v),f)*iv,s=dot(cross(u,delta),f)*iv;
        n=norm(n+(t.nb-n)*r+(t.nc-n)*s);
    }
    return dot(n,ray)>0?-n:n;
}
inline float occlusion(const Frame&b,const Lens&l,V ray,V n,int x,int y,float z){
    // Three rings cut at the range of the nearest mass.
    float radius=min(float(b.w)*.038f,max(4.f,l.f*.115f/z));
    float sum=0;
    constexpr int N=12;
    constexpr float px[N]={.107f,.021f,-.153f,-.025f,.292f,.272f,-.219f,-.328f,.899f,-.257f,-.968f,.303f};
    constexpr float py[N]={-.035f,.145f,.037f,-.156f,-.259f,.29f,.342f,-.311f,.322f,.964f,-.286f,-.942f};
    float nz=dot(n,ray),nx=dot(n,l.right),ny=-dot(n,l.up);
    for(int k=0;k<N;k++){
        int dx=int(roundf(px[k]*radius)),dy=int(roundf(py[k]*radius));
        if((unsigned)(x+dx)>=(unsigned)b.w||(unsigned)(y+dy)>=(unsigned)b.h)continue;
        float inv=b.inv[(y+dy)*b.w+x+dx];
        if(inv<.0001f)continue;
        float v=1/inv,dz=v-z,sc=v/l.f;
        float q=dz*nz+sc*(dx*nx+dy*ny);
        float d2=sq(dz)+sq(sc)*(dx*dx+dy*dy);
        if(d2>.124f||q<.00015f)continue;
        float fall=.0156f/(.0156f+d2);
        sum+=sat(q/std::sqrt(d2+1e-9f)-.058f)*fall;
    }
    return max(.21f,1-sum*(1.72f/N));
}
}
