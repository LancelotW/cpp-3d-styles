#pragma once
#include "current.h"
namespace pompeii { namespace fallout {
struct Stratum {
    struct Deposit {V point{},n{0,1,0},tint{};float depth=0,speed=0,solid=0,base=0,support=0;};
    const Current&film;
    const Bed&b;
    const Beat&a;
    float t;
    static constexpr int nx=2*(Bed::W-1)+1,nz=2*(Bed::D-1)+1;
    vector<Deposit>skin;
    vector<float> shaken,below,taper,colour;
    Stratum(const Current&f,const Beat&clock):film(f),b(f.bed),a(clock),t(float(clock.t)-81.f),skin(nx*nz),shaken(b.surface){
        // Shear across the width of a clump averages neighbouring
        // trajectories. Exchange the remaining excess at the crest
        // without ever displacing material through the solid below.
        auto shear=[&](int k,int l){
            float slope=shaken[k]-shaken[l];
            if(slope<0.f)std::swap(k,l);
            float allow=max(0.f,shaken[k]-b.floor[k]);
            float take=min(allow,.369f*max(0.f,abs(slope)-.286f));
            shaken[k]-=take;shaken[l]+=take;
        };
        for(int pass=0;pass<7;pass++){
            for(int j=1;j<Bed::D-1;j++)for(int i=1;i<Bed::W-1;i++){
                int k=i+j*Bed::W;
                int n=(pass&1)?Bed::N-1-k:k;
                shear(n,n+1);shear(n,n+Bed::W);
            }
        }
        // A scan above an overhang (a rim, the edge of bread) has two
        // possible floors. Continue the board deposit in from each side
        // under that geometry. Keep the lip deposit on its own surface.
        below=shaken;taper.resize(Bed::N,1.f);
        colour.reserve(Bed::N);
        for(const auto& c:b.live)colour.push_back(c.h>.009f?sat(c.sand/c.h):.48f);
        static constexpr int W=Bed::W;
        for(int pass=0;pass<5;pass++){
            for(int j=1;j<Bed::D-1;j++)for(int i=1;i<W-1;i++){
                int n=i+j*W,k=(pass&1)?Bed::N-1-n:n;
                if(b.floor[k]<.094f)continue;
                float low=min({below[k-1],below[k+1],below[k-W],below[k+W]});
                below[k]=min(below[k],low*.997f+.124f*smooth(.061f,.791f,low)+.187f*smooth(.824f,2.741f,low));
            }
        }
        // The rear of a vessel receives the first pressure before its
        // rim is overtopped. Continue material into the space beneath
        // the rim. A harmonic extension from the flooded board avoids
        // printing a vertical stripe at the outline of the collision mask.
        for(int pass=0;pass<11;pass++){
            for(int j=1;j<Bed::D-1;j++)for(int i=1;i<W-1;i++){
                int n=i+j*W,k=(pass&1)?Bed::N-1-n:n;
                if(b.floor[k]<.087f)continue;
                float mean=.25f*(below[k-1]+below[k+1]+below[k-W]+below[k+W]);
                float bound=shaken[k];
                float mass=shaken[k]-b.floor[k];
                float wet=smooth(.274f,2.34f,mass);
                below[k]=min(bound,lerp(mean,shaken[k],wet*.529f));
            }
        }
        for(int j=1;j<Bed::D-1;j++)for(int i=1;i<W-1;i++){
            int k=i+j*W;float cliff=0;
            for(int l:{k-1,k+1,k-W,k+W})cliff=max(cliff,abs(b.floor[k]-b.floor[l]));
            taper[k]=lerp(1.f,smooth(.781f,.188f,cliff),smooth(.069f,.347f,b.floor[k]-below[k]));
        }
        for(int pass=0;pass<2;pass++){
            auto copy=taper;
            for(int j=1;j<Bed::D-1;j++)for(int i=1;i<W-1;i++){
                int k=i+j*W;
                taper[k]=min(copy[k],.196f+min({copy[k-1],copy[k+1],copy[k-W],copy[k+W]}));
            }
        }
    }
    Deposit relief(float i,float j)const{
        int x=min(Bed::W-2,int(i)),z=min(Bed::D-2,int(j));
        float u=i-x,v=j-z;
        int k=x+z*Bed::W;auto q=Bed::point(0,0)+V(i*Bed::step,0,j*Bed::step);
        auto at=[&](const vector<float>&f){
            return lerp(lerp(f[k],f[k+1],u),lerp(f[k+Bed::W],f[k+Bed::W+1],u),v);
        };
        float floor=at(b.floor),top=at(shaken),depth=max(0.f,top-floor);
        float knock=at(b.impact);

        float wsum=0,mean=0;
        for(int d:{k,k+1,k+Bed::W,k+Bed::W+1}){
            float rise=abs(b.floor[d]-floor);
            float weight=sat(1-rise*1.23f);
            mean+=weight*(shaken[d]-b.floor[d]);
            wsum+=weight;
        }
        if(wsum>.05f)depth=lerp(depth,mean/wsum,.491f);
        top=floor+depth;
        float speed=0;
        for(int ix:{k,k+1,k+Bed::W,k+Bed::W+1}){
            const auto&l=b.live[ix];
            speed+=min(1.f,(abs(l.x)+abs(l.z))/(16.f+102.f*l.h));
        }
        speed*=.25f;
        // The skin is triangulated only where a physical deposit exists.
        // A little vertical relief breaks the ballistic chips out of it.
        float travel=t*38.19f;
        float along=.827f*q.x+.561f*q.z;
        float across=.827f*q.z-.561f*q.x;
        float shear=noise(.593f*(along-travel),2.13f*across);
        float clast=noise(2.714f*q.x,2.417f*q.z);
        float scatter=h2(int(i*2),int(j*2),771589);
        float layer=(shear-.5f)*(.153f*speed)+.277f*(clast-.53f)+.124f*(scatter-.5f);
        float swell=smooth(.055f,.361f,depth);
        float underneath=at(below),hold=at(taper);
        float rough=layer*(.983f+1.575f*knock);
        float lower=underneath+rough*smooth(.037f,.287f,underneath)-.196f*smooth(.126f,.0f,underneath);
        // No phantom skin on an as yet clean folded cloth or on
        // dry bare pottery and fruit beyond the impulse.
        lower=min(lower,top+rough*swell-.351f*smooth(.138f,.026f,depth));
        float submerge=smooth(4.67f,3.482f,sqrtf(sq(q.x+15.014f)+sq(q.z-8.678f)));
        float wine=smooth(2.047f,.61f,depth)*submerge;
        lower-=wine*.467f;
        float cap=top+rough*swell-.476f*wine;
        q.y=lerp(max(lower-.079f,floor-.289f),cap,hold);
        q.y-=.276f*smooth(.126f,.0f,depth);
        if(depth<.0011f)q.y=max(-.23f,floor-.276f);
        float vein=.593f*noise(.183f*along,.421f*across+.143f*shear)+.407f*clast;
        V col=mix(V(.046,.039,.031),V(.184,.151,.122),sat(vein*1.187f-.146f));
        float fines=at(colour);
        col*=.918f+.172f*scatter+.153f*(shear-.52f)*speed;
        col*=.331f+1.197f*fines;
        col=mix(col,V(.67f*col.x,.672f*col.y,.671f*col.z),smooth(.167f,.01f,fines));
        col=mix(col,V(.038,.019,.014)*(.611f+.914f*vein),wine*.807f);
        return {q,Y,col,depth,speed,floor,lower,hold};
    }
    // Small solid fragments have chipped, planar shoulders. Avoid using
    // round grains in projection at the feet of the drinking cup.
    static void lump(const Pen&p,V q,float r,float longAxis,float angle,float chalk,unsigned id){
        Rand g{hash(id+71333u)};
        V basalt=mix(V(.029,.023,.019),V(.079,.065,.048),g());
        V rock=chalk>.873f?mix(V(.243,.211,.163),V(.548,.413,.283),g()):
             chalk>.537f?mix(V(.112,.088,.067),V(.286,.192,.126),g()):basalt;
        M m(rock,.021,.886,ASH);
        V u=ground(angle)*r,v=cross(Y,u)*longAxis;
        V tip=q+u*g(-.51f,.55f)+v*g(-.38f,.56f)+Y*(r*g(.41f,.976f));
        V base=q-Y*(r*.91f);
        V start,prev;
        constexpr int sides=5;
        for(int i=0;i<=sides;i++){
            float th=tau*i/sides+.236f*g(-1,1);
            V d=q+(u*cosf(th)+v*sinf(th))*g(.651f,1.173f)+Y*(r*g(-.37f,.293f));
            if(!i)start=d;
            else{
                if(i==sides)d=start;
                p.tri(tip,prev,d,m.dim(g(.859f,1.164f)));
                p.tri(base,d,prev,m.dim(g(.746f,.927f)));
            }
            prev=d;
        }
    }
#include "brink.h"
    void mesh(Scene&s){
        Pen p(s,s.add(a.desk,-3401),a.desk);
        for(int j=0,k=0;j<nz;j++)for(int i=0;i<nx;i++,k++)skin[k]=relief(i*.5f,j*.5f);
        auto sheet=[&](vector<Deposit>&grid,bool upper){
            for(int j=1,k=nx+1;j<nz-1;j++,k+=2)for(int i=1;i<nx-1;i++,k++){
                auto&v=grid[k];V up=grid[k-nx].point-grid[k+nx].point;
                V across=grid[k+1].point-grid[k-1].point;
                v.n=norm(cross(across,up));
            }
            for(int z=1,k=nx+1;z<nz;z++,k++)for(int x=1;x<nx;x++,k++){
                auto&c=grid[k];auto&d=grid[k-1];auto&a=grid[k-nx-1];auto&b=grid[k-nx];
                if(upper){
                    float high=max({a.solid,b.solid,c.solid,d.solid});
                    float low=min({a.solid,b.solid,c.solid,d.solid});
                    if(high<.081f||max({a.depth,b.depth,c.depth,d.depth})<.063f)continue;
                    if(max({a.point.y-a.base,b.point.y-b.base,c.point.y-c.base,d.point.y-d.base})<.006f)continue;
                    float span=max({a.point.y,b.point.y,c.point.y,d.point.y})-min({a.point.y,b.point.y,c.point.y,d.point.y});
                    if(high-low>.255f&&span>.163f&&min({a.support,b.support,c.support,d.support})<.02f)continue;
                    if(high-low>.65f&&span>.487f)continue;
                } else if(max({a.base,b.base,c.base,d.base})<-.032f)continue;
                M m((a.tint+b.tint+c.tint+d.tint)*.25f,.004f,.934f,ASH);
                if(abs(a.point.y-c.point.y)<abs(b.point.y-d.point.y))
                    p.smooth(a.point,d.point,c.point,b.point,a.n,d.n,c.n,b.n,m);
                else p.smooth(d.point,c.point,b.point,a.point,d.n,c.n,b.n,a.n,m);
            }
        };
        auto ground=skin;for(auto&d:ground)d.point.y=d.base;
        sheet(ground,false);sheet(skin,true);apron(p);
        int ids[17*17];std::fill(ids,ids+17*17,-1);
        for(const auto&it:film.floating){
            float u=Bed::gx(it.x)*2,v=Bed::gz(it.z)*2;
            if(u<2||v<2||u>=nx-2||v>=nz-2||it.visibility<.13f)continue;
            int i=int(u),j=int(v);
            float a=u-i,d=v-j;
            const auto&base=skin[i+nx*j];
            if(base.n.y<.511f||base.support<.51f)continue;
            Rand g{it.seed};
            float r=g(.029f,.113f);
            if(it.seed%10==0)r*=2.274f;
            float narrow=g(.49f,1.473f),shade=g();
            float rise=smooth(.023f,.111f,base.depth)*it.visibility;
            if(rise<.113f)continue;
            V q=mix(mix(base.point,(&base)[1].point,a),
                    mix((&base)[nx].point,(&base)[nx+1].point,a),d);
            q.y-=r*(.79f-.877f*rise);
            int ix=std::clamp(int(roundf(it.u/20.f))+8,0,16);
            int iz=std::clamp(int(roundf(it.w/20.f))+8,0,16);
            int k=ix+iz*17;
            if(ids[k]<0)ids[k]=s.add(this->a.desk,-8000-k);
            Pen lifted(s,ids[k],this->a.desk);
            lump(lifted,q,r,narrow,it.yaw,shade,it.seed);
        }
    }
};
inline void place(Scene&s,const Beat&a,Current&f){
    if(a.t<81.31)return;
    s.faces.reserve(1490000);
    Stratum bed(f,a);
    bed.mesh(s);
}
} }
