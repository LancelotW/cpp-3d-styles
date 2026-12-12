#pragma once
#include "loaf.h"
namespace pompeii {
struct Image {
    int w,h;vector<float> z;vector<V> l;vector<int> id;
    Image(int w,int h):w(w),h(h),z(w*h,0),l(w*h),id(w*h,-1){}
    V sample(float x,float y)const{
        x=min(w-1.004f,max(0.f,x));y=min(h-1.004f,max(0.f,y));
        int i=int(x),j=int(y);float u=x-i,v=y-j;int k=i+w*j;
        return mix(mix(l[k],l[k+1],u),mix(l[k+w],l[k+w+1],u),v);
    }
};
// Orthographic shadows and the photographed negative share a subpixel
// scan converter. Perspective depth is reciprocal along the viewing axis.
template<bool ortho>
inline void fill(vector<float>&depth,int*number,int w,int h,V a,V b,V c,int id){
    int xl=max(0,int(ceilf(min({a.x,b.x,c.x})-.0001f)));
    int xh=min(w-1,int(floorf(max({a.x,b.x,c.x})+.0001f)));
    int yl=max(0,int(ceilf(min({a.y,b.y,c.y})-.0001f)));
    int yh=min(h-1,int(floorf(max({a.y,b.y,c.y})+.0001f)));
    if(xh<xl||yh<yl)return;
    V e=b-a,f=c-a;
    float d=e.x*f.y-e.y*f.x;if(abs(d)<1e-8f)return;
    float dx=f.y/d,dy=-f.x/d,ex=-e.y/d,ey=e.x/d;
    float dp=e.z*dx+f.z*ex,ox=xl-a.x;
    float idx=abs(dx)>1e-10f?1.f/dx:0.f,iex=abs(ex)>1e-10f?1.f/ex:0.f,ifx=abs(dx+ex)>1e-10f?-1.f/(dx+ex):0.f;
    for(int y=yl;y<=yh;y++){
        float row=y-a.y,p=ox*dx+row*dy,q=ox*ex+row*ey,base=a.z+p*e.z+q*f.z;
        int left=0,right=xh-xl;
        if(right>14){
            float l=0,hi=right;
            auto chop=[&](float a,float inv){float x=(-.000006f-a)*inv;if(inv>0)l=max(l,x);else if(inv<0)hi=min(hi,x);};
            chop(p,idx);chop(q,iex);chop(1-p-q,ifx);
            if(hi<l-.0003f)continue;
            left=max(0,int(l)-1);right=min(right,int(hi)+1);
        }
        int k=y*w+xl;
        auto covered=[&](int i){
            float u=p+i*dx,v=q+i*ex;
            return u>=-2.5e-6f&&v>=-2.5e-6f&&u+v<=1.0000025f;
        };
        auto store=[&](int i){
            float value=base+i*dp;
            if(ortho)depth[k+i]=max(value,depth[k+i]);
            else if(value>depth[k+i]){depth[k+i]=value;number[k+i]=id;}
        };
        // Coverage is convex on a scan line. Test its two margins exactly
        // and let the vectorised depth loop handle a confirmed interior.
        if(right-left>21&&covered(left+3)&&covered(right-3)){
            for(int i=left;i<left+3;i++)if(covered(i))store(i);
            for(int i=left+3;i<=right-3;i++)store(i);
            for(int i=right-2;i<=right;i++)if(covered(i))store(i);
        }else for(int i=left;i<=right;i++)if(covered(i))store(i);
    }
}
inline void expose(const Scene&s,const Lens&c,Image&b){
    float kx=(max(c.cx,b.w-c.cx)+.5f)/c.f,ky=(max(c.cy,b.h-c.cy)+.5f)/c.f;
    constexpr float near=.050f;
    for(int i=0;i<int(s.faces.size());i++){
        auto&t=s.faces[i];if(t.m.tex==POUR)continue;V l=c.view(t.a),m=c.view(t.b),r=c.view(t.c);
        if(max({l.z,m.z,r.z})<near)continue;
        if((l.x>l.z*kx&&m.x>m.z*kx&&r.x>r.z*kx)||(l.x<-l.z*kx&&m.x<-m.z*kx&&r.x<-r.z*kx)||
           (l.y>l.z*ky&&m.y>m.z*ky&&r.y>r.z*ky)||(l.y<-l.z*ky&&m.y<-m.z*ky&&r.y<-r.z*ky))continue;
        if(min({l.z,m.z,r.z})>=near){fill<false>(b.z,b.id.data(),b.w,b.h,c.project(l),c.project(m),c.project(r),i);continue;}
        V p[]={l,m,r,l},v[5];int n=0;
        for(int j=0;j<3;j++){
            if(p[j].z>=near)v[n++]=c.project(p[j]);
            if((p[j].z>=near)!=(p[j+1].z>=near)){
                V q=mix(p[j],p[j+1],(near-p[j].z)/(p[j+1].z-p[j].z));q.z=near;v[n++]=c.project(q);
            }
        }
        for(int j=1;j<n-1;j++)fill<false>(b.z,b.id.data(),b.w,b.h,v[0],v[j],v[j+1],i);
    }
}
struct ShadeMap {
    V dir,u,v,centre;
    int n;float scale;vector<float>d;
    ShadeMap(const Scene&s,V direction,V ctr,int n,float span):dir(norm(direction)),centre(ctr),n(n),scale(n/span),d(n*n,-190.f){
        u=axis(dir);v=cross(u,dir);
        for(auto&t:s.faces){
            if(t.m.tex==POUR||t.m.tex==WET||t.m.tex==SHADE||t.m.tex==CEILING||t.m.tex==WALL||t.m.tex==FRESCO||t.m.tex==STUCCO||t.m.tex==OVENBRICK||t.m.emit>0)continue;
            V a=project(t.a),b=project(t.b),c=project(t.c);
            if(max({a.x,b.x,c.x})<0||min({a.x,b.x,c.x})>=n||max({a.y,b.y,c.y})<0||min({a.y,b.y,c.y})>=n)continue;
            fill<true>(d,nullptr,n,n,a,b,c,0);
        }
    }
    V project(V p)const{
        p-=centre;return {dot(p,u)*scale+.5f*n,dot(p,v)*scale+.5f*n,dot(p,dir)};
    }
    float lit(V p,float cosine,bool softer=false)const{
        V q=project(p);
        int x=int(q.x),y=int(q.y);
        if(x<2||y<2||x>=n-3||y>=n-3)return 1;
        float a=q.x-x,b=q.y-y;
        float edge=min(min(q.x,q.y),min(n-1-q.x,n-1-q.y));
        float support=smooth(2.f,.132f*n,edge);
        const float*row=d.data()+y*n+x;
        float z=q.z+min(6.6f,(softer?1.57f:.88f)/max(.129f,abs(cosine)))/scale;
        if(!softer){
            float l=lerp(row[0]<z,row[1]<z,a),h=lerp(row[n]<z,row[n+1]<z,a);
            return lerp(1.f,lerp(l,h,b),support);
        }
        float c0=(row[-n-1]<z)*(1-a)+(row[-n]<z)+(row[-n+1]<z)+(row[-n+2]<z)*a;
        float c1=(row[-1]<z)*(1-a)+(row[0]<z)+(row[1]<z)+(row[2]<z)*a;
        float c2=(row[n-1]<z)*(1-a)+(row[n]<z)+(row[n+1]<z)+(row[n+2]<z)*a;
        float c3=(row[2*n-1]<z)*(1-a)+(row[2*n]<z)+(row[2*n+1]<z)+(row[2*n+2]<z)*a;
        return lerp(1.f,((1-b)*c0+c1+c2+b*c3)/9,support);
    }
};
inline V shadingNormal(const Face&t,V p){
    V db=t.nb-t.na,dc=t.nc-t.na;
    if(dot(db,db)+dot(dc,dc)<.00000001f)return t.na;
    V e=t.b-t.a,f=t.c-t.a,r=p-t.a;
    V k=cross(e,f);float den=dot(k,k);
    if(den<1e-22f)return t.na;
    float a=dot(cross(r,f),k)/den,b=dot(cross(e,r),k)/den;
    return norm(t.na+db*a+dc*b);
}
inline float obstruction(const Image&b,int x,int y,float inv,float footprint){
    int w=b.w,k=x+y*w;
    float scale=1.f/max(1.e-5f,footprint),amount=0;
    // A near contact and a wide one, kept on fixed axes so steel edges
    // do not sparkle when a polished part turns fractionally in a rack.
    for(int i=0;i<2;i++){
        float span=(i?.41f:.071f),sz=span*scale;
        int r=min(i?46:19,max(1,int(sz+.5f)));
        if(x<r||y<r||x+r>=w||y+r>=b.h)continue;
        int u=r*w,d=i?(r*w+r):r,e=i?(r*w-r):u;
        float delta=inv*inv*(i?8.f:7.f)*span;
        auto occ=[&](int ofs){
            float z=b.z[k+ofs]-inv;
            return sat(z*9/delta-.116f)*sat(1.f-z/delta);
        };
        float boundary=min(min(x,y),min(b.w-1-x,b.h-1-y));
        amount+=.134f*smooth(r-1.f,r*1.9f,boundary)*(occ(d)+occ(-d)+occ(e)+occ(-e));
    }
    return max(.28f,1-amount);
}
}
