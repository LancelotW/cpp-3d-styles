// Optional geometric rehearsal of the actual puppet at all camera positions.
// No images are generated, and none of these tests affect the performance.
#define main concertMain
#define HOLD_ORCHESTRA
#include "../main.cpp"
#undef main
#include <bit>
#include <cstdio>
#include <vector>
namespace rigtest {
using namespace maestro;
constexpr int lengths[]={144,96,96,144,96,96,144,72};
struct Range{
    float lo=999999,hi=-999999,a=0,b=0;
    void get(float x,float t){
        if(x<lo){lo=x;a=t;}
        if(x>hi){hi=x;b=t;}
    }
    void print(const char* label)const{
        if(lo<=hi)printf("%-25s %9.5f @%6.3f  ..  %9.5f @%6.3f\n",label,lo,a,hi,b);
    }
};
inline float angle(V a,V b){return acosf(clamp(dot(unit(a),unit(b)),-1,1))/deg;}
inline uint64_t fingerprint(){
    uint64_t state=14695981039346656037ULL;
    auto add=[&](float value){state^=std::bit_cast<uint32_t>(value);state*=1099511628211ULL;};
    for(const auto& face:stage::mesh){
        for(V v:{face.a,face.b,face.c,face.na,face.nb,face.nc,face.base,face.mat.rgb}){
            add(v.x);add(v.y);add(v.z);
        }
        add(face.factor);add(face.mat.kind);
    }
    return state;
}
inline V project(V v){
    auto& c=stage::cam;
    V d=v-c.o;
    float z=dot(d,c.d),j=c.lens/z/c.ss;
    return V(dot(c.r,d)*j+900,540-dot(c.u,d)*j,z);
}
inline float eyeClearance(const Frame& f,V eye) {
    auto& c=stage::cam;
    V h=project(f.rhand),k=project(f.tip),a=project(eye);
    V axis=k-h;axis.z=0;
    V v=a-h;v.z=0;
    float u=clamp(dot(v,axis)/max(dot(axis,axis),.0001f));
    if(lerp(h.z,k.z,u)>a.z)return 1e5f;
    // Check the whole shaft and allow an extra two eye widths at the fist.
    float extra=max(0.f,(.12f-u)/.12f)*2.3f;
    return len(v-axis*u)/(c.lens/c.ss*.027f/a.z)-extra;
}
int run(){
    stage::mesh.reserve(215000);
    stage::layer=stage::STAR;
    int count=0,seen=0,changes=0,bad=0,poor=0,shift=0,overlaps=0;
    int behind=0,mismatches=0,loose=0;
    uint64_t triangles=0;
    struct Case{int shot,frame;uint64_t hash;};
    std::vector<Case> checks;
    Range detailCount[4],exactStick,exactArms,exactHand,pages,faces,pole,collar,palms;
    Range rarm,larm,rfore,lfore,turn,tilt,roll,whack,arc,tip,lstep,rstep,crane,sole,present,overlap,lift;
    Range cornea,boots,hold,normal;
    for(int shot=0;shot<8;shot++) {
        Frame last;int detail=-1;
        V pbr,pbl;
        for(int frame=0;frame<lengths[shot];frame++){
            auto& camera=stage::cam;
            camera.set(stage::Shot(shot),1800,1080,lengths[shot],frame);
            float t=camera.t;
            Maker model(t);auto& f=model.f;count++;
            if(detail>=0&&detail!=model.lod){printf("Resolution %d -> %d at cut %.4f\n",detail,model.lod,t);++changes;}
            detail=model.lod;
            V a=f.jointR,b=f.elbowR,c=f.rhand,d=f.jointL,e=f.elbowL,h=f.lhand;
            Palm pa(f,1),pb(f,-1);
            rarm.get(len(a-b),t);larm.get(len(d-e),t);rfore.get(len(pa.wrist-b),t);lfore.get(len(pb.wrist-e),t);
            crane.get(len(f.tip-c),t);overlap.get(len(c-h),t);
            auto height=[](const Axis& boot,int s){return boot.p.y+support(boot,s);};
            sole.get(min(height(f.footR,1),height(f.footL,-1)),t);
            if(f.show>.999f)present.get(angle(f.baton,balcony-c),t);
            if((shot==3||shot==4)&&f.show>.999f)lift.get((project(h).y-project(f.tip).y)/1080.f,t);
            V pupil=project(f.eye);
            if(dot(f.head.z,unit(camera.o-f.eye))>.14f&&pupil.x>0&&pupil.x<1800&&pupil.y>0&&pupil.y<1080){
                float r=eyeClearance(f,f.head(.0536f+.0132f*f.look,0,.110f));
                float l=eyeClearance(f,f.head(-.057f+.0132f*f.look,0,.108f));
                if(min(r,l)<1e4f)cornea.get(min(r,l),t);
                if(r<1||l<1)overlaps++;
            }else behind++;
            V table(0,1.026f,.57f),spine=unit(V(0,.61f,1)),top=cross(spine,X);
            auto desk=[&](V p,float r,Range& m){
                p-=table;
                float x=abs(p.x),y=dot(p,top),z=dot(p,spine);
                if(x<.391f+r&&abs(z)<.239f+r)m.get(y-r-.068f,t);
            };
            if(!frame||t!=last.t){
                seen++;
                auto& mesh=stage::mesh;
                mesh.clear();model.trousers();
                size_t legEnd=mesh.size();
                model.coat();size_t armStart=mesh.size();
                model.arm(1);size_t rightEnd=mesh.size();
                model.arm(-1);size_t wandStart=mesh.size();
                model.wand();size_t wandEnd=mesh.size();
                model.visage();model.mane();
                triangles+=mesh.size();
                detailCount[detail].get(float(mesh.size()),t);
                float floor=1e3f,grip=1e3f;
                for(size_t i=0;i<mesh.size();i++){
                    const auto& skin=mesh[i];
                    bool wood=skin.mat.kind==SKIN||skin.mat.kind==PAINT||skin.mat.kind==WOOD;
                    auto finite=[](V a){return std::isfinite(a.x+a.y+a.z);};
                    if(!finite(skin.a)||!finite(skin.b)||!finite(skin.c)||!finite(skin.na)||!finite(skin.nb)||
                       !finite(skin.nc)||!finite(skin.base)||!finite(skin.mat.rgb)||!std::isfinite(skin.factor))bad++;
                    for(V n:{skin.na,skin.na+skin.nb,skin.na+skin.nc}){
                        float q=dot(n,n);
                        if(q<.80f||q>1.2f)poor++;
                        normal.get(q,t);
                    }
                    if(i<legEnd)floor=min({floor,skin.a.y,skin.b.y,skin.c.y});
                    if(i<armStart||i>=wandEnd)continue;
                    for(V p:{skin.a,skin.b,skin.c}){
                        desk(p,.002f,i>=wandStart?exactStick:wood?exactHand:exactArms);
                        if(i<rightEnd&&wood){
                            V delta=p-c;
                            float u=clamp(dot(f.baton,delta),-.034f,.030f);
                            grip=min(grip,len(delta-f.baton*u));
                        }
                    }
                }
                boots.get(floor,t);hold.get(grip,t);
                if(grip>.008f)loose++;
                if(frame==0||frame==lengths[shot]/2)checks.push_back({shot,frame,fingerprint()});
            }
            for(int i=0;i<=48;i++){
                float u=float(i)/48;
                V cane=mix(c,f.tip,u);
                desk(cane,.006f,pages);
                V where=f.head.rel(cane);
                V bounds={where.x/.156f,where.y/.198f,(where.z-.012f)/.147f};
                faces.get(len(bounds),t);palms.get(len(h-cane),t);
                for(int j:{-1,1}){
                    V pos(j*.666f,clamp(cane.y,0,.575f),-.341f);
                    pole.get(len(pos-cane),t);
                }
                if(cane.y<.61f)for(int k=0;k<=32;k++){
                    V rail=bez({-.665f,.539f,-.34f},{-.555f,.547f,-.824f},{.555f,.547f,-.824f},{.665f,.539f,-.34f},k/32.f);
                    collar.get(len(cane-rail),t);
                }
            }
            if(frame>0&&last.t!=t){
                float dt=t-last.t;
                turn.get(angle(last.head.z,f.head.z),t);tilt.get(angle(pbr,pa.inner),t);
                roll.get(angle(pbl,pb.inner),t);whack.get(angle(last.baton,f.baton),t);
                tip.get(len(f.tip-last.tip)/dt,t);arc.get(len(f.rhand-last.rhand)/dt,t);
                lstep.get(len(f.footL.p-last.footL.p)/dt,t);rstep.get(len(f.footR.p-last.footR.p)/dt,t);
                auto slide=[&](const Axis& a,const Axis& b,int side){
                    if(height(a,side)<.00001f&&height(b,side)<.00001f&&
                       (abs(a.p.x-b.p.x)+abs(a.p.z-b.p.z))>.00002f)shift++;
                };
                slide(f.footR,last.footR,1);slide(f.footL,last.footL,-1);
            }
            for(auto& p:{a,b,c,d,e,h,f.eye,f.chin,f.tip,pa.wrist,pb.wrist})
                if(!std::isfinite(p.x+p.y+p.z))bad++;
            pbr=pa.inner;pbl=pb.inner;last=f;
        }
    }
    for(auto i=checks.rbegin();i!=checks.rend();i++){
        stage::cam.set(stage::Shot(i->shot),1800,1080,lengths[i->shot],i->frame);
        stage::mesh.clear();maestro::draw(stage::cam.t);
        if(fingerprint()!=i->hash)mismatches++;
    }
    printf("%d exposures, %d poses, %llu triangles, %d resolution changes\n",count,seen,(unsigned long long)triangles,changes);
    printf("%d invalid coordinates, %d short normals, %d sliding supports, %d loose grips\n",bad,poor,shift,loose);
    printf("%d projected eye crossings in %d face-on exposures. %d mismatches in %zu reverse-order geometry hashes.\n",overlaps,count-behind,mismatches,checks.size());
    detailCount[1].print("Wide triangles");detailCount[2].print("Medium triangles");detailCount[3].print("Close triangles");
    normal.print("Normal length squared");boots.print("Lowest vertex");hold.print("Grip to stock axis");
    exactStick.print("Baton to score");exactHand.print("Hand to score");exactArms.print("Sleeve to score");
    pages.print("Shaft to score bound");faces.print("Stick to head in radii");pole.print("Stick to post");collar.print("Stick to rail");palms.print("Stick to other hand");
    rarm.print("Right upper arm");larm.print("Left upper arm");rfore.print("Right forearm");lfore.print("Left forearm");
    turn.print("Head step degrees");tilt.print("Right palm step");roll.print("Left palm step");whack.print("Baton step degrees");
    tip.print("Tip speed m/s");arc.print("Grip speed m/s");crane.print("Shaft length");overlap.print("Hands apart");
    lstep.print("Left step m/s");rstep.print("Right step m/s");sole.print("Support height");present.print("Balcony error degrees");
    lift.print("Palm below tip / frame");cornea.print("Eye clearance / radius");
    return (bad||poor||shift||loose||overlaps||mismatches||changes!=3||count!=888||seen!=492||
            boots.lo<-.0005f||boots.hi>.0005f||exactHand.lo<0||exactArms.lo<0||pages.lo<0||present.hi>.05f||lift.lo<.10f)?1:0;
}
}
int main(){return rigtest::run();}
