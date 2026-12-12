#pragma once
#include "mesh.h"
#include "fountain.h"
#include "discharge.h"
#include "cinders.h"
namespace vesuvio {
struct Plinian:Grid{
    const Day& day;
    bool run,empty=false;
    V eye,sun;
    float time;
    vector<vec> velocity;
    vector<int> clear;
    static constexpr int A=260,B=144,C=132;
    static constexpr int ax=(A+3)/4,ay=(B+3)/4,az=(C+3)/4;
    static V spacing(const Day& d){
        float a=d.time-47.541667f;
        if(d.shot==RUN)return V(167.f+64.f*d.t,46.3f,225.f+71.f*d.t);
        return V(17.4f+56.f*ss(1.18f,9.16f,a),
                 18.8f+23.8f*ss(-.28f,3.01f,a),
                 21.f+49.5f*ss(1.56f,8.87f,a));
    }
    static V corner(const Day& d){
        V s=spacing(d);
        if(d.shot==RUN)return V(-1421,763,-.524f*C*s.z);
        return V(vent.x-s.x*(A*.409f),479.f-287.f*ss(48.9f,52.8f,d.time),vent.z-s.z*(C*.53f));
    }
    explicit Plinian(const Day&d):
        Grid(A,B,C,corner(d),spacing(d)),day(d),run(d.shot==RUN),eye((d.cam.p-base)*inv),sun(d.sun*inv),
        time(run?d.time-57:d.time-47.541667f){
        empty=!run&&time<-.003f;
        if(empty)return;
        Timer cpu;
        int frame=run?224+int(time*5.01f):int(std::round((d.time-47)*24.f));
        const auto& gas=Fountain::expose(frame);
        cpu.mark("column");
        deposit(gas);cpu.mark("fall");
        blur();cpu.mark("diffuse");
        shadows(run?un(V(.92f,.415f,-.582f)):d.sun);
        light();cpu.mark("light");
        vector<float>().swap(up);
        if(run)vector<float>().swap(direct);
        distance();cpu.mark("distance");
        if(getenv("CALDERA_TRACE")){
            V centre=(vent-base)*inv;
            fprintf(stderr,"field %.3f %.3f %.3f  roof light %.4f at %.2fs  ",centre.x,centre.y,centre.z,shadow(day.cam.p),day.time);
        }
    }
    inline void scatter(V p,V v,float mass){
        V q=(p-base)*inv;
        if(q.x<1.f||q.y<1.f||q.z<1.f||q.x>=A-2.f||q.y>=B-2.f||q.z>=C-2.f)return;
        int x=q.x,y=q.y,z=q.z;
        float a=q.x-x,b=q.z-z,c=q.y-y;
        vec* d=dust.data()+ix(x,y,z);
        vec particle=v4(v,1.f)*mass;
        d[0]+=particle*((1-a)*(1-b)*(1-c));
        d[1]+=particle*(a*(1-b)*(1-c));
        d[A]+=particle*((1-a)*b*(1-c));
        d[A+1]+=particle*(a*b*(1-c));
        d[plane]+=particle*((1-a)*(1-b)*c);
        d[plane+1]+=particle*(a*(1-b)*c);
        d[plane+A]+=particle*((1-a)*b*c);
        d[plane+A+1]+=particle*(a*b*c);
    }
    void deposit(const vector<Grain>& gas){
        float cell=inv.x*inv.y*inv.z;
        float offset=run?fr(time*5.01f)/24.f:0.f;
        for(const auto& b:gas){
            V q=b.p;
            if(run)q+=b.v*offset;
            float h=q.y;
            float distal=sqrtf(q.x*q.x+q.z*q.z);
            float load=b.mass;
            if(!b.family)load*=1.f-(run?.854f:.792f)*ss(.079f,.814f,b.rain);
            float area=0;
            if(run){
                if(b.family||b.loft<.2f)continue;
                float w=day.t;
                float age=b.age+offset;
                float part=ss(.36f,.96f,b.loft);
                V p=vent+V(q.x*(2.483f+.872f*w)+5486.f+westward(age)*w,
                    (q.y-2910.f)*1.08f+2630.f-377.f*w-.057f*distal,q.z*(2.11f+.812f*w)-611.f-4481.f*w);
                p.y-=126.f*ss(2.81f,7.21f,age)*(1.31f-b.charge);
                p.y+=342.f*sinf(q.z*.00144f+q.x*.000561f+.17f*w)+227.f*sinf(q.z*.00291f+.52f)*part;
                V v=V(b.v.x*.653f+813.f,b.v.y*.235f-53.f,b.v.z*.671f-581.f);
                area=(4310.f+15512.f*ss(881,5410,distal))*part;
                float column=area*cell*load;
                scatter(p,v,column);
                if(q.x>53.f&&age>2.137f&&b.loft>.74f){
                    // The large grains have settled farther since we left
                    // the terrace. The sloping striations are transported
                    // sediment drawn from the same windblown crest.
                    float sleeve=ss(103.f,1318.f,q.x)*ss(7410.f,4110.f,q.x)*ss(2.148f,4.77f,age);
                    float fraction=ss(.082f,.894f,b.ballast);
                    vec patch=eddy().field(V(.00119f*(q.x-762.f*age),.431f*b.charge,
                                             .00161f*(q.z-213.f*age)));
                    float lane=ss(-.426f,1.294f,patch.z+.574f*patch.x);
                    float settled=sleeve*(.633f*lane+.367f)*fraction;
                    float drift=settled*(.741f+1.113f*b.inertia);
                    float sweep=1.33f*patch.w+.632f*patch.x-.237f*patch.z;
                    V tail=p+V(1656.f,-1703.f,717.f+1098.f*sweep)*drift;
                    float grains=column*sleeve*(.048f+.212f*lane);
                    V out=v+V(461.f,-376.f,-96.f)*settled;
                    scatter(tail,out,grains);
                }
                continue;
            }
            if(!b.family){
                float level=ss(40,2930,h);
                area=133.f+184.f*level+(746.f+3087.f*ss(621,3914,distal))*b.loft;
                area*=1.f-.672f*ss(806.f,2971.f,q.x)*ss(-951.f,657.f,q.z+.089f*q.x);
            }else if(b.family==1){
                area=162.f*ss(1.61f,.88f,b.age);
            }else{
                area=(245.f+667.f*ss(0,3.1f,b.age))*ss(-1093.f,-827.f,h)*ss(3867.f,2552.f,distal);
                if(b.inertia>.38f){
                    float contact=slopes().at(vent.x+q.x,vent.z+q.z)+7.f;
                    scatter(V(vent.x+q.x,contact,vent.z+q.z),b.v,cell*area*load*.68f);
                }
            }
            scatter(vent+q,b.v,cell*area*load);
        }
    }
    static float westward(float age){return 1321.f+237.f*age;}
    void blur(){
        // Deposit conservatively with a compact separable diffusion.
        // Velocity is carried by the very same mass as the ash.
        velocity.resize(dust.size());
        vec* from=dust.data();vec* to=velocity.data();
        for(int a:{1,A,plane}){
            for(int y=1;y<B-1;y++)for(int z=1;z<C-1;z++){
                int k=ix(1,y,z);
                for(int x=1;x<A-1;x++,k++){
                    to[k]=from[k]*.532f+(from[k+a]+from[k-a])*.234f;
                }
            }
            swap(from,to);
        }
        if(from!=dust.data())swap(dust,velocity);
        for(int k=0;k<plane*ny;k++){
            float q=dust[k].w;
            if(q<=.000000027f){dust[k]=velocity[k]=vec{};continue;}
            velocity[k]=dust[k]*(1.f/q);
        }
    }
    void light(){
        const auto& e=eddy();
        float gate=ss(.07f,.91f,day.t);
        // A second aperture opens towards the gulf. Integrate a slanted
        // path through the illuminated side of the plume, then use both
        // that hemisphere and the vertical sky to light the shaded face.
        vector<float> gulf(dust.size());
        V slant=un(run?V(-1.f,.429f,.12f):V(-.31f,.32f,-1.f));
        float ax=run?delta.x/abs(slant.x):delta.z/abs(slant.z);
        V off=slant*ax*inv;
        for(int y=B-2;y>=0;y--){
            int liy=min(B-1,y+max(1,int(off.y+.41f)));
            for(int z=0;z<C;z++){
                int liz=run?min(C-1,z+1):max(0,z-1);
                int id=ix(0,y,z);int prev=ix(0,liy,liz);
                for(int x=1;x<A;x++){
                    float side=run?gulf[prev+x-1]:mix(gulf[prev+x],gulf[prev+x-1],sat(-off.x));
                    gulf[id+x]=side*.986f+ax*dust[id+x].w;
                }
            }
        }
        for(int y=0;y<B;y++)for(int z=0;z<C;z++)for(int x=0;x<A;x++){
            int k=ix(x,y,z);vec a=dust[k];
            float m=a.w;
            if(m<.000000027f)continue;
            V p=at(x,y,z),home=p-vent;
            float tau=max(0.f,direct[k]-m*.5f*delta.y);
            float scatter=1.f/(1.f+.257f*tau);
            float key=expf(-.852f*tau);
            float ceiling=1.f/(1.f+.652f*up[k]);
            float through=1.f/(1.f+.415f*max(0.f,gulf[k]-m*ax*.5f));
            vec mineral=e.field((home+V(-66,-364,88)*time)*V(.0015f,.0011f,.0018f));
            float high=ss(591.f,3219.f,home.y+171.f*mineral.x);
            float fringe=ss(.0141f,.00036f,m);
            V src;
            if(run){
                V edge=mix(V(.74f,.444f,.247f),V(.12f,.112f,.119f),gate);
                V dark=mix(V(.035f,.026f,.024f),V(.005f,.008f,.015f),gate);
                src=dark+edge*(.787f*key+.261f*scatter+.062f*ceiling+.089f*fringe);
                src+=day.ambient*(through*(.336f+.168f*mineral.x));
            }else{
                float warmth=sat(1.f-high+.319f*mineral.x);
                V ore=mix(V(.679f,.694f,.754f),V(.494f,.341f,.268f),warmth);
                V coal=mix(V(.015f,.021f,.033f),V(.029f,.014f,.009f),warmth);
                float fill=(.163f+.089f*mineral.w+.054f*mineral.x)*ceiling;
                float surf=(.019f+.147f*through)*(.89f+.528f*mineral.z);
                float silver=key*(1.427f+.617f*fringe);
                src=coal*(.513f+.207f*fringe)+ore*day.direct*(.143f*scatter+silver)+day.ambient*(fill+surf);
                src+=V(.013f,.012f,.009f)*fringe*(.69f+.264f*mineral.y);
                if(day.flash>.001f){
                    float received=Discharge::irradiance(home,day.time);
                    src+=V(.341f,.372f,.593f)*received;
                }
            }
            dust[k]=v4(src*m,m);
        }
    }
    static int coarse(int i,int j,int k){return (i>>2)+ax*((k>>2)+az*(j>>2));}
    void distance(){
        clear.assign(ax*ay*az,10000);
        for(int y=0;y<B;y++)for(int z=0;z<C;z++)for(int x=0;x<A;x++){
            if(dust[ix(x,y,z)].w>0)clear[coarse(x,y,z)]=0;
        }
        auto pass=[this](int start,int size,int step){
            int at=start+step;
            for(int i=1;i<size;i++,at+=step)clear[at]=min(clear[at],1+clear[at-step]);
            at-=step*2;
            for(int i=1;i<size;i++,at-=step)clear[at]=min(clear[at],1+clear[at+step]);
        };
        for(int i=0;i<ay*az;i++)pass(i*ax,ax,1);
        for(int i=0;i<ay;i++)for(int j=0;j<ax;j++)pass(i*ax*az+j,az,ax);
        for(int i=0;i<ax*az;i++)pass(i,ay,ax*az);
    }
    float shadow(V p)const{
        if(empty||run)return 1;
        V uv=(p-base)*inv;
        float a=0,b=23000.f;
        if(!window(uv,sun,a,b))return 1.f;
        V q=uv+sun*(a+.009f);
        int i=std::clamp(int(q.x),0,A-2),j=std::clamp(int(q.y),0,B-2),k=std::clamp(int(q.z),0,C-2);
        float shade=eight(direct.data()+ix(i,j,k),A,plane,q.x-i,q.z-k,q.y-j);
        return .024f+.976f*expf(-.88f*max(0.f,shade));
    }
    inline V limit(V p)const{
        return {clip(p.x,.0001f,A-1.0001f),clip(p.y,.0001f,B-1.0001f),clip(p.z,.0001f,C-1.0001f)};
    }
    vec ray(V dir,float depth,int x,int y)const{
        vec transparent{0,0,0,1};
        if(empty)return transparent;
        V du=dir*inv;
        float t0=0,t1=depth;
        if(!window(eye,du,t0,t1))return transparent;
        float stride=1.f/max(.000001f,abs(du.x)+abs(du.y)+abs(du.z));
        float distance=0,trans=1.f;
        float ds=stride*(run?.981f:.999f);
        float cycle=fr((run?time*.573f:time*1.06f)+.381f),other=fr(cycle+.5f);
        float q=ss(0,1,abs(2*cycle-1));
        float ds0=.36f+.273f*h(x,y,12149);
        float close=1.f-sat(dot(dir,day.sun));
        float side=1.f/(1.f+48.f*close);
        V colour=0;
        float cut=close<.0047f?.000008f:.0054f;
        for(float t=t0;t<t1&&trans>cut;t+=ds){
            float dt=min(ds,t1-t),along=t+dt*ds0;
            V pos=eye+du*along;
            int i=int(pos.x),j=int(pos.y),k=int(pos.z);
            int gap=clear[coarse(i,j,k)];
            if(gap>4){t+=stride*(4.f*gap-16.f);continue;}
            vec raw=sample(pos);
            if(raw.w<.000000623f)continue;
            if(raw.w<.00000271f){
                float mu=dt*trans;
                colour+=v3(raw)*mu;
                trans-=mu*raw.w;distance+=along*mu*raw.w;
                continue;
            }
            V p=base+pos*delta-vent;
            V v=v3(eight(velocity.data()+ix(i,j,k),A,plane,pos.x-i,pos.z-k,pos.y-j));
            float hRise=ss(780,3370,p.y);
            float size=mix(.00767f,.00388f,hRise);
            if(run)size=.002314f;
            float sediment=run?ss(2111,667,p.y):ss(2613,1362,p.y)*ss(471,1168,p.y)*ss(641,1724,p.x);
            V strain(1.f,1.f-.591f*sediment,1.f);
            V a=(p-v*(cycle-.5f)*.37f)*size;
            V b=(p-v*(other-.5f)*.37f)*size;
            a.x+=.248f*sediment*a.y;
            b.x+=.248f*sediment*b.y;
            vec tuft=blend(eddy().field(a*strain),eddy().field(b*strain),q);
            V detail=V(.131f,.138f,.113f)*(run?.297f:1.f)*strain;
            V wave=v3(tuft)*(.82f+.792f*hRise);
            if(!run&&p.y<770.f)wave.y*=.416f+.584f*ss(72,712,p.y);
            if(run)wave.y*=1.141f+.471f*sediment;
            V load=wave*delta*.693f;
            V coord=p+load;
            auto grit0=grit().at((coord-v*((cycle-.5f)*.26f))*detail);
            auto grit1=grit().at((coord-v*((other-.5f)*.26f))*detail);
            auto lit=blend(grit0,grit1,q);
            wave+=V(.161f,.23f,.213f)*(lit.x-.91f);
            vec m=blend(raw,sample(limit(pos+wave)),.968f);
            if(m.w<.000000045f)continue;
            float pulse=ss(-1.49f,1.27f,tuft.w+.37f*tuft.x);
            float air=dt*m.w*(.19f+.79f*lit.x)*(.324f+1.626f*pulse);
            float through=1.f/(1.f+air*(1.f+air*.531f));
            float w=trans*(1.f-through);
            V unit=v3(m)/m.w;
            float light=.424f+.566f*ss(.047f,.38f,luma(unit));
            float ridge=max(.11f,.157f+.838f*lit.y)*(.691f+.613f*pulse);
            unit*=mix(1.f,ridge,light);
            unit*=1.f+side*(run?.19f:.474f);
            distance+=w*along;
            colour+=unit*w;
            trans*=through;
        }
        if(trans>.99999f)return transparent;
        distance/=max(.0001f,1.f-trans);
        if(run){
            float reach=ss(6919,30883,distance);
            V hue=day.aerial*(.341f+.23f*side)+day.direct*(.23f*side);
            colour=mix(colour,hue*(1-trans),.163f+.37f*reach);
        }else{
            float far=ss(0.f,10600.f,distance);
            float cover=ss(52.11f,55.91f,day.time);
            V veil=day.aerial*(.734f-.41f*cover);
            colour=mix(colour,veil*(1-trans),far*.193f);
        }
        return v4(colour,trans);
    }
    static V reflected(const Day& day,V dir,V sky){
        if(day.shot!=RUN||dir.y<.04f)return sky;
        float lower=.103f-.08f*day.t;
        float cloud=ss(lower-.081f,lower+.11f,dir.y+.092f*dir.z);
        return mix(sky,day.aerial*.67f,cloud*.714f);
    }
    // Integrate the dust in the first few kilometres of the valley.
    // This is the air between the court and the mountain. Its brighter
    // shafts narrow, travel and finally fall away with the *measured*
    // occlusion of the sun in the high plume.
    void shafts(Frame& f,const Mask& limits)const{
        if(run||time<1.48f)return;
        constexpr int N=342,M=186;
        vector<vec> illumination(N*M);
        float density=ss(1.48f,6.119f,time)*.000043f;
        for(int y=0;y<M;y++)for(int x=0;x<N;x++){
            V d=un(day.cam.ray((x+.5f)*f.w/N,(y+.5f)*f.h/M));
            float rho=density*ss(.929f,.217f,d.y);
            float shelter=ss(.62f,.099f,d.y);
            float angle=ss(.143f,.978f,dot(day.sun,d));
            float reach=3610.f+876.f*shelter;
            float step=reach/17.f,T=1.f;
            V exposure=0;
            for(int i=0;i<17;i++){
                V p=day.cam.p+d*(step*(i+.5f));
                float open=shadow(p);
                V flow=p+V(-135.f,31.f,66.f)*time;
                vec stirred=eddy().field(flow*V(.000813f,.00171f,.000835f));
                float dust=(.863f+.281f*stirred.z+.089f*stirred.w)*expf(-.000674f*max(0.f,p.y));
                float mass=T*rho*dust*step;
                V light=day.ambient*V(.249f,.286f,.334f);
                light+=day.direct*V(1.f,.927f,.837f)*(open*(.348f+.664f*angle));
                exposure+=light*mass;
                T-=mass;
            }
            illumination[x+N*y]=v4(exposure,T);
        }
        for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++){
            float z=limits(x,y);
            if(z<271.f)continue;
            float a=clip((x+.5f)*N/f.w-.5f,0,N-1.001f);
            float b=clip((y+.5f)*M/f.h-.5f,0,M-1.001f);
            vec v=four(illumination.data()+int(a)+N*int(b),N,a-int(a),b-int(b));
            V& c=f.color(x,y);
            c=mix(c,v3(v)+c*v.w,ss(271.f,4183.f,z));
        }
    }
    void resolve(Frame& f,const Mask& limits)const{
        if(empty)return;
        transport(*this,f,limits,run?1024:1200);
        if(!run&&time<2.74f)Ejecta<Plinian>(*this,f,limits).scatter();
        if(!run&&day.flash>.009f)Discharge::Shutter<Plinian>(*this,f,limits).open();
        shafts(f,limits);
    }
};
}
