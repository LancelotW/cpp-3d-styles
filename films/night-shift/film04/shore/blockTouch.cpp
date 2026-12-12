#include "block.h"
#include "spiralBody.h"
#include "spiralBlue.h"
#include "hermit.h"
// Offline contact diagnostic. Trace real limb edges against the dense,
// unchanged nacre and polymer meshes, including the tunnel in the prize.
namespace touch {
inline V lower(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V upper(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline float get(V p,int c){return c==0?p.x:c==1?p.y:p.z;}
struct Box{
    V lo=1.e7f,hi=-1.e7f;
    void add(V a){lo=lower(lo,a);hi=upper(hi,a);}
    bool meets(const Box&b)const{
        return lo.x<=b.hi.x&&hi.x>=b.lo.x&&lo.y<=b.hi.y&&hi.y>=b.lo.y&&lo.z<=b.hi.z&&hi.z>=b.lo.z;
    }
};
struct Tri:Box{
    V a,b,c;
    Tri(V a,V b,V c):a(a),b(b),c(c){add(a);add(b);add(c);}
    float cent(int axis)const{return get(lo,axis)+get(hi,axis);}
    bool test(V q,V w,V&at)const{
        V d=w-q,u=b-a,v=c-a,p=cross(d,v);
        float det=dot(p,u);if(abs(det)<1.e-16f)return false;
        V s=q-a;float k=dot(s,p)/det;if(k<0||k>1)return false;
        V t=cross(s,u);float l=dot(d,t)/det;if(l<0||l+k>1)return false;
        float z=dot(v,t)/det;if(z<0||z>1)return false;
        at=q+d*z;return true;
    }
    bool edges(const Tri&o,V&at)const{return test(o.a,o.b,at)||test(o.b,o.c,at)||test(o.c,o.a,at);}
};
struct Part:Box{int l=0,r=0,i=0,n=0;};
struct Tree{
    vector<Tri> shell;
    vector<Part> nodes;
    int build(int i,int n){
        int k=int(nodes.size());nodes.emplace_back();
        Part part;for(int j=i;j<i+n;j++){part.add(shell[j].lo);part.add(shell[j].hi);}
        if(n<9){part.i=i;part.n=n;nodes[k]=part;return k;}
        V d=part.hi-part.lo;int axis=d.x>d.y?(d.x>d.z?0:2):(d.y>d.z?1:2);
        auto begin=shell.begin()+i;
        std::nth_element(begin,begin+n/2,begin+n,[=](const Tri&a,const Tri&b){return a.cent(axis)<b.cent(axis);});
        part.l=build(i,n/2);part.r=build(i+n/2,n-n/2);nodes[k]=part;return k;
    }
    void ensure(int id,int level=2){
        if(!nodes.empty())return;
        Stage stage(Camera(224,96,{0,.6f,-2},{0,0,0},1.1f));
        ShellPose s;s.id=id;s.D=s.scale=1;
        shellwork::Mount mount(s);
        if(!id)shellwork::cap(stage,mount,1,0);
        else shellwork::gastropod(stage,mount,id,level,M(1,SHELL),M(1,NACRE));
        for(const auto&f:stage.faces)shell.emplace_back(s.to(f.a.p),s.to(f.b.p),s.to(f.c.p));
        build(0,int(shell.size()));
    }
    bool crosses(const Tri&t,V&at,int k=0)const{
        const Part&p=nodes[k];if(!p.meets(t))return false;
        if(p.n){for(int j=p.i;j<p.i+p.n;j++){
            auto&q=shell[j];if(q.meets(t)&&(q.edges(t,at)||t.edges(q,at)))return true;
        }return false;}
        return crosses(t,at,p.l)||crosses(t,at,p.r);
    }
};
struct Measure:Box{
    int count=0;
    void hit(V p){add(p);++count;}
    float span()const{return count?len(hi-lo):0;}
};
int examine(int id,float t){
    static Tree tree[6];
    auto b=block(t);auto&c=b.crabs[id];
    if(!c.visible)return 0;
    Stage g(Camera(574,246,c.p+V(.4f,.834f,-2.76f)*c.D,c.p+.234f*c.D*Y,1.112f),t);
    coenobita::Animal actor(g,c);
    vector<int>ends;vector<string>part;
    auto done=[&](string label){ends.push_back(g.faces.size());part.push_back(label);};
    actor.trunk();done("abd");
    for(int side:{-1,1}){
        auto sym=side<0?"s":"B";string pre=sym;
        actor.walkLeg(side,1);done(pre+"hind");
        actor.walkLeg(side,0);done(pre+"fore");
        actor.chela(side);done(pre+"paw");
        actor.ocular(side);done(pre+"eye");
        actor.antenna(side);done(pre+"ant");
    }
    actor.eat();done("mouth");
    int total=0;
    for(auto&s:b.shells)if(s.visible){
        if(s.id==c.home&&!getenv("SELF"))continue;
        if(len(c.p+Y*.25f*c.D-shellCenter(s))>c.D*.74f+s.D*.784f)continue;
        int j=s.id;
        tree[j].ensure(j);
        V x=s.r()/s.D,y=s.u()/s.D,z=s.f()/s.D,o=s.p;
        auto to=[&](V p)->V{p-=o;return {dot(x,p),dot(y,p),dot(z,p)};};
        bool any=false;
        for(int k=0,f0=0;k<ends.size();k++){
            Measure m;
            for(;f0<ends[k];f0++){
                auto&f=g.faces[f0];
                if(f.m.k==HAIR)continue;
                Tri tri(to(f.a.p),to(f.b.p),to(f.c.p));
                V at;
                if(tree[j].crosses(tri,at))m.hit(at);
            }
            if(m.count>0){
                total+=m.count;
                if(!any)printf("%6.3f C%d/S%d%s",t,id,j,j==c.home?"* ":"  ");
                any=true;
                printf(" %s %d/%.3f",part[k].c_str(),m.count,m.span()*s.D/c.D);
            }
        }
        if(any)printf("\n");
    }
    return total;
}
}
#ifndef BLOCK_TOUCH_LIBRARY
int main(int n,char**v){
    if(n<3)return 1;
    int id=atoi(v[1]);
    for(int k=2;k<n;k++){
        float lo,hi,step;
        if(sscanf(v[k],"%f:%f:%f",&lo,&hi,&step)==3){
            for(int j=0;lo+j*step<=hi+.0001f;++j)touch::examine(id,lo+j*step);
        }else touch::examine(id,atof(v[k]));
    }
}
#endif
