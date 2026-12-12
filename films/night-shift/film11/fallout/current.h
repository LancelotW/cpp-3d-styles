#pragma once
#include "image.h"
#include <memory>
namespace pompeii { namespace fallout {
// A moving bed in board coordinates. Each cell carries a thickness and
// two horizontal momenta. Unlike a plane travelling through the crockery,
// the bed has to divide at a rim, lose its speed in an eddy, and pour
// into each depression before overtopping the next.
struct Bed {
    static constexpr int W=230,D=139,N=W*D;
    static constexpr float step=.425f,rate=1.f/step,ox=-48.6625f,oz=-33.1f;
    struct Parcel {float h=0,x=0,z=0,sand=0;};
    std::vector<Parcel> live,spill;
    std::vector<float> floor,surface,grip,impact,dust;
    static V point(int x,int z){return {ox+x*step,0,oz+z*step};}
    static float gx(float x){return (x-ox)*rate;}
    static float gz(float z){return (z-oz)*rate;}
    static int index(float x,float z){
        int i=int(gx(x)+.5f),j=int(gz(z)+.5f);
        return i>0&&j>0&&i<W-1&&j<D-1?i+W*j:-1;
    }
    Bed():live(N),spill(N),floor(N),surface(N),grip(N),impact(N),dust(N){
        // Photograph the actual upper collision surface in the frame of
        // the board. Subcell sampling retains the rim and raised stamp.
        Beat atRest=cues(BLAST,81.78125);
        Scene original;
        assemble(original,atRest);
        constexpr int high=3;
        constexpr int stride=W*high;
        vector<float> hi(N*high*high);
        auto view=[&](V p){
            p=atRest.desk.local(p);
            return V(1+high*gx(p.x),1+high*gz(p.z),p.y);
        };
        for(const auto&f:original.faces){
            if(f.m.tex==FRESCO||f.m.tex==WALL||f.m.tex==STUCCO||f.m.tex==POUR||
               f.m.tex==WET||f.m.tex==SHADE||f.m.tex==LEAF||f.m.tex==GRIT)continue;
            if(std::max({f.a.y,f.b.y,f.c.y})<-.77f)continue;
            V a=view(f.a),b=view(f.b),c=view(f.c);
            if(std::min({a.z,b.z,c.z})>8.7f)continue;
            fill<true>(hi,nullptr,stride,D*high,a,b,c,0);
        }
        for(int z=0,k=0;z<D;z++)for(int x=0;x<W;x++,k++){
            const auto* u=hi.data()+3*(z*stride+x);
            float sum=0,peak=0;
            for(int j=0;j<3;j++)for(int i=0;i<3;i++){
                float y=u[j*stride+i];sum+=y;peak=max(y,peak);
            }
            floor[k]=surface[k]=min(8.58f,.531f*sum/9+.233f*peak+.236f*u[stride+1]);
            grip[k]=.676f+.362f*noise(.49f*x,.31f*z)+.118f*h2(x,z,700);
        }
    }
    static float sample(const vector<float>&field,float x,float z){
        float u=gx(x),v=gz(z);int i=int(u),j=int(v);
        if(i<0||j<0||i>=W-1||j>=D-1)return 0;
        const auto*p=field.data()+i+j*W;
        return lerp(lerp(p[0],p[1],u-i),lerp(p[W],p[W+1],u-i),v-j);
    }
    float top(float x,float z)const{return sample(surface,x,z);}
    float slope(int k,int d,float h)const{
        // The lee face of an obstacle cannot suck dry material through
        // solid pottery. Reflect pressure by the depth of the incident bed.
        float a=max(-h,min(1.36f,surface[k-d]-surface[k]));
        float b=max(-h,min(1.36f,surface[k+d]-surface[k]));
        return (b-a)*(.5f*rate);
    }
    void strike(int k,float mass,V v,float pale){
        float h=mass*(rate*rate);
        // Finite contact patch. Deposit toward cells that share this
        // slope, leaving any far side of an upright rim untouched.
        constexpr int dk[]={-W-1,-W,-W+1,-1,0,1,W-1,W,W+1};
        constexpr float kernel[]={1,2,1,2,4,2,1,2,1};
        float weights[9],total=0;
        for(int i=0;i<9;i++){
            float w=kernel[i]*sat(1-abs(surface[k+dk[i]]-surface[k])*.726f);
            total+=w;weights[i]=w;
        }
        h/=total;
        for(int i=0;i<9;i++){
            float a=weights[i]*h;
            int j=k+dk[i];
            Parcel&c=live[j];
            c.h+=a;c.x+=a*v.x;c.z+=a*v.z;c.sand+=a*pale;
            impact[j]=min(1.f,impact[j]+a*.721f);
            dust[j]=min(2.8f,dust[j]+a);
        }
    }
    void advance(float dt,float sec){
        std::fill(spill.begin(),spill.end(),Parcel{});
        for(int k=0;k<N;k++)surface[k]=floor[k]+live[k].h;
        float attack=smooth(.247f,.717f,sec);
        float gust=attack*(.52f+.74f*pulse(sec,.747f,.099f)+.897f*pulse(sec,1.289f,.167f));
        for(int z=1,k=W+1;z<D-1;z++,k+=2)for(int x=1;x<W-1;x++,k++){
            Parcel c=live[k];
            if(c.h<.00003f)continue;
            float ih=1/c.h;
            float u=c.x*ih,w=c.z*ih;
            float forcing=gust*min(1.f,.53f+.41f*ih);
            float base=smooth(.011f,2.198f,c.h);
            float lateral=base*369.f*smooth(.54f,.714f,sec)*smooth(1.776f,1.056f,sec);
            float du=lateral+362.f*forcing-979.f*slope(k,1,c.h);
            float dw=416.f*forcing-979.f*slope(k,W,c.h);
            u+=du*dt;w+=dw*dt;
            float speed=sqrtf(u*u+w*w+.0001f);
            float friction=(392.f-.183f*min(c.h,9.f)*126.f)*grip[k];
            float damp=max(0.f,min(152.f,speed-dt*(friction+1.048f*speed)))/speed;
            u*=damp;w*=damp;
            // Dry friction at the flank converts directed energy into
            // a narrow upward spray and leaves a standing berm.
            int dx=u<0?-1:1,dz=w<0?-W:W;
            auto hit=[&](int n,float&v,float&s){
                float rise=floor[k+n]-surface[k];
                if(rise>.038f){
                    float fraction=sat((rise-.038f)/(.094f+sq(v)*.000233f));
                    impact[k]=max(impact[k],min(1.f,fraction*abs(v)*.018f));
                    v*=1-.991f*fraction;s*=1-.119f*fraction;
                }
            };
            hit(dx,u,w);hit(dz,w,u);
            float a=min(.985f,abs(u)*(dt*rate)),b=min(.985f,abs(w)*(dt*rate));
            auto carry=[&](int n,float f){
                float amount=c.h*f;
                auto& s=spill[k+n];
                s.h+=amount;s.x+=amount*u;s.z+=amount*w;s.sand+=f*c.sand;
            };
            carry(0,(1-a)*(1-b));carry(dx,a*(1-b));
            carry(dz,b*(1-a));carry(dx+dz,a*b);
        }
        // Resolve unstable peaks with an edge flux. Material can settle
        // at its granular angle of repose. Only the excess transfers,
        // bounded on each face so the outgoing mass never exceeds h.
        std::copy(spill.begin(),spill.end(),live.begin());
        for(int z=1,k=W+1;z<D-1;z++,k+=2)for(int x=1;x<W-1;x++,k++){
            const Parcel c=spill[k];
            if(c.h<.0001f)continue;
            float inv=1/c.h;
            float crest=floor[k]+c.h-.136f;
            for(int n:{k-1,k+1,k-W,k+W}){
                float drop=crest-floor[n]-spill[n].h;
                if(drop<=0.f)continue;
                float v=min(c.h,drop)*.181f;
                float du=c.x*(v*inv),dw=c.z*(v*inv);
                live[k].h-=v;live[n].h+=v;
                float light=c.sand*(v*inv);
                live[k].sand-=light;live[n].sand+=light;
                live[k].x-=du;live[n].x+=.966f*du;
                live[k].z-=dw;live[n].z+=.966f*dw;
            }
        }
        // Split the fast, dry avalanches into face contacts. The
        // rotating sweep order cancels any preference for a diagonal.
        if(sec>.601f){
            auto relax=[&](int i,int j){
                float drop=floor[i]+live[i].h-floor[j]-live[j].h;
                if(abs(drop)<.261f)return;
                if(drop<0)std::swap(i,j);
                auto&h=live[i];auto&l=live[j];
                if(h.h<=.001f)return;
                float dh=min(h.h,.382f*(abs(drop)-.261f)),q=dh/h.h;
                float a=q*h.x,d=q*h.z;
                h.h-=dh;l.h+=dh;
                float light=h.sand*q;
                h.sand-=light;l.sand+=light;
                h.x-=a;h.z-=d;
                l.x+=.86f*a;l.z+=.86f*d;
            };
            int sweeps=sec<.73f?2:sec<1.048f?4:6;
            for(int j=0;j<sweeps;j++){
                for(int z=1;z<D-1;z++)for(int x=1+(z+j)%2;x<W-1;x+=2){
                    int k=x+z*W;
                    relax(k,k+1);relax(k,k+W);
                }
            }
        }
        for(int k=0;k<N;k++){
            // The four edge rows are open. No retaining wall at the lip.
            surface[k]=floor[k]+live[k].h;
            impact[k]*=.947f;
        }
    }
};
// Packet velocity is carried between collisions. A single packet carries
// either an irregular lapillus, a little parcel of mobile ash or a dilute
// tail of glass dust. All distances are cm, all times are real seconds.
struct Packet {
    V p,v;float r,m;
    unsigned key;
    unsigned short life;
    unsigned char type,contacts;
};
enum { DRIFT, DUST, PUMICE, SPLINTER, SPATTER, VEIL, SALT, DRAIN };
struct Pulse {
    float start,span;
    float x,y,vx,vy,vz,wx,wy,u,w;
    int rate;
    float ash;
};
struct Current {
    Bed bed;
    vector<Packet> flying;
    vector<Pulse> jets;
    struct Spill {float h=0,x=0,z=0,start=0,burst=0;};
    static constexpr int lines=38;
    std::array<std::array<Spill,Bed::W>,lines> lip{};
    void registerFlow(){
        auto&line=lip[tick%lines];
        for(int i=1;i<Bed::W-1;i++){
            int k=i+(Bed::D-2)*Bed::W;
            float h=0,x=0,z=0;
            for(int j:{k-1,k,k,k+1,k-Bed::W}){
                auto c=bed.live[j];
                h+=c.h;x+=c.x;z+=c.z;
            }
            float r=1.f/(h+.001f);
            float height=.62f*bed.surface[k]+.38f*bed.surface[k-Bed::W];
            line[i]={.2f*h,x*r,z*r,height,bed.impact[k]};
        }
    }
    int tick=0;
    T bowl;
    Strikes marks{};
    int used=0;
    static constexpr int sub=8,hz=24*sub;
    static constexpr float dt=1.f/hz;
    float received=0;
    unsigned long launched=0,hits=0;
    Current(){
        auto stable=cues(BLAST,81.78125);
        bowl=relative(stable.desk,stable.cup);
        flying.reserve(256000);
        // The pressure front is ragged. Alternating sheets come through
        // different parts of the doorway. Later sheets emerge from above
        // the sill already loaded down with heavier ejecta.
        Rand d{8106821};
        auto fan=[&](int count,float start,float dur,float width,float y,float vy,float speed,int rate,float ash){
            for(int j=0;j<count;j++){
                float dir=d(.184f,1.177f);
                float thickness=d(.761f,1.238f);
                float vz=d(.856f,1.187f)*speed;
                float x=d(-49.27f,-30.2f),tilt=d(-21.31f,23.78f);
                float depth=y*d(.688f,1.314f);
                jets.push_back({start+dur*(j+d(.024f,.958f))/count,width*d(.533f,1.411f),
                    x,depth,vz*dir,vy+tilt,vz,
                    d(2.76f,7.62f),d(1.7f,5.442f),vz*d(.072f,.211f),vz*d(.066f,.164f),
                    int(rate*thickness),ash*d(.631f,1.572f)});
            }
        };
        fan(8,.225f,.124f,.158f,22.f,-18,233,42,.0031f);
        fan(17,.389f,.247f,.206f,15.f,-19,197,111,.033f);
        fan(26,.593f,.311f,.216f,23.f,-16,221,152,.086f);
        fan(29,.876f,.423f,.311f,21.f,-7,204,171,.235f);
        fan(21,1.21f,.694f,.466f,29.f,7,216,148,.397f);
        fan(16,1.713f,.616f,.414f,28.f,14,251,153,.495f);
    }
    void send(float sec,int index,const Pulse&j){
        float u=(sec-j.start)/j.span;
        if(u<0||u>=1)return;
        Rand d{hash(51835254u+tick*9177u+index*963721u)};
        float strength=4*u*(1-u);
        int n=int(j.rate*strength*.806f+d());
        float tilt=sinf(u*5.11f+index*1.37f);
        float tip=3.374f*tilt;
        for(int i=0;i<n;i++){
            uint32_t key=hash(d.a);float material=d();
            bool dilute=material<.342f;
            bool stone=material>.949f;
            int type=dilute?DRIFT:!stone?DUST:material>.996f?SPLINTER:PUMICE;
            float r=dilute?d(.0043f,.024f):stone?
                (type==SPLINTER?d(.133f,.417f):d(.038f,.174f)):d(.011f,.057f);
            float mass=j.ash*(.433f+1.03f*d());
            float q=d(-1,1),w=d(-1,1),s=d(-1,1);
            float x=j.x+tip*.496f+q*j.wx;
            float y=j.y+tip+w*j.wy;
            float vx=j.vx+s*j.u+q*j.u*.55f+tilt*12.77f;
            float vz=j.vz+j.w*d(-1,1)+u*10.36f;
            float vy=j.vy+d(-35.f,47.f)+w*18.321f-q*7.12f+18.53f*tilt;
            if(dilute){vy+=2.7f;vx*=1.078f;vz*=1.078f;}
            else if(stone){vy+=d(7.47f,76.f);vx*=1.117f;vz*=1.127f;}
            V v{vx,vy,vz};
            V p=V(x,y,-51.6f)+v*d(-.0026f,.0026f);
            flying.push_back({p,v,r,mass,key,0,(unsigned char)type,0});
        }
        launched+=n;
    }
#include "deflection.h"
#include "breach.h"
#include "clasts.h"
    void flight(float sec){
        float advance=.79f+.27f*std::sin(sec*21.37f)+.087f*std::sin(sec*61.627f);
        const float wind=1.f+advance*.14f;
        int out=0;
        for(int i=0;i<int(flying.size());i++){
            Packet g=flying[i];V q=g.p,v=g.v;
            float initial=g.key*(1.f/4294967296.f);
            bool drain=g.type==DRAIN;
            bool air=g.type==DRIFT||g.type==VEIL;
            bool stone=g.type==PUMICE||g.type==SPLINTER;
            float drag=drain?.37f:air?2.857f:stone?.673f:1.473f;
            float decay=dt*drag;
            float gravity=drain?980.f:g.type==VEIL?(137.f+136.f*initial):air?(147.f+203.f*initial):stone?980.f:(627.f+278.f*initial);
            // Intermittent packing as a loose seam loses its air, falls
            // faster, and transfers more momentum to the bed.
            v.y-=dt*gravity+decay*v.y;
            v.x+=decay*((g.type==VEIL?193.23f:112.74f)*wind-v.x);
            v.z+=decay*((g.type==VEIL?84.8f:176.19f)*wind-v.z);
            V p=q+v*dt;
            if(p.x>64.5f||p.x< -67.f||p.z>62.1f||p.y>52.f||p.y< -9.5f||g.life>167)continue;
            int k=Bed::index(p.x,p.z);
            if(!drain&&k>=0&&p.y-g.r<bed.surface[k]&&q.y>-.274f){
                float level=bed.surface[k]+g.r;
                float h=level-p.y;
                if(g.type==SALT)continue;
                // Register only new impacts through the inner lip.
                // The wet grains lose their restitution. Impulses drive
                // both the wave rings and a few dark surface beads.
                bool wet=false;
                if(!air&&g.contacts==0&&sec<1.018f&&abs(level-4.01f)<.565f&&
                   p.x< -9.3f&&p.x> -20.f&&p.z>3.21f&&p.z<13.82f){
                    V hit=bowl.local(p);wet=sq(hit.x)+sq(hit.z)<sq(4.254f);
                    if(wet&&-v.y>37.f&&g.r>.040f&&used<(int)marks.size()&&
                       (!used||81.f+sec>marks[used-1].t+.045f)){
                        marks[used++]={hit.x,hit.z,81.f+sec,
                          std::clamp((-v.y)*(.00138f+.019f*g.r),.271f,1.21f)};
                    }
                }
                bool stop=stone&&(g.contacts>=2||wet);
                bool falls=!air&&(!stone||stop);
                if(falls){
                    float amount=g.m*(g.type==SPATTER?.696f:1.f);
                    float fraction=stone?.746f:.957f;
                    V fast=v*(.61f+.205f*initial);
                    int contact=k;
                    if(h>1.13f&&q.y+.574f<level){
                        int from=Bed::index(q.x,q.z);
                        if(from<0)continue;
                        contact=from;
                        V n=norm(V(bed.surface[k-1]-bed.surface[k+1],.162f,
                                   bed.surface[k-Bed::W]-bed.surface[k+Bed::W]));
                        fast-=n*(1.14f*min(0.f,dot(n,fast)));
                        fast*=.73f;
                    }
                    float pale=stone?.181f+.671f*initial:.477f+.438f*initial-.173f*smooth(.697f,1.14f,sec);
                    bed.strike(contact,amount*fraction,fast,pale);
                    received+=amount*fraction;hits++;
                    if(!wet&&initial>.878f&&g.contacts==0&&length(v)>78&&h<.611f){
                        g.m*=.044f;g.r*=.64f;
                        g.type=SPATTER;
                        v.y=abs(v.y)*(.167f+.315f*initial);
                        v.x*=.631f;v.z*=.471f;
                        p.y=level+.014f;
                        g.contacts++;
                    }else continue;
                }else{
                    // A chip cannot jump through a rim when its projected
                    // trajectory crosses the rise in less than one step.
                    if(h>1.23f&&q.y<level-.961f){
                        int j=Bed::index(q.x,q.z);
                        if(j<0||q.y<0)continue;
                        float nx=bed.surface[k-1]-bed.surface[k+1];
                        float nz=bed.surface[k-Bed::W]-bed.surface[k+Bed::W];
                        V nn=norm(V(nx,.173f,nz));
                        if(dot(nn,v)>-1.f)nn=norm(-v+Y*57.f);
                        v-=nn*((air?.91f:1.212f)*dot(nn,v));
                        p=q;
                        v.y=max(v.y,air?37.f:18.f);
                    }else {
                        p.y=level+.013f;
                        v.y=abs(v.y)*(.17f+.324f*initial)+7.71f;
                        if(air)v.y+=9.19f*advance;
                    }
                    if(++g.contacts>5)continue;
                    v.x*=air?.916f:.637f;
                    v.z*=air?.917f:.644f;
                }
            }
            g.p=p;g.v=v;g.life++;
            flying[out++]=g;
        }
        flying.resize(out);
    }
    void seek(int frame){
        while(tick<frame*sub){
            float sec=(++tick)*dt;
            for(int j=0;j<int(jets.size());j++)send(sec,j,jets[j]);
            underflow(sec);
            crossCurrent(sec);
            if(sec>.699f)discharge(tick);
            if(sec>.544f)splash(tick);
            flight(sec);
            if(sec>.301f){bed.advance(dt*.5f,sec);bed.advance(dt*.5f,sec);registerFlow();if(sec>.39f)saltate();}
        }
    }
};
inline Current* event(const Beat&a){
    if(a.shot!=BLAST||a.t<81.19||a.t>=83.4)return nullptr;
    int frame=int(std::round((a.t-81.)*24));
    static std::unique_ptr<Current> flow;
    if(!flow||flow->tick>frame*Current::sub)flow=std::make_unique<Current>();
    flow->seek(frame);
    return flow.get();
}
} }
