#pragma once
#include "nursery.h"
namespace reef {
// The optical handoff. Coordinates below are millimetres on a tangent
// plane at the ninth near rib. Registration, relief and seating therefore
// survive a change of focal length and do not move under the light.
struct Fault {
    float u0,v0,u1,v1,sweep,frequency,seed;
    V at(float t) const{
        float v=mix(v0,v1,t)+sinf(PI*t)*(sweep*sinf(frequency*t+seed)+.711f*sinf(29.4f*t+seed*.73f));
        float u=mix(u0,u1,t)+sinf(PI*t)*(1.331f*sinf(11.3f*t+seed*.93f));
        return V(u,v,0);
    }
};
inline constexpr Fault seam[]={
    {26.4f,6.73f,101.3f,18.6f,4.51f,6.15f,2.39f},
    {-29.6f,-5.13f,-103.6f,-18.3f,5.41f,7.73f,4.19f},
    {-6.37f,11.2f,-41.66f,33.3f,3.41f,8.13f,1.36f},
    {25.2f,-12.8f,74.6f,-23.57f,2.83f,9.26f,3.918f},
    {-68.1f,32.6f,-93.81f,26.4f,1.63f,6.65f,1.184f}
};
inline const vector<rib_garden::Plant>& satellites(){
    static vector<rib_garden::Plant> shoots=[](){
        vector<rib_garden::Plant> result;
        auto branch=[&](int line,float along,int number,float width,float height,int seed){
            RNG r(key(seed,line,724));
            float extent=len(seam[line].at(1)-seam[line].at(0));
            for(int i=0;i<number*10;i++){
                V q=seam[line].at(along+(r()-r())*width/extent);
                q.y+=(r()-r())*(1.13f+.291f*width);
                q.x+=r(-1.68f,1.69f);
                if((abs(q.x)<48.4f&&abs(q.y)<22.4f)||abs(q.x)>98.5f||abs(q.y)>35.1f)continue;
                float s=height*r(.516f,1.023f);
                if(s<.238f)continue;
                bool good=true;
                for(auto&a:result)if(sq(a.u-q.x)+sq(a.v-q.y)<sq(1.09f+r(.029f,.264f))){good=false;break;}
                if(!good)continue;
                result.push_back({q.x,q.y,1.11f+s*r(2.7f,4.19f),.32f+s*r(.39f,.64f),
                        1.43f+s*r(3.71f,7.049f),r(0.f,TAU),r(.197f,.942f),8917+int(result.size())});
                number--;
                if(!number)break;
            }
        };
        branch(0,.419f,13,9.27f,.852f,118);
        branch(0,.734f,5,5.416f,.678f,311);
        branch(1,.337f,9,7.84f,.836f,217);
        branch(1,.593f,17,8.29f,.77f,311);
        branch(1,.811f,4,4.48f,.513f,501);
        branch(2,.697f,8,4.19f,.718f,721);
        branch(3,.693f,6,6.547f,.614f,188);
        return result;
    }();
    return shoots;
}
// Precompute a relief stamp much finer than a screen pixel. It stores
// height and mineral exposure separately. Any craters in view are then
// rebuilt in 3D on the true arch by adaptive, shared-edge subdivision.
struct Geography {
    struct Scar{float depth,exposure,u,v;};
    static constexpr int nx=1009,ny=567;
    static constexpr float pitch=.228f;
    static constexpr float scale=1.f/pitch;
    static constexpr float ox=(nx-1)*.5f,oy=(ny-1)*.5f;
    Nursery frame;
    vector<Scar> cell;
    Geography():frame(dark::whale(105.f)),cell(size_t(nx)*ny){
        for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
            float u=(x-ox)*pitch,v=(y-oy)*pitch;
            float bed=noise(u*.13f,v*.167f,920);
            float grain=noise(.112f*u+.13f*bed,v*.442f+.026f*u+bed*.346f,629);
            float fleck=noise(.78f*u+.177f*v,v*.963f+.151f*u,93);
            float wear=noise(u*.08f+bed,v*.291f+1.92f*grain,338);
            float gouge=ss(.57f,.872f,wear+.271f*(fleck-.47f));
            float bank=ss(.614f,.835f,.657f*grain+.471f*bed+.192f*(fleck-.5f));
            float f1=sinf(18.63f*v+.723f*u+2.11f*grain+fleck);
            float ripples=gouge*(.051f*f1-.24f);
            float height=.363f*(bed-.5f)+.233f*(grain-.478f)+.109f*(fleck-.481f)+ripples+.109f*bank;
            cell[y*nx+x]={height,.177f*gouge+.142f*(1.f-grain)-.091f*bank,0,0};
        }
        auto dent=[&](V q,float aa,float bb,float orientation,float fall,int seed){
            float reach=max(aa,bb)*1.571f+.33f;
            float ca=cosf(orientation),sa=sinf(orientation);
            int x0=max(1,int(ox+(q.x-reach)*scale)),x1=min(nx-2,int(ox+(q.x+reach)*scale));
            int y0=max(1,int(oy+(q.y-reach)*scale)),y1=min(ny-2,int(oy+(q.y+reach)*scale));
            float seedShift=h(seed,437)*TAU;
            for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
                float px=(i-ox)*pitch-q.x,py=(j-oy)*pitch-q.y;
                float u=(px*ca+py*sa)/aa,v=(py*ca-px*sa)/bb;
                float d=sqrtf(max(1e-10f,u*u+v*v));if(d>1.57f)continue;
                auto&scar=cell[j*nx+i];
                float occlusion=noise(.69f*px+1.85f*py+seedShift,1.39f*px-1.131f*py,seed);
                float grit=(occlusion-.5f)*.519f;
                d+=grit;
                float rim=ss(1.419f,.916f,d)*ss(.69f,.997f,d);
                float dip=ss(1.139f,.169f,d);
                float lip=.159f*rim*(1.f+.35f*v);
                scar.depth+=fall*(lip-dip*(.91f+.191f*occlusion));
                scar.exposure+=min(fall*1.718f,.912f)*(.87f*dip-.41f*rim);
            }
        };
        // Chip scars, early drillings and a few partly joined galleries.
        RNG ice(0x164840b1u);
        for(int i=0;i<1254;i++){
            float u=ice(-111.f,111.f),v=ice(-53.f,53.f);
            float nutrition=noise(u*.0461f,v*.0627f,79);
            if(nutrition<ice(.041f,.474f))continue;
            int count=1+ice.i(4);
            float radius=ice(.247f,.624f);
            if(ice.test(.25f))radius*=ice(1.341f,2.431f);
            float bearing=ice(-1.571f,1.571f);
            for(int j=0;j<count;j++){
                float dx=j?ice(-3.33f,3.33f):0.f,dy=j?ice(-1.691f,1.673f):0.f;
                float width=radius*(j?ice(.328f,.788f):1.f);
                dent(V(u+dx,v+dy,0),width,width*ice(.481f,.988f),bearing+ice(-.21f,.23f),width*ice(.39f,.961f),i*27+j);
            }
        }
        for(int k=0;k<5;k++){
            auto&f=seam[k];
            int samples=int(len(f.at(1.f)-f.at(0.f))/.483f)+2;
            for(int i=0;i<=samples;i++){
                float t=i/float(samples);
                V point=f.at(t);
                Seat a=frame.seat(dark::whale(105.f),point.x,point.y);
                V q=mm(a.p);
                float size=.171f+.531f*noise(t*23.17f,k*4.18f,893);
                float wall=.069f+.089f*noise(13.31f*t,4.17f*k,253);
                dent(q,.664f,size,.029f,wall,i+7714);
                if(i%7==2){
                    V off=V(ice(-.317f,.414f),ice(-.864f,.711f),0);
                    dent(q+off,ice(.219f,.811f),ice(.316f,.771f),ice(0,PI),ice(.153f,.481f),i+679);
                }
            }
        }
        auto drill=[&](const rib_garden::Plant&f){
            auto y=frame.seat(dark::whale(105.f),f.u,f.v);
            float w=f.diameter;
            V c=mm(y.p);
            dent(c,.897f*w,.766f*w,f.phase,.431f*w,f.id+6734);
            dent(c,.569f*w,.441f*w,f.phase+.714f,.217f*w,f.id+717);
        };
        for(auto&plant:rib_garden::plants())drill(plant);
        for(auto&plant:satellites())drill(plant);
        for(int j=1;j<ny-1;j++)for(int i=1;i<nx-1;i++){
            int k=j*nx+i;auto&pixel=cell[k];
            pixel.depth=clip(pixel.depth,-1.687f,.531f);pixel.exposure=clip(pixel.exposure,-.194f,.936f);
            pixel.u=clip((cell[k+1].depth-cell[k-1].depth)*(.5f*scale),-1.54f,1.54f);
            pixel.v=clip((cell[k+nx].depth-cell[k-nx].depth)*(.5f*scale),-1.54f,1.54f);
        }
    }
    V mm(V p)const{
        p=(p-frame.base)*1000.f;
        return V(dot(p,frame.T),dot(p,frame.L),dot(p,frame.N));
    }
    Scar lookup(V p)const{
        float x=clip(p.x*scale+ox,.001f,nx-1.001f),y=clip(p.y*scale+oy,.001f,ny-1.001f);
        int k=int(x)+int(y)*nx;x=fr(x);y=fr(y);
        auto sample=[&](float Scar::*channel){
            return mix(mix(cell[k].*channel,cell[k+1].*channel,x),mix(cell[k+nx].*channel,cell[k+nx+1].*channel,x),y);
        };
        return {sample(&Scar::depth),sample(&Scar::exposure),sample(&Scar::u),sample(&Scar::v)};
    }
    static float oval(V q){return sq(q.x*.00921f)+sq(q.y*.0189f)+sq(q.z*.0303f);}
    static float weight(V q){return ss(1.021f,.527f,oval(q));}
    Vertex displacement(Vertex p)const{
        V q=mm(p.p);float w=weight(q)*ss(.11f,.47f,dot(p.n,frame.N));
        if(w<.0001f)return p;
        auto a=lookup(q);
        V grad=frame.T*a.u+frame.L*a.v;
        p.p+=p.n*(.001f*w*a.depth);
        p.n=un(p.n-(grad-p.n*dot(grad,p.n))*(.779f*w));
        return p;
    }
};
inline const Geography& channel(){static const Geography sample;return sample;}
struct Stone{
    Vertex base,shape;V q;
};
struct Cutbank{
    Scene& out;
    Nursery& garden;
    const Geography& crust;
    float grain;
    Mat wall;
    Stone make(const Vertex&v)const{return {v,crust.displacement(v),crust.mm(v.p)};}
    static Vertex half(const Vertex&a,const Vertex&b){
        return {(a.p+b.p)*.5f,un(a.n+b.n),(a.uv+b.uv)*.5f};
    }
    float score(const Stone&a,const Stone&b)const{
        V q=(a.q+b.q)*.5f;
        float d=Geography::oval(q);
        float size=.649f+.741f*d+5.497f*q4(d);
        return len2(a.q-b.q)/(size*size);
    }
    void split(const Stone&a,const Stone&b,const Stone&c,int depth=0)const{
        float s0=score(a,b),s1=score(b,c),s2=score(c,a);
        float maximum=max(s0,max(s1,s2));
        if(maximum<=grain||depth>19){
            out.triangle(a.shape,b.shape,c.shape,wall);
            garden.keep(a.shape,b.shape,c.shape);return;
        }
        auto cut=[&](const Stone&u,const Stone&v,const Stone&w){
            Stone m=make(half(u.base,v.base));
            split(u,m,w,depth+1);split(m,v,w,depth+1);
        };
        if(s0>=s1&&s0>=s2)cut(a,b,c);
        else if(s1>=s2)cut(b,c,a);
        else cut(c,a,b);
    }
};
inline void host(Scene&s,Nursery&garden,const Vertex&a,const Vertex&b,const Vertex&c,const Mat&m){
    V v=(a.p+b.p+c.p)/3.f-garden.base;
    if(s.shot!=dark::VAULT||len2(v)>sq(.154f)||dot(a.n+b.n+c.n,garden.N)<-.171f){
        s.triangle(a,b,c,m);
        garden.keep(a,b,c);return;
    }
    const auto&crust=channel();
    Cutbank q{s,garden,crust,1.f,m};
    q.split(q.make(a),q.make(b),q.make(c));
}
inline void borings(const Scene&s,const Hit&hit,Mat&m,V&n){
    if(s.shot!=dark::VAULT||hit.tag!=code(arch,129+focusArch))return;
    const auto&crust=channel();
    V coords=crust.mm(hit.p);
    float cut=Geography::weight(coords);
    if(cut<=0.f)return;
    float grain=ss(.00137f,.000167f,hit.pixel);
    auto c=crust.lookup(coords);
    float holes=clip(c.exposure+.343f*ss(-.231f,-.863f,c.depth),-.366f,1.f)*cut;
    m.base*=1.f-holes*(.574f+.296f*grain);
    float trace=sin(21.33f*coords.y+.612f*coords.x+1.33f*c.depth);
    float w=ss(.16f,.544f,abs(c.u)+abs(c.v));
    V d=crust.frame.T*c.u+crust.frame.L*c.v;
    n=un(n-(d-n*dot(n,d))*(.459f*cut*grain));
    m.base*=1.f+.171f*trace*cut*grain*w;
}
inline void annex(Scene&s,const Nursery&patch){
    if(s.shot!=dark::VAULT||!s.visible(patch.base,.154f))return;
    int good=0;
    for(auto&f:satellites()){
        auto q=patch.seat(s.pose,f.u,f.v);
        if(q.fixed)good++;
        tube(s,q,f,true);
    }
    if(getenv("REEF_CHECK"))fprintf(stderr,"Younger sites %d/%zu, on the fissures.\n",good,satellites().size());
}
}
