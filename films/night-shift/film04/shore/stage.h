#pragma once
#include "api.h"
inline const V sunlight=un(V(-.62f,.78f,.55f));
struct Camera{
    V p,r,u,f;
    int w,h;float F,cx,cy;
    float focus=12.f,iris=.11f;
    Camera()=default;
    Camera(int w,int h,V eye,V target,float lens,float roll=0,float vertical=.5f):
            p(eye),f(un(target-eye)),w(w),h(h),F(lens*w),cx(w*.5f),cy(h*vertical),focus(len(target-eye)){
        V ar=un(cross(Y,f)),au=un(cross(f,ar));
        r=ar*cosf(roll)+au*sinf(roll);u=au*cosf(roll)-ar*sinf(roll);
    }
    Camera(int w,int h,V eye,float yaw,float pitch,float roll,float lens,float vertical=.5f):
            Camera(w,h,eye,eye+V(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)),lens,roll,vertical){}
    Camera scaled(int scale)const{auto t=*this;t.w*=scale;t.h*=scale;t.F*=scale;t.cx*=scale;t.cy*=scale;return t;}
    V ray(float x,float y)const{return f+r*((x-cx)/F)+u*((cy-y)/F);}
    V project(V v)const{v-=p;float z=dot(v,f);return {cx+F*dot(v,r)/z,cy-F*dot(v,u)/z,z};}
};
struct Frame{
    int w,h;
    Pic color;Mask z;
    Frame(int w,int h):w(w),h(h),color(w,h),z(w,h){}
};
struct FilmTri{
    PN a,b,c;
    M m;
};
struct Stage{
    Camera cam;float s;int w,h;
    vector<FilmTri> faces;
    Stage(const Camera& c,float s=0):cam(c),s(s),w(c.w),h(c.h){faces.reserve(160000);}
    bool visible(V p,float radius)const{
        p-=cam.p;float z=dot(p,cam.f);if(z+radius<.005f)return false;
        float x=dot(p,cam.r),y=dot(p,cam.u);
        return abs(x)*cam.F<z*cam.cx+1.45f*radius*cam.F&&
               y*cam.F<z*cam.cy+1.45f*radius*cam.F&&-y*cam.F<z*(h-cam.cy)+1.45f*radius*cam.F;
    }
    void facet(PN a,PN b,PN c,M m){faces.push_back({a,b,c,m});}
    void smooth(V a,V b,V c,V na,V nb,V nc,M m){facet({a,na},{b,nb,1,0},{c,nc,0,1},m);}
    void tri(V a,V b,V c,M m){
        V n=un(cross(b-a,c-a));facet({a,n},{b,n,len(b-a),0},{c,n,0,len(c-a)},m);
    }
    void quad(V a,V b,V c,V d,M m){
        float w=len(b-a),h=len(d-a);
        V n=un(cross(c-a,d-b));
        facet({a,n},{b,n,w,0},{c,n,w,h},m);facet({a,n},{c,n,w,h},{d,n,0,h},m);
    }
    void quadUV(V a,V b,V c,V d,M m,float u,float v,float w,float h){
        V n=un(cross(c-a,d-b));facet({a,n,u,v},{b,n,u+w,v},{c,n,u+w,v+h},m);
        facet({a,n,u,v},{c,n,u+w,v+h},{d,n,u,v+h},m);
    }
    void face(V center,V u,V v,M m){V a=center-(u+v)*.5f;quad(a,a+u,a+u+v,a+v,m);}
    void block(V p,V u,V v,V w,M m){
        for(float d:{-.5f,.5f}){face(p+u*d,v,w,m);face(p+v*d,u,w,m);face(p+w*d,u,v,m);}
    }
    void box(V p,V size,M m){block(p,X*size.x,Y*size.y,Z*size.z,m);}
    void wire(V a,V b,float d,M m){
        if(len2(a-b)<1e-11f)return;
        V u=un(cross(b-a,cam.p-a))*d;
        face((a+b)*.5f,b-a,u,m);
    }
    void cable(V a,V b,float sag,float d,M m,int n=11){
        V p=a;for(int i=1;i<=n;i++){float t=float(i)/n;V q=mix(a,b,t)-Y*(4*t*(1-t)*sag);wire(p,q,d,m);p=q;}
    }
    void cyl(V a,V b,float r,M m,int n=10,float r2=-1,bool caps=true){
        if(r2<0)r2=r;
        V f=un(b-a),u=ortho(f),v=cross(f,u);
        float sl=(r-r2)/max(.000001f,len(b-a));
        V x=u,N=un(x+f*sl);
        for(int i=1;i<=n;i++){
            float t=TAU*i/n;V y=u*cosf(t)+v*sinf(t),Q=un(y+f*sl);
            PN p0{a+x*r,N,(i-1.f)/n,0},p1{a+y*r,Q,i/float(n),0};
            PN p2{b+y*r2,Q,i/float(n),1},p3{b+x*r2,N,(i-1.f)/n,1};
            facet(p0,p1,p2,m);facet(p0,p2,p3,m);
            if(caps){tri(a,p1.p,p0.p,m);tri(b,p3.p,p2.p,m);}
            x=y;N=Q;
        }
    }
    void oval(V p,V u,V v,V w,M m,int n=14,int lat=9){
        V ru=u/max(1e-12f,len2(u)),rv=v/max(1e-12f,len2(v)),rw=w/max(1e-12f,len2(w));
        for(int j=0;j<lat;j++){
            float lo=PI*(j/float(lat)-.5f),hi=lo+PI/lat;
            V a=p+v*sinf(lo),b=p+v*sinf(hi);float l=cosf(lo),k=cosf(hi);
            V na=rv*sinf(lo),nb=rv*sinf(hi);
            PN A{a+u*l,un(na+ru*l),0,j/float(lat)},B{b+u*k,un(nb+ru*k),0,(j+1.f)/lat};
            for(int i=1;i<=n;i++){
                float t=TAU*i/n;V x=u*cosf(t)+w*sinf(t),nn=ru*cosf(t)+rw*sinf(t);
                PN C{a+x*l,un(na+nn*l),i/float(n),j/float(lat)},D{b+x*k,un(nb+nn*k),i/float(n),(j+1.f)/lat};
                if(j>0)facet(A,C,B,m);if(j<lat-1)facet(B,C,D,m);
                A=C;B=D;
            }
        }
    }
    void ell(V p,V d,M m,int n=14){oval(p,X*d.x,Y*d.y,Z*d.z,m,n,max(5,n*2/3));}
    void rim(V p,V u,V v,float r,float d,M m,int n=24){
        V a=p+u*r;
        for(int i=1;i<=n;i++){float t=TAU*i/n;V b=p+(u*cosf(t)+v*sinf(t))*r;wire(a,b,d,m);a=b;}
    }
};
