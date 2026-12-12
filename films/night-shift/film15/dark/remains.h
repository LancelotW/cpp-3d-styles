#pragma once
#include "abyss.h"
namespace dark::bottom {
// The shaded sediment carries an imprint of where the soft tissues were,
// well beyond the living rim of the exposed bone. Bake thick and thin
// fractions from actual stations of the settled animal, including the
// whole width of each flipper. Coordinates are in the common survey.
struct Imprint {
    static constexpr int W=704,H=496;
    static constexpr float unit=38.f;
    Pic flux;
    Imprint():flux(W,H){
        auto layer=[&](V p,float r,V amount){
            float x=.5f*W+p.x*unit,z=.5f*H+p.z*unit,R=r*unit;
            float inv=1.f/sq(R);
            int x0=max(0,int(x-R)),x1=min(W-1,int(x+R)+1);
            int z0=max(0,int(z-R)),z1=min(H-1,int(z+R)+1);
            for(int j=z0;j<=z1;j++){
                float m=1.f-sq(j-z)*inv;
                for(int i=x0;i<=x1;i++){
                    float h=max(0.f,m-sq(i-x)*inv);
                    flux(i,j)+=amount*sq(h);
                }
            }
        };
        auto p=whale(82.6f);
        for(int i=0;i<=168;i++){
            float x=mix(-6.98f,6.31f,i/168.f);
            V centre=p.spine(x);
            float width=cetus::profile(x).width;
            float mass=(.53f+.54f*width)*(.817f+.382f*noise(.75f*x,0,871));
            float spread=.64f+1.756f*width;
            layer(centre,spread,V(.096f*mass/spread,.0f,.0f));
            for(int side:{-1,1}){
                V q=centre+Z*(.811f*width*side);
                float z=.474f+.411f*width;
                layer(q,z,V(.011f,.147f*mass/z,.0f));
                q+=horizon(.87f+1.106f*x)*(.47f+.193f*width);
                layer(q,z*.26f,V(.02f,.063f,.11f)*(.36f+.81f*::h(i,side,661)));
            }
        }
        for(int side:{-1,1}){
            for(int i=0;i<58;i++){
                float u=i/57.f;
                V centre=p.fin(side,u,.48f);
                float r=.83f+.413f*ss(.99f,.17f,u);
                float w=.852f+.322f*noise(u*8.273f,side,784);
                layer(centre,r*1.38f,V(.117f*w/r,.0f,.0f));
                for(float f:{.062f,.792f}){
                    V q=p.fin(side,u,f);float h=.331f+.149f*w;
                    layer(q,h,V(.016f,.129f*w,.124f*::h(i,side,96)));
                }
            }
            for(int i=0;i<29;i++){
                V q=p.fluke(side,(i+.51f)/29.f,.42f);
                layer(q,.761f,V(.093f,.044f,.0f));
            }
        }
        // Trap meandering tide lines around small changes in slope and
        // break the concentration into silty pockets and cleaner hollows.
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            V& q=flux(i,j);
            if(q.x+q.y<.002f)continue;
            float x=(i-.5f*W)/unit,z=(j-.5f*H)/unit;
            float a=fb(2.36f*x+.76f*z,2.181f*z,930);
            float b=fb(-1.132f*x+1.491f*z,-1.812f*z,468);
            q.x*=.574f+.864f*a;
            q.y*=.396f+1.181f*b;
            float jolt=fb(x*7.33f,z*8.14f-x*3.357f,61);
            q.z=.408f*min(.781f,q.z)+.564f*(a-.477f)+.625f*(b-.512f)+.277f*(jolt-.493f);
        }
    }
    inline V at(float x,float z)const{
        float u=x*unit+W*.5f,v=z*unit+H*.5f;
        if(u<0||v<0||u>=W-1||v>=H-1)return 0;
        return flux.sample(u,v);
    }
};
// Material that came to rest outside the body's footprint. Alternating
// currents carry small packets of the original deposit away from both
// edges of the flippers and the old flank. Outside a heavy accumulation,
// the sediment is variously exposed, darkened or fringed with pale growth.
struct Transport {
    static constexpr int W=Imprint::W,H=Imprint::H;
    Pic chart;
    static constexpr float scale=Imprint::unit;
    Transport():chart(W,H){
        auto settle=[&](V c,float radius,V dose){
            float x=c.x*scale+W*.5f,z=c.z*scale+H*.5f,r=radius*scale;
            float inv=1.f/(r*r);
            int x0=max(0,int(x-r)),z0=max(0,int(z-r)),x1=min(W-1,int(x+r)+1),z1=min(H-1,int(z+r)+1);
            for(int j=z0;j<=z1;j++)for(int i=x0;i<=x1;i++){
                float unit=max(0.f,1.f-(sq(i-x)+sq(j-z))*inv);
                chart(i,j)+=dose*sq(unit);
            }
        };
        auto p=whale(82.6f);
        for(int i=0;i<1300;i++){
            RNG r(mixhash(key(i,285515)));
            int side=r.test(.5f)?-1:+1;
            bool wing=r.test(.38f);
            V c,n;
            if(wing){
                float u=r(.072f,1.f),a=r.test(.493f)?1.f:0.f;
                c=p.fin(side,u,a);
                n=c-p.fin(side,u,.476f);
                n=un(V(n.x,0,n.z));
            }else{
                float u=r(-6.91f,6.64f);
                c=p.spine(u)+Z*(side*cetus::profile(u).width*.913f);
                n=Z*float(side);
            }
            float issued=r(.058f,1.141f),age=r(.12f,1.f);
            float drift=r.test(.62f)?1.f:-1.f;
            V current=un(V(drift,0,-.31f*drift+r(-.273f,.273f)));
            float strength=r(.277f,.783f);
            c+=n*(issued+.093f*r(-1,1))+current*(.48f*age*sq(r()));
            V dir=un(n*.57f+current);
            float size=r(.059f,.172f),curl=r(-.127f,.127f);
            int steps=r.i(15)+5;
            float q=r();
            V material=q<.43f?V(.32f,.11f,0):q>.73f?V(.0f,.036f,.453f):V(.142f,.517f,.0f);
            if(r.test(.114f))size*=1.78f;
            for(int j=0;j<steps;j++){
                float t=(j+.51f)/steps;
                float amplitude=ss(-.23f,.26f,t)*ss(1.02f,.593f,t);
                float radius=size*r(.73f,1.264f)*(.712f+.54f*t);
                settle(c,radius,material*(strength*amplitude));
                if(r.test(.517f))settle(c+cross(dir,Y)*(radius*r(-1.39f,1.39f)),radius*.43f,material*.566f);
                float eddy=curl+.12f*sinf(c.z*5.3f-c.x*4.89f);
                dir=un(dir+cross(dir,Y)*eddy+(current-dir)*.084f);
                c+=dir*(r(.221f,.49f)*size);
            }
        }
        // Organic matter can only occupy the available pore volume.
        for(auto& q:chart.a)q=V(1)-V(1.f/(1+q.x),1.f/(1+q.y),1.f/(1+q.z));
    }
    V read(float x,float z)const{
        float i=x*scale+W*.5f,j=z*scale+H*.5f;
        if(i<0||j<0||i>=W-1||j>=H-1)return 0;
        return chart.sample(i,j);
    }
};
inline void colony(const Scene& s,V p,V broad,V relief,float dots,float coal,
                   Mat& m,float& strength){
    static Imprint deposits;
    float time=ss(76.f,103.f,s.s);
    float mature=ss(90.f,139.f,s.s);
    // The cap is thinnest in the shallow tracks. Its dark wet rim breaks
    // into scattered pieces before the pale interior becomes continuous.
    float flow=broad.x-.798f,turn=broad.y-.49f;
    float x=p.x+.403f*flow+.088f*(dots-.5f)+.022f*relief.x;
    float z=p.z+.484f*turn+.154f*flow+.082f*(coal-.5f);
    V layer=deposits.at(x,z);
    float drift=.864f*ss(96.f,138.f,s.s);
    V flowfield=0;
    if(drift>0.f){
        static Transport carrier;
        flowfield=carrier.read(p.x+.178f*flow+.037f*(coal-.5f),p.z+.226f*turn+.07f*flow+.042f*(dots-.5f))*drift;
    }
    if(layer.x+layer.y+flowfield.x+.39f*flowfield.y<.008f)return;
    float pool=layer.x+.317f*layer.y;
    float normal=time*ss(.02f,.764f,pool+.116f*turn);
    pool=pool*(1.f-.724f*flowfield.z+.24f*flowfield.x)+.942f*flowfield.x+.286f*flowfield.y;
    float wet=mix(normal,time*ss(.031f,1.084f,pool+.196f*turn)*(.972f-.507f*flowfield.z+.071f*flowfield.x),drift);
    float edge=ss(.0f,.396f,pool)*ss(1.274f,.19f,pool);
    float fine=noise(p.x*83.13f,p.z*113.64f,386);
    float wash=.486f*turn+.364f*flow+.18f*(coal-.5f)+.183f*(dots-.5f);
    V c=mix(V(.362f,.343f,.29f),V(.169f,.205f,.187f),ss(-.23f,.17f,wash));
    m.base*=mix(V(1),c,wet);
    float tint=ss(.29f,.616f,layer.z+wash+.281f+.186f*dots);
    m.base*=mix(V(1),V(1.265f,1.023f,.828f),time*edge*tint);
    float activity=ss(.12f,.817f,pool)*(.376f+.624f*ss(.053f,.681f,layer.y+.187f*edge));
    float body=min(.917f,.216f*layer.x+.516f*layer.y);
    float germ=.307f*body+layer.z+.671f*wash+.238f*dots+.192f*fine-.14f;
    germ+=.653f*flowfield.y+.132f*flowfield.x-.418f*flowfield.z;
    activity=max(activity,.732f*ss(.073f,.508f,flowfield.y));
    float patch=mix(.886f,.61f,mature)+.089f*ss(3.22f,5.7f,abs(p.x));
    float boundary=ss(.287f,0.f,abs(germ-patch));
    float mat=ss(patch-.074f,patch+.019f,germ+.129f*(relief.z-1));
    float grain=ss(.461f,.862f,noise(p.z*24.61f,p.x*29.22f,187)+.197f*relief.z-.139f);
    float scale=activity*time;
    float crust=scale*sat(mat+.29f*grain*boundary);
    float value=.86f+.14f*coal+.209f*(fine-.5f)+.17f*(relief.z-1);
    V shell=mix(rgb(126,117,87),rgb(171,168,145),ss(.046f,.521f,layer.z+.261f*dots));
    m.base=mix(m.base,shell*value,crust*.514f);
    strength*=1.f+.93f*crust+.331f*scale*boundary;
}
}
