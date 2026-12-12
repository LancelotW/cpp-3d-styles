#include "cloud/domain.h"
#include "insula.h"

using namespace vesuvio;

// Drape a height field over the same triangles that are photographed.
// Tall vegetation is permeable. Ridges and lintels, roofs, walls and the
// coastal escarpment divert the fast suspension or toss it into the air.
struct Paving{
    static constexpr int nx=1352,nz=1370;
    static constexpr float x0=-401,z0=-530,h=.99f;
    vector<float> top;
    static V uv(V p){return V((p.x-x0)/h,p.y,(p.z-z0)/h);}
    float at(V p)const{
        V b=uv(p);
        if(b.x<=0||b.z<=0||b.x>=nx-1||b.z>=nz-1)return land(p.x,p.z);
        int i=b.x,j=b.z;
        return four(top.data()+i+j*nx,nx,b.x-i,b.z-j);
    }
    void insert(V p,V q,V r){
        p=uv(p);q=uv(q);r=uv(r);
        int i0=max(0,int(ceilf(min(p.x,min(q.x,r.x))))),i1=min(nx-1,int(max(p.x,max(q.x,r.x))));
        int j0=max(0,int(ceilf(min(p.z,min(q.z,r.z))))),j1=min(nz-1,int(max(p.z,max(q.z,r.z))));
        if(i0>i1||j0>j1)return;
        V a=q-p,b=r-p;float area=a.x*b.z-a.z*b.x;
        if(abs(area)<.00001f)return;
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float u=((i-p.x)*b.z-(j-p.z)*b.x)/area;
            float v=(a.x*(j-p.z)-a.z*(i-p.x))/area;
            if(u<0||v<0||u+v>1)continue;
            float& ht=top[i+j*nx];
            ht=max(ht,p.y+a.y*u+b.y*v);
        }
    }
    Paving():top(nx*nz){
        for(int j=0;j<nz;j++)for(int i=0;i<nx;i++)top[i+j*nx]=land(x0+i*h,z0+j*h);
        Stage scene(Camera(864,580,{-252,330,-550},{119,1,100},.212f),71.f,SURGE,.0f,1000000);
        campania(scene);
        for(auto& tr:scene.faces){
            Kind k=tr.m.k;
            if(k==LEAF||k==TWIG||k==TRUNK||k==ROPE||k==LINEN||k==SAIL||k==LUMEN)continue;
            insert(tr.a.p,tr.b.p,tr.c.p);
        }
    }
};
struct Ash{
    V p,v;
    float age,life,mass,drag;
};
struct StreetPass:Close{
    Paving coast;
    vector<Ash> a;
    vector<vec> grid;
    const Eddies& e;
    StreetPass():grid(count),e(eddy()){a.reserve(570000);}
    static constexpr float dt=1.f/24;
    void emit(int frame){
        float t=frame*dt;
        float f=origin(71+t);
        RNG r(key(frame,15679));
        for(int i=0;i<959;i++){
            float u=-229+i*1.022f;
            float race=channel(u,t);
            float lip=f-.548f*race+.46f*shear(u,t);
            V target=world(V(u,0,lip));
            float y=coast.at(target);
            vec wave=e.sample(V(.027f*u,.043f*t,.012f*f));
            vec bucket=e.field(V(u*.143f,t*.941f,f*.042f));
            float hot=sat(.51f+.348f*wave.y+.193f*bucket.w);
            float swing=5.2f*wave.z+2.71f*bucket.x;
            float loft=3.17f+11.f*hot+6.3f*ss(.31f,1.38f,wave.x);
            for(int j=0;j<8;j++){
                float age=r(0,dt);
                float q=r(0,1),slag=ss(0,1,q);
                float run=j<3?.917f:j<5?.56f:.073f;
                float bite=run*(23.8f+.37f*race+7.7f*wave.w);
                V p(u+r(-.56f,.56f),max(y,0.f)+1.47f+q*loft+r(-1.01f,.69f),lip+7.11f+swing+sq(q)*6.21f+r(-3.01f,3.01f)-bite);
                float vel=-88.f-19.7f*hot+6.217f*wave.x+14.1f*slag+r(-9.7f,6.7f);
                if(j==0)vel-=24.f;else vel-=run*7.9f;
                V v(swing*1.84f+r(-4.37f,3.61f),-3.1f+8.7f*slag+3.3f*wave.w+r(-3,4),vel);
                float life=r(1.1f,1.99f)+.31f*hot;
                float m=(.021f+.661f*hot*hot)*r(.32f,1.12f)*(.94f-.41f*slag);
                a.push_back({p+v*age,v,age,life,m,r(.77f,1.2f)});
            }
        }
    }
    void update(int frame){
        float t=frame*dt,f=origin(71+t);
        size_t out=0;
        for(auto b:a){
            b.age+=dt;
            if(b.age>=b.life)continue;
            V w=world(b.p);float hw=coast.at(w);
            V s0(b.p.x+6.3f*t,b.p.y-11.9f*t,b.p.z-f-7.91f*t);
            vec raw=e.field(s0*V(.0573f,.071f,.048f));
            vec q=e.field((s0+v3(raw)*3.72f)*.125f);
            float fill=sat((hw+3.51f-w.y)*.27f);
            float age=b.age/b.life;
            float tight=ss(13,1.21f,w.y-hw);
            float drag=(.225f+.79f*age+.44f*fill)*b.drag;
            b.v.x+=dt*(24.7f*raw.x+13.75f*q.x-1.29f*b.v.x);
            b.v.y+=dt*(-11.41f+17.72f*raw.z+19.1f*q.w+7.4f*tight-1.06f*b.v.y);
            b.v.z+=dt*((-42.f-b.v.z)*drag+19.7f*raw.w+8.41f*q.z);
            V b1=b.p+b.v*dt;
            if(b1.z-f>26.f)continue;
            V next=world(b1);
            float grade=coast.at(next);
            if(b1.y<grade+.36f){
                float penetration=grade+.36f-b1.y;
                float across=coast.at(next+span*1.84f)-coast.at(next-span*1.84f);
                b.v.x-=clip(across*1.71f,-12.f,12.f);
                b.v.y=max(b.v.y,1.41f+1.4f*abs(q.y)+min(28.f,2.94f*penetration));
                b.v.z+=min(12.f,penetration*2.51f);
                b1.y=grade+.361f;
                b.mass*=.965f;
            }
            b.p=b1;a[out++]=b;
        }
        a.resize(out);
        emit(frame);
    }
    void capture(int frame){
        float f=origin(71+frame*dt);
        std::fill(grid.begin(),grid.end(),vec{});
        double mass=0;
        for(auto& b:a){
            V p=(b.p-margin-Z*f)*inv;
            int i=p.x,j=p.y,k=p.z;
            if(i<1||i>=nx-1||j<1||j>=ny-1||k<1||k>=nz-1)continue;
            V fract=p-V(i,j,k);
            float life=b.age/b.life;
            float sooty=ss(.004f,.223f,life)*ss(1.f,.543f,life);
            float m=b.mass*sooty*.074f;
            mass+=m;
            vec q=v4(b.v+Z*speed,1.f)*m;
            float a=fract.x,c=fract.z,d=fract.y;
            vec* out=grid.data()+at(i,j,k);
            out[0]+=q*((1-a)*(1-c)*(1-d));out[1]+=q*(a*(1-c)*(1-d));
            out[nx]+=q*((1-a)*c*(1-d));out[nx+1]+=q*(a*c*(1-d));
            out[plane]+=q*((1-a)*(1-c)*d);out[plane+1]+=q*(a*(1-c)*d);
            out[plane+nx]+=q*((1-a)*c*d);out[plane+nx+1]+=q*(a*c*d);
        }
        int used=0;float peak=0;
        for(auto& v:grid)if(v.w>0){v.xyz*=1.f/v.w;used++;peak=max(peak,v.w);}
        if(frame%24==0)fprintf(stderr,"%.1f s.  %zu grains,  %d live cells  %.1f load  %.2f max.  %.2f CPU\n",
            71+frame*dt,a.size(),used,mass,peak,clock()/double(CLOCKS_PER_SEC));
    }
};
int main(int argc,char**argv){
    if(argc!=2)return 2;
    StreetPass s;Drifts file(argv[1],true);
    for(int k=-60;k<=216;k++){
        s.update(k);
        if(k>=0&&k%s.skip==0){s.capture(k);file.write(s.grid,k/s.skip);}
    }
    Drifts check(argv[1]); vector<vec> data;
    for(int k=0;k<Close::nsteps;k++) check.read(data,k);
}
