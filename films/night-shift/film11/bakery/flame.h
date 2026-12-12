#pragma once
#include "loaf.h"
#include "image.h"
namespace pompeii {
// Thermal turbulence is registered in the oven. Independent sheets of
// rising volatiles are sampled in depth, stopping against the hot masonry,
// loaves and logs on the actual negative.
struct Turbulence {
    static constexpr int dim=64;
    vector<float> field;
    Turbulence():field(dim*dim*dim){
        for(int i=0;i<int(field.size());i++)field[i]=(hash(i*0xbaae34b9u+1947)>>8)*5.96046448e-8f;
    }
    float operator()(float x,float y,float z)const{
        int i=int(floorf(x)),j=int(floorf(y)),k=int(floorf(z));
        float a=x-i,b=y-j,c=z-k;a*=a*(3-2*a);b*=b*(3-2*b);c*=c*(3-2*c);
        constexpr int mask=dim-1;
        int u=i&mask,v=(i+1)&mask,m=(j&mask)*dim,n=((j+1)&mask)*dim;
        auto slice=[&](int z){
            const float*p=field.data()+(z&mask)*(dim*dim);
            return lerp(lerp(p[m+u],p[m+v],a),lerp(p[n+u],p[n+v],a),b);
        };
        return lerp(slice(k),slice(k+1),c);
    }
    float operator()(V p)const{return (*this)(p.x,p.y,p.z);}
};
inline const Turbulence& ovenFlow(){static const Turbulence n;return n;}
struct Flames{
    // A 3-D heat field used only in the region above the live fuel.
    static constexpr int nx=107,ny=64,nz=116;
    static constexpr float unit=.486f;
    V origin{-17.83f,.13f,-43.04f};
    vector<V> vox;
    explicit Flames(const Beat&a):vox(nx*ny*nz){
        auto&wind=ovenFlow();float t=float(a.t);
        float rev=a.shot==OVEN?.751f:.503f;
        float strength=a.fire*(1-.027f*a.crossing);
        vector<float> seeds(nx*nz);
        struct Coal{float x,z,w,h,p;};
        static constexpr Coal roots[]={{17.49,-4.21,2.681,7.46,1.8f},{21.3,2.4,2.74,4.9,1.07f},{19.4,-12.27,4.1,5.5,1.9f},
            {15.783,-14.719,1.798,4.12,1.47f},{25.76,-12.11,4.36,11,1.831f},{28,-3,2.18,5.06,1.351f},
            {18,-26,3.1,5.4,1.27f},{13.435,-34.72,5.193,2.71,1.79f},{7.51,-38.94,6.14,2.2,1.56f},
            {.54,-39.03,3.75,2.18,1.273f},{-8.991,-38.45,3.501,1.908,1.498f},{-13.1,-35.4,3.62,2.976,1.309f},
            {21.17,-20.35,4.35,6.74,1.37f}};
        for(int k=0;k<nz;k++)for(int i=0;i<nx;i++){
            float x=origin.x+i*unit,z=origin.z+k*unit;
            float energy=0;
            for(auto c:roots){
                float delta=sq((x-c.x)/c.w)+sq((z-c.z)/c.h);
                energy=max(energy,c.p*sq(1/(1+delta*.617f)));
            }
            seeds[i+k*nx]=energy*(.673f+.327f*smooth(-39.f,-21.f,z));
        }
        auto ember=[&](float x,float z){
            x=max(0.f,min(nx-1.01f,(x-origin.x)/unit));z=max(0.f,min(nz-1.01f,(z-origin.z)/unit));
            int i=int(x),k=int(z);float u=x-i,v=z-k;auto r=seeds.data()+i+k*nx;
            return lerp(lerp(r[0],r[1],u),lerp(r[nx],r[nx+1],u),v);
        };
        for(int k=1;k<nz-1;k++)for(int j=1;j<ny-1;j++){
            float z=origin.z+k*unit,y=origin.y+j*unit;
            int i0=z<-26?1:23;
            float normalized=y/(19.872f*rev);
            for(int i=i0;i<nx-1;i++){
                float x=origin.x+unit*i;
                if(z>-25&&x+(.264f*y)<11)continue;
                float s=t*38.724f;
                float ax=wind(.132f*x,(y-s)*.079f,.123f*z+5.425f);
                float az=wind(.167f*z+2.87f,(y-s)*.094f,x*.116f+13.73f);
                float puff=.819f+.373f*y;
                float x2=x+(ax-.5f)*puff+.104f*y+.079f*y*sinf(.693f*z+.537f*y-7.1f*t);
                float z2=z+(az-.5f)*(puff+1.112f)-.071f*y+.119f*y*(ax-.361f);
                float e=ember(x2,z2);
                if(e<.062f)continue;
                float s0=wind(.3728f*x2,(y-s)*.162f,.319f*z2);
                float s1=wind(-.671f*z2,(y-s*1.143f)*.371f,.737f*x2);
                float s2=wind(1.213f*x2+.47f*s0,(y-s*.842f)*.581f,1.091f*z2);
                float f=.653f*ax+.311f*az+.721f*s0+.579f*s1+.379f*s2-1.296f;
                float energy=(e*.638f+.886f*f-.331f-normalized*.994f);
                float flame=smooth(-.096f,.127f,energy);
                if(flame<.00012f)continue;
                float rad=.024f+.68f*flame+.539f*sq(flame)*sat(energy+.305f);
                float tint=sat(.406f+energy*.871f+.13f*ax-.172f*normalized);
                float hot=smooth(.194f,.672f,energy);
                V colour=mix(V(1.031,.067,.001),V(1.737,.471,.019),tint);
                colour+=V(.512f,.691f,.196f)*hot;
                vox[i+nx*(k*ny+j)]=colour*(rad*.631f*strength*smooth(0,1.726f,y));
            }
        }
    }
    V sample(V p)const{
        V q=(p-origin)/unit;
        int i=int(q.x),j=int(q.y),k=int(q.z);
        if(i<0||i>=nx-1||j<0||j>=ny-1||k<0||k>=nz-1)return {};
        float a=q.x-i,b=q.y-j,c=q.z-k;
        const V*d=vox.data()+i+nx*(j+ny*k);
        auto slice=[&](const V*h){return mix(mix(h[0],h[1],a),mix(h[nx],h[nx+1],a),b);};
        return mix(slice(d),slice(d+nx*ny),c);
    }
    V march(V origin0,V dir,float z)const{
        float lo=0,hi=z;
        auto slab=[&](float q,float v,float start,float end){
            float a=(start-q)/v,b=(end-q)/v;
            lo=max(lo,min(a,b));hi=min(hi,max(a,b));
        };
        slab(origin0.x,dir.x,origin.x,origin.x+unit*(nx-1));
        slab(origin0.y,dir.y,origin.y,origin.y+unit*(ny-1));
        slab(origin0.z,dir.z,origin.z,origin.z+unit*(nz-1));
        if(hi<=lo)return {};
        V L{};float ds=.574f;
        for(float d=lo+.253f;d<hi;d+=ds){
            V p=origin0+dir*d;
            if((p.x+.32f*p.y>10.f||p.z<-27.f)&&p.y>.24f)L+=sample(p);
        }
        return L*((ds*.783f)/(1+.0271f*luma(L)));
    }
};
struct Haze{
    int w,h;vector<V>q;
    Haze(int w,int h):w(w),h(h),q(w*h){}
    V operator()(float u,float v)const{
        float x=min(w-1.002f,max(0.f,u)),y=min(h-1.002f,max(0.f,v));
        int i=int(x),j=int(y);float a=x-i,b=y-j;
        const auto*r=q.data()+i+j*w;
        return mix(mix(r[0],r[1],a),mix(r[w],r[w+1],a),b);
    }
};
inline void kiln(Image&b,const Lens&c,const Beat&a){
    Flames flames(a);
    int stride=b.w>=1350?4:3;
    auto&wind=ovenFlow();
    Haze fire((b.w+stride-1)/stride+1,(b.h+stride-1)/stride+1);
    Haze heat(fire.w,fire.h);
    float t=float(a.t);
    for(int j=0,k=0;j<fire.h;j++)for(int i=0;i<fire.w;i++,k++){
        int u=min(b.w-1,i*stride),v=min(b.h-1,j*stride),idx=u+b.w*v;
        V r=c.ray(u,v);
        float z=b.z[idx]>0?1/b.z[idx]:174.f;
        V l=flames.march(c.eye,r,z);
        float d=dot(a.loaf.p-c.eye,c.forward);
        V p=(c.eye-a.loaf.p)+r*(d+.313f);
        float h=max(0.f,p.y-.687f);
        float steam=0,loose=0;
        for(int s=0;s<5;s++){
            // Separate plumes born over the scored cuts. The low layer
            // is dense and narrow. Above it the draught curls them apart.
            float slab=d+(s-2)*3.47f;
            V e=p+r*((s-2)*3.47f);
            if(z<slab-.814f||e.y<3.71f||e.y>18.46f)continue;
            float y0=3.812f+1.713f*smooth(.063f,.577f,a.recipe.bake);
            float up=max(0.f,e.y-y0),rise=up-t*13.617f;
            float puff=wind(e.x*.421f+.161f*s,rise*.157f,e.z*.339f);
            float fold=wind(e.x*.223f+puff*.537f,rise*.069f+.471f*s,e.z*.264f);
            float curl=wind(e.x*.618f+.714f*fold,rise*.323f-2.13f*s,e.z*.487f+fold);
            float edge=(puff-.5f)*(.379f+.327f*up)+(fold-.5f)*(.213f+.719f*up);
            float left=-4.271f+2.147f*s+.61f*cosf(3.79f*s);
            float across=e.x-left-.149f*up+.124f*up*sinf(.54f*rise+.832f*s)+edge;
            float near=smooth(.02f,.96f,up)*smooth(12.18f,3.36f,up)*smooth(slab-.817f,slab+.913f,z);
            float branch=fall(across,.231f+.114f*up);
            float veil=fall(across-.571f+.327f*(curl-.5f)*up,.193f+.291f*up);
            float torque=smooth(.273f,.798f,.471f*curl+.529f*fold);
            steam+=(branch*.736f+veil*.41f)*near*(.109f+.827f*torque);
            loose+=smooth(.53f,.913f,.261f*puff+.379f*fold+.36f*curl)*near*smooth(11.57f,4.54f,abs(e.x));
        }
        float haze=smooth(4,43,z)*(1-a.crossing*.68f)*(.883f+.117f*wind(p.x*.071f,t,p.y*.044f));
        V mist=V(.018,.0049,.0017)*haze+mix(V(.327,.187,.086),V(.593,.514,.418),a.crossing)*(steam+.27f*loose)*(.003f+.026f*a.recipe.bake);
        fire.q[k]=l+mist;
        float dx=(wind(.378f*p.x,.128f*h-4.88f*t,.28f*p.z)-.5f)+.48f*(wind(.962f*p.x,.258f*h-8.575f*t,13.872f)-.5f);
        float dy=(wind(-.623f*p.x,.269f*p.y-4.111f*t,16.24f)-.5f);
        float power=(.71f+1.33f*smooth(d*.91f,d+19,z))*b.w*.002686f*a.fire*(1-.58f*a.crossing);
        heat.q[k]={dx*power,dy*power,0};
    }
    for(int j=0,k=0;j<b.h;j++)for(int i=0;i<b.w;i++,k++)b.l[k]+=fire(i/float(stride),j/float(stride));
    vector<V> blurred(b.l.size());
    for(int j=0,k=0;j<b.h;j++)for(int i=0;i<b.w;i++,k++){
        V shift=heat(i/float(stride),j/float(stride));
        blurred[k]=b.sample(i+shift.x,j+shift.y);
    }
    b.l.swap(blurred);
}
}
