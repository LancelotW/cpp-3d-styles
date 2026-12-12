#pragma once
#include "snow.h"

namespace dark::peel {
// The concentrations displaced by a jaw or a particular rib are small
// enough that we can integrate the individual compact kernels exactly.
// Each one is a sphere of suspended fines, rho(r) ~ (1 - r^2/R^2)^2.
// Intersect its chord with the photographed depth before accumulating it.
class Fines {
    const Gate& s;
    Pic& gate;
    static float integral(float x){
        // Integral from -1 to x, divided by the full 16/15 chord.
        return .5f+x*(.9375f+sq(x)*(-.625f+.1875f*sq(x)));
    }
public:
    Fines(const Gate& s,Pic& plate):s(s),gate(plate){}
    void haze(V p,float radius,float depth,float hue){
        const Camera& c=s.cam;
        V q=local(c,p);
        if(q.z<.006f+radius||depth<.00035f||!s.visible(p,radius))return;
        float scale=c.F/q.z;
        V lighting(.00026f,.00061f,.00078f);
        V light=0;
        for(const auto& l:s.lights){
            float k=l.voidLight(p);
            if(k<1e-4f)continue;
            float path=len(l.p-p)+len(c.p-p);
            light+=l.color*transport(path)*(k/(1+.071f*k));
        }
        lighting+=light*mix(V(.102f,.109f,.106f),V(.178f,.151f,.106f),hue);
        float x=c.cx-.5f+q.x*scale,y=c.cy-.5f-q.y*scale;
        float reach=radius*c.F/(q.z-radius)*sqrtf(1.f+(sq(q.x)+sq(q.y))/sq(q.z));
        int x0=max(0,int(floorf(x-reach))),x1=min(s.w-1,int(ceilf(x+reach)));
        int y0=max(0,int(floorf(y-reach))),y1=min(s.h-1,int(ceilf(y+reach)));
        float C=len2(q)-sq(radius);
        float inv=1/sq(radius);
        for(int j=y0;j<=y1;j++){
            float v=(c.cy-j-.5f)/c.F;
            float base=1+v*v,dy=q.z+q.y*v;
            for(int i=x0,k=x0+j*s.w;i<=x1;i++,k++){
                float z=s.plate.z[k];
                if(z<q.z-radius)continue;
                float u=(i+.5f-c.cx)/c.F;
                float a=base+u*u,b=dy+u*q.x;
                float d=b*b-a*C;
                if(d<=0)continue;
                float h=sqrtf(d);
                float w=a*z-b;
                if(w<=-h)continue;
                float f=min(1.f,d*inv/a);
                float tau=depth*f*f*sqrtf(f);
                if(w<h)tau*=integral(w/h);
                float mixFactor=tau/(1.f+.51f*tau+.078f*tau*tau);
                gate[k]=mix(gate[k],lighting,mixFactor);
            }
        }
    }
    void launch(V source,V v,float age,float r,float strength,U key,bool grains){
        if(age<0||age>3.71f||strength<.002f)return;
        RNG rng(key);
        float tint=.33f+.64f*rng(),spread=r*(.867f+.943f*rng());
        int n=std::clamp(int(7+strength*16),7,31);
        snow::Lens lens{s,gate};
        for(int i=0;i<n;i++){
            RNG p(mixhash(key+U(i)*137U+1337U));
            float t=age-.336f*sq(p());
            if(t<.0f)continue;
            float life=ss(0,.161f,t)*ss(3.19f,.531f,t);
            float drag=p(1.034f,2.741f);
            float roll=1-expf(-drag*t);
            float initial=p(.562f,1.541f);
            V velocity=v*initial+spread*V(p(-1.f,1.f),p(-.33f,1.f),p(-1.f,1.f))*p(.51f,2.063f);
            float r0=spread*p(.381f,1.163f);
            float radius=r0*(.678f+.724f*roll+.344f*t);
            V drift(p(.018f,.071f),-p(.019f,.065f),p(-.052f,.016f));
            float phase=p(0,TAU);
            V q=source+velocity*(roll/drag)+drift*t+
                V(cosf(phase+1.811f*t),sinf(phase+.836f*t),cosf(phase+2.132f*t))*radius*.639f;
            q.y=max(q.y,bed(q.x,q.z)-.036f);
            float power=strength*p(.473f,1.471f)*life/(1+t*t*1.741f);
            haze(q,radius,power,tint);
            if(!grains)continue;
            int seeds=4+p.i(8);
            for(int j=0;j<seeds;j++){
                V d=V(p(-1,1),p(-.722f,1.33f),p(-1,1));
                float size=p(.00039f,.00236f);
                V point=q+d*radius*.92f;
                float glow=p(.094f,.762f);
                U salt=p.word();
                if(point.y<=bed(point.x,point.z))continue;
                lens.mote(point,drift+velocity*(1-roll),un(d)*size,size,tint,glow*life,salt,true);
            }
        }
    }
    void action(){
        for(const Pulse& p:s.bursts){
            // Small feeding gestures carry a trace of fine matter with
            // the discrete sand grains even when the gap is in shadow.
            launch(p.p,p.v,p.age,p.radius*.61f,p.strength*.176f,p.key,false);
        }
        if(s.shot!=WINTER)return;
        // Along the receding belly as bone starts to break through the
        // thinning skin. The move is exposed on a compressed clock.
        for(int i=0;i<17;i++){
            U seed=key(5915,i);
            RNG r(seed);
            float x=mix(-2.832f,1.863f,(i+r())/17.f);
            float z=-r(.776f,1.13f);
            float arrival=90.773f+abs(x+.47f)*.755f+r(-.483f,2.952f);
            float a=s.s-arrival;
            if(a<0||a>2.51f)continue;
            float gain=r(.028f,.073f);
            V v=V(r(.054f,.217f),r(.168f,.378f),r(-.273f,-.142f));
            launch(ground(x,z),v,a*1.453f,r(.063f,.096f),gain,seed,true);
        }
        // The broad ends of the two scapulae touch the soft bottom
        // later than the free ribs. Their margins brush a little silt.
        if(s.s>98.37f){
            for(int side:{-1,1})for(int k=-2;k<=2;k++){
                U seed=key(8123,k,side);RNG r(seed);
                V at=side<0?V(-2.3053f,0,-1.8634f):V(-2.4574f,0,1.8475f);
                at+=V(.059f*k,0,-.013f*k*side);
                at.y=bed(at.x,at.z)+.018f;
                float age=s.s-98.406f-.063f*abs(k);
                V flow(r(-.168f,.156f),r(.101f,.189f),side*r(.086f,.137f));
                launch(at,flow,age,r(.038f,.078f),r(.034f,.071f),seed,true);
            }
        }
        // The weight of each unsupported length lands independently.
        // Date these puffs from the actual end of the articulated path.
        for(int i=0;i<14;i++)for(int side:{-1,1}){
            if(!reef::tipped(i,side))continue;
            float level=reef::dropStart(i,side)+.091f+.061f*h(i,side,548);
            float a=87.f,b=100.f;
            for(int k=0;k<15;k++){
                float m=.5f*(a+b);if(loss(m)<level)a=m;else b=m;
            }
            if(side<0){
                auto when=settling::nearRib(i);
                // The tip is already bearing on the clay. Lift a narrow
                // curl from its moving contact before the full flank lands.
                for(int j=0;j<13;j++){
                    U seed=key(i,j,83113);RNG rng(seed);
                    float t=mix(when.release,when.contact,(j+.37f)/13.f);
                    float age=s.s-t;
                    if(age<0||age>1.35f)continue;
                    V q=reef::rib(whale(t),i,1.f,side);
                    V d=reef::rib(whale(t+.023f),i,1.f,side)-q;
                    float load=ss(.001f,.028f,len(d));
                    V v=un(d)*rng(.087f,.202f)+Y*rng(.094f,.203f);
                    launch(q,v,age*2.31f,rng(.044f,.079f),.158f*load,seed,true);
                }
                b=when.contact;
            }
            float age=s.s-b;
            if(age<-.12f||age>2.4f)continue;
            auto p=whale(side<0?settling::nearRib(i).rest:b);
            for(int j=0;j<11;j++){
                U seed=key(i,side,j+76193);
                RNG rng(seed);
                float u=(j+rng())/11.f;
                V q=reef::rib(p,i,u,side);q.y=bed(q.x,q.z)+.016f;
                V v=V(rng(-.143f,.211f),rng(.187f,.427f),side*rng(.072f,.322f));
                launch(q,v,(age+.113f*u)*1.489f,rng(.046f,.131f),
                       rng(.046f,.112f)*(side<0?3.55f:.643f),seed,true);
            }
        }
    }
};
inline void expose(const Gate& s,Pic& image){
    if(s.shot!=WINTER&&s.bursts.empty())return;
    Fines a(s,image);a.action();
}
}
