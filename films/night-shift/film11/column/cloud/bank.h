#pragma once
#include "granules.h"
#include "hills.h"

namespace vesuvio {
inline float verge(float x,float s) {
    float u=x+1.75f*(s-7.3f);
    return .433f*u/(1.f+.0045f*abs(u))+8.1f*sinf(u*.233f+.114f*(s-7.f))+
        .098f*u*ss(50.f,447.f,abs(u))+10.f*sinf(u*.035f+1.116f+.23f*s)+
        8.5f*sinf(u*.069f+.591f*s)+.000121f*u*u;
}

inline float headwind(float x,float clock){
    float speed=clock-7.35f;
    return verge(x,clock)*.896f-21.9f+.92f*sinf(.529f*x-.614f*speed)+
        2.48f*cosf(.219f*x+.737f*speed)-.85f*sinf(.959f*x+.957f*speed);
}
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
    struct Heading {float x,z,wave,lift,back;};
    vector<Heading> tongues;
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
            origin={-4257,363,2433};cell={44.9f,38.1f,46.8f};nx=312;ny=201;nz=173;
            freePath=35.7f;detail=1.f/40.8f;step=23.16f;
            drift=V(-63.f,-541.f,21.f)*clock;
        }else if(kind==RUN){
            origin={4616.f,40.f,-17800.f};cell={146.f,100.f,164.f};nx=160;ny=98;nz=218;
            freePath=137.f;detail=1.f/126.f;step=88.f;
            drift=V(-744.f,-86.f,135.f)*clock;
        }else{
            front=frontZ(day.time);
            origin={-911.2f,-32.f,front-143.f};cell={3.92f,3.27f,3.88f};nx=382;ny=156;nz=191;
            freePath=3.68f;detail=1.f/3.64f;step=2.04f;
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
            tongues.resize(nx);
            for(int i=0;i<nx;i++){
                float x=origin.x+i*cell.x;
                float a=x*.0721f+.863f*clock,b=.047f*x-.819f*clock;
                tongues[i]={x,verge(x,clock),sinf(a),cosf(b),sinf(.219f*x+clock*.988f)};
            }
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
            float nearCone=ss(2665.f,1328.f,p.y);
            float descend=nearCone*ss(317.f,1194.f,abs(p.x-980.f)+abs(p.z-6550.f));
            float x=p.x-.174f*(p.y-1500.f);
            float lateral=ss(1600.f,4600.f,p.y);
            float lean=.053f*(p.z-6550.f)*sinf(.692f*clock+.0017f*p.y);
            x+=lean*lateral-clip((p.x-980.f)*.177f,-117.f,117.f)*descend*(clock-4.3f);
            driftUp=mix(driftUp,-84.f*(clock-4.76f),descend);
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
        return 519.f-367.f*ss(2400.f,6480.f,p.y);
    }
    template<int shot> inline V grainFlow(V p)const{
        if constexpr(shot==TREE){
            float q=ss(2670.f,5290.f,p.y);
            float wind=.084f*p.y+.043f*q*(clock-3.2f)*(p.x-700.f);
            float toRim=ss(2450.f,1340.f,p.y)*ss(325.f,1160.f,abs(p.x-980.f)+abs(p.z-6550.f));
            float u=(clock-4.76f)*toRim;
            float y=p.y-stageVelocity(p)*(clock-4.76f);
            return V(p.x-wind-u*clip((p.x-980.f)*.142f,-96.f,96.f),
                  mix(y,p.y+77.f*(clock-4.76f),toRim),
                  p.z+26.f*clock-u*clip((p.z-6550.f)*.133f,-87.f,87.f));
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
                if constexpr(shot==SURGE){
                    const Heading& eddy=tongues[i];
                    float reach=z-front;
                    float height=y-ground;
                    float a=ss(19.f,78.f,height)*ss(198.f,58.f,height);
                    float b=ss(134.f,4.f,reach)*ss(123.f,21.f,height);
                    float shear=clip((reach-eddy.z-.582f*height)*.217f,-7.4f,7.4f);
                    uvw=V(p.x+rowVelocity.x+eddy.lift*(3.19f*a+1.92f*b),
                        rowVelocity.y+eddy.back*.614f*b+eddy.wave*(5.74f*a+2.82f*b)+shear*.44f*b,
                        rowVelocity.z+eddy.lift*shear*b+3.16f*a*eddy.wave)*detail;
                }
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
                if constexpr(shot==SURGE){
                   // A steeper boundary and fewer bits of detached mist.
                   float f=ss(184.f,14.f,y-.1f*z);
                   level=mix(base,surface,.726f)+a.w*(.498f+.095f*f)+b.w*.438f-.207f-lift;
                   // As the upper head overturns, only fine ash can detach
                   // under its eave. The denser bed runs in the nested grid.
                   float face=z-front-tongues[i].z;
                   level-=1.13f*ss(-4.f,-32.f,face)*ss(51.f,13.f,y-ground);
                   if(beyond>0)level=mix(level,base-.207f-lift,ss(0.f,84.f,beyond));
                }
                if constexpr(shot==TREE){
                    float vent=ss(3100.f,1550.f,p.y);
                    float cap=ss(3460.f,6110.f,p.y);
                    level=mix(base,surface,.736f)+a.w*(.561f+.126f*vent)+
                         b.w*(.464f+.077f*cap)-.191f;
                }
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
        if(kind==SURGE)sun=un(V(-1.01f,.482f,-.224f));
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
        V bounce=kind==RUN?V(-.873f,-.548f,.324f):kind==SURGE?V(.738f,.109f,-.657f):V(-.271f,-.19f,-.925f);
        // The broad eastern sky grazes the right faces. It can remain
        // bright after direct sun is gone, but is occluded inside valleys
        // between billows. Keep this depth separate from the low return.
        vector<float> east;
        if(kind==TREE){
            sweep(un(V(.946f,.591f,-.462f)),false);
            east=mass;
        }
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
                        float altitude=ss(1410.f,5780.f,y);
                        float erosion=ss(3126.f,1168.f,y);
                        V dust=mix(V(.524f,.392f,.317f),V(.987f,.982f,.964f),altitude);
                        float mineral=clip(.894f-.267f*e.x+.086f*e.y,.613f,1.177f);
                        float body=ss(97.f,781.f,abs(p.x-1081.f));
                        V lead=V(.0048f,.00542f,.0072f)*(.74f+.372f*top);
                        float incident=max(0.f,east[k*plane+j*nx+i]-.5f*sigma);
                        float shell=.748f*expf(-1.21f*incident)+.252f/(1.f+.577f*incident);
                        V glare=mix(V(.846f,.626f,.493f),V(.533f,.632f,.789f),altitude);
                        float sheen=(.348f+.026f*body+.123f*erosion)*shell;
                        float rim=ss(.18f,.88f,keyLight);
                        V silver=mix(V(1.31f,.904f,.61f),V(1.61f,1.458f,1.264f),altitude);
                        V light=V(.215f,.266f,.334f)*(.009f+.267f*top+.067f*diff)+
                            V(.103f,.125f,.152f)*(.711f*powf(air,1.49f)+.109f*diff)+glare*sheen+
                            silver*(.874f*keyLight+.218f*rim+.018f*top);
                        float hotCore=ss(2650.f,1330.f,y)*ss(1148.f,146.f,abs(p.x-986.f));
                        c=lead+light*dust*(mineral*fines*(1.f-.29f*hotCore));
                        c+=V(.065f,.036f,.019f)*((.14f+.86f*air)*erosion*sat(.63f+.97f*e.x));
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
                        float low=ss(144.f,11.f,h);
                        float returnAir=powf(air,1.65f);
                        float fine=.93f-.173f*e.x-.214f*e.y;
                        V deep=V(.0051f,.00542f,.00712f)*(.69f+.47f*top);
                        V fill=V(.035f,.046f,.067f)*(.185f*diff+.842f*top)+
                            V(.038f,.038f,.042f)*(returnAir*(.76f+.45f*low));
                        V key=V(.314f,.371f,.438f)*(.83f*keyLight+.066f*diff+.094f*sq(keyLight));
                        // The nearest lobe is lit from the open gulf while the
                        // massive interior receives only the sky above it.
                        float factor=ss(145.f,-11.f,z-front)*(1.1f-.51f*ss(77.96f,79.66f,day.time));
                        V reflected=V(.087f,.104f,.123f)*(factor*returnAir*low*ss(0.f,7.f,h));
                        float iron=sat(.177f+.53f*e.x+.155f*e.y+.238f*low);
                        V pigment=mix(V(.848f,.965f,1.111f),V(1.29f,1.017f,.793f),iron);
                        float clay=ss(71.f,2.f,h-5.17f*e.x)*ss(171.f,37.f,z-front);
                        pigment*=mix(V(1),V(.827f,.618f,.446f),clay*(.63f+.37f*iron));
                        c=(deep+fill+key+reflected)*pigment*(fine*(.803f+.197f*base)*(.65f+.35f*sky));
                        c+=V(.675f,.757f,.927f)*((glow0+glow1)*(.112f+.49f*diff+.126f*top+.35f*air));
                        float sea=ss(13.f,-21.f,z)*ss(12.f,.9f,y)*ss(57.f,-6.f,z-front);
                        c+=V(.053f,.064f,.076f)*(sea*returnAir*fines*ss(79.64f,78.54f,day.time));
                    }
                    e.x=c.x;e.y=c.y;e.z=c.z;
                }
            }
        }
        vector<float>().swap(mass);
    }
};
}
