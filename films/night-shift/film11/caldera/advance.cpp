#include "cloud/domain.h"
using namespace vesuvio;

// The moving window keeps the few hundred metres of contact between the
// hot suspension and the displaced air. Solids cross this mesh at one
// frame velocity. All stored velocities are relative to the mesh.
struct Current:Domain{
    static constexpr float dt=1.f/24;
    static constexpr int preroll=3*24;
    vector<vec> state,tmp,spin;
    vector<float> pressure,other,rhs;
    struct Column{float h,drag,inflow;vec force;};
    vector<Column> hills;
    const Eddies& e;
    Current():state(count),tmp(count),spin(count),pressure(count),other(count),rhs(count),hills(plane),e(eddy()){}
    void terrain(float t){
        float f=origin(71+t);
        for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            V b=point(x,0,z);V p=world(b+Z*f);
            float coast=land(p.x,p.z);
            float drag=ss(7,24,p.z)*ss(365,230,p.z)*ss(328,163,abs(p.x));
            float ridge=ss(.073f,.132f,tooth(p.x*.033775f+.043f*sinf(.038f*p.z)))*
                ss(.076f,.21f,tooth((p.z-42.f)*.07087f));
            float roof=drag*(1.f-ridge)*(3.5f+5.f*noise(.0541f*p.x,.061f*p.z,24));
            float m=coast+roof;
            // Rough basaltic ground and a succession of inhabited blocks.
            V r(b.x+6*t,0,b.z-22*t);
            vec u=e.field(r*V(.00479f,1,.009f));
            float a=130+61.f*u.x+34.f*sinf(.0111f*b.x-.593f*t);
            float wave=8.4f*u.y+7.3f*sinf(.012f*b.x-.86f*t)+4.7f*sinf(.0564f*b.x+.32f*t);
            hills[x+nx*z]={m,drag,clip(a,69.f,250.f),vec{u.x,wave,u.z,u.w}};
        }
    }
    inline vec inflow(V b,float h,const Column& c,float t)const{
        V seed(b.x+5*t,h-2*t,b.z+23*t);
        vec r=e.sample(seed*V(.0101f,.012f,.014f));
        float gap=b.z-shear(b.x,t)+22*r.z+8*r.x-.658f*h;
        float top=c.inflow+24.f*r.y+18.f*r.w;
        float body=ss(-24,19,gap)*ss(top+27,top-8,h);
        float mid=ss(98.f,6.f,h);
        float dark=ss(71.f,31.f,h);
        float density=max(.05f,.54f+.24f*r.x-.16f*r.w)*(.68f+.71f*mid);
        V wind(1.f+1.8f*r.x,.81f*r.y,57.f);
        V src(c.force.y+5.f*r.x, -3.f-11.f*mid+7.5f*r.y, -9.f-23.f*mid-7.5f*r.z+6.f*r.w);
        src.z+=18.2f*ss(45,181,h);
        float gas=body*(.42f+.52f*dark)*density;
        return v4(mix(wind,src,sat(body*1.52f)),gas);
    }
    void begin(){
        float t=-preroll*dt;
        terrain(t);
        for(int y=0;y<ny;y++)for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            int k=at(x,y,z);V b=point(x,y,z);const auto& c=hills[x+nx*z];
            float h=b.y-c.h;
            state[k]=h<0?vec{0,0,speed,0}:inflow(b,h,c,t);
        }
    }
    void advect(float t){
        auto* src=state.data();
        V ds=inv*dt;
        for(int y=0;y<ny;y++)for(int z=0;z<nz;z++){
            for(int x=0;x<nx;x++){
                V p(x,y,z),b=point(x,y,z);
                int k=at(x,y,z);
                const auto& c=hills[x+nx*z];
                float h=b.y-c.h;
                if(h<-.3f){
                    tmp[k]=vec{0,0,speed,0};continue;
                }
                // Lifted RK2 backtrace. Oversampling the upper shear
                // layer keeps the advected material out of the roof.
                V d=v3(src[k]);
                V mid=clamp(p-d*ds*.5f);
                vec sample=field(src,mid);
                V q=clamp(p-v3(sample)*ds);
                vec v=field(src,q);
                float m=v.w;
                if(b.z>158.f){
                    vec source=inflow(b,h,c,t);
                    v=blend(v,source,ss(158.f,258.f,b.z)*(.265f+.53f*ss(202.f,303.f,b.z)));
                }
                // Flow inertia, dilution, heating and vertical settling.
                float load=ss(.002f,.128f,m),bed=ss(79,11,h);
                float head=ss(-52,35,b.z);
                float central=ss(-78.f,16.f,b.z)*ss(200.f,43.f,b.z);
                float mixup=4.f*c.force.z+8.6f*sinf(b.x*.0117f+1.41f*t);
                float drive=clip(-26.5f-11.41f*bed-3.38f*c.force.w +14.51f*ss(61,185,h) +
                    .26f*(18.f-b.z)+.25f*h,-43.f,21.f);
                float entrain=ss(-29,27,b.z-.19f*h);
                // The fast lower current is fed by the reservoir uphill.
                // Detached veils are more susceptible to the opposing air.
                float inert=load*(.453f+.54f*bed);
                v.z+=dt*((drive-v.z)*(1.21f*inert)+
                    (54.f-v.z)*(1.f-load)*(.327f+.79f*(1-head)));
                v.x+=dt*((c.force.y-v.x)*load*(.427f+.43f*bed)-.051f*v.x);
                v.y+=dt*((-14.61f-9.f*bed)*ss(.12f,.77f,m)+
                    (8.9f+mixup)*load*ss(.69f,.17f,m)+3.31f*c.force.w*load-.125f*v.y);
                // Air which cannot penetrate the front turns over it.
                float lift=central*ss(83.f,21.f,h)*(1.09f-abs(2*entrain-1.f));
                v.y+=dt*lift*load*(19.54f+mixup*.53f);
                float traction=ss(8.9f,.0f,h);
                v.z+=(speed-v.z)*dt*traction*(.252f+1.084f*c.drag);
                v.y=mix(v.y,max(v.y,(-3.41f-h)*1.83f),ss(11,0,h));
                if(h<1.14f&&v.y<0)v.y*=.42f;
                float edge=ss(7.f,1.f,z);
                v.z=mix(v.z,55.f,edge);
                v.w*=1.f-dt*(.016f+.19f*edge);
                tmp[k]=v;
            }
        }
        // BFECC error estimate for the ash scalar. Clamp to local
        // extrema at departure so a wisp cannot create negative mass.
        for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
            for(int x=1;x<nx-1;x++){
                int k=at(x,y,z);
                vec v=tmp[k];
                if(v.w<.000041f)continue;
                V p(x,y,z);
                float back=field(tmp.data(),clamp(p+v3(v)*ds)).w;
                float a=.442f*(state[k].w-back);
                float lo=min(v.w,min(min(src[k+1].w,src[k-1].w),min(src[k+plane].w,src[k-plane].w)));
                float hi=max(v.w,max(max(src[k+1].w,src[k-1].w),max(src[k+plane].w,src[k-plane].w)));
                tmp[k].w=clip(v.w+a,min(lo,min(src[k+nx].w,src[k-nx].w)),max(hi,max(src[k+nx].w,src[k-nx].w)));
            }
        }
        swap(state,tmp);
    }
    void vortices(){
        auto* a=state.data();
        constexpr float ux=.5f/step.x,uy=.5f/step.y,uz=.5f/step.z;
        for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++)for(int x=1;x<nx-1;x++){
            int k=at(x,y,z);
            vec px=(a[k+1]-a[k-1])*ux,py=(a[k+plane]-a[k-plane])*uy,pz=(a[k+nx]-a[k-nx])*uz;
            V w(py.z-pz.y,pz.x-px.z,px.y-py.x);
            spin[k]=v4(w,len(w));
        }
        for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
            for(int x=1;x<nx-1;x++){
                int k=at(x,y,z);
                float h=step.y*y+margin.y-hills[x+nx*z].h;
                if(h<1.21f||spin[k].w<.013f)continue;
                V n((spin[k+1].w-spin[k-1].w)*ux,(spin[k+plane].w-spin[k-plane].w)*uy,
                    (spin[k+nx].w-spin[k-nx].w)*uz);
                V f=cross(un(n),v3(spin[k]));
                float pinch=ss(.14f,2.3f,spin[k].w)*ss(17.f,9.31f,spin[k].w);
                a[k]+=v4(f*(dt*3.82f*pinch));
            }
        }
    }
    void project(){
        auto* a=state.data();
        constexpr float ux=.5f/step.x,uy=.5f/step.y,uz=.5f/step.z;
        const float aa=1.f/sq(step.x),bb=1.f/sq(step.y),cc=1.f/sq(step.z),div=.5f/(aa+bb+cc);
        for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
            int k=at(1,y,z);
            for(int x=1;x<nx-1;x++,k++){
                float dv=(a[k+1].x-a[k-1].x)*ux+(a[k+plane].y-a[k-plane].y)*uy+(a[k+nx].z-a[k-nx].z)*uz;
                float m=ss(.002f,.119f,a[k].w);
                float source=ss(24.f,92.f,step.y*y+margin.y)*m*.036f;
                rhs[k]=(source-dv)*div;
                pressure[k]*=.693f;
            }
        }
        for(int it=0;it<10;it++){
            const float* __restrict p=pressure.data();
            float* __restrict o=other.data();
            const float* __restrict r=rhs.data();
            for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
                int k=at(1,y,z);
                for(int x=1;x<nx-1;x++,k++){
                    o[k]=r[k]+((p[k+1]+p[k-1])*aa+(p[k+plane]+p[k-plane])*bb+(p[k+nx]+p[k-nx])*cc)*div;
                }
            }
            swap(pressure,other);
        }
        auto* p=pressure.data();
        for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++)for(int x=1;x<nx-1;x++){
            int k=at(x,y,z);
            float h=step.y*y+margin.y-hills[x+nx*z].h;
            if(h<-.3f)continue;
            vec v=a[k]-vec{(p[k+1]-p[k-1])*ux,(p[k+plane]-p[k-plane])*uy,(p[k+nx]-p[k-nx])*uz,0.f};
            a[k]=vec{clip(v.x,-68,68),clip(v.y,-68,91),clip(v.z,-84,74),clip(v.w,0.f,1.55f)};
        }
    }
    void info(int k){
        if(k%24)return;
        double mass=0,lit=0;
        int marked=0;float high=0,mean=0,lo=1e6,hi=-1e6;
        for(auto v:state){mass+=v.w;lit+=v.w>.000071f;}
        for(int x=2;x<nx-2;x++){
            float lead=1e6,crest=0;
            for(int z=0;z<nz;z++)for(int y=1;y<ny-1;y++){
                auto v=state[at(x,y,z)];
                if(v.w<.032f)continue;
                V b=point(x,y,z);
                if(b.z<120)crest=max(crest,b.y);
                lead=min(lead,b.z);
            }
            if(lead<1e5){marked++;mean+=lead;lo=min(lead,lo);hi=max(lead,hi);high+=crest;}
        }
        fprintf(stderr,"%5.2fs  support %.1f%%  load %.3f  front %+.2f  [%+.1f,%+.1f] high %.1f  %.2f CPU\n",
            71+k*dt,lit*100/count,mass/count,mean/marked,lo,hi,high/marked,clock()/double(CLOCKS_PER_SEC));
    }
};
int main(int argc,char**argv){
    if(argc!=2)return 2;
    Packed file(argv[1],true);
    Current a;
    a.begin();a.info(-Current::preroll);
    for(int k=-Current::preroll+1;k<=216;k++){
        a.terrain(k*Current::dt);a.advect(k*Current::dt);a.vortices();a.project();
        a.info(k);if(k>=0&&k%a.skip==0)file.write(a.state,k/a.skip);
    }
    Packed check(argv[1]);vector<vec> data;
    for(int k=0;k<Domain::nsteps;k++) check.read(data,k);
}
