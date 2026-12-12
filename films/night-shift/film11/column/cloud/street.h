#pragma once
#include "bank.h"

namespace vesuvio {
// A second, finer domain travels with the dense toe of the current. It
// crosses the first arcades in less than a quarter of a second. Projection
// and extinction still happen along the same rays as the larger domain.
struct RoofMap {
    static constexpr float west=-190.f,south=-7.f,scale=1.61f;
    Mask ridge;
    RoofMap(const Stage& scene):ridge(593,371){
        for(const auto& face:scene.faces){
            Kind kind=face.m.k;
            if(kind!=ROOF&&kind!=TILE&&kind!=BRICK&&kind!=PLASTER&&
               kind!=ASHLAR&&kind!=ROCK&&kind!=SOIL&&kind!=MARBLE&&
               kind!=POTTERY&&kind!=PLANK)continue;
            V a=face.a.p,b=face.b.p,c=face.c.p;
            if(min(a.z,min(b.z,c.z))>222.f||max(a.z,max(b.z,c.z))<1.f)continue;
            int x0=max(0,int(ceilf((min(a.x,min(b.x,c.x))-west)*scale)));
            int x1=min(ridge.w-1,int(floorf((max(a.x,max(b.x,c.x))-west)*scale)));
            if(x0>x1)continue;
            int z0=max(0,int(ceilf((min(a.z,min(b.z,c.z))-south)*scale)));
            int z1=min(ridge.h-1,int(floorf((max(a.z,max(b.z,c.z))-south)*scale)));
            if(z0>z1)continue;
            b-=a;c-=a;
            float area=b.x*c.z-b.z*c.x;
            if(abs(area)<.0001f)continue;
            float det=1.f/area;
            for(int k=z0;k<=z1;k++){
                float z=south+k/scale-a.z;
                for(int i=x0;i<=x1;i++){
                    float x=west+i/scale-a.x;
                    float u=(x*c.z-z*c.x)*det,v=(z*b.x-x*b.z)*det;
                    if(u<-.00001f||v<-.00001f||u+v>1.00001f)continue;
                    ridge(i,k)=max(ridge(i,k),a.y+b.y*u+c.y*v);
                }
            }
        }
        // Close tiny ridge-tile gaps. A two-sided low pass is important:
        // the ground is fixed, but the gas mesh is moving fast across it.
        Mask tmp(ridge.w,ridge.h);
        for(int j=0;j<ridge.h;j++)for(int i=0;i<ridge.w;i++)
            tmp(i,j)=.25f*(ridge.at(i-1,j)+ridge.at(i+1,j))+.5f*ridge(i,j);
        for(int j=0;j<ridge.h;j++)for(int i=0;i<ridge.w;i++)
            ridge(i,j)=.25f*(tmp.at(i,j-1)+tmp.at(i,j+1))+.5f*tmp(i,j);
    }
    inline float here(float x,float z)const{
        return ridge.sample((x-west)*scale,(z-south)*scale);
    }
    inline float ahead(float x,float z)const{
        float a=max(here(x,z+2.91f),here(x+.25f,z+6.14f));
        float b=max(here(x-.8f,z+10.22f),here(x+.48f,z+13.9f));
        float c=max(here(x-.17f,z+17.26f),here(x-.53f,z+21.9f));
        return max(a,max(b-1.94f,c-4.21f));
    }
};
// Add light to the neighbouring *gas* voxels only. The recesses of the
// arcades are dark and the uncovered pools of lamplight die one by one.
// As soon as a given flame goes out so does its contribution to the ash.
template<class Grid>inline void scatterFire(Grid& v,const Stage& scene){
    for(const auto& l:scene.lights){
        if(l.p.y>48.f||peak(l.c)<.002f)continue;
        V q=(l.p-v.origin)*v.inv;
        bool torch=l.radius>.02f;
        float radius=torch?8.8f:5.3f;
        V r=v.inv*radius;
        int x0=max(0,int(q.x-r.x)),x1=min(v.nx-1,int(q.x+r.x+1.f));
        int y0=max(0,int(q.y-r.y)),y1=min(v.ny-1,int(q.y+r.y+1.f));
        int z0=max(0,int(q.z-r.z)),z1=min(v.nz-1,int(q.z+r.z+1.f));
        if(x0>x1||y0>y1||z0>z1)continue;
        V colour=l.c*V(1.32f,.926f,.627f)*(torch?.49f:.238f);
        float fall=1.f/sq(radius);
        for(int k=z0;k<=z1;k++)for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
            Quartet& e=v.lit[i+j*v.nx+k*v.plane];
            if(e.w<-.49f)continue;
            V d=(V(i,j,k)-q)*v.cell;
            float s=len2(d);
            if(s>=radius*radius)continue;
            float front=ss(-1.37f,2.19f,-d.z);
            float phase=.72f+.28f*front;
            float transfer=sq(1.f-s*fall)*phase/(1.f+.172f*s);
            V light=colour*transfer;
            e.x+=light.x;e.y+=light.y;e.z+=light.z;
        }
    }
}
struct Street {
    static constexpr int nx=416,ny=65,nz=157,plane=nx*ny;
    V origin,cell,inv,last;
    vector<Quartet> lit;
    bool active=false;
    array<float,nx> margin;
    inline float marchLimit(V p)const{
        float u=clip((p.x-origin.x)*inv.x,0.f,nx-1.001f);
        int i=int(u);
        float z=mix(margin[i],margin[i+1],u-i);
        float toe=p.z-z;
        float near=ss(-21.f,-10.f,toe)*ss(29.f,17.f,toe);
        float water=ss(6.84f,1.85f,p.y)*ss(18.f,6.f,p.z);
        return mix(2.38f,mix(.927f,.29f,water),near);
    }
    inline Quartet read(V p)const{
        V q=(p-origin)*inv;
        if(q.x<0||q.y<0||q.z<0||q.x>=nx-1||q.y>=ny-1||q.z>=nz-1)return {0,0,0,-1.1f};
        int x=int(q.x),y=int(q.y),z=int(q.z);
        return lerpCube(lit.data()+x+y*nx+z*plane,nx,plane,q.x-x,q.y-y,q.z-z);
    }
    struct Line {
        float x,lead,rise,pitch,bite,splash,comb;
    };
    void deflect(const Bank& macro,const Stage& g){
        float seconds=macro.clock;
        float gain=ss(4.91f,5.68f,seconds)*ss(8.89f,8.29f,seconds);
        if(gain<.00001f)return;
        active=true;
        origin=V(-182.41f,-3.611f,macro.front-80.37f);
        cell=V(.817f,.702f,.837f);
        inv=V(1.f/cell.x,1.f/cell.y,1.f/cell.z);
        last=origin+cell*V(nx-1.0001f,ny-1.0001f,nz-1.0001f);
        lit.assign(size_t(plane)*nz,Quartet{0,0,0,-1.18f});
        RoofMap tile(g);
        const auto& grains=dust();
        array<Line,nx> row;
        float t=seconds-7.433f;
        for(int i=0;i<nx;i++){
            float x=origin.x+i*cell.x;
            margin[i]=macro.front+headwind(x,seconds);
            float feature=.8f*sinf(x*.173f+1.04f*t)+.51f*cosf(.367f*x-2.948f*t);
            float feed=.81f*sinf(x*.0805f-1.63f*t)+.42f*cosf(.205f*x+.88f*t);
            row[i]={x,verge(x,seconds),feature,feed,
                1.44f*sinf(.813f*x+.947f*t)+.747f*sinf(.479f*x-4.14f*t),
                headwind(x,seconds),.5f+.5f*sin(.87f*x+1.397f*t)};
        }
        for(int k=1;k<nz-1;k++){
            float z=origin.z+k*cell.z;
            const auto& arc=macro.view[std::clamp(int((z-macro.origin.z)*macro.inv.z),0,macro.nz-1)];
            float ground=groundHeight(z);
            float shore=ss(6.71f,-.73f,z);
            float sea=ss(3.51f,-4.31f,z);
            float zfade=ss(-79.14f,-70.f,z-macro.front)*ss(48.f,38.6f,z-macro.front);
            for(int i=1;i<nx-1;i++){
                auto [x,lead,rise,pitch,bite,splash,comb]=row[i];
                if(x<arc.west-8.f||x>arc.east+8.f)continue;
                float d=z-macro.front-lead;
                float wave=z-macro.front-splash;
                if(d< -41.f||d>33.f)continue;
                float roof=0,upwind=0;
                if(z>-25.f){
                    roof=max(0.f,tile.here(x,z)-ground);
                    upwind=max(0.f,tile.ahead(x,z)-ground);
                }
                float lip=max(0.f,roof-upwind*.77f);
                float throwup=clip(.53f*lip+.32f*upwind,0.f,8.13f);
                float ridge=2.98f*rise+pitch*2.1f+bite;
                float stream=d+ridge+13.947f;
                float seaWind=wave-.57f*bite;
                float waterGain=shore*ss(-10.91f,-.19f,seaWind)*ss(18.3f,3.03f,seaWind);
                float curtain=ss(-39.f,-26.f,d)*ss(33.f,18.f,d)*zfade*gain;
                curtain*=ss(0.f,17.f,min(float(i),float(nx-1-i)));
                if(curtain<.0005f)continue;
                float roll=.357f*d+2.531f*t+rise*1.87f;
                float jet=2.416f*ss(-21.f,6.f,d)*ss(22.f,1.f,d);
                float waveA=sinf(roll)*jet;
                float waveB=cosf(roll)*jet;
                float coarse=noise(.147f*x-.64f*t,.086f*d+1.96f*t,91032);
                float elevation=8.52f+3.77f*pitch+2.13f*rise+throwup+3.124f*coarse;
                float grad=ss(34.f,-9.f,d);
                float windShear=ss(22.f,-11.f,d)*rise*.354f;
                float fall=ss(-21.f,2.f,z)*ss(16.f,1.f,z);
                float del=clip(2.92f+.58f*upwind+.21f*roof,0.f,13.f);
                float waterCap=(.59f+.429f*rise+.48f*comb+.463f*coarse)*waterGain;
                float bay=sea*ss(79.77f,78.79f,g.s);
                float edgeN=.68f*comb+1.23f*coarse;
                float fade=1.37f*(1.f-curtain)+ss(-81.f,-107.f,z)*.14f;
                float lineX=x+2.21f*t+.15f*d+.7f*waveB;
                float lineZ=(z-macro.front)*.86f+.97f*waveA;
                int hi=min(ny-2,int((ground+elevation+14.f-origin.y)*inv.y)+1);
                int lo=max(1,int((ground-7.22f-origin.y)*inv.y));
                for(int j=lo;j<=hi;j++){
                    float y=origin.y+j*cell.y;
                    float h=y-ground;
                    if(y>arc.high+7.64f)break;
                    // Roof impacts deflect the jet. Low lanes run faster
                    // than covered ones and emerge offset at the rampart.
                    float behind=del*ss(upwind+2.41f,upwind-7.f,h);
                    float u=h-.21f*throwup-.089f*roof;
                    float dx=stream-behind+windShear*u;
                    float nosed=ss(-1.21f,6.75f,dx);
                    float rotation=waveA+.26f*u-throwup*.51f;
                    float sy=y-6.4f*t+.194f*d+rotation+.51f*waveB;
                    V p=V(lineX+.074f*u,sy,lineZ+.263f*u+rise*u*.037f);
                    Quartet a=grains.curl(p*1.327f);
                    Quartet b=grains.curl(rotateCloud(p)*3.288f+a.xyz()*2.373f);
                    float rumple=1.26f*a.w+.809f*b.w;
                    float part=elevation+1.338f*waveA+.83f*waveB+1.73f*a.z+.65f*b.x;
                    float profile=clip(.321f+.67f*nosed+.022f*dx,0.f,1.272f);
                    float yshape=ss(2.f,8.f,h);
                    float face=.068f*(dx-1.87f*waveB)+.228f;
                    float crown=(part*profile-u)*.12f+.047f;
                    float foot=(h+2.72f+.517f*a.y)*.273f;
                    float load=min(min(face,crown),min(foot,.723f))+.535f*rumple;
                    load-=.132f*grad*yshape+.217f*ss(37.f,41.f,y)+.091f;
                    // The leading pressure pulse blasts a low scud of
                    // sea water ahead, torn open on every breaking crest.
                    float spray=min(.134f,(waterCap+.751f*a.w-h)*.264f+
                                      .24f*rumple+.116f*edgeN-.142f);
                    spray-=.124f*sq(max(0.f,h-1.f));
                    spray=min(spray,.18f+.241f*(h+.18f));
                    spray-=.672f*(1.f-waterGain);
                    float salt=ss(-.446f,.162f,spray)*ss(-.23f,.58f,spray-load+.233f);
                    load=max(load,spray);
                    load-=fade+1.43f*ss(39.6f,41.1f,y);
                    if(load<-.79f)continue;
                    float sediment=sat(.742f-.11f*yshape+.42f*a.w+.183f*b.y+.17f*pitch-.32f*fall);
                    float mottled=clip(.939f-.41f*a.w-.13f*b.w+.169f*b.x,.53f,1.33f);
                    lit[k*plane+j*nx+i]={sediment,mottled,salt*bay,load};
                }
            }
        }
        illuminate(macro,g);
        scatterFire(*this,g);
    }
    void illuminate(const Bank& macro,const Stage& scene){
        // Extinction under a raking light on the moist windward face.
        // Integrate light along a slanted ray from the bay and retain
        // sky exposure separately for each steep curl of the head.
        vector<float> previous(plane),next(plane),above(nx);
        float flash=macro.kind==SURGE?.7f*spark(scene.s,76.20833f):0.f;
        for(int k=0;k<nz;k++){
            std::fill(above.begin(),above.end(),0.f);
            float z=origin.z+k*cell.z;
            float soft=ss(-99.f,19.f,z);
            float wet=ss(9.f,-11.f,z);
            for(int j=ny-2;j>=0;j--){
                float y=origin.y+j*cell.y;
                int start=j*nx;
                for(int i=0;i<nx;i++){
                    auto& q=lit[k*plane+start+i];
                    int u=start+i,l=max(0,i-1)+start;
                    float d=mix(mix(previous[u],previous[l],.51f),
                            mix(previous[u+nx],previous[l+nx],.51f),.673f);
                    float extinction=ss(-.103f,.32f,q.w)*.52f;
                    next[u]=d+extinction;
                    if(q.w<-.719f){q.x=q.y=q.z=0;continue;}
                    float light=expf(-1.021f*(d+.29f*extinction));
                    float albedo=1.f/(1.f+.43f*d);
                    float sky=1.f/(1.f+.632f*above[i]);
                    above[i]+=extinction;
                    float mist=q.z;
                    float iron=q.x;
                    V base=mix(V(.061f,.068f,.081f),V(.064f,.0417f,.027f),iron);
                    V direct=mix(V(.147f,.184f,.224f),V(.154f,.119f,.091f),iron*.651f);
                    float hood=ss(.3f,7.f,y);
                    float scattered=(.173f+.72f*albedo+.157f*sky);
                    V c=base*scattered+direct*(.523f*light+.109f*sky);
                    c*=q.y*(.525f+.475f*soft)*(.671f+.329f*hood);
                    c+=V(.03f,.037f,.045f)*flash;
                    V salt=V(.147f,.193f,.236f)*((.13f+.61f*light+.189f*sky+.159f*albedo)*q.y);
                    c=mix(c,salt,mist*(.67f+.33f*wet));
                    q.x=c.x;q.y=c.y;q.z=c.z;
                }
            }
            previous.swap(next);
        }
    }
};
}
