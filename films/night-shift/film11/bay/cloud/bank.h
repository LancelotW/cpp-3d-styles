#pragma once
#include "granules.h"
#include "hills.h"

namespace vesuvio {
// A mass lattice in world space. Each parcel has its own age, buoyancy,
// expansion and overturning. Joining parcels here, before attenuation
// and self-shadowing, avoids seams in the folds between jets.
struct Bank {
    V origin,cell,inv,last;
    int nx,ny,nz,plane;
    float clock,front,step,freePath,detail;
    V drift;
    int kind;
    vector<float> mass;
    vector<Quartet> lit;
    Mask footprint;
    struct Arc {
        float west=-1e8f,east=1e8f,low=-1e8f,high=1e8f;
        inline float excess(float x,float y)const{
            return max(max(west-x,x-east),max(low-y,y-high));
        }
    };
    vector<Arc> view;
    struct Span {
        int lo=INT_MAX,hi=-1;
        void grow(float centre,float radius,int size){
            lo=min(lo,max(1,int(floorf(centre-radius))-1));
            hi=max(hi,min(size-3,int(ceilf(centre+radius))+1));
        }
    };
    Span activeX,activeY,activeZ;
    explicit Bank(const Day& day):clock(day.time-(day.shot==TREE?47.f:day.shot==RUN?57.f:71.f)),kind(day.shot){
        if(kind==TREE){
            origin={-2574,868,3600};cell={41,37,43};nx=250;ny=189;nz=161;
            freePath=37.f;detail=1.f/41.f;step=22.8f;
            drift=V(-63.f,-541.f,21.f)*clock;
        }else if(kind==RUN){
            origin={4616.f,40.f,-17800.f};cell={146.f,100.f,164.f};nx=160;ny=98;nz=218;
            freePath=137.f;detail=1.f/126.f;step=88.f;
            drift=V(-744.f,-86.f,135.f)*clock;
        }else{
            front=frontZ(day.time);
            origin={-918.2f,-32.f,front-158.f};cell={5.15f,4.25f,5.12f};nx=302;ny=127;nz=144;
            freePath=6.25f;detail=1.f/4.6f;step=3.24f;
            drift={1.71f*clock,-5.86f*clock,-front};
        }
        plane=nx*ny;
        last=origin+cell*V(nx-1.001f,ny-1.001f,nz-1.001f);
        inv={1.f/cell.x,1.f/cell.y,1.f/cell.z};
        mass.assign(size_t(plane)*nz,-.93f);
        // Beyond the camera's angular field we still need the current
        // for shadowing. A widening collar takes its smallest folds out
        // of the calculation gradually, leaving the parent flow intact.
        view.resize(nz);
        if(kind==SURGE){
            float left=1e6f,right=-left,bottom=left,top=-left;
            const Camera& c=day.cam;
            for(float u:{0.f,float(c.w)})for(float v:{0.f,float(c.h)}){
                V r=c.ray(u,v);
                left=min(left,r.x/r.z);right=max(right,r.x/r.z);
                bottom=min(bottom,r.y/r.z);top=max(top,r.y/r.z);
            }
            for(int k=0;k<nz;k++){
                float d=max(0.f,origin.z+k*cell.z-c.p.z);
                view[k]={c.p.x+d*left-15.f,c.p.x+d*right+15.f,
                         c.p.y+d*bottom-16.f,c.p.y+d*top+16.f};
            }
        }
    }
    static float frontZ(float s){
        float q=s-73.1f;
        return 450.f-q*86.21f+.496f*sq(max(0.f,q-1.5f))+.66f*sq(max(0.f,q-3.5f))+.58f*sq(max(0.f,q-5.5f));
    }
    inline float density(V r)const{
        int i=int(r.x),j=int(r.y),k=int(r.z);
        return lerpCube(mass.data()+i+j*nx+k*plane,nx,plane,r.x-i,r.y-j,r.z-k);
    }
    inline Quartet read(V r)const{
        int i=int(r.x),j=int(r.y),k=int(r.z);
        return lerpCube(lit.data()+i+j*nx+k*plane,nx,plane,r.x-i,r.y-j,r.z-k);
    }
    void ball(V p,V size,float ax=0,float az=0,float strength=1.f){
        if(strength<=.001f||size.x<=.05f||size.y<=.05f||size.z<=.05f)return;
        V a=(p-origin)*inv,r=size*inv;
        float top=strength-.895f*sq(ss(.378f,.0f,strength));
        float extent=sqrtf(top+.93f);
        int j0=max(0,int(floorf(a.y-extent*r.y))),j1=min(ny-1,int(ceilf(a.y+extent*r.y)));
        if(j1<j0)return;
        // The first vent is only a few tens of cells across. Restrict
        // transport to the union's bounding box, including the shears.
        activeX.grow(a.x,(r.x+abs(ax)*size.y*inv.x)*extent,nx);
        activeY.grow(a.y,r.y*extent,ny);
        activeZ.grow(a.z,(r.z+abs(az)*size.y*inv.z)*extent,nz);
        V id=V(1.f/r.x,1.f/r.y,1.f/r.z);
        for(int j=j0;j<=j1;j++){
            float dy=(j-a.y)*id.y;
            float X=a.x+ax*dy*size.y*inv.x,Z=a.z+az*dy*size.y*inv.z;
            float y=top-dy*dy;
            if(y<-.927f)continue;
            float rz=sqrtf(max(0.f,y+.93f))*r.z;
            int k0=max(0,int(Z-rz)),k1=min(nz-1,int(Z+rz)+1);
            for(int k=k0;k<=k1;k++){
                float q=y-sq((k-Z)*id.z);
                if(q<-.926f)continue;
                float rx=sqrtf(max(0.f,q+.93f))*r.x;
                int i0=max(0,int(X-rx)),i1=min(nx-1,int(X+rx)+1);
                float* dest=mass.data()+k*plane+j*nx;
                for(int i=i0;i<=i1;i++){
                    float local=q-sq((i-X)*id.x);
                    float e=dest[i];
                    float gap=max(0.f,.178f-abs(local-e));
                    dest[i]=max(local,e)+1.405f*gap*gap;
                }
            }
        }
    }
    // Material coordinates. The inner jet overtakes entrained air.
    // Where it flattens under the inversion, the current turns outward.
    inline V advect(V p)const{
        if(kind==TREE){
            float spread=ss(3450.f,5580.f,p.y);
            float flow=ss(790.f,2460.f,p.y);
            float elapsed=max(0.f,clock-3.12f);
            float driftUp=(clock-4.76f)*stageVelocity(p);
            float x=p.x-.174f*(p.y-1500.f);
            return {x-(36.f+.068f*(x-1020.f))*spread*elapsed,
                    p.y-driftUp+89.f*spread*sinf(x*.0028f+clock*1.59f),
                    p.z+42.f*flow*clock-48.f*spread*elapsed};
        }
        if(kind==SURGE){
            float above=p.y-.088f*max(0.f,p.z);
            float q=p.z-front;
            float roll=ss(8.f,80.f,above);
            return {p.x+1.55f*clock+2.01f*sinf(.051f*q+.87f*clock),
                p.y-clock*5.28f+q*.124f*roll+.55f*clock*roll,
                q+.18f*above+4.08f*sinf(above*.044f-1.34f*clock)};
        }
        return p+drift;
    }
    inline float stageVelocity(V p)const{
        return 409.f-291.f*ss(2300.f,6690.f,p.y);
    }
    template<int shot> inline V grainFlow(V p)const{
        if constexpr(shot==TREE){
            float q=ss(2670.f,5290.f,p.y);
            float wind=.084f*p.y+.043f*q*(clock-3.2f)*(p.x-700.f);
            return V(p.x-wind,p.y-stageVelocity(p)*(clock-4.76f),p.z+26.f*clock);
        }else if constexpr(shot==SURGE){
            float q=p.z-front;
            return V(p.x+1.64f*clock-.083f*q,p.y-5.44f*clock+.12f*q,q+.18f*p.y);
        }else return p+drift;
    }
    template<int shot>void fold(){
        static_assert(shot==TREE||shot==RUN||shot==SURGE);
        const auto& grains=dust();
        lit.assign(mass.size(),Quartet{0,0,0,-1.25f});
        for(int k=activeZ.lo;k<=activeZ.hi;k++)for(int j=activeY.lo;j<=activeY.hi;j++){
            float y=origin.y+cell.y*j,z=origin.z+cell.z*k;
            int line=j*nx+k*plane;
            float ground=max(0.f,.094f*(z-7.f)+7.f*ss(-10.f,31.f,z));
            float lift=shot==SURGE?min(1.7f,max(0.f,(ground-6.15f-y)*.18f)):0.f;
            V rowVelocity;
            if constexpr(shot==SURGE)rowVelocity=advect({0,y,z});
            for(int i=activeX.lo;i<=activeX.hi;i++){
                int ix=line+i;
                float base=mass[ix];
                if(base<-.92f)continue;
                V p(origin.x+cell.x*i,y,z);
                float beyond=shot==SURGE?view[k].excess(p.x,p.y):0.f;
                if(beyond>84.f){
                    lit[ix].w=base-.163f-lift;
                    continue;
                }
                V uvw;
                if constexpr(shot==SURGE)uvw=V(p.x+rowVelocity.x,rowVelocity.y,rowVelocity.z)*detail;
                else if constexpr(shot==RUN)uvw=(p+drift)*detail;
                else uvw=advect(p)*detail;
                auto a=grains.curl(uvw*1.328f);
                auto b=grains.curl(rotateCloud(uvw)*3.12f+a.xyz()*2.417f);
                V offset=a.xyz()*2.471f+b.xyz()*1.28f;
                V q=V(i,j,k)+offset;
                q.x=clip(q.x,.01f,nx-1.01f);q.y=clip(q.y,.01f,ny-1.01f);q.z=clip(q.z,.01f,nz-1.01f);
                float surface=density(q);
                float level=mix(base,surface,.686f)+a.w*.612f+b.w*.466f-.163f;
                if(beyond>0)level=mix(level,base-.163f,ss(0.f,84.f,beyond));
                level-=lift;
                if(shot==TREE&&p.y<1780.f){
                    float rock=slopes().at(p.x,p.z);
                    level-=clip((rock-21.f-p.y)*.028f,0.f,1.71f);
                }
                float edge=min(min(min(float(i),float(nx-1-i)),min(float(j),float(ny-1-j))),min(float(k),float(nz-1-k)));
                level-=1.27f*ss(6.f,1.f,edge);
                lit[ix]={a.w,b.w,0,level};
            }
        }
    }
    void disturb(){
        if(kind==TREE)fold<TREE>();
        else if(kind==RUN)fold<RUN>();
        else fold<SURGE>();
    }
    // Upwind transport of integrated extinction. A ray from each lattice
    // point exits a cell on one of three faces. Its four upstream samples
    // have already been visited in this sweep, including at oblique sun.
    void illuminate(const Day& day){
        V sun=day.sun;
        if(kind==SURGE)sun=un(V(-.839f,.76f,.124f));
        if(kind==RUN)sun=un(V(-.27f,-.26f,-.89f));
        auto sweep=[&](V sun,bool primary){
        V stepLight=sun*inv;
        float distance=1.f/max(abs(stepLight.x),max(abs(stepLight.y),abs(stepLight.z)));
        stepLight*=distance;
        int ix=stepLight.x>0?1:-1,iy=stepLight.y>0?1:-1,iz=stepLight.z>0?1:-1;
        int a=ix,b=iy*nx,c=iz*plane;
        float u=abs(stepLight.x),v=abs(stepLight.y),w=abs(stepLight.z);
        if(v>u){swap(a,b);swap(u,v);}
        if(w>u){swap(a,c);swap(u,w);}
        float kappa=distance/freePath;
        std::fill(mass.begin(),mass.end(),0.f);
        Span X=activeX,Y=activeY,Z=activeZ;
        if(primary&&kind==TREE){
            // Continue the shadow downstream onto the whole mountain.
            if(ix>0)X.lo=1;else X.hi=nx-2;
            if(iy>0)Y.lo=1;else Y.hi=ny-2;
            if(iz>0)Z.lo=1;else Z.hi=nz-2;
        }
        int xa=ix>0?X.hi:X.lo,ya=iy>0?Y.hi:Y.lo,za=iz>0?Z.hi:Z.lo;
        for(int z=za;z>=Z.lo&&z<=Z.hi;z-=iz)for(int y=ya;y>=Y.lo&&y<=Y.hi;y-=iy){
            int line=z*plane+y*nx;
            for(int x=xa;x>=X.lo&&x<=X.hi;x-=ix){
                int i=line+x,k=i+a;
                float prev=mix(mix(mass[k],mass[k+b],v),mix(mass[k+c],mass[k+b+c],v),w);
                float sigma=ss(-.08f,.43f,lit[i].w)*kappa;
                mass[i]=prev+sigma;
                if(primary)lit[i].z=lit[i].w>=-.71f?prev+sigma*.43f:0.f;
            }
        }
        };
        sweep(sun,true);
        if(kind==TREE){
            int row=12;
            footprint=Mask(nx,nz);
            for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
                float optical=mass[z*plane+row*nx+x];
                footprint(x,z)=1.f/(1.f+.862f*optical);
            }
        }
        // A second, much softer source. The bright strip of sea below
        // the overcast can illuminate the folds that the sun cannot see.
        V bounce=kind==RUN?V(-.873f,-.548f,.324f):kind==SURGE?V(.528f,.264f,-.82f):V(-.271f,-.19f,-.925f);
        sweep(un(bounce),false);
        const float along=cell.y/freePath;
        vector<float> roof(nx);
        for(int k=activeZ.lo;k<=activeZ.hi;k++){
            std::fill(roof.begin(),roof.end(),0.f);
            for(int j=activeY.hi;j>=activeY.lo;j--){
                float y=origin.y+cell.y*j,z=origin.z+cell.z*k;
                for(int i=activeX.lo;i<=activeX.hi;i++){
                    Quartet& e=lit[k*plane+j*nx+i];
                    if(e.w<-.71f){e.x=e.y=e.z=0;continue;}
                    float sigma=ss(-.06f,.41f,e.w);
                    float up=roof[i]+sigma*along*.47f;
                    roof[i]+=sigma*along;
                    if(kind==SURGE&&view[k].excess(origin.x+cell.x*i,y)>0){
                        e.x=e.y=e.z=0;
                        continue;
                    }
                    float sunDepth=e.z;
                    float top=1.f/(1.f+.249f*up);
                    float air=1.f/(1.f+max(.0f,mass[k*plane+j*nx+i]-.45f*sigma)*.447f);
                    float diff=1.f/(1.f+.208f*sunDepth);
                    float keyLight=.762f*expf(-.957f*sunDepth)+.238f*diff;
                    float fines=.968f-.132f*e.x-.133f*e.y;
                    V p(origin.x+cell.x*i,y,z);
                    V c;
                    if(kind==TREE){
                        float altitude=ss(1550.f,5490.f,y);
                        V dust=mix(V(.56f,.492f,.433f),V(.939f,.906f,.876f),altitude);
                        float mineral=clip(.905f-.22f*e.x+.077f*e.y,.72f,1.11f);
                        V lead=V(.012f,.013f,.017f)*(.64f+.372f*top);
                        V light=V(.346f,.408f,.498f)*(.006f+.29f*top+.092f*diff)+
                            V(.153f,.157f,.174f)*(.75f*air+.16f*diff)+
                            V(1.23f,1.038f,.806f)*(.874f*keyLight+.012f*top);
                        c=lead+light*dust*(mineral*fines);
                        if(day.flash>.001f){
                            float f=len2((p-V(588.f,4527.f,5688.f))*.00173f);
                            c+=V(.066f,.089f,.132f)*(day.flash/(1.f+sq(f)))*(.64f+.73f*air);
                        }
                    }else if(kind==RUN){
                        V scatter=mix(V(.169f,.158f,.157f),V(.049f,.06f,.084f),day.bruise);
                        float low=ss(6550.f,1500.f,y);
                        c=scatter*((.073f+.433f*keyLight+.319f*top+.084f*diff+.36f*air)*fines);
                        c+=V(.305f,.230f,.169f)*((.056f*low+.691f*keyLight+.155f*air)*(.79f-.72f*day.bruise));
                        float overlap=ss(4610.f,1890.f,y)*ss(8700.f,-2100.f,z);
                        float aperture=ss(56.17f,58.74f,day.time)*ss(64.05f,60.36f,day.time);
                        c+=V(.536f,.245f,.079f)*(aperture*overlap*(.186f+.58f*keyLight+.24f*air));
                    }else{
                        float h=y-.098f*max(0.f,z);
                        float altitude=ss(2.f,110.f,h);
                        float base=.67f+.33f*altitude;
                        float sky=ss(-96.f,22.f,z);
                        float glow0=day.flash*(.68f/(1.f+len2((p-V(178,234,front+91.f))*.0128f))
                                +.38f/(1.f+len2((p-V(81,197,front+53.f))*.0227f)));
                        float glow1=day.second*(.65f/(1.f+len2((p-V(-151,142,front+94.f))*.0156f))
                                +.51f/(1.f+len2((p-V(-89,184,front+42.f))*.0291f)));
                        V deep=V(.0111f,.0114f,.0135f)*(.74f+.40f*top);
                        V fill=V(.061f,.082f,.108f)*(.285f*diff+.625f*top)+V(.041f,.0432f,.0465f)*(.98f*air);
                        V key=V(.171f,.254f,.331f)*(.95f*keyLight+.048f*diff);
                        c=(deep+fill+key)*(fines*base*(.79f+.21f*sky));
                        c+=V(.459f,.595f,.772f)*((glow0+glow1)*(.114f+.53f*diff+.176f*top+.37f*air));
                        // Entrainment of cold air at the bed of the current.
                        // The eye first picks out this paler, dilute layer
                        // behind the buildings. It billows over the parapet
                        // and the parent current extinguishes it in turn.
                        float levelY=y-.098f*max(0.f,z)-7.87f*ss(-8.f,24.f,z);
                        float trace=z-front-.31f*p.x/(1.f+.00361f*abs(p.x));
                        float shelf=24.f+7.85f*sinf(.0307f*p.x+.778f*clock)+3.812f*sinf(.0646f*z-.813f*clock);
                        float hollow=gaussian((levelY-shelf-8.61f*e.x-4.3f*e.y)/(18.93f+6.21f*e.x));
                        float thin=ss(143.f,5.f,trace)*(.68f+.32f*ss(83.f,-7.f,trace));
                        float raking=ss(79.56f,78.48f,day.time);
                        V fringe=V(.117f,.167f,.221f);
                        float blush=hollow*thin*raking*(.65f+.24f*air+.27f*diff+.234f*keyLight);
                        c+=fringe*(blush*(.952f-.27f*e.y+.19f*e.x));
                        // A little cold, entrained spray where the surge reaches the gulf.
                        float salty=ss(16.f,-14.f,z)*ss(21.f,1.5f,y)*ss(80.f,-6.f,z-front);
                        c+=V(.074f,.102f,.134f)*(salty*fines*(.20f+.69f*air+.58f*keyLight)*raking);
                    }
                    e.x=c.x;e.y=c.y;e.z=c.z;
                }
            }
        }
        vector<float>().swap(mass);
    }
};
}
