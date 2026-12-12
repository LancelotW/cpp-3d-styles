#pragma once
#include "bivalve.h"
#include "nursery.h"
namespace reef {
// Recruitment comes in spatially separated cohorts. A snaking bed of
// living shells follows the nutrient-rich arcs in the sediment. Darker
// deposits gather below the vertebral bodies and chalk fragments fringe
// the old feeding fields. The fin and skull have their own lees.
struct Rookery{
    float x,z,r0,r1,yaw,density,big;
};
struct Settler{
    V p,N;
    float radius,space,life,chance;
    int id,next;
};
struct Town{
    static constexpr int nx=158,nz=128;
    static constexpr float step=.112f;
    std::array<int,nx*nz> head;
    vector<Settler> list;
    int rejected=0;
    Town(){
        head.fill(-1);
        list.reserve(14650);
        // The largest animals find a foothold first. Later cohorts grow
        // in the spaces they leave. Centres are tested in neighbouring
        // cells, so adjoining patches are unaware of any artificial edge.
        auto fit=[&](float x,float z,float r,float bound,float life,float chance,int id){
            int ix=int(floorf(x/step))+nx/2,iz=int(floorf(z/step))+nz/2;
            if(ix<1||iz<1||ix>=nx-1||iz>=nz-1)return false;
            for(int a=ix-1;a<=ix+1;a++)for(int b=iz-1;b<=iz+1;b++){
                for(int j=head[a+b*nx];j>=0;j=list[j].next){
                    const auto&q=list[j];
                    if(sq(q.p.x-x)+sq(q.p.z-z)<sq(q.space+bound)){rejected++;return false;}
                }
            }
            V p=dark::ground(x,z);
            V n=dark::normal(x,z,.007f);
            int at=ix+iz*nx,old=head[at];
            head[at]=int(list.size());
            list.push_back({p,n,r,bound,life,chance,id,old});
            return true;
        };
        vector<Rookery> shoal={
            {-2.01f,-.67f,.59f,.27f, .18f,.79f,.86f},
            {-1.59f,-.85f,.33f,.44f,-.51f,1.3f,.97f},
            {-1.14f,-.749f,.54f,.19f,.32f,2.31f,.94f},
            {-.748f,-.534f,.47f,.29f,.46f,1.98f,1.09f},
            {-.561f,-.219f,.291f,.184f,.51f,1.96f,.89f},
            {-.25f,-.796f,.388f,.176f,-.19f,1.92f,.82f},
            {.13f,-.486f,.54f,.314f,-.12f,2.46f,1.1f},
            {.408f,-.212f,.271f,.108f,.791f,2.61f,.74f},
            {.636f,-.749f,.478f,.239f,-.429f,1.36f,1.05f},
            {1.065f,-.316f,.487f,.209f,.032f,1.937f,1.07f},
            {1.73f,-.516f,.458f,.196f,-.014f,1.714f,1.09f},
            {2.472f,-.472f,.629f,.267f,-.367f,2.1f,1.f},
            {2.84f,-.511f,.813f,.16f,.133f,1.83f,.79f},
            {3.276f,-.286f,.548f,.179f,-.074f,1.77f,.827f},
            {3.097f,-.756f,.382f,.28f,-.17f,1.25f,.92f},
            {4.086f,-.428f,.561f,.183f,.699f,1.39f,.89f},
            {-2.919f,-.913f,.735f,.281f,.28f,1.21f,1.1f},
            {-3.997f,-1.f,.685f,.221f,-.053f,.83f,1.04f},
            {-2.066f,-1.414f,.474f,.411f,-.03f,1.2f,1.02f},
            {-1.146f,-1.443f,.714f,.206f,.246f,1.16f,.824f},
            {.329f,-1.121f,.562f,.363f,-.471f,.819f,.871f},
            {.935f,-1.606f,.527f,.196f,-.69f,.68f,.921f},
            {-2.291f,-.324f,.791f,.49f,.43f,.83f,1.13f},
            {1.626f,.608f,.816f,.241f,-.317f,1.03f,.917f},
            {-1.233f,.56f,1.164f,.327f,.432f,1.18f,.992f},
            {-.373f,.766f,.784f,.353f,-.17f,1.374f,1.1f},
        };
        auto p=dark::whale(156.f);
        for(int side:{-1,1}){
            for(int i=0;i<6;i++){
                float t=.151f+.119f*i;
                V c=arm(p,t,i%2?.736f:.248f,side);
                V d=arm(p,t+.041f,.411f,side)-arm(p,t-.041f,.411f,side);
                shoal.push_back({c.x,c.z,.397f,.168f,atan2f(d.z,d.x),side<0?1.11f:.741f,.719f});
            }
        }
        for(int i=0;i<52;i++){
            RNG r(key(i,422,129));
            float x=r(-6.77f,5.87f),z=(i%2?1:-1)*r(.36f,1.993f);
            shoal.push_back({x,z,r(.117f,.591f),r(.071f,.278f),r(-1.71f,1.42f),r(.39f,1.72f),r(.591f,1.013f)});
        }
        for(int band=0;band<3;band++){
            for(int patch=0;patch<int(shoal.size());patch++){
                auto&f=shoal[patch];
                RNG r(key(patch,band,4702));
                float a=cosf(f.yaw),b=sinf(f.yaw);
                int count=int(f.r0*f.r1*f.density*(band==0?262.f:band==1?922.f:1757.f));
                for(int i=0;i<count;i++){
                    float dx=(r()-r()+r()-.5f),dz=(r()-r()+r()-.5f);
                    float A=dx*f.r0,B=(dz+sin(4.f*dx+f.x*5.23f)*.243f)*f.r1;
                    float x=f.x+A*a-B*b,z=f.z+A*b+B*a;
                    float bank=noise(x*5.61f-z*2.14f,z*5.13f+x*1.35f,72);
                    float seam=noise(x*15.37f,z*18.721f,414);
                    float wealth=.719f*bank+.342f*seam;
                    if(wealth<.24f+r()*.26f)continue;
                    float size=band==0?r(.0161f,.0421f):band==1?r(.0079f,.0229f):r(.0026f,.0091f);
                    float chance=r(),radius=size*f.big;
                    float space=radius*(band==0?.833f:band==1?.801f:.677f);
                    float life=ss(.064f,.916f,.33f*chance+.726f*bank+.459f*seam);
                    int id=U(1123+patch*95023+i+band*19081);
                    fit(x,z,radius,space,life,r(),id);
                }
            }
        }
        // Isolated valves and low points of pearl far from the main beds.
        for(int i=0;i<2872;i++){
            RNG r(key(i,916,11));
            float x=r(-6.99f,6.17f),z=(r()+r()-1.f)*4.042f;
            float size=r(.0041f,.023f)*(.57f+.472f*h(i,121));
            fit(x,z,size,.772f*size,r(.083f,.52f),r(),18237632+i);
        }
        // In the lee of the paddle the shells lie in narrow windrows.
        // Small tongues wash through the knuckles, then open out along
        // the gently scalloped leading edge and fray towards the tip.
        for(int row=0;row<3;row++)for(int i=0;i<2142;i++){
            RNG r(key(i,row,4473));
            float t=r(.068f,.997f);
            float floor0=noise(11.71f*t,row*4.101f,824);
            float fringe=noise(t*24.56f,row*7.721f,133);
            float pool=ss(.162f,.669f,.71f*floor0+.54f*fringe);
            if(!r.test((row==2?.267f:.81f)*pool+.053f))continue;
            float k=row==0?.061f:row==1?.827f:.441f;
            float w=.187f+.111f*ss(.37f,.781f,t)+.134f*(1-pool);
            float bend=.051f*sinf(35.63f*t+.92f*row)+.121f*(floor0-.49f);
            float u=k+(r()-r()+r()-.5f)*w+bend;
            V a=arm(p,t,u,-1);
            float drift=r()-.5f;
            float stain=1.f-.414f*ss(.784f,.981f,t);
            float size=r(.0051f,.028f)*stain;
            float slack=(1.f-pool)*.23f+.041f;
            fit(a.x+slack*drift,a.z+slack*(r()-.5f),size,.736f*size,
                .412f+.259f*fringe,r(.369f,.999f),22000000+row*3000+i);
        }
    }
};
inline const Town& town(){static const Town c;return c;}
inline bool emerged(const Settler&site,int shot){
    if(shot==dark::CITY&&site.radius<.0051f&&site.chance>.316f)return false;
    return shot==dark::PARISH||shot==dark::CITY||(shot==dark::VAULT&&site.chance<=.418f);
}
struct Specimen{Valve f;V color;int lod;bool buried;};
inline Specimen specimen(const Settler&site,int shot,float seconds){
    V p=site.p;float r=site.radius;
    float interest=(shot==dark::PARISH?
            ss(-2.44f,-1.41f,p.x)*ss(5.271f,3.23f,p.x)*ss(1.87f,.923f,abs(p.z)):
            shot==dark::VAULT?ss(2.3f,1.05f,abs(p.x+.611f))*ss(1.92f,.815f,abs(p.z-.041f)):.0f);
    float focus=ss(-1.94f,-1.51f,p.x)*ss(2.463f,1.414f,p.x)*ss(1.178f,.823f,abs(p.z));
    float density=shot==dark::PARISH?349.f+interest*(748.f+1471.f*focus):shot==dark::CITY?209.f:371.f+379.f*interest;
    bool wing=site.id>=22000000;
    float resolution=r*(wing&&shot==dark::CITY?512.f:density);
    int lod=resolution>73.f?4:resolution>34.f?3:resolution>14.f?2:resolution>4.87f?1:0;
    int id=site.id;
    RNG rng(key(id,2981));
    bool single=rng()>.219f+.673f*site.life;
    bool oldValve=single&&rng.test(.382f);
    bool thin=site.radius<.015f&&rng.test(.568f);
    float form=thin?rng(.32f,.571f):rng(.519f,.839f);
    float inflate=thin?rng(.183f,.309f):rng(.253f,.504f);
    float angle=rng(0,TAU),pitch=rng(-.976f,.978f)*(single?.421f:1.f);
    float bank=single?PI*.5f+rng(-.478f,.316f):rng(-1.282f,1.282f);
    if(single&&rng.test(.62f))bank+=PI;
    float yaw=rng(.199f,.987f);
    V up=site.N,t=axial(horizon(angle),up);
    V side=un(cross(t,up));
    V u=revolve(t,up,pitch);
    V b=revolve(up,-t,pitch);
    V v=revolve(b,side,bank),w=un(cross(u,v));
    if(!single&&v.y>0){v=-v;w=-w;}
    // Sediment covers the umbo of the feeding pair. Their lighter
    // ventral margins, and occasionally an open slit, face the water.
    float height=sqrtf(sq(u.y)+sq(v.y*form)+sq(w.y*inflate));
    float offset=single?r*(.013f+.086f*yaw):r*height*(yaw*.917f-.468f);
    if(single&&dot(w,up)>0.f){
        // A concave valve rests by its lip. Lower its hinge by the lean
        // of its actual marginal plane, retaining a little burial even
        // if it has fallen quite flat on soft sediment.
        float lean=sqrtf(sq(dot(u,up))+sq(dot(v,up)*form));
        offset=min(offset,r*(oldValve?(.121f*lean-.084f):(.302f*lean-.053f))-.00029f);
    }
    float age=h(id,72);
    p+=up*offset;
    float dark=thin?.21f+.774f*h(id,47):.087f+.371f*sq(h(id,621));
    if(single)dark*=.53f;
    V color=shellPigment(id,dark,age);
    if(wing)color=mix(color,rgb(225,218,197),.391f+.289f*age);
    color*=.826f+.256f*h(id,143);
    float open=0;
    if(!single&&lod>0&&rng.test(.543f)){
        float cycle=seconds*(.411f+.792f*age)+TAU*site.life;
        open=(.005f+.067f*sq(h(id,59)))*(.783f+.33f*sinf(cycle))*ss(.291f,.879f,site.life);
    }
    Valve f={p,u,v,w,r,form,inflate,open,id,single,oldValve,thin};
    return {f,color,lod,offset<0};
}
// The leg unit can plant a toe on a real valve without building a mesh
// cache or replicating a placement heuristic. Cast just the columns of
// the spatial index along a vertical ray and use the same vertices as in
// the camera, including the animated gap and the fractured rim.
struct Pin{
    float x,z,top;
    void test(V a,V b,V c){
        float ax=x-a.x,az=z-a.z,bx=b.x-a.x,bz=b.z-a.z,cx=c.x-a.x,cz=c.z-a.z;
        float det=bx*cz-bz*cx, u=ax*cz-az*cx,v=bx*az-bz*ax;
        if(det<0){u=-u;v=-v;det=-det;}
        if(u<0||v<0||u+v>det||det<1.0e-15f)return;
        top=max(top,a.y+((b.y-a.y)*u+(c.y-a.y)*v)/det);
    }
    void triangle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&){test(a.p,b.p,c.p);}
    void quad(V a,V b,V c,V d,V,V,V,V,const Mat&){test(a,b,c);test(a,c,d);}
};
inline float bedTop(float x,float z,float seconds){
    Pin foot{x,z,dark::bed(x,z)};
    if(seconds<100.f)return foot.top;
    int shot=seconds<141.f?dark::VAULT:seconds<151.f?dark::PARISH:dark::CITY;
    const auto&area=town();
    int ix=int(floorf(x/Town::step))+Town::nx/2,iz=int(floorf(z/Town::step))+Town::nz/2;
    if(ix<1||iz<1||ix>=Town::nx-1||iz>=Town::nz-1)return foot.top;
    for(int i=ix-1;i<=ix+1;i++)for(int j=iz-1;j<=iz+1;j++){
        for(int k=area.head[i+j*Town::nx];k>=0;k=area.list[k].next){
            const auto&site=area.list[k];
            if(sq(site.p.x-x)+sq(site.p.z-z)>sq(1.46f*site.radius))continue;
            if(!emerged(site,shot))continue;
            const auto&q=specimen(site,shot,seconds);
            valves(foot,q.f,q.lod,q.color);
        }
    }
    return foot.top;
}
inline void shells(Scene&s){
    const auto&area=town();
    size_t used=0;
    int detailed=0,living=0,buried=0;
    for(auto&site:area.list){
        V p=site.p;float r=site.radius;
        if(!s.visible(p,r*2.f+.071f))continue;
        if(!emerged(site,s.shot))continue;
        auto q=specimen(site,s.shot,s.s);
        valves(s,q.f,q.lod,q.color);
        used++;living+=!q.f.single;detailed+=(q.lod>1);buried+=q.buried;
    }
    if(getenv("REEF_CHECK"))fprintf(stderr,"Shellfield %zu settled, %d rejected for spacing, %zu in view, %d detailed, %d living pairs, %d centres below grade.\n",
                                    area.list.size(),area.rejected,used,detailed,living,buried);
}
}
