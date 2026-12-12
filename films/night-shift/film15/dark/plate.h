#pragma once
#include "camera.h"
#include "filament.h"
#include "../blue/skin/skin.h"

namespace dark {
// The main gate and the lamps use the same clipped perspective projection.
// Dynamic, double-sided triangles are consumed immediately, even on a day
// when several million small animals pass through the field of view.
struct Record {
    V uv,velocity;float rough=0,trans=0;int tag=0,object=WHALE;
};
inline V local(const Camera& c,V p){
    p-=c.p;return V(dot(p,c.r),dot(p,c.u),dot(p,c.f));
}
struct Imprint {
    Camera cam;
    Frame *plate=nullptr;Image<Record> *record=nullptr;
    Mask shadow;
    Filament fine;
    float near=.004f;
    float *z=nullptr;
    int W=0,H=0;
    size_t faces=0;
    void init(const Camera& c,Frame* f=nullptr,Image<Record>* data=nullptr) {
        cam=c;plate=f;record=data;W=c.w;H=c.h;
        if(plate)z=plate->z.a.data();
        else{shadow=Mask(W,H);std::fill(shadow.a.begin(),shadow.a.end(),FAR);z=shadow.a.data();}
    }
    inline Vertex clipAt(const Vertex& a,const Vertex& b)const{
        float q=(near-a.p.z)/(b.p.z-a.p.z);
        Vertex x{mix(a.p,b.p,q),mix(a.n,b.n,q),mix(a.uv,b.uv,q)};
        x.p.z=near;return x;
    }
    template<bool light>inline void ink(const Vertex& a,const Vertex& b,const Vertex& c,
                                  const Mat& m,int part,V velocity){
        float A=1/a.p.z,B=1/b.p.z,C=1/c.p.z;
        float ax=cam.cx-.5f+cam.F*a.p.x*A,ay=cam.cy-.5f-cam.F*a.p.y*A;
        float bx=cam.cx-.5f+cam.F*b.p.x*B,by=cam.cy-.5f-cam.F*b.p.y*B;
        float cx=cam.cx-.5f+cam.F*c.p.x*C,cy=cam.cy-.5f-cam.F*c.p.y*C;
        if constexpr(!light){
            if(fine.catches(part,m.tag)){
                fine.raster(a,b,c,m,part,velocity,W,H,z,A,B,C,ax,ay,bx,by,cx,cy);
                return;
            }
        }
        float xmin=max(0.f,min(ax,min(bx,cx))),xmax=min(W-1.f,max(ax,max(bx,cx)));
        float ymin=max(0.f,min(ay,min(by,cy))),ymax=min(H-1.f,max(ay,max(by,cy)));
        if(xmin>xmax||ymin>ymax)return;
        int left=ceilf(xmin),right=floorf(xmax),top=ceilf(ymin),bottom=floorf(ymax);
        if(left>right||top>bottom)return;
        float x1=bx-ax,x2=cx-ax,y1=by-ay,y2=cy-ay;
        float det=x1*y2-y1*x2;if(abs(det)<1e-9f)return;
        float inv=1/det,ux=y2*inv,vx=-y1*inv,uy=-x2*inv,vy=x1*inv;
        bool scan=right-left>8&&bottom-top>1;
        float k0=y1!=0?x1/y1:0,k1=cy!=by?(cx-bx)/(cy-by):0,k2=y2!=0?x2/y2:0;
        faces++;
        for(int y=top;y<=bottom;y++){
            int lo=left,hi=right;
            if(scan){
                float low=xmax,high=xmin;
                auto intersect=[&](float px,float py,float qy,float slope){
                    if((y>=py&&y<=qy)||(y<=py&&y>=qy)){
                        float u=px+(y-py)*slope;low=min(low,u);high=max(high,u);
                    }
                };
                intersect(ax,ay,by,k0);intersect(bx,by,cy,k1);intersect(ax,ay,cy,k2);
                lo=max(left,int(floorf(low)));hi=min(right,int(ceilf(high)));
            }
            float v0=(y-ay)*vy,u0=(y-ay)*uy;
            for(int x=lo,k=lo+y*W;x<=hi;x++,k++){
                float u=(x-ax)*ux+u0,v=(x-ax)*vx+v0,t=1-u-v;
                if(u<-.000018f||v<-.000018f||t<-.000018f)continue;
                float depth=1.f/(t*A+u*B+v*C);
                if(depth>=z[k])continue;
                z[k]=depth;
                if constexpr(!light){
                    float l=t*A*depth,r=u*B*depth,bk=v*C*depth;
                    plate->color[k]=m.base;plate->sheen[k]=m.sheen;
                    plate->n[k]=a.n*l+b.n*r+c.n*bk;
                    (*record)[k]={a.uv*l+b.uv*r+c.uv*bk,velocity,m.rough,m.trans,m.tag,part};
                }
            }
        }
    }
    template<bool light>inline void raster(const Vertex& a,const Vertex& b,const Vertex& c,const Mat& m,
                                          int part,V velocity){
        V u=local(cam,a.p),v=local(cam,b.p),w=local(cam,c.p);
        if(max(u.z,max(v.z,w.z))<=near)return;
        float W0=cam.cx/cam.F,H0=cam.cy/cam.F;
        if((u.x>W0*u.z&&v.x>W0*v.z&&w.x>W0*w.z)||
           (u.x< -W0*u.z&&v.x< -W0*v.z&&w.x< -W0*w.z)||
           (u.y>H0*u.z&&v.y>H0*v.z&&w.y>H0*w.z)||
           (u.y< -H0*u.z&&v.y< -H0*v.z&&w.y< -H0*w.z))return;
        Vertex p{u,a.n,a.uv},q{v,b.n,b.uv},r{w,c.n,c.uv};
        if(min(u.z,min(v.z,w.z))>near){
            ink<light>(p,q,r,m,part,velocity);return;
        }
        Vertex list[3]={p,q,r},out[5];int k=0;
        for(int i=0;i<3;i++){
            const Vertex& x=list[i];const Vertex& y=list[(i+1)%3];
            if(x.p.z>=near)out[k++]=x;
            if((x.p.z>=near)!=(y.p.z>=near))out[k++]=clipAt(x,y);
        }
        for(int j=2;j<k;j++)ink<light>(out[0],out[j-1],out[j],m,part,velocity);
    }
    void shadowTri(V a,V b,V c){raster<true>({a,0,0},{b,0,0},{c,0,0},{},0,0);}
};

struct Source{
    Imprint map;
    V p=0,f=Z,r=X,u=Y,color=1;
    float power=0,reach=0,width=.7f,spread=.73f,falloff=1,opening=.064f;
    void place(int size,V pos,V aim,V hue,float flux,float angle,float radius,float scale){
        width=angle;opening=radius;reach=len(pos-aim);
        Camera camera(size,size,pos,aim,.5f/(1.564f*width));
        p=pos;f=camera.f;r=camera.r;u=camera.u;color=hue;power=flux;
        spread=1/(width*width);falloff=sq(scale);map.init(camera);
    }
    // Normalised angular profile of a diffuse high-output bank, including
    // the slight oval beam, the broad collar and a quiet, feathered skirt.
    inline float beam(float u,float v)const{
        float q=(u*u*.935f+v*v*1.063f+.05f*u*v)*spread;
        return ss(2.182f,1.096f,q)*(.826f/(1+q*(1.183f+q*(1.12f+.98f*q)))+.174f/(1+3.8f*q));
    }
    inline float sample(int x,int y,float u,float v,float z,float softness)const{
        int k=x+y*map.W;
        auto tap=[&](int j){return sat((z-map.z[j])*softness);};
        return mix(mix(tap(k),tap(k+1),u),mix(tap(k+map.W),tap(k+map.W+1),u),v);
    }
    // Contact-hardening penumbrae. Compare a tangent plane in projector
    // space against the sampled blocker, then integrate a finite pupil.
    // The kernel broadens with the gap and contracts to a single bilinear
    // lookup where a limb, shell or edge of bone rests on the bed.
    inline float obstruction(float u,float v,float z,float nl,int object,V n,U seed)const{
        float x=map.cam.cx-.5f+map.cam.F*u,y=map.cam.cy-.5f-map.cam.F*v;
        if(x<0||x>=map.W-1||y<0||y>=map.H-1)return 1.f;
        float pixel=z/map.cam.F;
        float bias=pixel*(.43f+.69f/max(.19f,nl))+.00017f;
        if(object==WHALE)bias+=.0134f;
        float soft=1.f/max(.00025f,pixel*.88f);
        int i=int(x),j=int(y);
        float middle=sample(i,j,x-i,y-j,z-bias,soft);
        float maxDisk=min(.0147f*map.W,opening*map.cam.F/(z+1.e-6f));
        float distance=min(min(x,y),min(map.W-1.001f-x,map.H-1.001f-y));
        maxDisk=min(maxDisk,distance);
        if(maxDisk<.83f)return 1-.99f*middle;
        float nn=max(.24f,-dot(n,f+r*u+this->u*v));
        float dx=dot(n,r)*pixel/nn,dy=-dot(n,this->u)*pixel/nn;
        float range=0,number=0;
        auto blocker=[&](int a,int b){
            float check=map.z[a+b*map.W];
            float shift=(a-x)*dx+(b-y)*dy;
            float gap=z+shift-bias-check;
            if(gap>0){
                float amount=min(1.f,soft*gap);
                range+=amount*min(maxDisk,(gap*opening*map.cam.F)/(z*max(.025f,check)));
                number+=amount;
            }
        };
        blocker(i,j);
        float rad=.762f*maxDisk;
        blocker(int(x+.5f+rad),int(y+.5f));
        blocker(int(x+.5f-rad),int(y+.5f));
        blocker(int(x+.5f),int(y+.5f+rad));
        blocker(int(x+.5f),int(y+.5f-rad));
        if(number==0)return 1-.99f*middle;
        if(number>=4.999f&&middle>=.997f)return .01f;
        rad=min(maxDisk,range/(number+.0002f)+.36f);
        if(rad<.61f)return 1-.99f*middle;
        // Successive samples are a golden angle apart. Twenty-four rotations
        // are cycled in a fixed screen-space order to suppress banding.
        static const auto kernels=[](){
            array<array<V,12>,24> q;
            for(int t=0;t<24;t++)for(int j=0;j<12;j++){
                float a=2.3999632f*j+TAU*t/24.f,r=sqrtf((j+.51f)/12);
                q[t][j]=V(r*cosf(a),r*sinf(a),0);
            }
            return q;
        }();
        auto& disk=kernels[mixhash(seed)%24];
        float sum=0;
        for(int m=0;m<12;m++){
            float q=disk[m].x*rad,j=disk[m].y*rad;
            float xp=x+q,yp=y+j;int a=int(xp),b=int(yp);
            float zz=z+q*dx+j*dy-bias;
            sum+=sample(a,b,xp-a,yp-b,zz,soft);
        }
        float amount=ss(.56f,1.426f,rad);
        return 1-.99f*mix(middle,sum*(1.f/12),amount);
    }
    inline float voidLight(V point)const{
        V d=point-p;
        float z=dot(d,f);if(z<=.001f)return 0;
        float inv=1.f/z,x=dot(d,r)*inv,y=dot(d,u)*inv;
        float gain=beam(x,y);if(gain<=.0001f)return 0;
        float px=map.cam.cx-.5f+map.cam.F*x,py=map.cam.cy-.5f-map.cam.F*y;
        if(px>=0&&py>=0&&px<map.W-1&&py<map.H-1){
            int i=int(px),j=int(py);
            float penumbra=clip(.008f*z,.0024f,.044f);
            gain*=1-sample(i,j,px-i,py-j,z-.19f*penumbra,1/penumbra);
        }
        return power*gain/(len2(d)+falloff);
    }
};
struct Gate final:Scene{
    Carriage lens;
    Camera prior;
    Frame plate;Image<Record> data;
    Imprint view;
    Source lights[2];
    struct Facet{V centre,speed;int tag;};
    vector<Facet> facets;
    size_t next=0,registered=0;
    size_t faces=0;
    Gate(const Carriage& l,int id,float t):
        Scene(l.c,starts[id]+(lengths[id]-1)*t/24.f,id,t),lens(l),
        prior(dive(id,w,h,t-24*l.shutter/(lengths[id]-1)).c),plate(w,h),data(w,h){view.init(cam,&plate,&data);}
    void triangle(const Vertex& a,const Vertex& b,const Vertex& c,const Mat& m)override{
        faces++;
        V speed=velocity;view.fine.curve=-1;
        if(object==ANIMAL&&m.tag>=300&&m.tag<=309&&next<facets.size()){
            auto& path=facets[next++];
            if(path.tag==m.tag&&len2((a.p+b.p+c.p)/3.f-path.centre)<.000016f){
                speed=path.speed;registered++;
                path.centre-=(a.p+b.p+c.p)/3.f;view.fine.curve=int(next-1);
            }
        }
        view.raster<false>(a,b,c,m,object,speed);
        if(shadow){
            lights[0].map.shadowTri(a.p,b.p,c.p);
            lights[1].map.shadowTri(a.p,b.p,c.p);
        }
    }
    void carcass(){
        if(shot>WINTER)return;
        drawWhale(plate,*this);
        vector<ShadowTri> hull;hull.reserve(22000);whaleShadow(*this,hull);
        for(const auto& q:hull)for(auto& l:lights)l.map.shadowTri(q.a,q.b,q.c);
    }
};
}
