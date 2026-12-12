#pragma once
#include "breath.h"
#include "column.h"

namespace blue {
struct Light {
    const Stage& g;
    V sun,sky;
    bool warm,deep,near;
    V extinction,down;
    float depthFade;
    const Sea* ocean=nullptr;
    Flux flux,detail;
    Shadow shadow;
    Mirror mirror;
    Window window;
    Clearing clouds;
    Spindrift spindrift;
    Light(const Stage& g):g(g),sun(sunInWater(g.shot)),sky(toSky(sun)),
               warm(g.shot==BREATH),deep(g.shot==VEIL),near(g.shot==MARKINGS||g.shot==STILL),window(g){
        // Loss of contrast on the return path and attenuation of diffuse
        // skylight with depth are different optical quantities.
        extinction=warm?V(.142f,.052f,.043f):V(.239f,.079f,.069f);
        down=warm?V(.121f,.036f,.023f):V(.174f,.051f,.039f);
        if(g.shot==WEIGHT){extinction=V(.199f,.079f,.06f);down=V(.153f,.059f,.043f);}
        if(deep){extinction=V(.237f,.102f,.092f);down=0;}
        depthFade=g.shot==WEIGHT?mix(1.92f,.549f,ss(.035f,1.12f,g.t)):1;
    }
    void prepare(const Sea* surface,const vector<ShadowTri>& triangles){
        ocean=surface;if(deep)return;
        V center=g.whales[0].root;
        if(warm&&g.whales.size()>1)center=mix(center,g.whales[1].root,.21f);
        int n=g.w>1280?1856:1232;
        shadow.expose(triangles,sun,center,n,18.3f);
        if(!surface)return;
        if(g.shot==WEIGHT){
            clouds.expose(g,sun);
            flux.expose(*surface,sun,center,216,50.2f,13,.343f,false);ocean=nullptr;return;
        }
        mirror.build(triangles);
        spindrift.advance(g,triangles);
        V point=g.cam.p+g.cam.f*g.cam.focus;
        if(near)center=mix(center,point,.452f);
        flux.expose(*surface,sun,center,near?272:352,20.82f,near?10:14,.1065f,false);
        if(near)detail.expose(*surface,sun,point,492,g.shot==STILL?6.68f:4.88f,14,.237f,true);
    }
    inline float energy(V p)const{
        float x=flux.lookup(p);
        if(near)x=detail.lookup(p,true,x);
        return min(8.f,x*clouds.sunlight(p));
    }
    inline V illumination(V p)const{return exp3(down*min(0.f,p.y))*depthFade;}
    inline V lamp(V p)const{
        // Narrow, off-axis inspection light on the observing vehicle.
        const auto& c=g.cam;
        V from=c.p+c.r*.456f+c.u*.494f;
        V axis=un(c.f-c.r*.095f-c.u*.128f),l=p-from;
        float d=len(l),r=dot(l,axis)/max(.01f,d);
        float a=.27f*ss(.675f,.977f,r)+.73f*ss(.907f,.994f,r);
        return V(1.01f,1.084f,1.13f)*(16.f*a/(1.57f+d*d))*exp3(-extinction*d);
    }
    inline V animal(V p,V wo,V n,V albedo,float sheen)const{
        float facing=sat(dot(n,wo)),graze=1-facing;
        if(deep){
            V lampdir=un(g.cam.p+g.cam.r*.456f+g.cam.u*.494f-p);
            float nd=sat(dot(n,lampdir)*.899f+.101f);
            float g=dot(n,un(lampdir+wo));
            float spec=powf(sat(g),37)*sheen*.046f;
            return (albedo*(.068f+.921f*nd)+V(spec))*lamp(p)
                   +albedo*V(.001f,.012f,.022f)*ss(.8f,0,this->g.t);
        }
        float mu=dot(n,sun),scatter=ss(-.18f,.12f,mu),up=n.y*.5f+.5f;
        float vis=scatter>.0001f?shadow.light(p,n):0;
        float beam=energy(p);
        float caustic=.043f+.788f*beam*sqrtf(max(.0f,beam-.07f));
        V solar=warm?V(2.45f,2.245f,1.935f):V(2.213f,1.852f,1.509f);
        V diffuse=mix(warm?V(.111f,.218f,.365f):V(.059f,.143f,.189f),V(.211f,.33f,.471f),sq(up));
        float ndl=max(0.f,(mu+.068f)*.936f);
        V h=un(sun+wo);float ndh=sat(dot(n,h));
        float rough=mix(.39f,.123f,sat(sheen));
        float a2=sq(rough),d=1+(a2-1)*ndh*ndh;
        float specGate=(.002f+.019f*sq(sheen)+.118f*q4(1-sat(dot(wo,h))))*a2/(.19f+3.6f*d*d*max(.2f,facing));
        float spec=shineTerm(specGate,ndh,sheen,facing);
        V direct=solar*(vis*caustic*scatter);
        V reflected=V(.075f,.193f,.246f)*(.37f+.63f*ss(-.29f,.579f,2*facing*n.y-wo.y));
        V rim=reflected*((.045f+.74f*q4(graze))*sheen);
        if(g.shot==WEIGHT){
            diffuse+=V(.096f,.227f,.329f)*(.61f+.73f*up);
            diffuse*=.591f+.336f*clouds.sunlight(p);
        }
        // The thin film of light seen reflected from the sky is strongest
        // on the turned slopes of a fold. Keep the wet dark skin visible.
        V reflectedEye=n*(2*facing)-wo;
        float window=ss(.39f,.891f,reflectedEye.y);
        float lobe=sat(dot(reflectedEye,sun));
        float sheenSun=q8(q4(lobe));
        V silver=mix(V(.014f,.058f,.074f),V(.636f,.796f,.93f),window);
        silver+=V(1.63f,1.34f,1.02f)*(sheenSun*(.177f+.31f*beam)*vis);
        float glass=(.0051f+.063f*q4(graze))*(.27f+.931f*sheen);
        V result=albedo*(diffuse+direct*ndl)+direct*spec+rim+silver*glass;
        if(g.shot==BELOW||g.shot==BREATH){
            float pale=ss(.162f,.713f,luma(albedo));
            result+=albedo*(warm?V(.051f,.138f,.152f):V(.11f,.21f,.251f))*(pale*(1-up*.68f));
        }
        if(g.shot==STILL)result+=albedo*V(.031f,.048f,.061f)*(.64f+.36f*ss(-.43f,.53f,n.y));
        return result*illumination(p);
    }
    inline float shineTerm(float g,float ndh,float s,float view)const{
        return min(.7f,g+.011f*q8(ndh)*s*s+.31f*powf(ndh,88)*s*s*(1.076f-view));
    }
    inline V skyOutside(V d,float blur)const{
        float mu=sat(dot(d,sky)),e=1-mu;
        V tint=mix(V(.964f,1.091f,1.243f),warm?V(.293f,.616f,.984f):V(.346f,.587f,.85f),sqrtf(sat(d.y)));
        float clouds=fb(3.81f*d.x+2.6f*d.y+.026f*g.s,4.09f*d.z-1.41f*d.y,3553);
        tint=mix(tint,V(1.364f,1.392f,1.432f),.73f*ss(.489f,.738f,clouds));
        float radiance=.021f/(.019f+e)+.0055f/(.0024f+e);
        float area=.000019f+blur*blur;
        radiance+=(.00468f/area)*expf(-e/area);
        return tint*(warm?.871f:.754f)+V(3.867f,3.182f,2.318f)*radiance;
    }
    inline V surface(V p,V d,float pixel)const{
        Window::Split boundary=window.sample(*ocean,p,d,pixel);
        V n=boundary.normal;
        float mu=sat(dot(n,d)),tr=boundary.transmitted;
        V skyCol=tr>.0003f?skyOutside(boundary.sky,boundary.blur):V(0);
        if(spindrift.moving&&tr>.034f)skyCol=spindrift.light(*ocean,p,boundary.sky,sky,skyCol);
        V reflect=d-n*(2*mu);
        float elev=ss(-.89f,.18f,reflect.y);
        V ref=mix(warm?V(.0019f,.043f,.117f):V(.003f,.053f,.101f),warm?V(.009f,.211f,.39f):V(.006f,.167f,.264f),elev*elev);
        if(tr<.955f){
            auto painted=[&](V point,V direction){
                V normal,c;
                float t=mirror.trace(point,direction,normal,c);
                if(t>=24)return V(0);
                V a=point+direction*t;
                float shadowed=shadow.visibility(a+normal*.012f),ang=sat(dot(normal,sun));
                float intensity=flux.lookup(a);
                // A finite facet of a wave sees a patch of skin. The
                // secondary image averages the narrowest caustics first.
                float fluxMean=(near?.731f:1.f),incident=1+fluxMean*(intensity-1);
                V gray=V(.209f,.287f,.359f)+V(2.17f,1.85f,1.697f)*(ang*shadowed*incident);
                V radiance=c*illumination(a)*gray;
                return (radiance-ref)*exp3(-extinction*t);
            };
            V reflected=painted(p,reflect);
            if(near){
                V a=painted(p-boundary.offset,un(reflect-boundary.sweep));
                V b=painted(p+boundary.offset,un(reflect+boundary.sweep));
                reflected=reflected*.382f+(a+b)*.309f;
            }
            ref+=reflected*ss(.955f,.863f,tr);
        }
        V color=ref+(skyCol-ref)*boundary.filter;
        if(ocean->bow.rate>0){
            float white=ocean->bow.bubbles(p.x,p.z)*1.217f;
            if(white>.013f){
                V phase=ocean->chop.get(p.x*1.21f,p.z*1.21f);
                float fizz=fb(p.x*36.61f+phase.x*5.12f+g.s*.81f,p.z*27.09f+phase.y*4.31f-g.s*3.41f,551);
                float hot=ss(.664f,.831f,fizz+white*.294f);
                color=mix(color,V(1.745f,1.994f,2.127f),sat(white*(.257f+.817f*fizz)));
                color+=V(2.794f,2.944f,2.844f)*(hot*white);
            }
        }
        return color;
    }
};

struct Water {
    const Stage& g;
    const Light& l;
    int dx=4,nx=0,ny=0,nb=0;
    float inv=0;
    vector<float> beams;
    Water(const Stage& g,const Light& l):g(g),l(l){}
    void integrate(){
        if(l.deep)return;
        dx=g.w<1024?3:4;nx=(g.w+dx-1)/dx+1;ny=(g.h+dx-1)/dx+1;
        nb=l.near?41:54;
        float range=l.near?23.f:38.f;
        inv=(nb-1)/sqrtf(range);
        beams.resize(size_t(nx)*ny*nb);
        for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            V d=un(g.cam.ray(i*dx+.5f,j*dx+.5f));
            float* ray=beams.data()+size_t(j*nx+i)*nb;
            float sum=0,z=0;
            float shift=.5f+(h(i,j,981)-.5f)*.27f;
            ray[0]=0;
            for(int k=1;k<nb;k++){
                float next=sq(k/inv),delta=next-z;
                float distance=z+shift*delta;
                V p=g.cam.p+d*distance;
                if(p.y>.35f){for(int m=k;m<nb;m++)ray[m]=sum;break;}
                float vis=l.shadow.visibility(p);
                float f=l.flux.lookup(p);
                float broad=.026f+.816f*f+.158f*f*f;
                float cone=.152f*min(f,1.f)+.927f*sq(clip(f-.341f,0.f,4.42f));
                float intensity=vis*mix(broad,cone,l.warm?.913f:g.shot==BELOW?.861f:.339f);
                if(g.shot==WEIGHT)intensity*=l.clouds.sunlight(p);
                float through=expf(-.079f*distance+.054f*min(0.f,p.y));
                sum+=intensity*through*(.079f*delta);
                ray[k]=sum;z=next;
            }
        }
    }
    inline float volume(int x,int y,float distance)const{
        int i=x/dx,j=y/dx;
        float u=float(x-i*dx)/dx,v=float(y-j*dx)/dx;
        float q=min(nb-1.001f,sqrtf(max(0.f,distance))*inv);
        int k=int(q);float w=q-k;
        const float* p=beams.data()+(j*nx+i)*nb+k;
        auto get=[&](int a){return mix(p[a],p[a+1],w);};
        return mix(mix(get(0),get(nb),u),mix(get(nx*nb),get((nx+1)*nb),u),v);
    }
    inline V openWater(V d,float length)const{
        float t=sat(.5f+.5f*d.y),dir=.08f+.92f*t*t;
        V tint=l.warm?mix(V(.00096f,.014f,.052f),V(.038f,.169f,.319f),dir):
                     mix(V(.00073f,.0114f,.032f),V(.028f,.159f,.268f),dir);
        if(g.shot==WEIGHT){
            V p=g.cam.p+d*min(length*.48f,13.7f);
            tint*=(.479f+1.526f*ss(-.398f,.733f,d.y-.316f*d.x))*(.744f+.221f*l.clouds.sunlight(p));
        }
        V k=l.extinction-l.down*d.y;
        V hem=V(l.extinction.x/k.x,l.extinction.y/k.y,l.extinction.z/k.z);
        return tint*hem*(V(1)-exp3(-k*length))*l.illumination(g.cam.p);
    }
    inline V backlight(int x,int y,V d,float length)const{
        float ct=dot(d,l.sun),x0=max(0.f,1-ct);
        float phase=.085f+.032f/(.029f+x0)+.007f/(.00351f+x0);
        if(l.warm||g.shot==BELOW)phase*=1.12f+.23f*ss(.68f,.968f,ct);
        V sunHue=l.warm?V(.092f,.267f,.349f):V(.077f,.309f,.374f);
        sunHue=mix(sunHue,V(.513f,.548f,.497f),.82f*ss(.921f,1.007f,ct));
        float light=volume(x,y,length);
        if(g.shot==WEIGHT)return V(.011f,.303f,.521f)*(max(.08f,phase+.028f)*l.depthFade*light);
        return sunHue*(phase*l.depthFade*light);
    }
    inline V abyss(V d,float dist)const{
        float blue=ss(-.7f,.93f,d.y)*ss(.916f,-.163f,g.t);
        V out=V(.00189f,.00442f,.00557f)+V(.00028f,.0196f,.0359f)*blue;
        V axis=un(g.cam.f-g.cam.r*.142f-g.cam.u*.094f);
        float spot=ss(.847f,1.02f,dot(axis,d));
        return out*(1-expf(-.237f*dist))+V(.00168f,.00317f,.00337f)*(sq(spot)*(1-expf(-.65f*dist)));
    }
    void expose(Frame& f)const{
        const auto& c=g.cam;
        for(int j=0;j<g.h;j++)for(int i=0;i<g.w;i++){
            int k=i+j*g.w;
            V ray=c.ray(i+.5f,j+.5f);
            float s=len(ray);
            V dir=ray/s;
            float near=f.z[k]*s;
            bool hasSurface=false;
            if(l.ocean&&dir.y>.026f&&-c.p.y<dir.y*72&&near*dir.y>-c.p.y-.77f){
                float t=l.ocean->crossing(c.p,dir);
                if(t>0&&t<near){near=t;hasSurface=true;f.z[k]=near/s;f.n[k]=0;}
            }
            V color;
            if(near<155.f){
                V p=c.p+dir*near;
                if(hasSurface){
                    float pixel=near/c.F*min(2.7f,1/max(.16f,dir.y));
                    color=l.surface(p,dir,pixel);
                }else color=l.animal(p,-dir,f.n[k],f.color[k],f.sheen[k]);
                color*=exp3(-l.extinction*near);
            }
            if(l.deep)color+=abyss(dir,near);
            else {
                V ambient=openWater(dir,near),shaft=backlight(i,j,dir,near);
                if(!hasSurface&&near<32.f&&g.shot!=WEIGHT){
                    float blocked=ss(.1f,.77f,dir.y)*ss(.25f,4.716f,near);
                    ambient*=1-.294f*blocked;shaft*=1-.222f*blocked;
                }
                color+=ambient+shaft;
            }
            f.color[k]=color;
        }
    }
};
}
