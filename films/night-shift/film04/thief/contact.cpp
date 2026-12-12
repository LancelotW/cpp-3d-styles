#include "hood.h"
using namespace thief;
static float annular(V v,const ShellPose&cap,int&band){
    V p=cap.to(v)/cap.D;
    float a=atan2f(p.y,p.x);if(a<0)a+=TAU;
    float rad=sqrtf(sq(p.x)+sq(p.y));
    float d=-p.z;
    auto box=[](float p,float q){return sqrtf(sq(max(0.f,p))+sq(max(0.f,q)))+min(0.f,max(p,q));};
    auto field=[&](float x,float y,float lo,float hi,int i){
        V r=shellwork::capPoint(a,{x,clip(d,lo,hi),0},i);
        V z=shellwork::capPoint(a,{y,clip(d,lo,hi),0},i);
        float off=-r.z-clip(d,lo,hi);
        return box(max(len(flat(V(r.x,0,r.y)))-rad,rad-len(flat(V(z.x,0,z.y)))),max(lo+off-d,d-hi-off))*cap.D;
    };
    float a0=field(.463f,.499f,.002f,.056f,4);
    if((a>1.36f&&a<1.577f)||(a>4.714f&&a<4.856f))a0=1e5f;
    float a1=field(.464f,.496f,.067f,.362f,0);
    float a2=field(0,.469f,.354f,.395f,1);
    float v0=min(a0,min(a1,a2));band=v0==a0?0:v0==a1?1:2;return v0;
}
static float partDistance(const Strike&b,V p){
    float best=1e4f;
    for(int j:{0,1}){
        V q=b.jaw[j].local(p);
        float x=clip(q.x-(j?.04f:0),-.03f,4.1f);
        Form k=section(x);
        float y=(q.y-k.g)*(j?-1.f:1.f);
        float d=j?k.l:k.h;
        float z=fabs(q.z);
        float w=k.w*(j?.936f:1.f);
        float hull=sqrtf(y*y+z*z);
        float A=(hull>.00001f&&d>1e-5f)?hull*(1.f-1.f/sqrtf(max(.00001f,sq(max(0.f,y)/d)+sq(z/w)))):hull;
        float ax=max(0.f,max(-q.x-.027f,q.x-4.16f));
        float delta=max(A,-y);
        best=min(best,ax>0?sqrtf(ax*ax+sq(max(0.f,delta))):delta);
    }return best;
}
int main(){
    printf("hit on seal angle %.5f radians\n",biteAngle());
    for(int id:{0,9})for(int k=id?82:144;k<(id?172:165);k++){
        Shot shot(id,k);float s=shot.seconds;auto b=block(s);auto cam=Take(shot).lens(2016,864,b);
        auto check=[&](bool ok,const char*what) {
            if(ok)return;
            fprintf(stderr,"FAILED %s frame %d, %s\n",coast::takes[id].name,k,what);
            std::exit(3);
        };
        Strike bird(s);const auto&cap=b.shells[0];
        auto&sh=b.shells[id?1:0];
        float upper=1e4f,lower=1e4f;
        float ul=1e4f,ll=1e4f;
        float rim[2]={0,0};int zone[2]={};
        for(int j=0;j<2;j++){
            auto& q=bird.jaw[j];float best=1e4;
            for(int i=0;i<=154;i++){
                float x=-.029f+i*.0036f;
                for(int a=0;a<54;a++){
                    V p=q.at(horn(x,a*TAU/54,j));int idx=0;
                    float d=annular(p,cap,idx);
                    if(d<best){best=d;zone[j]=idx;rim[j]=cap.to(p).z;}
                    float&y=j?ll:ul;
                    y=min(y,p.y-ground(p.x,p.z));
                }
            }
            (j?lower:upper)=best;
        }
        float bottom=0,top=1e5f,jaw=1e5f,floor=1e5f,left=1e5f,right=0,capFloor=1e5f,capBottom=-1e5f;
        if(id){
            for(auto& e:shellwork::footprint(1)){
                V p=sh.at(e*sh.D);V t=cam.project(p);
                bottom=max(bottom,t.y/cam.h);top=min(top,t.y/cam.h);
                left=min(left,t.x/cam.w);right=max(right,t.x/cam.w);
                floor=min(floor,p.y-ground(p.x,p.z));jaw=min(jaw,partDistance(bird,p));
            }
            for(int i=0;i<112;i++)for(float r:{0.f,.451f,.478f}){
                float a=i*TAU/112;
                V p=cap.at(shellwork::capPoint(a,{r,r>.47f?.381f:.395f,0})*cap.D);
                capFloor=min(capFloor,p.y-ground(p.x,p.z));capBottom=max(capBottom,cam.project(p).y/cam.h);
            }
            if(k>=114&&k<=148)check(jaw>0.f,"bill through new shell");
            if(k>=115&&k<=116)check(jaw<.10f,"missed close pass");
            if(k==116)check(abs(upper)<.012f&&lower>.018f,"first touch");
            if(k==119)check(min(upper,lower)>.16f,"no daylight on recoil");
            if(k>=125&&k<=148){
                check(max(abs(upper),abs(lower))<.012f&&!zone[0]&&!zone[1],"lost seal");
                check(bottom<.925f&&top>.05f,"hero leaves frame");
            }
            if(k==147)check(capBottom>0,"early exit");
            if(k==148)check(capBottom<0,"late exit");
            printf("%d %.3f shell L%.3f R%.3f Y%.3f:%.3f foot%+.3f cap%+.3f bottom%.3f beak%+.3f hand%+.3f#%d@%.3f %+.3f#%d@%.3f\n",
                   k,s,left,right,top,bottom,floor,capFloor,capBottom,jaw,upper,zone[0],rim[0],lower,zone[1],rim[1]);
        }else{
            Stage g(cam,s);hermit(g,b.crabs[0]);V nearest;
            for(auto& t:g.faces)for(auto v:{t.a.p,t.b.p,t.c.p}){
                float d=partDistance(bird,v);if(d<jaw){jaw=d;nearest=v;}
            }
            V p=cam.project(nearest);float skin=jaw;jaw=1e5f;
            for(int i=0;i<214;i++)for(int j=0;j<57;j++){
                float a=TAU*i/214,d=.393f*j/56;
                V p=cap.at(shellwork::capPoint(a,{.492f,d,.9f},d<.06f?4:0)*cap.D);
                jaw=min(jaw,partDistance(bird,p));
            }
            check(skin>0.f&&jaw>0.f,"bill catches hermit or cap");
            if(k==151){
                check(skin<.39f&&jaw<.43f,"miss too wide");
                check(ul<0.f&&ll<0.f,"tips missed sand");
            }
            printf("%d %.3f animal %.3f at %.0f,%.0f cap %.3f tip to sand %.3f %.3f\n",k,s,skin,p.x,p.y,jaw,ul,ll);
        }
    }
    puts("Sampled miss, sand contact, cap touch, recoil, pinch and lift passed.");
}
