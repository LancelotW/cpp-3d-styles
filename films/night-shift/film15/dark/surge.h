#pragma once
#include "snow.h"
namespace dark::surge {
// Soft bottom impact. A pair of rolling sheets starts along the keel.
// The flipper displaces a later, much smaller pressure front of its own.
// Motion is solved from the age of each parcel, making every film frame
// independent. Dense portions are integrated along both light and eye rays.
inline float coherent(V p,int seed){
    int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);
    float u=sm(p.x-x),v=sm(p.y-y),w=sm(p.z-z);
    U k=key(x,y,z)+U(seed)*1435973U;
    auto layer=[&](U k){
        return mix(mix(hash(k),hash(k+key(1)),u),
                   mix(hash(k+key(0,1)),hash(k+key(1,1)),u),v);
    };
    return mix(layer(k),layer(k+key(0,0,1)),w);
}
// Sub-grid entrainment. This periodic scalar field is carried with the
// decelerating sheet, on top of its much coarser resolved advection.
// Trilinear interpolation is done on a wraparound volume; its three
// length scales are prefiltered to the march interval along an eye ray.
struct Filigree {
    static constexpr int M=64,span=M+1;
    vector<float> grain;
    Filigree():grain(span*span*span){
        auto n=[](V q,int period,int seed){
            int x=floorf(q.x),y=floorf(q.y),z=floorf(q.z);
            float u=sm(q.x-x),v=sm(q.y-y),w=sm(q.z-z);
            auto value=[&](int a,int b,int c){
                return hash(key((a+x)&(period-1),(b+y)&(period-1),(c+z)&(period-1))+U(seed));
            };
            auto layer=[&](int c){
                return mix(mix(value(0,0,c),value(1,0,c),u),
                           mix(value(0,1,c),value(1,1,c),u),v);
            };
            return mix(layer(0),layer(1),w);
        };
        for(int z=0;z<=M;z++)for(int y=0;y<=M;y++)for(int x=0;x<=M;x++){
            V q=V(x,y,z)/M;
            V p=q+V(.059f,-.043f,.035f)*(n(q*8,8,6981)-.5f);
            float a=n(p*16,16,447),b=n(p*32,32,5281),c=n(p*64,64,1989);
            float v=.573f*a+.316f*b+.111f*c;
            grain[x+span*(z+span*y)]=clip(.973f+5.576f*(v-.5f),.059f,2.737f);
        }
    }
    inline float get(V q)const{
        int x=floorf(q.x),y=floorf(q.y),z=floorf(q.z);
        float u=q.x-x,v=q.y-y,w=q.z-z;
        auto a=grain.data()+(x&63)+span*((z&63)+span*(y&63));
        auto slice=[&](const float* a){
            return mix(mix(a[0],a[1],u),mix(a[span],a[span+1],u),w);
        };
        return mix(slice(a),slice(a+span*span),v);
    }
};
struct Tracer{V point,v;float radius,lum;U salt;};
struct Cell{
    V source=0;float density=0;
    Cell operator+(const Cell& a)const{return {source+a.source,density+a.density};}
    Cell operator-(const Cell& a)const{return {source-a.source,density-a.density};}
    Cell operator*(float a)const{return {source*a,density*a};}
};
struct Pool {
    static constexpr int NX=352,NY=72,NZ=224,stride=NX*NZ,coarseX=NX/8,coarseZ=NZ/8;
    static constexpr V resolution=V(20.f,27.777778f,20.f);
    static constexpr V pitch=V(.05f,.036f,.05f);
    static constexpr V start=V(-9.44f,-.921f,-8.72f);
    static constexpr V limit=V(8.06f,1.599f,2.38f);
    vector<Cell> q;
    std::array<unsigned char,(NX/8)*(NY/8)*(NZ/8)> active{};
    vector<Tracer> motes;
    float t=0;
    float mass=1;
    int touched=0;
    const Filigree *texture=nullptr;
    V roll;
    inline V coord(V p)const{return (p-start)*resolution;}
    static inline int address(int x,int y,int z){return x+z*NX+y*stride;}
    inline void deposit(V p,V radius,float amount){
        V at=coord(p),r=radius*resolution;
        int left=max(0,int(ceilf(at.x-r.x))),right=min(NX-1,int(floorf(at.x+r.x)));
        int low=max(0,int(ceilf(at.y-r.y))),high=min(NY-1,int(floorf(at.y+r.y)));
        int near=max(0,int(ceilf(at.z-r.z))),far=min(NZ-1,int(floorf(at.z+r.z)));
        float factor=amount/(radius.x*radius.y*radius.z);
        for(int j=low;j<=high;j++){
            float h=1-sq((j-at.y)/r.y);
            for(int k=near;k<=far;k++){
                float d=h-sq((k-at.z)/r.z);if(d<=0)continue;
                int idx=address(left,j,k);
                for(int i=left;i<=right;i++,idx++){
                    float v=max(0.f,d-sq((i-at.x)/r.x));
                    q[idx].density+=v*v*factor;
                }
            }
        }
    }
    inline Cell lookup(V p)const{
        int x=int(p.x),y=int(p.y),z=int(p.z);
        float u=p.x-x,v=p.y-y,w=p.z-z;
        const Cell* a=q.data()+address(x,y,z);
        auto face=[&](const Cell* a){
            return mix(mix(a[0],a[1],u),mix(a[NX],a[NX+1],u),w);
        };
        return mix(face(a),face(a+stride),v);
    }
    inline float density(V p)const{
        if(p.x<0||p.x>=NX-1||p.y<0||p.y>=NY-1||p.z<0||p.z>=NZ-1)return 0;
        int x=int(p.x),y=int(p.y),z=int(p.z);
        float u=p.x-x,v=p.y-y,w=p.z-z;
        const Cell* a=q.data()+address(x,y,z);
        auto face=[&](const Cell* a){
            return mix(mix(a[0].density,a[1].density,u),mix(a[NX].density,a[NX+1].density,u),w);
        };
        return mix(face(a),face(a+stride),v);
    }
    inline void prime(V p,V direction,float point,float onset,float speed,float strength,float vertical,float mass,
                      int number,U salt,bool fin=false){
        float a=t-onset;if(a<=0)return;
        V side=un(cross(Y,direction));
        V stem=un(direction);
        // Compression ejects a sediment-bearing layer that rolls over as
        // its contact with undisturbed water retards the free surface.
        float momentum=(fin?2.06f:1.79f);
        float texture=noise(1.31f*point,.813f*a,916);
        float curl=(.75f+.511f*texture);
        float limitLift=vertical*curl;
        float broad=.627f+.78f*noise(point*2.641f,.311f*a,268);
        for(int i=0;i<number;i++){
            RNG rng(mixhash(salt+U(i)*137653U));
            float leave=rng();
            float age=a-leave*leave*(fin?.839f:1.443f);
            bool late=rng.test(.358f);
            if(late)age-=rng(.03f,.81f);
            if(age<0)continue;
            float shape=rng(.68f,1.011f);
            float phase=rng(-.651f,.483f),duration=log1pf(age/momentum);
            float speedBias=.214f*(noise(1.032f*point,7.734f*leave,721)-.45f);
            float v0=speed*(.886f+.187f*rng()+speedBias)*(late?rng(.206f,.752f):1.f);
            float travelled=v0*momentum*duration;
            float core=limitLift*(1-expf(-1.035f*age))*(late?.619f:1.f);
            core*=.777f+.621f*noise(point*2.061f+.339f*leave,.078f*a,832);
            float radius=core*shape;
            float cycle=(.526f+1.64f*curl+.598f*(1-shape))*log1pf(age);
            float plume=ss(1.26f,3.278f,age);
            cycle*=1-(fin?.226f:.128f)*plume;
            float angle=-.5f*PI+cycle+phase+1.36f*leave;
            float amplitude=rng(.32f,1.f);
            float lift=core*(.718f+.193f*plume)+radius*amplitude*sinf(angle);
            if(fin)lift+=core*plume*(.375f+.411f*noise(point*3.396f,leave*3.381f,658));
            float bias=noise(point*3.303f,.694f*a,65);
            lift+=core*rng(-.285f,.243f)+.024f+core*(bias-.5f)*.87f;
            float sideways=(.026f+.158f*core)*rng(-1,1)+.065f*age*(texture-.5f);
            float out=travelled+radius*amplitude*cosf(angle);
            V centre=p+stem*out+side*sideways+X*(.046f*age);
            centre.y=bed(centre.x,centre.z)+max(.006f,lift);
            float swell=ss(0,.347f,age);
            float r=(.063f+.141f*(1-expf(-.668f*age)))*rng(.639f,1.291f);
            float density=mass*strength*broad*swell*expf(-.109f*age)*rng(.386f,1.525f);
            density*=late?.754f:1.f;
            V axes=V(r*1.18f,r*(.51f+.386f*ss(.0f,1.f,age)),r);
            deposit(centre,axes,density);
            if(rng.test(.734f)){
                V drift=stem*(v0/(1+age/momentum))+Y*(.19f*core*cosf(angle));
                V offset=V(rng(-1,1),rng(-1,1),rng(-1,1))*r*.786f;
                motes.push_back({centre+offset,drift,rng(.000734f,.002767f),
                                 1.246f*swell*expf(-.136f*age)*rng(.247f,1.683f),rng.word()});
            }
        }
    }
    void release(const Gate& s){
        t=s.s;mass=1;
        if(const char* q=getenv("DARK_SILT"))mass=atof(q);
        constexpr int points=168;
        for(int side:{-1,1}){
            for(int i=0;i<points;i++){
                float x=mix(-6.692f,4.737f,(i+.353f*::h(i,side))/points);
                float shoulder=x+1.81f,base=.927f*cetus::profile(x).width;

                float tap=.82f+.386f*noise(.931f*x,side,201);
                float head=ss(-4.476f,-6.311f,x),tail=ss(.61f,4.45f,x);
                V origin(x,0,side*(.197f+.647f*base));
                float nx=-.078f+.443f*tail-.831f*head+.348f*(noise(.672f*x,side,75)-.5f);
                V front(nx,0,float(side));
                float force=(.427f+.621f*base)*(1.f-.387f*tail)*tap;
                float speed=(.974f+.251f*base)*(1-.326f*tail)*tap;
                float touch=54.493f+.0321f*sq(shoulder)+.061f*(noise(x*2.37f,side,378)-.41f);
                float height=(.212f+.316f*base)*(.693f+.647f*noise(x*.592f,side,281));
                prime(origin,front,x,touch,speed,force,height,.0019f*mass,32,key(i,229,side));
            }
        }
        // A smaller, oblique sheet peels off the heavy edge of the paddle.
        // It reaches the housing several seconds after the body impact.
        auto rest=whale(60.f);
        for(int i=0;i<69;i++){
            float span=.521f+.472f*i/68.f;

            V a=rest.fin(-1,span-.01f,.36f),b=rest.fin(-1,span+.01f,.36f);
            V tangent=un(V(b.x-a.x,0,b.z-a.z));
            float age=56.117f+ss(.98f,.54f,span)*.727f;
            float e=ss(.506f,.879f,span);
            float kick=(.77f+.26f*noise(span*17.321f,.44f,561));
            for(int side:{-1,1}){
                V p=rest.fin(-1,span,side<0?.119f:.797f);
                V out=un(cross(Y,tangent)*(-side)+tangent*(.06f+.72f*ss(.743f,.995f,span)));
                if(side<0)out=un(out+V(-.361f,0,-.211f));
                float strength=(.406f+.786f*e)*(side<0?1.f:.43f);
                prime(p,out,span*4.6f,age,(side<0?1.544f:.993f)*kick,strength,
                      (.249f+.249f*e)*kick,.00137f*mass,23,key(i,1347,side),true);
            }
        }
        // The first displaced water strikes the folded joint again.
        // A pair of oblique vortices rolls up and overtakes the nearby
        // lens. The smaller one shears off before meeting the housing.
        for(int i=0;i<36;i++){
            float u=i/35.f,span=.689f+.254f*u;
            V origin=rest.fin(-1,span,.135f);
            V out=un(V(-.988f+.331f*u,0,-.511f-.486f*u));
            float start=56.367f+.417f*(1-u);
            float kick=ss(.015f,.268f,u)*ss(1.02f,.856f,u);
            float scale=.67f+.516f*noise(3.918f*u,.21f,631);
            float height=(.324f+.227f*scale)*(.72f+.44f*noise(8.67f*u,-.356f,94));
            prime(origin,out,3.88f*u,start,(1.58f+.201f*u)*scale,kick,height,.000876f*mass,
                  25,key(i,5419),true);
        }
        for(int i=0;i<37;i++){
            float k=(i+.5f)/37.f,angle=-PI*k;
            V n=horizon(angle);float kick=.72f+.314f*noise(k*4.33f,0,929);
            V p=rest.fin(-1,.983f,.436f);
            prime(p+n*.103f,n,3.17f*k,56.127f,1.37f*kick,.761f,.295f,.000937f*mass,19,key(i,7733,26),true);
        }
    }
    void disperse(){
        float seconds=t-54.54f;
        vector<float> curl(q.size());
        static const auto bottom=[](){
            vector<float> v(stride);
            for(int j=0;j<NZ;j++)for(int i=0;i<NX;i++)
                v[j*NX+i]=bed(start.x+i*pitch.x,start.z+j*pitch.z)-.045f;
            return v;
        }();
        float stamp=1.81f*log1pf(max(0.f,seconds*.646f));
        for(int y=0;y<NY;y++)for(int z=0;z<NZ;z++){
            int row=address(0,y,z);
            for(int x=0;x<NX;x++){
                Cell& v=q[row+x];if(v.density<.001f)continue;
                V p=start+V(x,y,z)*pitch;
                if(p.y<bottom[z*NX+x]){v.density=0;continue;}

                V drift=p-V(.082f*seconds,.121f*seconds,p.z<0?-stamp:stamp);
                float twist=coherent(drift*1.55f,261);
                V u=drift+V(.061f,-.108f,.262f)*twist;
                float small=coherent(u*6.57f,17),ash=coherent(u*12.317f,916);
                V swirl=V(.97f*small+.37f*twist-.67f,.76f*ash+.43f*small-.59f,twist+.42f*ash-.71f);
                float advected=density(V(x,y,z)+swirl*3.37f);
                float grain=.257f*twist+.441f*small+.302f*ash;
                float value=mix(v.density,advected,.778f);
                curl[row+x]=value*clip(.793f+4.016f*(grain-.462f),.032f,2.67f);
            }
        }
        for(size_t i=0;i<q.size();i++)q[i].density=curl[i];
    }
    inline void wake(int x,int y,int z){
        int a=x>>3,b=y>>3,c=z>>3;
        int center=a+(c+b*coarseZ)*coarseX;
        if(active[center]==2)return;
        for(int j=max(b-1,0);j<=min(b+1,NY/8-1);j++)
        for(int k=max(c-1,0);k<=min(c+1,coarseZ-1);k++)
        for(int i=max(a-1,0);i<=min(a+1,coarseX-1);i++){
            auto& q=active[i+(k+j*coarseZ)*coarseX];if(q==0)q=1;
        }
        active[center]=2;
    }
    void lamp(const Gate& s){
        for(int y=0;y<NY;y++)for(int z=0;z<NZ;z++){
            int row=address(0,y,z);
            for(int x=0;x<NX;x++){
                Cell& v=q[row+x];if(v.density<.0001f)continue;
                wake(x,y,z);touched++;
                V at(x,y,z);
                V p=start+at*pitch;
                if(!s.visible(p,.224f))continue;
                V lit;
                float travel=len(s.cam.p-p);
                for(const auto& lamp:s.lights){
                    float beam=lamp.voidLight(p);if(beam<.0001f)continue;
                    V line=lamp.p-p;float d=len(line);V l=line/d;
                    V ds=l*resolution;
                    float shadow=.051f*v.density+.143f*density(at+ds*.089f)
                               +.217f*density(at+ds*.264f)+.396f*density(at+ds*.586f)
                               +.617f*density(at+ds*1.138f);
                    float soft=.14f+.86f*expf(-.826f*shadow);
                    lit+=lamp.color*transport(travel+d)*(min(7.f,beam)*soft);
                }
                v.source=(lit*V(.141f,.127f,.096f)+V(.0016f,.0029f,.0032f))*v.density;
            }
        }
    }
    inline Cell ray(const Gate& s,V origin,V ray,float end)const{
        float lo=.014f,hi=end;
        for(int i=0;i<3;i++){
            float inv=1.f/(abs(ray[i])<1e-7f?1.e-7f:ray[i]);
            float a=(start[i]-origin[i])*inv,b=(limit[i]-origin[i])*inv;
            lo=max(lo,min(a,b));hi=min(hi,max(a,b));
        }
        if(hi<=lo)return {};
        float m=len(ray),dt=.044f/m;
        V base=origin+roll;
        V axis2=ray*V(60.427f,68.2f,58.04f);
        V at2=base*V(60.427f,68.2f,58.04f);
        at2.x+=base.z*13.371f;axis2.x+=ray.z*13.371f;
        at2.z+=base.y*17.326f;axis2.z+=ray.y*17.326f;
        Cell out;float weight=1;
        V at=coord(origin),axis=ray*resolution;
        for(float a=lo+.5f*dt;a<hi;){
            V q=at+axis*a;
            if(q.x<0||q.x>NX-1.01f||q.y<0||q.y>NY-1.01f||q.z<0||q.z>NZ-1.01f){a+=dt;continue;}
            int index=(int(q.x)>>3)+((int(q.z)>>3)+(int(q.y)>>3)*coarseZ)*coarseX;
            if(!active[index]){a+=dt*5.071f;continue;}
            Cell hit=lookup(q);
            if(hit.density>.0001f){
                float ds=.044f;
                if(a<8.6f){
                    float q=texture->get(at2+axis2*a);
                    float amount=max(.12f,.876f-.094f*a);
                    ds*=1+amount*(q-1.f);
                }
                float od=ds*hit.density;
                float k=ds/(1+.508f*od+.106f*od*od);
                out.source+=hit.source*(k*weight);
                weight*=max(0.f,1.f-k*hit.density);
                if(weight<.004f)break;
            }
            a+=dt;
        }
        if(end<21.f&&weight>.001f){
            V form=origin+ray*end,g=coord(form);
            if(g.y>-.5f&&g.y<NY-1&&g.z>0&&g.z<NZ-1&&g.x>0&&g.x<NX-1){
                V step=un(s.lights[0].p-form)*resolution;
                float tau=.087f*density(g+step*.045f)+.153f*density(g+step*.151f)+.241f*density(g+step*.336f)
                           +.379f*density(g+step*.617f)+.487f*density(g+step*.978f)+.683f*density(g+step*1.598f);
                weight*=.362f+.638f*expf(-.621f*tau);
            }
        }
        out.density=1-weight;
        return out;
    }
    void expose(const Gate& s,Pic& frame){
        if(s.shot!=TOUCH||s.s<54.45f)return;
        q.resize(NX*NY*NZ);
        release(s);
        static Filigree fieldNoise;
        texture=&fieldNoise;
        float lift=max(0.f,t-56.161f);
        float forward=2.051f*log1pf(.519f*lift);
        roll=V(.627f*forward-.013f*lift,-.133f*lift,.865f*forward+.171f*(t-54.46f));
        disperse();lamp(s);
        // The physical grains are exposed at the full gate. The 3-D
        // fluid is sampled with a pitch of no more than three pixels,
        // with a further integration on every depth discontinuity.
        int step=s.w>=1580?3:2;
        if(const char* value=getenv("DARK_PITCH"))step=std::clamp(atoi(value),1,4);
        int w=(s.w+step-1)/step,h=(s.h+step-1)/step;
        float scale=1.f/step;
        Image<Cell> field(w,h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            int x=step*i,y=step*j;
            float z=s.plate.z(x,y);
            field(i,j)=ray(s,s.cam.p,s.cam.ray(x+.5f,y+.5f),z);
        }
        for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.w;x++,k++){
            Cell q=field.sample(scale*x,scale*y);
            if(q.density<.0002f)continue;
            int a=(x/step)*step,b=(y/step)*step;
            int c=min(a+step,s.w-1),d=min(b+step,s.h-1);
            float z=s.plate.z[k];
            if(abs(s.plate.z(a,b)-z)>.245f||abs(s.plate.z(c,d)-z)>.245f||
               abs(s.plate.z(a,d)-z)>.245f||abs(s.plate.z(c,b)-z)>.245f)
                q=ray(s,s.cam.p,s.cam.ray(x+.5f,y+.5f),z);
            frame[k]=frame[k]*(1-q.density)+q.source;
        }
        if(getenv("DARK_TRACE"))fprintf(stderr,"(%d) ",touched);
        vector<Cell>().swap(q);
    }
    void dust(const Gate& s,Pic& frame){
        snow::Lens eye{s,frame};
        for(const auto& j:motes)
            eye.mote(j.point,j.v,un(j.v)*(.64f*j.radius),j.radius,.87f,j.lum,j.salt,true);
    }
};
}
