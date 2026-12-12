// Blocking and mechanical checks, from the same camera and stamp as a print.
// No frame rendering or external assets.
#include "continuity.h"
using namespace solaire;
using namespace tessera;
namespace {
struct Rectangle{
    float left=1e8f,top=1e8f,right=-1e8f,bottom=-1e8f,ground=1e8f;
    void add(const Lens& l,V p){
        V q=l.screen(l.view(p));
        left=min(left,q.x);right=max(right,q.x);top=min(top,q.y);bottom=max(bottom,q.y);
        ground=min(ground,p.y);
    }
    void report()const{
        printf(" %5.0f %5.0f %5.0f %5.0f",left,top,right,bottom);
    }
};
Rectangle boxOf(const Lens& l,const Scene& s){
    Rectangle r;
    for(auto&f:s.faces){r.add(l,f.a);r.add(l,f.b);r.add(l,f.c);}
    return r;
}
float endpointDistance(V a,V b,V p){V d=b-a;return length(p-a-d*sat(dot(p-a,d)/max(1.e-17f,dot(d,d))));}
}
int main(){
    bool success=true;
    constexpr int width=1998,height=1080;
    float gap=0,closest=1,inside=1e4f,clearance=1e5f;
    int entrance=-1,seat=-1;
    Scene s;
    puts("PLACE. Frame, carriage extension (mm), cusp movement / position in frame, filament offset (mm)");
    for(int i=0;i<96;i++){
        float t=78+i/24.f;
        auto a=blocking("place",t);
        Lens l(width,height,a.cam);
        auto m=machine(t);
        V tip=tooth(t),q=l.screen(l.view(tip));
        if((i>=19&&i<=43)||(i>=77&&i<=82)){
            // Measure from the actual leaf point to the closest side of
            // the swept bristle tube, not to the centre of the pickup.
            float dist=1;
            s.faces.clear();s.contacts.clear();polisher(s,t);
            for(auto&f:s.faces){
                if(f.m.texture!=BRUSH||f.a.x<-.001f+m.x+.384f||f.a.y>.053f)continue;
                if(abs(f.a.z-m.z)>.065f)continue;
                dist=min({dist,endpointDistance(f.a,f.b,tip),endpointDistance(f.b,f.c,tip),endpointDistance(f.c,f.a,tip)});
            }
            if((i>=20&&i<=42)||(i>=78&&i<=81)){
                gap=max(gap,dist);
                closest=min(closest,dist);
            }
            printf("%3d  %6.2f %7.1f %7.1f %6.3f\n",i,m.reach*180,q.x,q.y,1000*dist);
        }
    }
    puts("CRANE. Frame, polisher boundaries at camera gate, floor ornament boundaries");
    int full=-1;
    for(int i=0;i<168;i++){
        float t=82+i/24.f;
        auto a=blocking("carpet",t);
        Lens l(width,height,a.cam);
        auto m=machine(t);
        if(m.z<=1.45)success=false;
        Rectangle box;
        for(float u:{-3.30f,3.30f})for(float v:{-1.266f,1.266f})box.add(l,floorAt(u,v));
        for(float u:{-2.82f,2.82f})for(float v:{-1.55f,1.55f})box.add(l,floorAt(u,v));
        if(full<0&&box.left>=0&&box.right<width&&box.top>=0&&box.bottom<height)full=i;
        s.faces.clear();s.contacts.clear();polisher(s,t);
        Rectangle actor=boxOf(l,s);
        float edge=min(min(actor.left,actor.top),min(width-actor.right,height-actor.bottom));
        if(i>=24)inside=min(inside,edge);
        for(auto&f:s.faces)if(f.a.y<.045f)
             clearance=min(clearance,-fringe-redSize*1.26f-f.a.x);
        if(!(i%8)||i==124||i==135||i==155||i==167){
            printf("%3d   ",i);actor.report();printf("   ");if(i<64)printf(" partial");else box.report();puts("");
        }
    }
    puts("INSPECTION. Frame, projected silhouette of the falling maple, low point (mm), signal");
    for(int i=0;i<120;i++){
        float t=89+i/24.f;
        auto a=blocking("inspection",t);
        Lens l(width,height,a.cam);
        auto q=descent(t);
        s.faces.clear();s.contacts.clear();
        october::Blade b(s,q.p,lastSize,q.yaw,q.pitch,q.roll,q.curl,0xe5080d,741,3,0,.00016f);
        b.draw();seatStem(b,0,t);
        Rectangle actor=boxOf(l,s);
        if(entrance<0&&actor.bottom>=0)entrance=i;
        if(seat<0&&actor.ground<.001f)seat=i;
        if((i%6==0)||(i>=9&&i<=14)||(i>=79&&i<=89)||(i>=99&&i<=102)){
            printf("%3d   ",i);actor.report();printf("  %6.2f  %.2f\n",actor.ground*1000,a.light);
        }
        if(i>=36&&i<100&&a.light<.95f)success=false;
        if((i<36||i>=100)&&a.light>.05f)success=false;
    }
    printf("Tip to filament %.3f to %.3f mm. First full area f%d. Machine safety %.1f px, outer row clearance %.1f mm.\n",
        1000*closest,1000*gap,full,inside,clearance*1000);
    printf("First falling maple point in gate at f%d, first floor contact at f%d.\n",entrance,seat);
    success&=inside>=8&&gap<.0034f&&clearance>0&&entrance==11&&seat==84&&full>=110&&full<=124;
    return success?0:1;
}
