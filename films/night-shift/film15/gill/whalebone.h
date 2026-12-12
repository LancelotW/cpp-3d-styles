#pragma once
#include "glass.h"
namespace gill {
// The convex outside of a weathered rib, with the long axis along z.
// Distances less than the grid pitch are resolved in the microfacet pass.
struct Calcite{
    static constexpr int W=961,H=1921;
    static constexpr float pitch=.1125f,inv=1/pitch;
    struct Cell{float y,ore,veil;};
    vector<Cell> cells;
    static float xAt(int i){return (i-(W-1)*.5f)*pitch;}
    static float zAt(int j){return (j-(H-1)*.5f)*pitch;}
    static int iAt(float x){return max(0,min(W-2,int(x*inv+(W-1)*.5f)));}
    static int jAt(float z){return max(0,min(H-2,int(z*inv+(H-1)*.5f)));}
    static float spine(float x,float z){
        x-= .0025f*z*z-.029f*z;
        return 42*(sqrtf(max(.0002f,1-sq(x/56.f)))-1)-.00061f*z*z-.014f*z;
    }
    static float score(float x,float z){
        // Unequal longitudinal clefts in weathered chalk, with a shallow
        // wandering trough through the little bare area in the garden.
        return x+18.668f+.032f*(z+22.f)+.393f*sinf(.24f*z-.1f)+.139f*sinf(.67f*z+.70f);
    }
    inline float height(float x,float z)const{
        int i=iAt(x),j=jAt(z);
        float a=sat(x*inv+(W-1)*.5f-i),b=sat(z*inv+(H-1)*.5f-j);
        const Cell* c=&cells[j*W+i];
        return mix(mix(c[0].y,c[1].y,a),mix(c[W].y,c[W+1].y,a),b);
    }
    inline V floor(float x,float z)const{return {x,height(x,z),z};}
    inline V normal(float x,float z,float span=.31f)const{
        return unit({height(x-span,z)-height(x+span,z),2*span,height(x,z-span)-height(x,z+span)});
    }
    void dent(float x,float z,float rx,float rz,float depth,float rim,float seed,float weather=1){
        int i0=iAt(x-1.67f*rx),i1=iAt(x+1.67f*rx),j0=jAt(z-1.67f*rz),j1=jAt(z+1.67f*rz);
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            Cell& a=cells[j*W+i];
            float dx=(xAt(i)-x)/rx,dz=(zAt(j)-z)/rz;
            float r=sqrtf(sq(dx+.071f*dz)+sq(dz))*(.953f+.13f*noise(xAt(i)*3.7f+seed,zAt(j)*3.7f));
            float m=1-ss(.27f,1.05f,r),edge=bell((r-1.02f)*4.1f);
            a.y+=edge*rim-depth*m;
            a.ore=sat(a.ore+(edge*.17f-m*.7f)*weather);
            a.veil=sat(a.veil+(.18f*edge-.84f*a.veil*m)*weather);
        }
    }
    // Registration marks from DARK / reef's locked ninth-rib survey.
    // u follows the rib, v crosses it. Keep the same five fracture paths
    // below the minute weathering and borings peculiar to this close view.
    void faults(){
        struct Path{
            float u0,v0,u1,v1,bend,cycles,phase;
            V point(float t)const{
                float q=sinf(PI*t);
                float x=mix(v0,v1,t)+q*(bend*sinf(cycles*t+phase)+.711f*sinf(29.4f*t+.73f*phase));
                float z=mix(u0,u1,t)+1.331f*q*sinf(11.3f*t+.93f*phase);
                return {x,0,z};
            }
        };
        constexpr Path lines[]={
            {26.4f,6.73f,101.3f,18.6f,4.51f,6.15f,2.39f},
            {-29.6f,-5.13f,-103.6f,-18.3f,5.41f,7.73f,4.19f},
            {-6.37f,11.2f,-41.66f,33.3f,3.41f,8.13f,1.36f},
            {25.2f,-12.8f,74.6f,-23.57f,2.83f,9.26f,3.918f},
            {-68.1f,32.6f,-93.81f,26.4f,1.63f,6.65f,1.184f}
        };
        RNG r{160729u};
        for(const auto& f:lines){
            int count=2+int(length(f.point(1)-f.point(0))/.416f);
            for(int i=0;i<=count;i++){
                float t=float(i)/count;
                V q=f.point(t);
                float k=noise(t*23.17f,2.79f*f.phase);
                float radius=.164f+.387f*k;
                dent(q.x,q.z,radius,.571f,.044f+.048f*r(),.006f+.006f*k,r()*15,.242f);
                if(i%8==3){
                    float w=.176f+.327f*r();
                    dent(q.x+.617f*r.s(),q.z+.417f*r.s(),w,w*1.25f,.12f+.10f*r(),.016f,r()*8,.62f);
                }
            }
        }
    }
    Calcite():cells(W*H){
        for(int j=0;j<H;++j)for(int i=0;i<W;++i){
            float x=xAt(i),z=zAt(j);
            float f=n2(.167f*x-.044f*z,.147f*z),g=turbulence(.43f*x+11,.31f*z+3);
            float c=n2(.122f*x+2.96f,.069f*z-.296f);
            float a=x+.256f*n2(.64f*x,.27f*z)+.93f*g+.067f*f;
            float hard=turbulence(a*1.6f,z*.47f);
            float vein=.68f*n2(1.37f*a,z*.118f)+.32f*n2(3.1f*a+.54f,z*.18f);
            float blotch=n2(2.23f*x-.82f*z,.91f*x+2.46f*z);
            float veil=ss(-.18f,.67f,.56f*c+.52f*g+.32f*f+.31f*hard+.12f*blotch-.135f*vein);
            float y=spine(x,z)+.25f*f+.29f*g+.139f*hard+.093f*vein+.204f*veil+.039f*blotch;
            y-=.123f*ss(.16f,.64f,-vein)*ss(-.6f,.17f,-f);
            y+=.014f*n2(x*6.8f,z*6.78f);
            float cleft=score(x,z)+.07f*blotch+.065f*hard;
            float cut=ss(-.73f,.07f,c+.51f)*ss(61.f,31.f,fabsf(z));
            float trough=(.286f*bell(cleft*4.03f)+.121f*bell(cleft*1.23f))*cut;
            float split=(.117f*bell((cleft-.71f+.083f*f)*7.82f))*(.74f+.25f*c)*cut;
            float lip=.067f*bell((fabsf(cleft)-.45f)*7.4f)*cut;
            y+=lip-trough-split;
            float ore=sat(.54f+.135f*f+.18f*g+.12f*blotch+.173f*vein+.21f*hard-.841f*trough-.952f*split+.56f*lip);
            float channel=n2((x-.034f*z+.317f*f)*2.65f,.073f*z+.214f*g);
            float tarnish=ss(.24f,.81f,f-.21f*c);
            float band=bell((c+.28f*f+.054f*channel-.217f)*25.8f)*tarnish;
            ore=sat(ore+(.059f+.106f*tarnish)*channel-.261f*band);
            cells[j*W+i]={y,ore,veil};
        }
        faults();
        // Pitted old cortex and groups of exposed channels in the cancellous bone.
        RNG r{391791u};
        for(int n=0;n<3962;n++){
            float x=r.range(-44,44),z=r.range(-61,61);
            float h=r.range(.05f,.296f),m=2+int(r()*6);
            for(int i=0;i<m;i++){
                float radius=h*r.range(.33f,1.21f);
                dent(x+r.s()*h*3.6f,z+r.s()*h*5,radius,radius*r.range(.94f,2.31f),radius*r.range(.25f,1.16f),radius*.091f,r()*20);
            }
        }
        for(const auto& p:landscape()){
            float d=p.diameter;
            dent(p.v,p.u,d*.685f,d*.728f,.421f*d,.119f*d,p.phase);
        }
    }
    void draw(Glass& g)const {
        const Camera& c=g.c;
        const int jump=g.q.shot==BREATHE?4:1;
        // Back surface is never a flat. A fine continuous mesh resolves
        // the shoulders of every occupied bore and the long shadows there.
        constexpr int block=24;
        for(int jj=0;jj<H-1;jj+=block)for(int ii=0;ii<W-1;ii+=block){
            int x1=min(ii+block,W-1),y1=min(jj+block,H-1);
            float x=xAt((ii+x1)/2),z=zAt((jj+y1)/2);
            V centre=floor(x,z);
            if(!c.visible(centre,2.72f+ss(31,53,fabsf(x))*5))continue;
            if(g.q.shot==DRIFT&&c.depth(centre)>c.focus+52.f)continue;
            int skip=jump;
            std::array<Vertex,block+1> a,b;
            for(int j=jj;j<=y1;j+=skip){
                for(int i=ii;i<=x1;i+=skip){
                    auto m=cells[j*W+i];
                    float fx=xAt(i),fz=zAt(j);
                    V p={fx,m.y,fz};
                    float dx=cells[j*W+max(0,i-1)].y-cells[j*W+min(W-1,i+1)].y;
                    float dz=cells[max(0,j-1)*W+i].y-cells[min(H-1,j+1)*W+i].y;
                    V sn=unit({dx,2*pitch,dz});
                    int k=i-ii;
                    b[k]=g.vertex(p,sn,m.ore,m.veil);
                    if(i>ii&&j>jj&&fabsf(fx-.0025f*fz*fz+.029f*fz)<55.98f)g.quad(a[k-skip],a[k],b[k],b[k-skip],BONE);
                }
                swap(a,b);
            }
        }
    }
    void encrust(Glass& g)const{
        if(g.q.shot==BREATHE)return;
        // Pinhead calcifications against the ragged entrance to the burrow.
        // Colonies of fine white filaments bridge patches of the basal mat.
        for(const auto& worm:landscape()){
            float x=worm.v,z=worm.u;
            V centre=floor(x,z);
            if(!g.c.visible(centre,1.76f)||g.c.size(centre)<16.f)continue;
            RNG r{unsigned(worm.id)*113901u+938234u};
            int clumps=4+r.pick(7);
            for(int j=0;j<clumps;++j){
                float theta=r()*TAU,d=worm.diameter*r.range(.673f,1.382f);
                V shift=radial(theta);
                V p=centre+shift*d;
                float scale=r.range(.043f,.133f);
                int n=3+r.pick(9);
                for(int i=0;i<n;i++){
                    V q=floor(p.x+r.s()*scale*1.6f,p.z+r.s()*scale*1.66f);
                    float w=scale*r.range(.151f,.523f);
                    V t=q+shift*(w*r.range(-1.f,.5f))+Y*(w*r.range(.48f,1.59f));
                    g.cord(q,w,t,w*r.range(.56f,1.08f),tag(CRUST,r(),worm.id*1591+j*32+i),0,1,false);
                }
            }
        }
        RNG r{14188391u};
        for(int j=0;j<2094;j++){
            float x=r.range(-31,32),z=r.range(-39,40);float tone=r();
            V p=floor(x,z);
            if(!g.c.visible(p,1.91f)||g.c.size(p)<14.f)continue;
            RNG b{unsigned(j+31)*4317u};
            float v=cells[jAt(z)*W+iAt(x)].veil;
            if(v<.27f&&tone<.763f)continue;
            float d=b.range(.054f,.293f);
            if(tone>.874f){
                V up=normal(x,z),n=unit(flatten(radial(4.8f*tone+.718f*b.s()),up)),axis=cross(n,up);
                float rad=d*.617f;
                V base=p+up*(.39f*rad);
                // A worn calcareous test. Individual chambers increase in
                // diameter along a low logarithmic coil and catch silt.
                float start=b()*TAU;
                for(int i=0;i<9;i++){
                    float u=i/8.f,k=start+7.88f*u;
                    V q=base+(n*cosf(k)+axis*sinf(k))*(.71f*rad*(.131f+.873f*sq(u)));
                    float w=rad*(.209f+.293f*u);
                    g.oval(q,n*w,axis*w,up*w*.71f,tag(CRUST,sat(.49f+.32f*u+.15f*b()),j*19+i),7,5,w>.048f);
                }
            }else{
                int strands=4+b.pick(15);
                float phase=2.81f*b();
                for(int k=0;k<strands;k++){
                    V a=floor(x+b.s()*d,z+b.s()*d*1.38f);
                    float len=d*b.range(.39f,1.89f);
                    V flow=drift(a,g.q.s,.018f)*len;
                    V tip=a+flow*.83f+Y*(len*b.range(.43f,.78f))+radial(phase+.68f*b.s())*.43f*len;
                    V mid=a+Y*(len*.52f)+flow*.13f+X*(.039f*b.s());
                    V mid2=mix(mid,tip,.53f)+Y*.096f*len;
                    float w=b.range(.0022f,.0097f);
                    auto id=tag(DIATOM,.51f+.47f*b(),j*41+k);
                    V old=a;
                    for(int n=1;n<=6;n++){
                        float t=n/6.f;
                        V next=cubic(a,mid,mid2,tip,t)+radial(phase)*(.036f*len*sinf(t*TAU));
                        g.cord(old,w*(1.073f-.73f*t),next,w*(.997f-.79f*t),id,t-1.f/6.f,t,false);
                        old=next;
                    }
                }
            }
        }
    }
    void bloomDebris(Glass& g)const{
        // Tiny raised grains gather in the hollows of the advancing bacterial
        // mat. Their silhouettes break up even the sharp edge of the rib.
        RNG r{361085u};
        for(int j=0;j<16500;j++){
            float x=r.s()*41,z=r.s()*61;
            float s=r(),tone=r(),k=r();
            if(g.q.shot==BREATHE&&(fabsf(x-g.c.look.x)>10||fabsf(z-g.c.look.z)>19))continue;
            V p=floor(x,z);
            if(!g.c.visible(p,1.21f))continue;
            RNG b{uint32_t(j+23)*1519u};
            float v=cells[jAt(z)*W+iAt(x)].veil;
            float size=.024f+.087f*fourth(s)+.095f*sq(v)*cu(k);
            if(g.c.size(p)*size<.38f)continue;
            int count=2+int((3+v*6)*s);
            for(int i=0;i<count;i++){
                float rad=size*(.37f+.88f*b());
                V a=floor(x+b.s()*size*4,z+b.s()*size*5.9f);
                a.y+=rad*(b()*.54f-.22f);
                V d=rad*V(.58f*b.s(),.33f*b(),1.1f*b.s());
                g.cord(a-d*.29f,rad,a+d,rad*b.range(.59f,1.18f),tag(k>.855f?SILT:CHALK,.56f*tone+.44f*b(),j*19+i),0,1,rad>.067f);
            }
            if(v>.14f&&b()<.14f+v*.64f){
                int blades=4+b.pick(9);
                for(int i=0;i<blades;i++){
                    V a=floor(x+b.s()*.27f,z+b.s()*.32f);
                    float h=.037f+.248f*b(),rad=b.range(.007f,.029f);
                    V d=drift(a,g.q.s,.015f)*(.58f*h)+V(.1f*b.s(),h,.08f*b.s());
                    V m=a+.52f*d+.029f*Y;
                    uint32_t t=tag(DIATOM,b(),j*29+i);
                    V last=a;
                    for(int j=1;j<=4;j++){
                        float f=j*.25f;V q=cubic(a,a+Y*(.71f*h),m,a+d,f);
                        g.cord(last,rad*(.89f-.45f*f),q,rad*(.75f-.58f*f),t,f-.25f,f,false);
                        last=q;
                    }
                }
            }
        }
    }
};
} // gill
