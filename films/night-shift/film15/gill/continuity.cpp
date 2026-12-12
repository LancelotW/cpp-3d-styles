// Optional camera and kinematic checks. This program never makes pixels.
#include "decapod.h"
#include "framing.h"
#include <set>

using namespace gill;
namespace {
int errors=0;
void expect(bool good,const char* message){
    if(!good&&errors++<8)std::fprintf(stderr,"%s\n",message);
}

// Sample the same emitted mesh as the camera, independent of visibility.
struct Contact {
    struct Dummy {V f=unit(Y-Z);void put(V,float,V,float){}} lamp;
    const Calcite& bone;
    bool measure=false;
    float shell=100.f,fan=100.f,drift=0;
    V start;
    int index=0;
    float lengths[64]{};
    explicit Contact(const Calcite& b):bone(b){}
    void inspect(V p,float r,uint32_t id){
        Skin k=Skin(id&255);
        if(k!=CHITIN&&k!=TELSON&&k!=EYE&&k!=GLASS)return;
        float y=p.y-bone.height(p.x,p.z)-r;
        if(k==TELSON)fan=min(fan,y);else shell=min(shell,y);
    }
    void cord(V a,float ra,V b,float rb,uint32_t id,float u,float v,bool){
        if(measure){
            if((id&255)!=LEG)return;
            if(u==0)start=a;
            if(v==1){
                float before=lengths[index],now=length(b-start);
                if(before>0)drift=max(drift,fabsf(now-before));else lengths[index]=now;
                ++index;
            }
        }else{inspect(a,ra,id);inspect(b,rb,id);}
    }
    void point(V p,float r,uint32_t id,bool){inspect(p,r,id);}
    void oval(V p,V a,V b,V c,uint32_t id,int,int,bool){
        inspect(p,sqrtf(sq(a.y)+sq(b.y)+sq(c.y)),id);
    }
    Vertex vertex(V p,V n,float u,float v){return {p,n,u,v};}
    void quad(Vertex a,Vertex,Vertex c,Vertex,uint32_t id){inspect(a.p,0,id);inspect(c.p,0,id);}
};
void actor(const Calcite& rock){
    Contact probe(rock);
    int minimum=6;
    float slip=0;
    V grip[6];
    for(int k=27*8;k<216*8;k++){
        float s=(k*.125f+.5f)/24.f;
        Scuttle a(s,rock);
        Shrimp<Contact> shrimp(probe,a);
        if(k%8==0){
            probe.measure=false;
            shrimp.build();
        }
        probe.index=0;
        probe.measure=true;
        for(int side:{-1,1}){
            shrimp.walkingLegs(side);shrimp.chelae(side);
        }
        expect(probe.index==56,"A split limb escaped the rigid segment check");
        int support=0;
        for(int side:{-1,1})for(int i=0;i<3;i++){
            V p=a.foot(i,side);
            float gap=p.y-rock.height(p.x,p.z);
            if(gap<.032f)++support;
            int j=2*i+(side>0);
            if(k==105*8)grip[j]=p;
            if(k>105*8&&s<6.37f)slip=max(slip,length(grip[j]-p));
        }
        if(s<6.37f||s>7.56f)minimum=min(minimum,support);
    }
    std::printf("Minimum planted feet %d, toe slip during meal %.7f mm, segment variation %.7f mm\n"
                "Minimum carapace and fan clearance %.3f and %.3f mm\n",minimum,slip,probe.drift,probe.shell,probe.fan);
    expect(minimum>=2&&slip<.0001f,"A planted foot lost its purchase");
    expect(probe.drift<.0001f,"Check limb reach");
    expect(probe.shell>0&&probe.fan>0,"Hard shell intersects the floor");
}
}
int main(){
    Calcite rock;
    std::set<int> ids;
    for(const auto& p:landscape()){
        Organism o(p,rock,110.f);
        expect(ids.insert(p.id).second,"Duplicate animal ID");
        expect(fabsf(p.v)<Calcite::xAt(Calcite::W-2)&&fabsf(p.u)<Calcite::zAt(Calcite::H-2)
               &&fabsf(p.v-.0025f*p.u*p.u+.029f*p.u)<55.86f,"Bore beyond the bone mesh");
        expect(o.root.x==p.v&&o.root.z==p.u&&o.root.y<rock.height(p.v,p.u),"Detached trunk");
    }
    std::printf("%zu mapped animals, %zu palps\n",ids.size(),4*ids.size());
    expect(ids.size()==275,"Check the colony map");
    V mark=rock.floor(named(223).v,named(223).u);
    expect(tide(mark,126)>0.f&&fabsf(tide(mark,127.03f))<.01f&&tide(mark,128)<0.f,"Current reversal shifted");
    for(Shot s:{BLOOM,BREATHE,DRIFT}){
        int n=s==BLOOM?240:s==BREATHE?288:216;
        float low=1000,high=0,focus=0,rate=0,clearance=1000;
        for(int frame=0;frame<n;frame++){
            Take q(1824,1200,frame,n,s);
            Camera c=photograph(q,rock);
            expect(std::isfinite(c.focus)&&c.focus>c.nearZ&&std::isfinite(c.field)&&c.field>0,"Invalid macro focus");
            for(const auto& p:landscape()){
                V foot=rock.floor(p.v,p.u);
                float lower=length(c.eye-foot)-p.crown-p.stem-2.65f;
                if(lower>c.stop)continue;
                Organism worm(p,rock,q.s);
                auto probe=[&](V at,float radius){clearance=min(clearance,length(c.eye-at)-radius-c.stop);};
                for(int j=0;j<=20;j++)probe(worm.axis(j/20.f),worm.width(j/20.f));
                for(int j=0;j<4;++j){
                    Palp branch(worm,j);
                    for(int i=0;i<=26;++i)probe(branch.at(i/26.f),branch.radius(i/26.f));
                    for(int i=0;i<branch.count();++i)for(int side:{-1,1}){
                        auto leaflet=branch.leaf(side,i);
                        if(length(c.eye-leaflet.b)>1.9f+c.stop)continue;
                        for(int l=1;l<=9;l++)probe(leaflet.at(l/9.f),leaflet.thick(l/9.f));
                    }
                }
            }
            if(frame>0)rate=max(rate,fabsf(1.f-c.focus/focus));
            low=min(low,c.field);high=max(high,c.field);focus=c.focus;
            if(s==DRIFT&&frame>=58){
                Scuttle a(q.s-132.f,rock);
                V p=c.project(a.eye(1));
                expect(p.x>0&&p.x<q.w&&p.y>0&&p.y<q.h,"The near eye left frame after entry");
            }
        }
        expect(clearance>0,"Lens passed through a crown");
        std::printf("%3d poses, field %.3f to %.3f mm, largest focus change %.3f%%\n",n,low,high,100*rate);
    }
    actor(rock);
    return errors?1:0;
}
