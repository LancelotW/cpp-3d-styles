#pragma once
#include "eruption.h"
#include "street.h"

namespace vesuvio {
struct Exposure {
    V light;float amount;
    inline Exposure operator+(const Exposure& b)const{return {light+b.light,amount+b.amount};}
    inline Exposure operator-(const Exposure& b)const{return {light-b.light,amount-b.amount};}
    inline Exposure operator*(float t)const{return {light*t,amount*t};}
};
// The four depths follow the actual accumulation of optical thickness.
// Each high-resolution tile, roof or sail can therefore cut into the
// cloud independently, even after sampling the volume over a wide pupil.
struct Deep {
    V light;
    float amount=0,start=0,quarter=0,half=0,end=0;
    inline Exposure at(float d)const{
        if(d>=end)return {light,amount};
        if(d<=start||amount<.00001f)return {V(0),0};
        float a;
        if(d<quarter)a=min(.205f,amount)*(d-start)/max(.001f,quarter-start);
        else if(d<half)a=mix(.205f,min(.596f,amount),(d-quarter)/max(.001f,half-quarter));
        else a=mix(min(.596f,amount),amount,(d-half)/max(.001f,end-half));
        return {light*(a/amount),a};
    }
};
struct Ranges {
    static constexpr int tile=12;
    struct Pair {float near=1e7f,far=-1;};
    int nx,ny;
    vector<Pair> slices;
    Ranges(const Bank& v,const Camera& c,int w,int h):nx((w+tile-1)/tile),ny((h+tile-1)/tile),slices(nx*ny){
        constexpr int width=8;
        float sx=float(w)/(c.w*tile),sy=float(h)/(c.h*tile);
        for(int k=v.activeZ.lo/width*width;k<=v.activeZ.hi;k+=width)
        for(int j=v.activeY.lo/width*width;j<=v.activeY.hi;j+=width)
        for(int i=v.activeX.lo/width*width;i<=v.activeX.hi;i+=width){
            bool active=false;
            for(int z=k;z<min(k+width,v.nz)&&!active;z++)for(int y=j;y<min(j+width,v.ny)&&!active;y++){
                int b=z*v.plane+y*v.nx;
                for(int x=i;x<min(i+width,v.nx);x++)if(v.lit[b+x].w>-.49f){active=true;break;}
            }
            if(!active)continue;
            V a=v.origin+v.cell*V(i-1,j-1,k-1);
            V b=a+v.cell*(width+2);
            float l=1e7f,r=-l,t=l,d=r,n=l,f=r;
            for(int mask=0;mask<8;mask++){
                V p=V(mask&1?a.x:b.x,mask&2?a.y:b.y,mask&4?a.z:b.z)-c.p;
                float z=dot(p,c.f);
                n=min(n,z);f=max(f,z);
                if(z<=.001f)continue;
                float x=(c.cx+c.F*dot(p,c.r)/z)*sx,y=(c.cy-c.F*dot(p,c.u)/z)*sy;
                l=min(l,x);r=max(r,x);t=min(t,y);d=max(d,y);
            }
            if(f<=.001f)continue;
            if(n<=.001f){l=t=0;r=float(nx);d=float(ny);}
            int x0=max(0,int(floorf(l))),y0=max(0,int(floorf(t)));
            int x1=min(nx-1,int(floorf(r))),y1=min(ny-1,int(floorf(d)));
            for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
                Pair& q=slices[y*nx+x];q.near=min(q.near,n);q.far=max(q.far,f);
            }
        }
    }
    Pair get(int x,int y)const{return slices[x/tile+(y/tile)*nx];}
};
#include "umbra.h"
struct Fog {
    Umbra umbra;
    int w=0,h=0;float sx=0,sy=0;
    vector<Deep> plate;
    Mask footprint;
    V corner,voxel,key;
    inline float shadow(V p)const{
        if(!footprint.w)return 1.f;
        p+=key*((corner.y+12.f*voxel.y-p.y)/key.y);
        float x=(p.x-corner.x)/voxel.x,z=(p.z-corner.z)/voxel.z;
        float ramp=min(min(x,footprint.w-1.f-x),min(z,footprint.h-1.f-z));
        if(ramp<=0)return 1.f;
        return mix(1.f,footprint.sample(x,z),ss(0.f,10.f,ramp));
    }
    template<typename Volume>static inline bool intersect(V from,V d,const Volume& v,float& a,float& b){
        for(int i=0;i<3;i++){
            if(abs(d[i])<1e-8f){
                if(from[i]<=v.origin[i]||from[i]>=v.last[i])return false;
                continue;
            }
            float r=1.f/d[i];
            float near=(v.origin[i]-from[i])*r,far=(v.last[i]-from[i])*r;
            a=max(a,min(near,far));b=min(b,max(near,far));
        }
        return a<b;
    }
    template<int kind>
    static Deep march(const Day& day,const Bank& v,const Street& bed,const Silt& pores,V direction,Ranges::Pair bounds,float jitter){
        Deep out;
        float scale=len(direction);V d=direction/scale;
        float first=max(.012f,bounds.near*scale),last=bounds.far*scale;
        float nearBed=FAR,farBed=0;
        if constexpr(kind==SURGE)if(bed.active){
            nearBed=.015f;farBed=FAR;
            if(intersect(day.cam.p,d,bed,nearBed,farBed)){
                first=min(first,nearBed);
                last=max(last,farBed);
            }else{nearBed=FAR;farBed=0.f;}
        }
        if(!intersect(day.cam.p,d,v,first,last))return out;
        float step=v.step;
        V a=(day.cam.p-v.origin)*v.inv,b=d*v.inv;
        float t=first+step*jitter;
        float lightDistance=0,op=0;
        V energy(0);
        const float frequency=v.detail;
        float advance=step*1.93f;
        V grainZero,grainSlope;
        if constexpr(kind!=TREE){
            grainZero=v.grainFlow<kind>(day.cam.p)*(frequency*3.75f);
            if constexpr(kind==SURGE)grainSlope=V(d.x-.083f*d.z,d.y+.12f*d.z,d.z+.18f*d.y)*(frequency*3.75f);
            else grainSlope=d*(frequency*3.75f);
        }
        while(t<last&&op<.9864f){
            V u=a+b*t;
            if(u.x<0||u.y<0||u.z<0||u.x>=v.nx-1||u.y>=v.ny-1||u.z>=v.nz-1){t+=step;continue;}
            Quartet e=v.read(u);
            float local=0,limit=advance;
            if constexpr(kind==SURGE){
                if(t>=nearBed&&t<=farBed){
                    V at=day.cam.p+d*t;
                    limit=bed.marchLimit(at);
                    Quartet f=bed.read(at);
                    if(f.w>-.624f){
                        local=ss(-.47f,.031f,f.w);
                        float amount=ss(-.42f,.118f,f.w-e.w+.132f)*local;
                        float outline=max(f.w,e.w);
                        e=e+(f-e)*amount;
                        e.w=outline;
                    }
                }
            }
            if(e.w<-.658f){t+=limit;continue;}
            if(e.w<-.434f){t+=min(limit,step*1.29f);continue;}
            // A saturated path inside an unbroken bank has only
            // its diffuse tail left to contribute. Integrate that tail
            // at its optical centre over the final two mean free paths.
            if(op>.921f&&e.w>.544f&&local<.1f&&t+v.freePath*2.f<last){
                Quartet inside=v.read(u+b*(v.freePath*.88f));
                if(inside.w>.337f){
                    float residual=.98947f-op;
                    energy+=mix(e.xyz(),inside.xyz(),.527f)*(residual*.992f);
                    lightDistance+=residual*(t+.667f*v.freePath);
                    out.end=t+v.freePath*(1.561f-.78f*ss(.923f,.985f,op));
                    op+=residual;
                    break;
                }
            }
            V q;
            if constexpr(kind==TREE)q=v.grainFlow<kind>(day.cam.p+d*t)*(frequency*3.75f);
            else q=grainZero+grainSlope*t;
            Lift powder=pores.powder(q);
            Lift minute=pores.powder(rotateCloud(q)*3.142f+V(4.782f*powder.rough,-3.217f*powder.rough,17.342f));
            float rho=e.w+powder.rough+.531f*minute.rough;
            float stride=step;
            float relief=powder.light+.68f*(minute.light-1.f);
            if constexpr(kind==TREE){
                relief=1.f+1.43f*(powder.light-1.f)+.884f*(minute.light-1.f);
                rho+=.096f*powder.rough+.184f*minute.rough;
            }
            if constexpr(kind==SURGE){
                float close=ss(724.f,56.f,t);
                stride*=(1.f-.277f*close)*(1.f+.531f*ss(.439f,.95f,op));
                stride=min(stride*(1.f-.54f*local),limit);
            }
            if(rho<-.12f){t+=stride;continue;}
            float ds=stride/v.freePath;
            float cloud=ss(-.113f,.254f,rho)*(.74f+.41f*sat(rho)+.23f*powder.rough);
            float depth=cloud*ds*(1.f+1.568f*local);
            float absorb=depth/(1.f+depth*(.5f+.074f*depth));
            float alpha=(1.f-op)*absorb;
            float reach=t+stride*.5f;
            if(op==0.f&&alpha>0.f)out.start=max(0.f,reach-stride);
            if(op<.002f&&op+alpha>=.002f)out.start=max(0.f,reach-stride*(1.f-(.002f-op)/max(.0000001f,alpha)));
            if(op<.205f&&op+alpha>=.205f)out.quarter=reach-stride*(1.f-(.205f-op)/alpha);
            if(op<.596f&&op+alpha>=.596f)out.half=reach-stride*(1.f-(.596f-op)/alpha);
            if(alpha>.0001f||(alpha>0.f&&op<.002f))out.end=reach;
            V c=e.xyz()*clip(relief,.28f,1.72f);
            energy+=c*alpha;
            op+=alpha;
            lightDistance+=alpha*t;
            t+=stride;
        }
        if(op<.00011f)return {};
        // A trace amount of ash near a knot can cross the threshold
        // without crossing the per-step noise floor. Keep the complete
        // optical interval, with coincident knots on transparent paths.
        out.amount=op;
        if constexpr(kind==SURGE||kind==TREE){
            // At high optical depth complete the unresolved tail in ash.
            // Even one per cent of a bright flame creates a false pinhole.
            float delta=ss(.961f,.986f,op)*(.9999f-op);
            energy*=1.f+delta/op;
            float ratio=1.f+delta/op;
            lightDistance*=ratio;
            op=out.amount=op+delta;
        }
        out.end=max(max(out.start,out.end),max(out.half,out.quarter));
        out.half=out.half<=0?out.end:max(out.half,out.quarter);
        out.quarter=out.quarter<=0?out.half:out.quarter;
        out.start=min(out.start,out.quarter);
        float distance=lightDistance/op;
        V mid=day.cam.p+d*distance;
        V haze;float optical;
        if constexpr(kind==TREE){
            float elevation=ss(1190.f,4710.f,mid.y);
            haze=mix(V(.201f,.207f,.218f),V(.134f,.161f,.198f),elevation);
            optical=distance*(.0000246f-.0000133f*elevation);
        }else if constexpr(kind==RUN){
            haze=day.aerial*(.534f-.22f*sat(d.y));
            optical=distance*.0000162f;
        }else{
            // The last turbulent wavelengths are sampled along the
            // optical centre of the visible air. A short shutter blurs
            // them preferentially along the fast direction of flow.
            float close=ss(601.f,100.f,distance);
            if(close>.001f){
                V q=grainZero+grainSlope*distance;
                V flow((q.x+.28f*q.y)*1.307f,(q.y-.19f*q.x)*1.169f,q.z*.313f);
                Lift vx=pores.powder(flow);
                V s=rotateCloud(flow)*3.405f+V(3.1f*vx.rough,-2.21f*vx.rough,1.117f);
                Lift vy=pores.powder(s);
                float swell=(vx.light-1.013f)*.574f+(vy.light-1.013f)*.367f;
                float approach=ss(236.f,14.f,distance);
                if(approach>.001f){
                    Lift vz=pores.powder(rotateCloud(s)*2.903f+V(1.72f*vy.rough,0,-3.879f*vy.rough));
                    swell+=approach*(.321f*(vz.light-1.01f)+.378f*(vx.rough-.64f*vy.rough));
                }
                energy*=clip(1.f+close*swell,.42f,1.54f);
            }
            haze=day.aerial*(.563f+.26f*sat(d.y));
            optical=distance*day.airCoeff*.593f;
        }
        out.light=mix(haze*op,energy,expf(-optical));
        return out;
    }
    template<int shot>void project(const Day& day,const Bank& v,const Street& bed){
        const auto& grains=dust();
        const Camera& cam=day.cam;
        int limit=shot==TREE?1696:shot==RUN?1196:1682;
        w=min(cam.w,limit);h=max(2,int(roundf(float(cam.h)*w/cam.w)));
        sx=float(w)/cam.w;sy=float(h)/cam.h;
        plate.resize(size_t(w)*h);
        Ranges ranges(v,cam,w,h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            auto hit=ranges.get(i,j);if(hit.near>=hit.far)continue;
            V d=cam.ray((i+.5f)/sx,(j+.5f)/sy);
            float jitter=.119f+.762f*::h(i,j,831);
            plate[i+j*w]=march<shot>(day,v,bed,grains,d,hit,jitter);
        }
    }
    explicit Fog(const Day& day,const Stage& scene){
        if((day.shot==TREE&&day.time<47.322f)||day.shot<TREE)return;
        Timer clock;Bank v(day);
        if(day.shot==TREE)pine(v);
        else if(day.shot==RUN)downwind(v);
        else current(v);
        if(v.activeX.lo>v.activeX.hi||v.activeY.lo>v.activeY.hi||v.activeZ.lo>v.activeZ.hi)return;
        clock.mark("carrier");v.disturb();clock.mark("fold");v.illuminate(day);clock.mark("shadow");
        Street bed;
        if(day.shot==SURGE){
            scatterFire(v,scene);
            bed.deflect(v,scene);
            clock.mark("streets");
        }
        if(day.shot==TREE){
            umbra.cast(v,day);
            footprint=std::move(v.footprint);corner=v.origin;key=day.sun;voxel=v.cell;
            project<TREE>(day,v,bed);
        }
        else if(day.shot==RUN)project<RUN>(day,v,bed);
        else project<SURGE>(day,v,bed);
        clock.mark("integral");
    }
    inline V over(float x,float y,float distance,V under)const{
        if(!w)return under;
        float a=clip(x*sx-.5f,0,w-1.001f),b=clip(y*sy-.5f,0,h-1.001f);
        int i=int(a),j=int(b),k=i+j*w;
        if(plate[k].amount+plate[k+1].amount+plate[k+w].amount+plate[k+w+1].amount<1e-6f)return under;
        float u=a-i,v=b-j;
        Exposure c=mix(mix(plate[k].at(distance),plate[k+1].at(distance),u),
                       mix(plate[k+w].at(distance),plate[k+w+1].at(distance),u),v);
        return c.light+under*(1.f-c.amount);
    }
    inline V reflected(const Camera& c,V d,V under)const{
        if(!w)return under;
        float z=dot(d,c.f);if(z<.145f)return under;
        float x=c.cx+c.F*dot(d,c.r)/z,y=c.cy-c.F*dot(d,c.u)/z;
        float gate=min(min(x,c.w-x),min(y,c.h-y))/c.w;
        if(gate<-.04f)return under;
        return mix(under,over(x,y,FAR,under),ss(-.04f,.027f,gate));
    }
};
}
