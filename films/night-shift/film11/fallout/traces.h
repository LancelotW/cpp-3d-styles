#pragma once
#include "extinction.h"
namespace pompeii { namespace fallout {
struct Trails {
    const Suspended& cloud;
    const Negative& negative;
    const Beat& cue;
    Lens eye,opening,closing;
    Image&view;
    V shift,delta;
    float aperture,focus,scale,end;
    static constexpr float duration=.00229f;
    static Lens moving(const Beat&cue,int w,int h,float dt){
        Beat q=cues(BLAST,cue.t+dt);
        Lens c(q.cam,w,h);
        c.eye=q.desk.local(c.eye);
        c.side=q.desk.localDir(c.side);c.up=q.desk.localDir(c.up);
        c.forward=q.desk.localDir(c.forward);
        return c;
    }
    Trails(const Negative&film,const Lens&c,Image&img):cloud(film.air),negative(film),
      cue(cloud.cue),eye(c),opening(moving(cue,c.w,c.h,-.5f*duration)),
      closing(moving(cue,c.w,c.h,.5f*duration)),view(img){
        aperture=c.f*cue.cam.aperture*.56f;
        focus=1.f/cue.cam.focus;
        end=1-smooth(82.81f,83.325f,cloud.t);
        scale=smooth(81.251f,81.457f,cloud.t)*end;
        eye.eye=cue.desk.local(c.eye);
        eye.side=cue.desk.localDir(c.side);eye.up=cue.desk.localDir(c.up);
        eye.forward=cue.desk.localDir(c.forward);
    }
    static float sample(unsigned k){return float(hash(k)>>8)*(1.f/16777216);}
#include "pebble.h"
    void glint(const Packet&grain,V position,V velocity,float r,float density,unsigned key){
        V p=eye.view(position);
        if(p.z<4.31f)return;
        V v=eye.project(p);
        float radius=r*v.z*eye.f;
        float flare=min(.064f*view.w,aperture*abs(v.z-focus));
        float width=sqrtf(sq(radius)+sq(flare)+.308f);
        if(v.x< -width-1||v.x>view.w+width||v.y< -width-1||v.y>view.h+width)return;
        if(width>.082f*eye.w)return;
        float clarity=negative.clear(v,p.z);
        float amount=clarity*density*scale*smooth(4.31f,8.99f,p.z);
        if(amount<.0023f)return;
        V open=opening.view(position-velocity*(duration*.5f));
        V close=closing.view(position+velocity*(duration*.5f));
        if(open.z<2||close.z<2)return;
        V travel=closing.project(close)-opening.project(open);
        float len=sqrtf(sq(travel.x)+sq(travel.y)+.00013f);
        float extent=min(1.f,min(.126f*eye.w,29.f*width)/len);
        travel*=extent;len*=extent;
        float inv=1.f/(len*len);
        float hard=sq(radius/width);
        float opacity=amount*hard*min(1.f,1.754f*width/len);
        if(opacity<.00113f)return;
        // Most of the supply is basaltic and unlit. Broken plaster and
        // fast, turning mineral faces catch low gold kicks from the wick.
        bool stone=grain.type==SPLINTER||grain.type==PUMICE;
        float u=sample(key+1),a=sample(key+2),d=sample(key+3);
        float mixrock=stone?u*.934f:.041f+.914f*u;
        float tone=mixrock>.839f?.272f+.553f*a:mixrock<.491f?.008f+.047f*a:.078f+.113f*a;
        float roll=d*6.28318f+grain.life*((a-.437f)*.797f);
        float ca=cosf(roll),sa=sinf(roll);
        float face=.244f+.716f*sq(.769f*ca-.397f*sa)+.224f*u;
        V colour=V(.97,.86,.68)*(.237f+1.08f*face);
        if(u<.47f)colour=V(.624f,.641f,.634f)*(.56f+.72f*face);
        auto local=cloud.sample(Suspended::at(position));
        float coeff=1/max(local.k,.00001f);
        float overhead=local.k>.00001f?(local.r+.48f*local.b)*coeff:.021f;
        float flame=0.f;
        if(cue.fire>0){
            V d=position-cloud.source;
            float front=1.f/(1+dot(d,d)*.00381f);
            flame=(local.k>.00001f?local.w*coeff:front*.13f)*(.33f+1.35f*face);
        }
        V incident=V(.991,.992,1.016)*(overhead*6.717f+.061f*cloud.exposure+.013f);
        incident+=V(1,.476,.148)*(flame*6.414f);
        V radiance=incident*colour*tone;
        if(stone&&radius>1.95f){
            float silhouette=shape(grain,position,v,radius,amount,flare,len,extent,incident);
            if(silhouette>=.999f)return;
            opacity*=1-silhouette;
            amount*=1-silhouette;
        }
        // Project the angular outline onto each row of the swept hull,
        // then integrate its travel across that row. Short thumps retain
        // real dark shoulders where one flake turns in front of another.
        float f=1.f/width;
        float narrow=1.f/lerp(1.f,stone?.461f+.553f*d:.691f+.278f*u,hard);
        float rim=width*1.367f+.613f;
        float dy=.5f*abs(travel.y)+rim;
        int y0=max(0,int(v.y-dy)),y1=min(view.h-1,int(v.y+dy));
        float angular=smooth(.791f,2.996f,radius)*hard;
        float frac=1.437f*width/len;
        for(int y=y0;y<=y1;y++){
            float py=y-v.y;
            float a0=-.5f,a1=.5f;
            if(abs(travel.y)>.01f){
                float a=py/travel.y,b=rim/abs(travel.y);
                a0=max(a0,a-b);a1=min(a1,a+b);
                if(a0>a1)continue;
            }
            float l=a0*travel.x,h=a1*travel.x;
            int x0=max(0,int(v.x+min(l,h)-rim)),x1=min(view.w-1,int(v.x+max(l,h)+rim));
            for(int x=x0;x<=x1;x++){
                int k=y*view.w+x;
                if(view.z[k]>v.z*1.008f)continue;
                float px=x-v.x;
                float mid=(px*travel.x+py*travel.y)*inv;
                float q=std::clamp(mid,-.5f,.5f);
                float X=(px-travel.x*q)*f,Y=(py-travel.y*q)*f;
                if(X*X+Y*Y>1.94f)continue;
                float dx=X*ca+Y*sa,dz=(Y*ca-X*sa)*narrow;
                float veil=smooth(1.287f,.172f,dx*dx+dz*dz);
                float cov=opacity*veil*(1-.297f*sq(2*q)),shine=1.f;
                if(angular>.09f){
                    float q0=max(-.5f,mid-frac),q1=min(.5f,mid+frac);
                    if(q0>=q1)continue;
                    float lit=0.f,light=0.f;
                    for(int sample=0;sample<5;sample++){
                        float t=lerp(q0,q1,(sample+.5f)*.2f);
                        float xx=(px-travel.x*t)*f,yy=(py-travel.y*t)*f;
                        float u=xx*ca+yy*sa,w=(yy*ca-xx*sa)*narrow;
                        float chip=max({u-.216f*w,-.667f*u-.693f*w,.673f*u+.846f*w,-.841f*u+.463f*w,1.023f*w,-1.087f*w});
                        float mask=lerp(u*u+w*w,max(.684f*(u*u+w*w),chip*1.14f),angular);
                        float facet=1+angular*((u-.37f*w+.21f*a>.11f?.341f:-.219f)-.197f*yy);
                        float alpha=smooth(1.164f,.588f,mask)*(1.212f-2.54f*t*t);
                        lit+=alpha;light+=alpha*facet;
                    }
                    cov=min(.989f,amount*hard*.2f*(q1-q0)*lit);
                    shine=light/max(lit,.001f);
                }
                view.l[k]=mix(view.l[k],radiance*shine,cov);
            }
        }
    }
    void expose(){
        if(scale<=.001f)return;
        // The active packet array is in launch order, so incoming ejecta
        // tend to lie farther away. Sort into a shallow set of depth bins.
        auto&f=cloud.current.flying;
        constexpr int count=64;
        std::array<vector<int>,count> bins;
        for(int i=0;i<int(f.size());i++){
            auto&g=f[i];
            V v=eye.view(g.p);
            if(v.z<3.9f||abs(v.x)>.783f*v.z||abs(v.y)>.471f*v.z)continue;
            int j=std::clamp(int(v.z*.4999f),0,count-1);
            bins[j].push_back(i);
        }
        for(int bin=count-1;bin>=0;bin--)for(int i:bins[bin]){
            const auto&g=f[i];
            bool stone=g.type==PUMICE||g.type==SPLINTER;
            float size=g.type==SPLINTER?1.073f:stone?.753f:g.type==SALT?1.24f:1.061f;
            if(g.type==SPLINTER&&((g.key&15u)==0))size*=1.52f;
            float power=stone?.854f:g.type==DRIFT?.414f:.93f;
            glint(g,g.p,g.v,g.r*size,power,g.key);
        }
    }
};
} }
