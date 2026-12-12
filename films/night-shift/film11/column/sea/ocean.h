#pragma once
#include "wakes.h"
#include "mirror.h"
#include "lights.h"
#include "spray.h"
#include "travel.h"
#include "pressure.h"

namespace littoral {

struct WaterPoint {
    V d; // dh/dx, dh/dz, breaker density
    float transmission=1, shoal=0;
};
struct ProjectedWater {V screen;WaterPoint attr;};
struct Pool { float z=FAR;WaterPoint attr; };

struct WaterRaster {
    const Stage&g;
    const Field&sea;
    const Breakers&wakes;
    Image<Pool> pool;
    const Frame&f;
    int top;
    WaterRaster(const Stage&g,const Field&sea,const Breakers&wakes,const Frame&f):
        g(g),sea(sea),wakes(wakes),f(f){
        const Camera&c=g.cam;
        const Pressure pressure(g);
        V forward=un(V(c.f.x,0,c.f.z));
        V right=cross(Y,forward);
        float slope=(.5f*c.w)/c.F;
        float h0=c.project(c.p+forward*100-right*(121*slope)).y;
        float h1=c.project(c.p+forward*100+right*(121*slope)).y;
        top=max(0,min(c.h,int(floorf(min(h0,h1)))-3));
        if(top>=c.h)return;
        pool=Image<Pool>(c.w,c.h-top);
        float floorView=min(c.ray(0,c.h).y,c.ray(c.w,c.h).y);
        float near=max(.21f,(c.p.y-.86f)/max(.05f,-floorView)*.86f);
        float range=1.23f*slope;
        int nx=std::clamp(int(c.w*.303f),230,635);
        float lateralStep=range*2/nx;
        vector<ProjectedWater> old(nx+1),line(nx+1);
        float depth=near;
        bool first=true;
        while(depth<90200.f){
            float fade=ss(480.f,62.f,depth),settle=ss(1150.f,405.f,depth);
            float ds=max(.0032f,5.f/c.w)*sqrtf(1+depth*.042f+sq(depth*.0037f));
            float step=min(.187f,ds);
            V base=c.p+forward*depth-right*(depth*range);base.y=0;
            V move=right*(depth*lateralStep);
            for(int i=0;i<=nx;i++){
                V p=base+move*i;
                WaterPoint a;
                if(p.z<5.63f&&settle>0){
                    V w=sea.low(p.x,p.z,fade)*settle;
                    float white=0;
                    wakes.hulls(p,w,white,a.transmission);
                    float overturn=0;
                    wakes.shore(p,w,white,a.shoal,&overturn);
                    pressure.reach(p,w,white,a.transmission);
                    float rise=clip(1.f+1.22f*w.y,.56f,1.64f);
                    p.y+=w.y+.078f*sq(w.y);
                    // A short orbital excursion steepens the crests without
                    // shifting their profiles out of phase with their slopes.
                    float chop=.176f*fade*(1-.64f*a.shoal);
                    p.x+=w.x*chop;p.z+=w.z*chop+overturn;
                    a.d={w.x*rise,w.z*rise,white};
                }
                V q=c.project(p);q.z=1.f/max(.0001f,q.z);
                line[i]={q,a};
                if(!first&&i>0){
                    const auto&a=old[i-1],&b=old[i],&d=line[i-1],&e=line[i];
                    if(max(max(a.screen.x,b.screen.x),max(d.screen.x,e.screen.x))<=0||
                       min(min(a.screen.x,b.screen.x),min(d.screen.x,e.screen.x))>=g.w)continue;
                    tri(a,b,d);tri(d,b,e);
                }
            }
            first=false;old.swap(line);
            depth*=1.f+step;
        }
    }
    inline void tri(const ProjectedWater&a,const ProjectedWater&b,const ProjectedWater&c){
        V p=a.screen,q=b.screen,r=c.screen;
        int x0=max(0,int(ceilf(min(p.x,min(q.x,r.x))-.50005f)));
        int x1=min(g.w-1,int(floorf(max(p.x,max(q.x,r.x))-.49995f)));
        if(x0>x1)return;
        int y0=max(top,int(ceilf(min(p.y,min(q.y,r.y))-.50005f)));
        int y1=min(g.h-1,int(floorf(max(p.y,max(q.y,r.y))-.49995f)));
        if(y0>y1)return;
        V t=q-p,u=r-p;
        float area=t.x*u.y-t.y*u.x;if(abs(area)<1.0e-8f)return;
        float dx=u.y/area,dy=-u.x/area,ex=-t.y/area,ey=t.x/area;
        for(int y=y0;y<=y1;y++){
            auto*out=&pool(0,y-top);
            float ny=y+.5f-p.y;
            for(int x=x0;x<=x1;x++){
                float nx=x+.5f-p.x;
                float l=dx*nx+dy*ny,k=ex*nx+ey*ny;
                if(l<-.00003f||k<-.00003f||l+k>1.00003f)continue;
                float z=1.f/(p.z+l*t.z+k*u.z);
                if(z>=out[x].z||z>=f.z(x,y)||z<=.01f)continue;
                float v=1.f-l-k;
                out[x]={z,{
                    a.attr.d*v+b.attr.d*l+c.attr.d*k,
                    a.attr.transmission*v+b.attr.transmission*l+c.attr.transmission*k,
                    a.attr.shoal*v+b.attr.shoal*l+c.attr.shoal*k}};
            }
        }
    }
};

// Nearest two bubble walls in a single distorted layer of young foam.
// The distance between them, as well as the distance to a centre, matters
// because the larger cells leave wet, angular gaps between smaller ones.
inline V pearls(float u,float v){
    int a=int(floorf(u)),b=int(floorf(v));
    float first=5,second=5,air=0;
    float dx=u-a,dy=v-b;
    for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
        U m=key(a+i,b+j,9714);
        float x=i+.09f+.82f*hash(m)-dx;
        float y=j+.09f+.82f*hash(m+1256u)-dy;
        float q=x*x+y*y;
        if(q<first){second=first;first=q;air=hash(m+3978u);}
        else if(q<second)second=q;
    }
    return V(first,second-first,air);
}

inline float lace(V p,float coverage,float s,float px,float shelf){
    if(coverage<.041f)return 0;
    // Two opposed drifts stretch the foam into filaments. In shallow water
    // the backwash sweeps the smaller, older bubbles through the first layer.
    float x=p.x-.173f*s,z=p.z-.26f*s+.177f*shelf*sinf(.92f*s);
    float drift=noise(x*.84f,z*.79f,707);
    float bend=noise(.529f*x+1.39f*drift,.81f*z-.13f*s,467);
    float stretch=fb(1.72f*x+drift*3.45f,2.57f*z-3.27f*bend,617);
    float u=x+drift*.48f-.294f*stretch,v=z-bend*.365f+.16f*stretch;
    float bubbles=noise(u*11.47f-v*2.6f,v*17.3f+u*.46f,877);
    float cells=1.f-ss(.011f,.128f,abs(bubbles-.514f));
    float fine=ss(.121f,.0096f,px);
    float crest=coverage+1.047f*(stretch-.497f)+.391f*(drift-.52f)-.184f*(bend-.47f);
    crest+=fine*(.18f*cells+.296f*(bubbles-.581f));
    float wet=ss(.068f,.62f,crest);
    float head=ss(.294f,.988f,crest);
    float trunk=.57f+.331f*stretch+.201f*(fine*bubbles+.5f*(1-fine));
    float field=(.182f*wet+.74f*head)*trunk;
    float edge=ss(.191f,.571f,crest)*ss(.976f,.658f,crest);
    float silk=field+(.057f+.242f*fine*cells)*edge;
    float clarity=ss(.054f,.012f,px)*ss(.161f,.42f,crest);
    if(clarity>.025f){
        V q=pearls(9.7f*u-2.41f*v+stretch,13.1f*v+u*1.302f-.128f*s);
        float wall=ss(.199f,.002f,q.y);
        float air=ss(.17f,.022f,q.x)*ss(.321f,.86f,q.z);
        float mist=ss(.273f,.849f,stretch+.133f*(bubbles-.5f));
        silk+=clarity*(.207f*wall-.518f*air-.136f*mist);
    }
    return sat(silk)*ss(.041f,.193f,coverage);
}

inline void expose(Frame&out,const Stage&g,const Weather&sky){
    if(g.shot==TREE)return;
    Timer m;
    const Camera&c=g.cam;
    Fleet fleet(g);
    Field waves(g.s);
    Breakers wakes(fleet,g.s);
    Mirror mirror(out,g,fleet);
    Lamps lamps(g,out);
    m.mark("mirror");
    WaterRaster raster(g,waves,wakes,out);
    m.mark("swells");
    float gust=waves.wind;
    float ash=g.shot==SURGE?ss(78.219f,78.851f,g.s):0;
    float sunEnergy=g.shot==SURGE?.086f:g.shot==RUN?(1.f-.946f*ss(.31f,.98f,g.t)):1.f;
    for(int y=raster.top;y<g.h;y++){
        const auto*r=&raster.pool(0,y-raster.top);
        for(int x=0;x<g.w;x++){
            float z=r[x].z;
            if(z>=FAR-.1f)continue;
            V ray=c.ray(x+.5f,y+.5f);
            V pos=c.p+ray*z;
            if(pos.z>4.44f)continue;
            ray=un(ray);
            auto attr=r[x].attr;
            V w=attr.d;
            float grazing=1.f/max(.076f,-ray.y);
            float footprint=z/c.F*sqrtf(grazing*(.5f+.5f*sqrtf(grazing)));
            float ripple=ss(.249f,.017f,footprint),skin=ss(.052f,.004f,footprint);
            float gusting=noise(pos.x*.097f+pos.z*.054f-.121f*g.s,
                                pos.z*.217f-pos.x*.042f-.179f*g.s,739);
            float fetch=.69f+.587f*gusting;
            w.x*=.864f+.136f*fetch;w.y*=.864f+.136f*fetch;
            float driftx=pos.x+.19f*w.x+.08f*pos.y,driftz=pos.z+.197f*w.y;
            if(ripple>0){
                V r=waves.ripple.at(driftx,driftz);
                float weight=ripple*fetch*clip(.98f+.92f*pos.y,.64f,1.43f);
                w.x+=r.x*weight;w.y+=r.z*weight;
                if(skin>0){
                    V v=waves.skin.at(driftx+.067f*r.x,driftz+.067f*r.z);
                    w.x+=v.x*skin;w.y+=v.z*skin;
                }
            }
            float crest=ss(.134f,.293f,pos.y)*ss(.025f,.141f,sq(w.x)+sq(w.y));
            float white=lace(pos,w.z+(.07f+.615f*gust)*crest,g.s,footprint,attr.shoal);
            V n=un(V(-w.x,1,-w.y));
            float incidence=sat(-dot(n,ray));
            V refl=ray+n*(2.f*incidence);
            float reflectedHeight=refl.y;
            refl.y=max(.001f,refl.y);
            V env=sky.sky(refl);
            if(z>92.f){
                // Subpixel facets still scatter light when their displaced
                // crests recede into a fraction of a vertical pixel.
                float blur=ss(92.f,713.f,z);
                V binormal=V(refl.z,0,-refl.x);
                V s0=sky.sky(un(refl+Y*.095f+binormal*.041f));
                V s1=sky.sky(un(refl+Y*.194f-binormal*.092f));
                V s2=sky.sky(un(refl+Y*.047f-binormal*.041f));
                env=mix(env,s0*.42f+s1*.284f+s2*.296f,blur*.898f);
            }
            float fog=ss(1000.f,75.f,z);
            if(auto e=mirror.query(pos,refl)){
                float distance=max(0.f,e->z-z);
                float visibility=(1.f-ash)*ss(652.f,17.6f,distance);
                V tint=e->c*V(.925f,.95f,.934f);
                env=mix(env,tint,visibility*.97f);
            }
            float aspect=ss(-.114f,.102f,reflectedHeight);
            float f=1.f-incidence;
            float fresnel=.0221f+.9779f*q4(f)*f;
            float light=attr.transmission;
            float cover=1;
            if((g.shot!=SURGE||white>.02f)&&z<320)cover=sunshine(pos,n);
            float forward=sat(dot(n,sky.sun));
            float roll=sat(.46f+2.6f*pos.y-.91f*w.x-.14f*w.y);
            V deep=sky.ambient*V(.024f,.093f,.111f)+
                sky.direct*V(.014f,.050f,.043f)*((.23f+.77f*cover)*(.13f+.87f*forward));
            deep*=.61f+.58f*roll+.097f*gusting;
            if(g.shot==TERRACE||g.shot==COAST)deep*=V(.766f,1.126f,1.095f);
            V transmitted=deep;
            if(attr.shoal>.001f&&out.z(x,y)<FAR-.01f){
                float travel=max(0.f,out.z(x,y)-z);
                V bottom=out.color(x,y)*V(.752f,.947f,.926f);
                transmitted=mix(deep,bottom,attr.shoal*expf(-.93f*travel));
            }
            float gate=(.234f+.766f*aspect)*(.61f+.39f*light);
            V c=mix(transmitted,env*gate,fresnel*(.82f+.103f*fog));
            c*=.37f+.63f*light;
            if(white>.001f){
                V surf=V(.895f,.921f,.916f)*(sky.ambient*.93f+sky.direct*(cover*(.146f+.96f*forward)));
                if(g.shot==SURGE&&g.s>77.381f){
                    float toe=pos.z-vesuvio::Bank::frontZ(g.s)-vesuvio::headwind(pos.x,g.s-71.f);
                    float scud=ss(-21.f,-2.f,toe)*ss(22.f,7.1f,toe);
                    surf+=V(.104f,.128f,.154f)*scud;
                }
                float lift=light+.443f*(1.f-light);
                c=mix(c,surf*lift,min(.959f,white));
            }
            if(cover>.003f&&sunEnergy>.002f){
                V half=un(sky.sun-ray);
                float delta=len2(half-n);
                float spread=.0107f+.0047f*gust+(.028f+.0082f*fetch)*(1.f-skin)+.034f*(1.f-ripple);
                float denom=sq(spread);
                float q=delta/denom;
                float edge=.31f+.69f*ss(-.042f,.15f,reflectedHeight);
                if(q<89.f){
                    float narrow=expf(-.50f*q)*(.0093f/(denom+.000161f));
                    float broad=expf(-.058f*q)*(.00056f/(denom+.00099f));
                    float glint=(narrow+broad)*edge*sunEnergy*cover*light*(1-.87f*white);
                    c+=sky.direct*glint;
                }
            }
            if(!lamps.bins.empty()&&ash<.997f){
                c+=lamps.light(x,pos,n,ray,footprint)*
                   ((1.f-ash)*(.53f+.47f*light)*(1-.72f*white));
            }
            if(attr.shoal>.7f&&out.z(x,y)<FAR-.01f){
                float thickness=(out.z(x,y)-z)*max(.17f,-ray.y);
                float fringe=ss(.002f,.058f,thickness);
                c=mix(out.color(x,y)*V(.576f,.684f,.741f),c,.217f+.783f*fringe);
            }
            out.color(x,y)=c;
            out.z(x,y)=z;
        }
    }
    integrate(out,raster,g.shot);
    if(g.shot==RUN)for(auto&b:fleet.ships)if(b.id==20)BladeShutter(g,out).expose(b,raster);
    Spray(g,sky,out,waves).scatter(fleet);
    m.mark("glitter");
}
}
