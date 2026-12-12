#pragma once
#include "chips.hpp"
namespace water {
struct Impact {V p; float t,strength;};
inline std::vector<Impact> impulses;
// A quarter-metre spatial index lets hundreds of independent landing times
// reach their own patch of the road without a pass over the whole migration.
struct ImpactMap {
    static constexpr int W=42,H=128;
    struct Link {int event,next;};
    std::array<int,W*H> head;
    std::vector<Link> links;
    static int ix(float x){return int(std::floor(x*4))+W/2;}
    static int iz(float z){return int(std::floor(z*4));}
    void clear(){head.fill(-1);links.clear();impulses.clear();}
    void add(int event,V p){
        int i=ix(p.x),j=iz(p.z);
        for(int y=std::max(j-1,0);y<=std::min(H-1,j+1);y++)
        for(int x=std::max(i-1,0);x<=std::min(W-1,i+1);x++){
            int &first=head[y*W+x];
            links.push_back({event,first});first=int(links.size()-1);
        }
    }
    int first(float x,float z)const{
        int i=ix(x),j=iz(z);
        return unsigned(i)<W&&unsigned(j)<H?head[j*W+i]:-1;
    }
};
inline ImpactMap strikes;
inline void impact(V p,float t,float strength=1.f){
    if(strength<.001f)return;
    strikes.add(int(impulses.size()),p);impulses.push_back({p,t,strength});
}
template<class F> inline void eject(const Impact &i,float t,F emit){
    bool drop=std::abs(i.t-59.91f)<.003f;
    bool migrant=i.t>=74.f;
    bool bead=i.strength<.50f&&!migrant;
    uint32_t seed=cell(int(i.p.x*7241),int(i.p.z*5172),67121);
    float size=std::sqrt(std::max(0.f,i.strength));
    for(int j=0;j<(drop?24:bead?3:migrant?8:18);j++){
        uint32_t r=scramble(seed+137*j);
        float phi=TAU*unorm(r);
        V outward(std::cos(phi),0,std::sin(phi));
        float v=(.063f+.304f*roll(r+6))*size;
        V vel=outward*v+V((drop||bead?0.f:-.062f),(.19f+.45f*roll(r+22))*size,0);
        if(bead)vel*=.68f;
        if(j==0&&drop)vel=V(.012f,.69f,-.003f);
        float age=t-.008f*roll(r+31);
        if(age<0)continue;
        V p=i.p+outward*.0024f+vel*age+V(0,-4.905f*age*age+.00034f,0);
        if(p.y<=.00001f)continue;
        float radius=(.000081f+.00042f*sq(roll(r+57)))*size*(migrant?1.68f:1.f);
        if(j==0&&drop)radius=.00076f;
        emit(p,vel-V(0,9.81f*age,0),radius,.72f+1.22f*roll(r+282));
    }
}
struct TrackSample {float x=0, strength=0;};
struct RoadState {
    float rumble=0, expansion=0;
    bool macro=false, animation=false, mid=false;
    std::array<TrackSample,106> strips[2];
    float origin[2]={};
    // The water displaced by each tyre is convected downstream from
    // its actual departure point. Sample that history in road coordinates.
    void prepare(Scene &s){
        rumble=drive(13.10f,0).station-1.20f;
        expansion=drive(37.40f,0).station+1.20f;
        macro=s.shot=="visitor"||s.shot=="jump";
        mid=macro||s.shot=="pilgrims"||s.shot=="goodnight";
        animation=s.time<61;
        strikes.clear();
        if(macro&&s.time>59.65f&&s.time<60.75f) impact({1.049f,0,2.474f},59.91f,1.18f);
        for(int k=0;k<2;k++){
            auto &a=strips[k];
            a.fill({});
            Car c=s.car[k];
            origin[k]=c.station+1.25f;
            if(!animation)continue;
            int j=0;
            for(int i=0;i<124&&j<105;i++){
                float age=(i+1)/32.f;
                Car v=drive(s.time-age,k);
                while(v.station+1.25f<=origin[k]-j&&j<105){
                    float u=sat((c.station+1.25f-(origin[k]-j))/std::max(.001f,c.station-v.station));
                    float t=std::max(0.f,age-(1-u)/32);
                    a[j++]={mix(c.x,v.x,u),ramp(3.16f,.1f,t)*(.61f+.34f*v.brake)*ramp(.1f,5.f,v.speed)};
                }
                c=v;
            }
        }
    }
    void swipe(float x,float z,float aa,float &sweep,float &shore)const{
        sweep=shore=0;
        if(!animation||aa>.16f)return;
        for(int k=0;k<2;k++){
            float u=origin[k]-z;
            if(u<0||u>104.f)continue;
            int j=int(u);float f=u-j;
            auto &a=strips[k][j],&b=strips[k][j+1];
            float d=std::abs(std::abs(x-mix(a.x,b.x,f))-(k?.758f:.747f));
            if(d>.27f)continue;
            float alpha=mix(a.strength,b.strength,f);
            float radius=(k?.122f:.113f)+.0025f*std::min(u,33.f);
            float edge=.011f+.00135f*u+aa;
            float groove=(d<.1f&&aa<.03f)?1-.20f*ramp(.006f,.0015f,std::abs(frac(d*22.2f+.42f)-.5f)*.045f):1;
            sweep=std::max(sweep,alpha*ramp(radius+edge,radius-edge,d)*groove);
            shore=std::max(shore,alpha*ramp(.023f+1.24f*edge,0,std::abs(d-radius-.009f)));
        }
    }
};
inline RoadState paving;
inline float fifth(float v){return v*v*v*v*v;}
inline float bell(float v){float y=one(1-v*v);return y*y;}

// A broad gravel hollow and the little runnel left by the downslope tyre.
// Its position is fixed for the whole sequence, including both landings.
inline float pool(float x,float z){
    if(x<.68f||x>2.32f||z<2.26f||z>2.74f)return 0;
    float w=noise(x*20.7f,z*23.2f,37)-.5f;
    float n=noise(x*65.7f,z*67.2f,50)-.5f;
    float bed=noise(x*7.17f,z*8.65f,191)-.5f;
    float pz=z+.024f*w+.010f*n+.027f*bed,px=x+.038f*(noise(x*12.6f,z*12.6f,188)-.5f);
    float d=sq((px-.964f)/.183f)+sq((pz-2.496f)/.102f);
    float e=sq((px-1.170f)/.114f)+sq((pz-2.473f-.041f*bed)/.041f);
    float f=sq((px-1.461f)/.164f)+sq((pz-2.468f+.022f*w)/.093f);
    float f2=sq((px-2.064f)/.159f)+sq((pz-2.448f+.016f*w)/.081f);
    float f3=sq((px-1.735f)/.143f)+sq((pz-2.506f+.097f*w)/.048f);
    // Little depressions filled by the overflow, connected only on the
    // downhill side. Let the gravel break the outlines into narrow islands.
    float f4=sq((px-1.364f)/.066f)+sq((pz-2.366f+.038f*w)/.033f);
    float f5=sq((px-1.873f)/.092f)+sq((pz-2.417f-.035f*bed)/.039f);
    float r=std::min({d,e,f,f2,f3,f4,f5})+.347f*w+.226f*n+.203f*(noise(x*177,z*172,384)-.5f);
    return ramp(1.221f,.724f,r);
}

struct Ripple {
    float dx=0,dz=0,glint=0;
    void ring(float x,float z,float t,float amp){
        if(t<.0f||t>.69f||x*x+z*z>.055f)return;
        float r=std::sqrt(x*x+z*z+1.0e-11f);
        // Dispersive capillary waves. The short, fast precursor is followed
        // by a broader packet. Both die as the circumference grows.
        float d=r-.274f*t-.0038f+.00039f*t*(noise(x*56.f,z*56.f,162)-.5f);
        float edge=.014f+.033f*t;
        if(std::abs(d)>edge)return;
        float y=d/edge;
        float packet=(1-y*y)*(1-y*y);
        float phase=d*(422.f+158.f*y)+1.9f*t+.21f*(x-z)/r;
        float a=packet*amp*ramp(-.003f,.020f,t)*ramp(.68f,.18f,t)/(1+4.2f*t)*(.79f+.21f*sq((x-z)/r));
        float tilt=.071f*a*std::sin(phase);
        dx+=x/r*tilt; dz+=z/r*tilt;
        float shoulder=std::sin(phase-.37f);
        float facet=.38f+.62f*std::abs(z+.11f*x)/r;
        glint+=a*facet*(.018f+(shoulder>0?.88f:.41f)*sq(sq(shoulder)));
    }
};
inline Ripple waterNormal(float x,float z,float time,float detail){
    Ripple w;
    if(!impulses.empty()){
        for(int j=strikes.first(x,z);j>=0;j=strikes.links[j].next){
            const Impact &i=impulses[strikes.links[j].event];
            w.ring(x-i.p.x,z-i.p.z,time-i.t,i.strength*detail);
        }
    }
    // Sparse ordinary rain impacts, indexed in world space. A drop's wave
    // cannot reach a cell edge, so no nearest-neighbour search is required.
    float X=x*3.4f,Z=z*3.4f;
    int i=int(std::floor(X)),j=int(std::floor(Z));
    uint32_t h=cell(i,j,533);
    float period=.79f+.91f*roll(h+71),clock=time/period+unorm(h),t=period*frac(clock);
    if(t<.31f){
        h=scramble(h+0x6a09e667u*uint32_t(std::floor(clock)));
        float a=(frac(X)-.359f-.282f*roll(h+1))*.29412f;
        float b=(frac(Z)-.359f-.282f*roll(h+2))*.29412f;
        float amp=.13f+.335f*roll(h+3);
        w.ring(a,b,t,amp*detail*ramp(.31f,.12f,t));
    }
    return w;
}
struct Stripe {float paint=0,gold=0,rib=0,joint=0,iron=0,retro=0,seal=0,patch=0;};
inline Stripe markings(float x,float z,float ax,float az,float wear,float chip){
    Stripe p;
    float edge=std::abs(x),fray=std::min(1.f,.019f/std::max(.0001f,ax));
    if(edge<.15f+ax||std::abs(edge-3.80f)<.15f+ax){
        float scuff=noise(z*5.f,x*18.f,21);
        float grit=noise(x*121.f,z*112.f,131);
        float worn=(.0075f*(grit-.5f)+.0025f*(chip-.6f))*fray+.003f*(scuff-.5f);
        float dist=edge<2?edge-.077f:std::abs(edge-3.80f)-.069f;
        float f=ramp(ax,-ax,dist+worn);
        float g=ramp(.37f,.157f,.25f*wear+.36f*grit+.21f*scuff+.18f*chip-.068f*ramp(-.027f,0.f,dist));
        float flake=noise(x*94.f,z*1.635f,413);
        float scratch=ramp(.727f,.95f,flake)*ramp(.88f,.47f,scuff);
        p.paint=f*(1.f-.89f*g*fray)*(1-.34f*scratch);
        p.retro=p.paint*(.83f+.29f*flake);
        p.gold=edge<2?p.paint:0;
        p.rib=f*ramp(-.006f-ax,.0005f,dist);
    }
    float v=z-paving.rumble;
    if(std::abs(v)<2.6f&&x<-.13f&&x>-3.72f){
        float u=std::abs(frac(v/.79f+.5f)-.5f)*.79f;
        float bar=ramp(.138f+az,.138f-az,u)*ramp(2.2f,2.14f,std::abs(v))*ramp(1.70f+ax,1.70f-ax,std::abs(x+1.91f));
        p.rib+=bar*ramp(.11f-az,.139f,u);
        p.paint=std::max(p.paint,bar*ramp(.12f,.4f,.54f*wear+.46f*chip));
        p.retro=std::max(p.retro,bar*.71f);
    }
    float q=std::abs(z-paving.expansion);
    if(q<.45f+az){
        float finger=std::abs(frac(x*9.7f)-.5f);
        float edgeZ=.039f+.049f*ramp(.21f,.29f,finger);
        p.joint=ramp(.257f+az,.257f-az,q);
        p.iron=p.joint*ramp(edgeZ-az,edgeZ+az,q)*ramp(.177f+az,.177f-az,q);
        if(q>.119f&&q<.166f)p.iron*=1-.86f*ramp(.014f+ax,.012f-ax,std::abs(frac(4.85f*x)-.5f)*.206f);
        p.paint*=1-p.joint;
        p.gold*=1-p.joint;
        p.retro*=1-p.joint;
    }
    // Old infill alongside the gutter and the centre construction seam.
    float shoulder=std::abs(edge-4.012f+.011f*wear);
    p.seal=ramp(.016f+ax,.007f-ax,shoulder);
    if(edge<.23f){
        float seam=std::abs(x+.114f+.02f*(noise(1.5f*z,6,818)-.5f)-.012f*(wear-.5f));
        p.seal+=ramp(.012f+ax,.002f-ax,seam)*.59f;
    }
    // Cold-patched sections of binder and narrow poured repairs. A repair
    // belongs to the road chainage, so even a tiny insert sees it in register.
    if(z< -8.f&&ax<.24f&&az<.48f){
        int section=int(std::floor((z+8.f)/14.f));
        uint32_t seed=scramble(uint32_t(section)^0x98aef341u);
        float c=roll(seed+11);
        float along=z-(14.f*section+3.4f+7.2f*roll(seed+2)-8.f);
        if(std::abs(along)<3.f){
            float across=x-(-3.51f+6.92f*roll(seed+1));
            if(c<.42f){
                float pitch=across*(roll(seed+7)-.5f)*.29f;
                float u=std::abs(across)-(.29f+.81f*roll(seed+21));
                float v=std::abs(along+pitch)-(.55f+1.53f*roll(seed+41));
                float d=std::max(u,v)+.069f*(wear-.5f)+.017f*(chip-.4f);
                float feather=std::max(.0027f,u>v?ax:az);
                p.patch=ramp(feather,-feather,d);
                p.seal+=.68f*ramp(.026f+feather,.003f-feather,std::abs(d));
            }else if(c<.82f&&std::abs(along)<1.33f&&std::abs(across)<2.72f){
                float scar=along+across*(roll(seed+19)-.5f)*.59f+.13f*(wear-.5f);
                scar+=.37f*(noise(2.7f*x,.28f*z,732)-.5f)+.073f*(noise(x*13.9f,z*5.f,19)-.5f);
                float taper=ramp(2.65f,.41f,std::abs(across));
                float width=(.009f+.023f*wear)*taper;
                // Keep the feather inside the last hairline tip of the seam.
                float inner=std::min(.001f,.33f*width);
                p.seal+=ramp(width+az,inner-az,std::abs(scar))*ramp(.093f,.009f,az)*ramp(0,.11f,taper);
            }
        }
    }
    p.seal=one(p.seal);
    return p;
}

inline V finish(const Scene &s,const Hit &h){
    float x=h.x,z=h.station;
    float ux=dot(h.view,h.r),uz=dot(h.view,h.f);
    float nv=std::max(.012f,std::abs(dot(h.n,h.view)));
    float px=h.pixel,anis=1/nv;
    float ax=std::max(.00038f,px*(.59f+.45f*std::abs(ux)*anis));
    float az=std::max(.00038f,px*(.59f+.45f*std::abs(uz)*anis));
    float footprint=std::max(.00012f,px*(.76f+.21f*std::sqrt(anis)));
    float seeGrit=ramp(.074f,.001f,footprint);
    float p=noise(x*.85f,z*.607f,276), q=noise(2.52f*x+1.02f*z,2.31f*z-.92f*x,831);
    float n=noise(x*8.07f,z*6.91f,53),grain=noise(x*28.3f,z*24.77f,104);
    float crack=noise(x*11.14f,z*.717f,573);
    float wear=.24f*p+.16f*q+.31f*n+.29f*grain;
    float scuff=noise(x*73.07f,z*66.5f,15);
    float flake=noise(x*137.4f,z*161.7f,48);
    float hero=paving.mid?pool(x,z):0;
    Grit t{.438f,.908f,0,0};
    if(footprint<.072f){
        float X=x+.029f*(p-.5f)+.018f*(q-.5f)+.006f*(n-.5f);
        float Z=z+.019f*(q-.5f)+.007f*(crack-.5f)+.003f*(grain-.5f);
        float relief=paving.mid?ramp(.00110f,.00040f,footprint)*ramp(.032f,.116f,nv)*(1-hero):0;

        if(relief>.013f){
            float depth=.00113f*relief*anis;
            t=bed().relief(X,Z,depth*ux,depth*uz,footprint);
        }else t=bed().get(X,Z,footprint);
    }
    Stripe stripe=markings(x,z,ax,az,wear,t.h);
    float path=std::abs(std::abs(std::abs(x)-1.89f)-.768f);
    float rut=ramp(.352f,.057f,path+.031f*(q-.5f)+.041f*(p-.5f));
    float track,thrown;
    paving.swipe(x,z,ax,track,thrown);
    float dip=.383f*p+.28f*q+.159f*n+.076f*grain+.102f*crack;
    float bedlevel=(dip-.46f)*1.31f+.07f*rut+.045f*(scuff-.5f);
    float local=bedlevel+.31f*(.478f-t.h)+.058f*(grain-.5f);
    float poolLevel=ramp(.071f,.249f,local);
    float glaze=ramp(-.11f,.049f,local);
    float bank=paving.mid?ramp(.47f,.16f,std::abs(z-2.465f))*ramp(1.17f,.79f,std::abs(x-1.45f)):0.f;
    poolLevel=std::max(hero,poolLevel*(1-.49f*stripe.paint)*(1-.79f*bank));
    float wet=one(.102f+.263f*glaze+.515f*poolLevel+.047f*rut-.37f*track+.31f*thrown);
    wet=one(wet+.129f*stripe.patch+.17f*stripe.seal);
    wet=mix(wet,.995f,hero);
    wet=mix(wet,.25f+.52f*stripe.iron,stripe.joint);
    float meniscus=4*hero*(1-hero);
    float cobble=(.167f+.833f*seeGrit)*(1-.94f*poolLevel);
    float fshape=.49f*t.h+.26f*grain+.25f*flake;
    // Tar, tyre-polished aggregate and the dark translucent layer below water.
    float chroma=.60f*(t.a-.81f)+.46f*(q-.5f)+.32f*(n-.5f)+.29f*(crack-.5f);
    float value=std::max(.115f,(1.f+chroma+.11f*(scuff-.5f))*(.81f+.45f*t.h));
    V albedo=V(.041f,.0448f,.0508f)*value;
    albedo+=V(.0062f,.0023f,-.0027f)*(p+n-1)*value;
    albedo*=std::max(.12f,1-.171f*rut-.278f*track-.52f*stripe.seal-.17f*stripe.patch);
    V mark=mix(V(.692f,.683f,.634f),V(.744f,.270f,.016f),one(3*stripe.gold));
    mark*=.758f+.31f*wear+.091f*(t.a-.8f);
    mark*=1-.251f*stripe.rib;
    albedo=mix(albedo,mark,stripe.paint);
    albedo=mix(albedo,V(.013f,.014f,.016f)+V(.153f,.162f,.166f)*stripe.iron,stripe.joint);
    if(std::abs(x)>4.014f){
        float drain=ramp(4.014f,4.039f,std::abs(x));
        float slab=std::abs(frac(z*.66f)-.5f);
        float gap=ramp(.015f+az,.004f-az,slab*1.515f);
        albedo=mix(albedo,V(.124f,.123f,.113f)*value*(.92f-.7f*gap),drain);
        wet*=1-.3f*drain;
    }
    float slopeX=t.du*cobble,slopeZ=t.dv*cobble;
    float roughX=.037f*(scuff-.5f)+.026f*(flake-.5f)+.016f*(grain-.5f);
    float roughZ=.052f*(flake-.5f)-.029f*(scuff-.5f)+.019f*(crack-.5f);
    float gravel=one(.63f*seeGrit+.37f);
    float rough=(1-.882f*wet)*(.58f+.70f*(1-fshape))*(1-.77f*hero);
    float a=(.103f*slopeX+gravel*roughX)*rough+.0018f*(grain-.5f)+.0012f*(n-.5f);
    float b=(.103f*slopeZ+gravel*roughZ)*rough+.0018f*(n-.5f)+.0011f*(crack-.5f);
    if(meniscus>.012f){
        // Surface tension lifts the film very slightly against the gravel.
        // Adjacent catches follow the changing normal at the irregular bank.
        float dx=pool(x+.00086f,z)-hero,dz=pool(x,z+.00086f)-hero;
        a+=.055f*dx*meniscus;b+=.055f*dz*meniscus;
    }
    Ripple wave;
    if(wet>.45f&&footprint<.009f){
        wave=waterNormal(x,z,s.time,ramp(.009f,.00032f,footprint));
        a+=wave.dx*wet;b+=wave.dz*wet;
    }
    // Differentiate the mirror ray under a perturbation of the surface
    // normal. In grazing shots this stretches reflections along the road.
    V perturb=(h.r*a+h.f*b)*nv-h.n*(a*ux+b*uz);
    float dist=std::min(s.cam.focal*.96f,s.h*4.1f);
    float dx=dist*dot(perturb,s.cam.r),dy=-dist*dot(perturb,s.cam.u);
    float blur=(.00038f+.0067f*rough+.00055f*(1-seeGrit))*std::min(s.cam.focal,s.h*3.f);
    V reflection=s.reflection(h,dx,dy,blur);
    float f=.025f+.948f*fifth(1-nv);
    float optical=(.176f+.86f*wet)*(.98f-.38f*stripe.paint)+.21f*stripe.iron;
    float occ=.75f+.25f*h.ao;
    float gloss=1+.21f*(grain-.5f)+(.37f*(t.h-.438f)+.23f*(flake-.5f))*(1-poolLevel);
    V reflected=reflection*((.020f+.91f*f)*optical*occ*gloss);
    reflected/=1+.055f*std::max({reflected.x,reflected.y,reflected.z});
    float slant=ux*slopeX+uz*slopeZ;
    float key=std::clamp(1.f-1.7f*slant+.45f*(t.h-.44f),.18f,2.16f);
    float mineral=std::max(.08f,1.f+.27f*(t.a-.81f)+.25f*(grain-.5f));
    float retro=1+stripe.retro*(.34f+.63f*(1-nv));
    float transmission=(1-.56f*wet-.15f*track)*(1-.52f*hero)*(1-.31f*f);
    V scattered=albedo*(h.ambient*(.77f+.22f*mineral)+h.diffuse*(key*retro))*(h.ao*mix(transmission,.85f-.39f*wet,stripe.paint));
    // A finite rough specular lobe is still present between the clean glazes.
    float broken=one(.55f+.77f*(flake-.5f)+.57f*(fshape-.5f)+.6f*slant);
    float peak=std::max({h.spec.x,h.spec.y,h.spec.z});
    float head=ramp(.37f,.625f,std::min({h.spec.x,h.spec.y,h.spec.z})/(peak+.00015f));
    // Account for the small emitting area of a sealed-beam headlamp. The
    // planar lens is already visible in the mirror. Its rough return is split
    // into broken catches between flakes, with a bright but finite crest.
    float facets=.024f+.32f*broken*broken+1.04f*fifth(broken);
    float breakup=(.44f+.77f*wet)*(.16f+.97f*facets);
    float specular=mix(breakup,.49f,hero)*(.94f-.53f*stripe.paint)+.27f*stripe.iron;
    float gain=mix(.94f,.028f+.034f/(1+.45f*peak),head);
    float aSpec=specular*gain*occ;
    V spec=h.spec*(aSpec/(1+.11f*peak*aSpec));
    if(footprint<.0029f&&hero<.998f){
        // Grazing backlight cuts across individual pieces of quartz. This
        // secondary normal is for exposed rock, separate from the water film.
        V N=norm(h.n+(h.r*t.du+h.f*t.dv)*1.19f);
        float facing=dot(h.view,N);
        if(facing>.01f){
            float shine=0;
            V keyTint;
            for(const Car &car:s.car){
                V here=car.local(h.p);
                if(here.z<1.83f||here.z>7.f||car.lights<=.01f)continue;
                V L=car.point(std::copysign(.584f,here.x),.678f,1.887f)-h.p;
                float d2=dot(L,L);
                V H=norm(h.view+L*(1/std::sqrt(.001f+d2)));
                float spot=1.f/(1+180.f*std::max(0.f,1-dot(N,H)));
                float glint=sq(spot)*car.lights/(1+.29f*d2);
                keyTint+=V(.78f,.742f,.665f)*glint;
            }
            float rim=dot(N,norm(h.view+norm(h.r*.68f+h.n*.85f-h.f*.48f)));
            shine=1.f/sq(1+217.f*std::max(0.f,1-rim));
            float visible=ramp(.0029f,.00051f,footprint)*sq(1-hero)*(.94f-.80f*poolLevel)*ramp(.015f,.22f,facing);
            spec+=(keyTint*.72f+V(.109f,.173f,.26f)*shine)*(visible*occ);
        }
    }
    V crest=(h.ambient*.19f+h.diffuse*.122f+V(.018f,.027f,.041f))*(wave.glint*wet);
    if(hero>.001f){
        crest+=h.ambient*(hero*(.038f+.092f*f)*(.71f+.28f*n));
        crest+=(h.ambient*.67f+h.diffuse*.14f)*meniscus*(.023f+.61f*fifth(broken));
    }
    return scattered+reflected+spec+crest;
}
}
