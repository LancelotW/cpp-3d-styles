#pragma once
#include "reef/reef.h"
namespace dark {
// Finish the two surveyed faces of each scapula together. The long
// margin has a rounded section, with a thin lip, a small fan of
// supporting flutes and weathered corners. Keep the cup and socket.
struct Blade:Scene{
    Scene& stage;
    int side;
    static constexpr int N=16,M=25;
    V samples[2][N+1][M+1]{};
    V axis;
    int count=0;
    explicit Blade(Scene& s,int sign):Scene(s.cam,s.s,s.shot,s.t),stage(s),side(sign){
        pose=s.pose;loss=pose.loss;
        V base=reef::arm(pose,0,.338f,side)-X*.061f;
        V rear=base+V(-.442f,.171f,side*.788f);
        rear.y=reef::soil(rear)+(side>0?.037f:.054f);
        V chord=un(rear-base-V(.017f,.074f,-.037f*side));
        axis=un(cross(X+Z*(.21f*side),chord));
        if(axis.y<0)axis=-axis;
    }
    void triangle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&m)override{
        if(m.tag==reef::code(reef::plate,5801+side)){
            auto record=[&](const Vertex& v){
                int i=std::clamp(int(.5f+N*v.uv.x),0,N);
                int j=std::clamp(int(.5f+.5f*M*(v.uv.y+1)),0,M);
                samples[dot(v.n,axis)>0.f][i][j]=v.p;
            };
            record(a);record(b);record(c);count++;
        }else if(m.tag!=reef::code(reef::collar,5801+side))
            stage.triangle(a,b,c,m);
    }
    static inline V spline(V a,V b,V c,V d,float u){
        float v=1-u;return mix(b,c,u*u*(3-2*u))+(c-a)*(.5f*u*v*v)-(d-b)*(.5f*u*u*v);
    }
    V grid(int face,float u,float v)const{
        float t=sat(u)*N,k=.5f*(clip(v,-1,1)+1)*M;
        int x=min(int(t),N-1),y=min(int(k),M-1);t-=x;k-=y;
        auto ring=[&](int j){
            const V* q=samples[face][j];
            return spline(q[max(0,y-1)],q[y],q[y+1],q[min(y+2,M)],k);
        };
        return spline(ring(max(0,x-1)),ring(x),ring(x+1),ring(min(x+2,N)),t);
    }
    struct Sample {V p,uv;};
    Sample form(float u,float v,float crest,float face)const{
        // crest = 0 on either broad face, 1 on the outside arris.
        float inner=1-crest;
        float t=mix(.016f*inner,1-.022f*inner,u);
        float d=v*(1-.033f*inner);
        float q=ss(.684f,.995f,abs(d))*ss(.707f,1.f,t);
        t-=q*(.033f+.014f*side*d);
        d*=1-.076f*q-.047f*ss(.264f,.0f,t)*sq(d);
        float ridge=(.005f*sinf(10.1f*d+side)+.0033f*sinf(17.4f*d-3.4f*t+side)+
                     .0028f*sinf(39.77f*d-2.31f*t+side));
        float scallop=ss(.784f,1.f,u);
        t-=scallop*(.0076f+ridge);
        d*=1+ss(.741f,.99f,abs(v))*(.009f*sinf(28.32f*u-3.44f*v)+.006f*sinf(57.7f*u+v*2.3f)-.011f);
        V f=grid(1,t,d),b=grid(0,t,d);
        V n=un(f-b),centre=.5f*(f+b);
        float r=.5f*len(f-b);
        float variation=.57f*fb(14.1f*t,23.2f*d,612+side)+.43f*noise(t*41.7f,d*48.71f,618);
        float fan=ss(.069f,.54f,t)*ss(1.f,.694f,t);
        float strut=q4(cosf(9.04f*d+.511f*t+.215f*sinf(6.73f*t+side)));
        float corrugation=.014f*strut+.018f*d*d+.0073f*sinf(9.6f*d+1.41f*t);
        float bulge=fan*(corrugation-.004f)+scallop*(ridge+.0025f);
        float grain=(variation-.48f)*.0118f*ss(.074f,.48f,t);
        float support=.937f-.188f*ss(.272f,.912f,t)+.167f*(variation-.5f);
        float rolled=r*support+.0037f*strut*fan;
        return {centre+n*(bulge+grain+face*rolled),V(t,d*(.182f+t*.372f),.04f*face)};
    }
    void finish(){
        if(!count)return;
        constexpr int H=27,W=39,P=2*(W+H),S=7;
        constexpr int gridSize=(W+1)*(H+1),total=gridSize*2+P*(S-1);
        std::vector<Vertex> mesh;mesh.reserve(total);
        auto emit=[&](Sample q){mesh.push_back({q.p,0,q.uv});};
        float close=1e3f;
        for(int k=0;k<2;k++)for(int j=0;j<=H;j++)for(int i=0;i<=W;i++){
            float u=j/float(H),v=2.f*i/W-1;
            Sample q=form(u,v,0,k?1.f:-1.f);emit(q);
            if(j>=H-1&&!k)close=min(close,q.p.y-reef::soil(q.p));
        }
        std::array<int,P> circle;
        int size=0;
        for(int i=0;i<W;i++)circle[size++]=i;
        for(int j=0;j<H;j++)circle[size++]=W+j*(W+1);
        for(int i=W;i>0;i--)circle[size++]=i+H*(W+1);
        for(int j=H;j>0;j--)circle[size++]=j*(W+1);
        for(int k=1;k<S;k++){
            float a=PI*k/S;
            for(int corner:circle){
                float u=float(corner/(W+1))/H,v=2.f*(corner%(W+1))/W-1;
                emit(form(u,v,sinf(a),-cosf(a)));
            }
        }
        for(auto& v:mesh)v.p.y+=clip(-.0052f-close,-.021f,.014f)*ss(.138f,.884f,v.uv.x);
        // One joined normal field across the two faces and the rolled
        // section. Opposite windings orient the two sides of the plate.
        std::vector<std::array<int,3>> triangles;
        triangles.reserve(2*total);
        auto facet=[&](int i,int j,int k){
            V n=un(cross(mesh[j].p-mesh[i].p,mesh[k].p-mesh[i].p));
            mesh[i].n+=n;mesh[j].n+=n;mesh[k].n+=n;
            triangles.push_back({i,j,k});
        };
        auto quad=[&](int a,int b,int c,int d){facet(a,b,c);facet(a,c,d);};
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            int a=i+j*(W+1),b=a+gridSize;
            quad(a,a+W+1,a+W+2,a+1);
            quad(b,b+1,b+W+2,b+W+1);
        }
        auto rim=[&](int k,int j){
            int q=j%P;
            return k==0?circle[q]:k==S?circle[q]+gridSize:2*gridSize+(k-1)*P+q;
        };
        for(int k=0;k<S;k++)for(int j=0;j<P;j++)
            quad(rim(k,j),rim(k,j+1),rim(k+1,j+1),rim(k+1,j));
        V face=mesh[gridSize+gridSize/2].n;
        bool invert=dot(face,axis)<0;
        for(auto&v:mesh)v.n=un(invert?-v.n:v.n);
        Mat m=reef::bone(5801+side,reef::plate,.958f);
        for(auto id:triangles){
            if(invert)std::swap(id[1],id[2]);
            stage.triangle(mesh[id[0]],mesh[id[1]],mesh[id[2]],m);
        }
    }
};
inline void blade(Scene& s,int side){
    Blade source(s,side);reef::scapula(source,side);source.finish();
}
}
