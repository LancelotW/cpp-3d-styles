#include "night.h"
#include "optics2.h"
#include "drift.h"
#include "shutter.h"
void airscrews(Frame&out,const Action&act,const Camera&cam){
    V eye=act.ship.to(cam.p);
    for(float d:{-1.f,1.f}){
        V hub(d*3.118f,3.008f,3.101f);
        V p=cam.project(act.ship.at(hub));
        if(p.z<.03f)continue;
        float view=abs(un(eye-hub).z);
        int disk=3+int(1.66f*cam.F/max(.3f,p.z-1.36f));
        int lo=max(0,int(p.x)-disk),hi=min(cam.w-1,int(p.x)+disk);
        int top=max(0,int(p.y)-disk),bottom=min(cam.h-1,int(p.y)+disk);
        float spin=act.s*(172.94f+.573f*d)+d*.91f;
        bool stopping=act.take==ANSWER;
        float turns=stopping?Rescue::idleTurns(act.s,int(d)):Rescue::rollTurns(act.s,int(d));
        float speed=stopping?Rescue::idleRPS(act.s,int(d)):Rescue::rollRPS(act.s,int(d));
        for(int y=top;y<=bottom;y++)for(int x=lo;x<=hi;x++){
            V v=cam.ray(x+.5f,y+.5f);
            float t=(hub.z-eye.z)/dot(v,act.ship.f);
            if(t<.12f||(out.z(x,y)>0&&t>out.z(x,y)+.024f))continue;
            V w=eye-hub+V(dot(v,act.ship.r),dot(v,act.ship.u),dot(v,act.ship.f))*t;
            float r=sqrtf(w.x*w.x+w.y*w.y);
            if(r<.171f||r>1.397f)continue;
            if(act.take==LAND||act.take==ANSWER){
                float tip=ss(1.26f,1.274f,r)*ss(1.395f,1.376f,r);
                exposeBlade(out.color(x,y),out.coverage(x,y),w,r,tip,turns,speed,p.z/cam.F);
                continue;
            }
            float a=atan2f(w.y,w.x)+spin;
            float near=ss(.267f,.064f,act.rev);
            float blade=ss(.68f-.63f*act.rev,1.063f,cosf(3*a-.51f*r));
            float width=clip(.162f/(r+.23f),.07f,.48f);
            float tip=ss(1.277f,1.287f,r)*ss(1.395f,1.376f,r);
            float fine=bell(r,1.389f,.009f);
            float op=(.43f+.79f*blade)*width+(.024f+.136f*blade)*tip;
            op=mix(op,(.014f+.492f*blade)*(.764f+.228f*tip),near*.81f);
            float g=ss(-.69f,1.f,(w.y+w.x*.33f)/r);
            V col=mix(rgb(24,28,33),rgb(92,121,154),g*.81f);
            col+=V(.82f,.84f,.81f)*((.057f+.29f*g)*tip+.127f*fine);
            col+=V(.83f,.834f,.83f)*(.43f*ss(.76f,1.f,w.y/r)+.038f);
            V&dst=out.color(x,y);
            float alpha=op*ss(1.403f,1.361f,r)*ss(.155f,.23f,r);
            dst=mix(dst,col,alpha);out.coverage(x,y)=mix(out.coverage(x,y),1.f,alpha);
        }
    }
}
void expose(Frame&out,Stage&g,const Camera&cam,LightRig&rig,const Action&act,int sample,int layer){
    int w=cam.w,h=cam.h;
    NightAir night{act,cam};
    float fac=1.f/(sample*sample);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V c=0;float zmin=1e8f,alpha=0;
        int a0=x*sample,b0=y*sample;
        bool alone=g.image(a0,b0).id==g.image(a0+sample-1,b0+sample-1).id&&g.image(a0,b0).id==g.image(a0,b0+sample-1).id&&g.image(a0,b0).id==g.image(a0+sample-1,b0).id;
        if(layer&&alone&&!g.image(a0,b0).id)continue;
        int limit=alone?1:sample;
        V ray0=cam.ray(x+.5f,y+.5f),dir=un(ray0);
        V aerial=0;bool hasBG=false;
        for(int j=0;j<limit;j++)for(int i=0;i<limit;i++){
            int a=a0+i,b=b0+j;
            auto hit=g.image(a,b);
            V ray=alone?ray0:g.cam.ray(a+.5f,b+.5f);
            if(alone&&sample>1&&hit.id){
                auto last=g.image(a0+sample-1,b0+sample-1);
                hit.iz=.5f*(hit.iz+last.iz);hit.u=.5f*(hit.u+last.u);hit.v=.5f*(hit.v+last.v);
            }
            float z=hit.id?1.f/hit.iz:1e7f;
            V p=cam.p+ray*z,col;
            if(!hit.id||p.y<waterY){
                if(layer)continue;
                if(!hasBG){
                    if(ray0.y<-.0001f){
                        float t=(waterY-cam.p.y)/ray0.y;
                        aerial=night.openWater(dir,cam.p+ray0*t,t);zmin=min(zmin,t);
                    }else aerial=night.sky(dir);
                    hasBG=true;
                }
                col=aerial;
            }else{
                bool air=layer==1;
                auto&surf=g.surfaces[hit.id];
                if(air)col=rig.plane(surf,p,-dir,hit.u*z,hit.v*z,z);
                else col=rig.outside(surf,p,-dir,hit.u*z,hit.v*z,z);
                if(!air&&surf.m.k!=GROUND&&surf.m.k!=CARLAMP&&surf.m.k!=LIGHT){
                    if(surf.m.k==CARPAINT||surf.m.k==CARGLASS||surf.m.k==DIESEL||surf.m.k==HAN)col*=V(.18f,.216f,.293f);
                    else col=night.ridge(col,p,z,dir,surf.m.k);
                }else if(air&&z>55)col=mix(col,rgb(14,22,37),ss(55,396,z)*.683f);
                else if(!air&&surf.m.k==GROUND&&z>71)col=mix(col,rgb(12,18,30),ss(75,1184,z)*.78f);
                zmin=min(zmin,z);
            }
            c+=col;alpha+=1;
        }
        out.z(x,y)=zmin>1.e7f?0:zmin;out.color(x,y)=c*(alone?1.f:fac);out.coverage(x,y)=alpha*(alone?1.f:fac);
    }
    g.image.reset();
    drawSpots(out,g,cam);
}
inline void render(Take take,int w,int h,int f,int n,Crags&world){
    Timer time;
    int sample=2;if(auto x=getenv("FLIGHTSAMPLES"))sample=std::clamp(atoi(x),1,3);
    Action act(take,f,n);Camera cam=act.camera(w,h);
    Stage g(cam.scaled(sample),act.t,act.s);
    LightRig rig(act,g);Exposure lens(act,cam,n);
    world.paint(g);time.mark("crags");
    Settlement set{g,act};
    set.fishing();
    if(take==LAND||take==ANSWER){set.runway();vehicles(g,act,-1);}
    time.mark("village");
    Frame out(w,h);
    expose(out,g,cam,rig,act,sample,0);time.mark("shade");
    vector<Surface>().swap(g.surfaces);
    lens.background(out);time.mark("shutter");
    tyreShadows(out,act,cam);
    Haze haze{out,cam,act};
    {
        Stage air(cam.scaled(sample),act.t,act.s);Twin(air,act).build();
        Frame hero(w,h);expose(hero,air,cam,rig,act,sample,1);
        airscrews(hero,act,cam);
        if(take==CIRCLE)haze.ridgeCloud(hero);
        lens.over(out,hero,1);
    }
    time.mark("plane");
    haze.snow();
    if(take==LAND||take==ANSWER){
        Stage vans(cam.scaled(sample),act.t,act.s);vehicles(vans,act,1);
        Frame drive(w,h);expose(drive,vans,cam,rig,act,sample,2);
        lens.over(out,drive,2);
    }
    time.mark("optics");
    NightAir{act,cam}.scatter(out);
    glow(out.color,.816f);
    writeFrame(out.color);
    time.mark("log");if(getenv("SKYTIME"))fprintf(stderr,"\n");
}
int main(int argc,char**argv){
    if(argc!=7){fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    string shot=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<8||h<4||n<1||first<0||count<0||first+count>n)return 2;
    Take take;
    if(shot=="horizon")take=HORIZON;
    else if(shot=="abort")take=ABORT;
    else if(shot=="circle")take=CIRCLE;
    else if(shot=="land")take=LAND;
    else if(shot=="answer")take=ANSWER;
    else return 2;
    Timer time;
    Crags world;time.mark("topography");
    for(int j=0;j<count;j++)render(take,w,h,first+j,n,world);
    return 0;
}
