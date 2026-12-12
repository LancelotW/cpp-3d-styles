#include "reef.h"
#include "../camera.h"
#include "garden.h"
namespace audit {
struct Tri{V a,b,c,p;float r;int id;};
struct Gate:dark::Scene{
    using dark::Scene::Scene;
    vector<Tri>triangles;
    size_t roots=0,samples=0;
    size_t invalid=0,degenerate=0;
    void triangle(const dark::Vertex&a,const dark::Vertex&b,const dark::Vertex&c,const dark::Mat&m)override{
        for(auto&p:{a,b,c})if(!(len2(p.p)<1000&&len2(p.n)>.44f&&len2(p.n)<1.73f&&len2(p.uv)<1e8f))invalid++;
        V n=cross(b.p-a.p,c.p-a.p);
        if(!(len2(n)>5e-22f)){degenerate++;return;}
        V p=(a.p+b.p+c.p)/3.f;
        float r=sqrtf(max(len2(p-a.p),max(len2(p-b.p),len2(p-c.p))));
        triangles.push_back({a.p,b.p,c.p,p,r,m.tag});
    }
};
inline float pointSegment(V p,V a,V b){
    V d=b-a;return len2(a+d*sat(dot(d,p-a)/max(1e-18f,len2(d)))-p);
}
inline float nearest(V p,const Tri&t){
    V ab=t.b-t.a,bc=t.c-t.b,ca=t.a-t.c;
    V n=cross(ab,bc);
    float a=dot(cross(ab,p-t.a),n);
    float b=dot(cross(bc,p-t.b),n);
    float c=dot(cross(ca,p-t.c),n);
    if(a>=0&&b>=0&&c>=0)return sq(dot(p-t.a,n))/max(1.e-24f,len2(n));
    return min(pointSegment(p,t.a,t.b),min(pointSegment(p,t.b,t.c),pointSegment(p,t.c,t.a)));
}
int check(int id){
    float seconds=dark::starts[id];
    auto gate=Gate(Camera(1824,1200,V(.13f,3.45f,-9.41f),V(0,1,0),.475f),seconds+3.f,id,.3f);
    reef::build(gate);
    int n=dark::lengths[id];
    int closest=0,collisions=0;float minimum=1.f,at=0.f;
    V position=0,contact=0;
    auto&mesh=gate.triangles;
    printf("%s mesh %zu faces, %zu invalid corners, %zu sub-nanometre or collapsed faces.\n",dark::shots[id],mesh.size(),gate.invalid,gate.degenerate);
    int steps=(n-1)*4;
    // Exact broad phase by swept intervals, followed by distance to the
    // closest point on each candidate triangle. Every sampled camera is
    // included in its interval's sphere. The 24-sample block is 1/4 s.
    constexpr int samples=24;
    constexpr float limit=.25f;
    vector<V> path(steps+1);
    for(int j=0;j<=steps;j++)path[j]=dark::dive(id,1824,1200,float(j)/steps).c.p;
    vector<int> bin;
    bin.reserve(60000);
    auto refill=[&](int start){
        int end=min(steps,start+samples-1);
        V p=path[(start+end)/2];
        float r=0;
        for(int j=start;j<=end;j++)r=max(r,len2(path[j]-p));
        r=sqrtf(r)+limit+.000001f;
        bin.clear();
        for(int i=0;i<int(mesh.size());i++){
            auto&t=mesh[i];
            if(len2(t.p-p)<=sq(t.r+r))bin.push_back(i);
        }
    };
    for(int j=0;j<=steps;j++){
        if(j%samples==0)refill(j);
        V eye=path[j];
        float z=limit;int which=0;V location=0;
        for(int index:bin){
            auto&t=mesh[index];
            if(len2(t.p-eye)>sq(t.r+z))continue;
            float d=nearest(eye,t);
            if(d<z*z){z=sqrtf(d);which=t.id;location=t.p;}
        }
        if(j%96==0||j==steps){
            printf(" %7.3f  lens (%+.3f,%+.3f,%+.3f), clearance %s%.1f mm\n",seconds+j/96.f,eye.x,eye.y,eye.z,z==limit?">":"",z*1000);
        }
        if(z<minimum){minimum=z;position=eye;contact=location;closest=which;at=j/96.f+seconds;}
        if(z<.010f)collisions++;
    }
    printf("%d eye samples at 96 Hz, %.1f mm minimum at %.4f s, %d under 10 mm.\n",steps+1,minimum*1000,at,collisions);
    printf(" lens (%+.4f,%+.4f,%+.4f) nearest tissue %d key %d centre (%+.4f,%+.4f,%+.4f).\n",position.x,position.y,position.z,reef::kind(closest),reef::seedOf(closest),contact.x,contact.y,contact.z);fflush(stdout);
    return gate.invalid||collisions;
}
}
int main(){
    using namespace audit;
    printf("Macro hosts %zu, secondary %zu. Shell sites %zu.\n",rib_garden::plants().size(),reef::satellites().size(),reef::town().list.size());
    int r=check(dark::VAULT);int t=check(dark::PARISH);
    return r||t;
}
