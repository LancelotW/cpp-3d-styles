#pragma once
#include "undertow.h"
#include "lamella.h"
#include "cloudlight.h"
namespace water::pool {
// Depth-sorted analytical lenses. Millimetric bubbles would cost millions
// of opaque triangles and lose the window at their centres. Instead each
// ray finds the near side of an oblate air pocket and its critical circle.
// The bubbles live in the world. Bins are merely a screen-space index.
struct Beads {
    enum Kind : unsigned char { AIR, FROTH, DUST, SPRAY, SHRED, FIZZ, SPUTTER };
    struct Lens {
        float x,y,d;
        float u,v,w,h; // inverse two-dimensional change of basis
        float radius,aa,strength,seed,box;
        Kind kind;
        float illumination=1.f;
    };
    Undertow trail;
    Lamellae sheets;
    Airlight gas;
    std::vector<RippleMark> rain;
    std::vector<Lens> lens;
    std::vector<uint32_t> heads,ids,cursor;
    static constexpr int block=8;
    int across=0,high=0;
    Cue c{};
    bool active=false;
    inline void drop(V p,float radius,float opacity,float seed,Kind kind=AIR,
                     float squeeze=1.f,float roll=0.f) {
        if(opacity<=.003f||radius<=.00002f)return;
        if(trail.present&&(kind==AIR||kind==FROTH)){
            if(kind==AIR)trail.scatter(p,radius,opacity);
            return;
        }
        if(gas.outside&&(kind==SPRAY||kind==SHRED||kind==FIZZ)){
            float projected=kind==SHRED?std::min(squeeze,2.84f):kind==FIZZ?.29f:1.f;
            gas.emit(p,radius,opacity*projected);
        }else if(gas.active&&(kind==AIR||kind==FROTH)){
            gas.emit(p,radius,opacity*(kind==FROTH?.119f:1.f));
        }
        V q=p-c.eye;
        float z=dot(c.forward,q);
        if(z<=.081f)return;
        float f=c.focal/z;
        float dx=dot(c.right,q),dy=-dot(c.up,q);
        float x=.5f*c.w+dx*f,y=.5f*c.h+dy*f;
        float rx=f*radius*sqrtf(1+sqr(dx/z)),ry=f*radius*squeeze*sqrtf(1+sqr(dy/z));
        float pad=std::max(rx,ry)*(kind==AIR?1.16f:1.f)+1.12f;
        if(x< -pad||x>c.w+pad||y< -pad||y>c.h+pad)return;
        float r=sqrtf(rx*ry);
        if(r<.083f&&kind!=DUST)return;
        float core=kind==DUST?.62f:.51f;
        if(r<core){
            opacity*=sqr(r/core);
            rx*=core/r;ry*=core/r;
        }
        float co=cosf(roll),si=sinf(roll);
        lens.push_back({x,y,len(q),co/rx,si/rx,-si/ry,co/ry,r,std::min(.78f,.68f/std::max(.51f,r)),
                        opacity,seed,pad,kind});
    }
    inline void bubble(V p,float r,float opacity,float seed,float t) {
        float a=ramp(.005f,.022f,r);
        float w=turn*seed+t*(13.f+8.f*seed);
        float aspect=1.f-a*(.267f+.097f*cosf(w));
        float roll=a*(.306f*sinf(w*.81f)+.39f*(seed-.5f))-.08f;
        drop(p,r,opacity*ramp(.017f,.11f,-p.y),seed,AIR,aspect,roll);
    }
    template<class F> inline void tiles(const Lens& a,F visit)const {
        int x0=std::max(0,int((a.x-a.box)/block)),x1=std::min(across-1,int((a.x+a.box)/block));
        int y0=std::max(0,int((a.y-a.box)/block)),y1=std::min(high-1,int((a.y+a.box)/block));
        for(int j=y0;j<=y1;++j)for(int i=x0;i<=x1;++i)visit(i+j*across);
    }
    // A ligament keeps its reflection even after it has separated from
    // the film. Resolve its area through the same mirror lens as the
    // sheet and store it among the folds at the correct optical depth.
    inline void echo(const Lens& a,V p){
        if(p.y<.008f||!sheets.lit||(a.kind!=SPRAY&&a.kind!=SHRED))return;
        auto& mirror=sheets.reflection;
        auto& lens=mirror.plane;
        V pos=lens.point(p);
        if(pos.z<=0.f)return;
        float size=a.radius*pos.z*dot(p-c.eye,c.forward)*lens.fx/c.focal;
        float extent=sqrtf(size*size+.513f);
        float wet=a.strength*sqr(size/extent)*ramp(.008f,.059f,p.y);
        if(wet<.024f)return;
        int i0=std::max(int(ceilf(pos.x-extent)),0),i1=std::min(int(pos.x+extent),lens.w-1);
        int j0=std::max(int(ceilf(pos.y-extent)),0),j1=std::min(int(pos.y+extent),lens.h-1);
        if(i1<i0||j1<j0)return;
        float depth=len(p-lens.eye);
        C dye=mix({.034f,.179f,.232f},{1.17f,1.33f,1.39f},ramp(.064f,.842f,a.seed))*a.illumination;
        float square=1.f/sqr(extent);
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float d=(sqr(i-pos.x)+sqr(j-pos.y))*square;
            float alpha=.696f*wet*ramp(1.f,.136f,d);
            if(alpha<.018f)continue;
            mirror.deposit(i+j*lens.w,dye,alpha,depth);
            mirror.top=std::min(mirror.top,j);mirror.bottom=std::max(mirror.bottom,j);
        }
    }
    void index() {
        trail.integrate();
        active=!lens.empty()||sheets.front.present;
        if(!active)return;
        if(gas.active){
            gas.send();
            for(auto& b:lens){
                V r=c.forward+c.right*((b.x-.5f*c.w)/c.focal)+c.up*((.5f*c.h-b.y)/c.focal);
                V p=c.eye+unit(r)*b.d;
                float ambient=gas.outside?.317f:.221f;
                b.illumination=ambient+(1.f-ambient)*gas.transmission(p);
                if(gas.outside)echo(b,p);
            }
        }
        std::sort(lens.begin(),lens.end(),[](const Lens& a,const Lens& b){return a.d>b.d;});
        across=(c.w+block-1)/block;high=(c.h+block-1)/block;
        heads.assign(across*high+1,0);
        for(auto& a:lens)tiles(a,[&](int j){++heads[j+1];});
        for(size_t i=1;i<heads.size();++i)heads[i]+=heads[i-1];
        cursor=heads;ids.resize(heads.back());
        for(uint32_t i=0;i<lens.size();++i)tiles(lens[i],[&](int j){ids[cursor[j]++]=i;});
    }
    inline C composite(V ray,C colour,float limit,float& focus)const {
        if(!active)return colour;
        float scale=c.focal/std::max(.05f,dot(ray,c.forward));
        float x=.5f*c.w+dot(c.right,ray)*scale,y=.5f*c.h-dot(c.up,ray)*scale;
        int bx=int(x/block),by=int(y/block);
        if(unsigned(bx)>=unsigned(across)||unsigned(by)>=unsigned(high))return colour;
        int key=bx+by*across;
        uint32_t last=heads[key+1];
        int node=sheets.front.fragments(ray);
        for(uint32_t k=heads[key];k<last;k++){
            const Lens& a=lens[ids[k]];
            if(a.d>limit+.003f)continue;
            float dx=x-a.x,dy=y-a.y;
            float u=a.u*dx+a.v*dy,v=a.w*dx+a.h*dy;
            float q=u*u+v*v;
            if(q>1.48f+a.aa)continue;
            if(a.kind==AIR&&a.radius>1.9f) {
                // Inertial flattening at the top and a wobbling lower
                // skin. Only the small pockets are close to spherical.
                float b=ramp(1.9f,7.4f,a.radius),asym=a.seed-.5f;
                v+=b*((.11f+.23f*asym)*(u*u-.29f)+.093f*u*(q-.56f));
                u*=1.f+b*(.107f*v+.22f*asym*v*v);
                q=u*u+v*v;
            }
            if(q>1.f+a.aa)continue;
            float alpha=a.strength*ramp(1.f+a.aa,1.f-a.aa,q);
            if(alpha<.002f)continue;
            if(node>=0)colour=sheets.front.over(node,colour,limit,a.d,focus);
            if(a.kind==FROTH){
                C c=V(.358f,.761f,.891f)*a.illumination;
                c+=C(.007f,.122f,.173f)*(1.f-a.illumination);
                colour=mix(colour,c,alpha*sqr(clip(1.f-q)));continue;
            }
            if(a.kind==DUST) {
                colour+=V(.517f,.824f,.861f)*(alpha*clip(1.f-q));continue;
            }
            if(a.kind==FIZZ) {
                float upper=ramp(.38f,-.84f,v),edge=ramp(.299f,.931f,q);
                float lamp=clip(.061f+.871f*a.seed+.311f*upper-.088f*edge);
                C crest=mix(C{.016f,.126f,.178f},C{1.217f,1.492f,1.494f},lamp);
                if(a.radius>.962f) {
                    float hi=bell((u+.287f)/.34f)*bell((v+.431f)/.242f);
                    crest+=C{1.19f,1.31f,1.29f}*hi;
                    crest*=1.f-.59f*bell((q-.68f)/.191f)*ramp(-.68f,.34f,v);
                }
                if(alpha>.229f)focus=std::min(focus,a.d);
                if(gas.outside)crest*=.39f+.61f*a.illumination;
                colour=mix(colour,crest,alpha);continue;
            }
            bool shred=a.kind==SHRED;
            bool spray=a.kind==SPRAY||shred||a.kind==SPUTTER;
            C small=spray?C(.827f,1.06f,1.11f):C(.475f,.827f,1.035f);
            small*=.29f+1.38f*a.seed;
            if(spray&&jumpShot(c.shot)){
                C far=mix({.006f,.063f,.098f},{.209f,.505f,.648f},ramp(.053f,.378f,a.seed));
                small=mix(far,C{1.491f,1.672f,1.704f},ramp(.231f,.683f,a.seed));
                // In the close shot a tiny drop on a cheek transmits the
                // warm hue behind it except at the specular rim.
                if(c.shot==stage::AIR){
                    float rim=a.kind==SPUTTER?.678f:.326f;
                    small=mix(colour*.78f,small,clip(rim+.481f*fourth(a.seed)));
                }
            }
            if(a.radius<1.f) {
                colour=mix(colour,small*a.illumination,alpha*.96f);
                if(alpha>(spray?.21f:.47f))focus=std::min(focus,a.d);
                continue;
            }
            float centre=sqrtf(std::max(.0001f,1.f-q));
            V normal=unit(c.right*u-c.up*v-ray*centre);
            V reflection=ray+normal*(2.f*centre);
            float up=reflection.y;
            C sky=mix(C{.002f,.037f,.071f},C{.065f,.325f,.452f},ramp(-.81f,.24f,up));
            sky=mix(sky,C{.971f,1.39f,1.46f},ramp(.48f,.91f,up));
            float critical=1.f-ior*ior*q;
            float ring=critical>0.f?fresnel(centre,sqrtf(critical),ior):1.f;
            ring=lerp(ring,ramp(.39f,.705f,q),clip(a.aa*1.44f));
            if(spray)ring=.15f+.68f*fourth(1.f-centre);
            C rear=colour*(.87f-.39f*q)+C(.018f,.050f,.058f);
            if(spray)rear=mix(rear,C{.529f,.84f,.855f},c.shot==stage::AIR?.143f:.311f);
            C bead=mix(rear,sky,ring);
            if(spray&&jumpShot(c.shot))bead=mix(bead,small,.63f*ramp(.388f,.197f,a.seed));
            // One direct image of the sun and a smaller one, inverted,
            // through the far interface. The dark strip between the
            // central window and the halo is as important as the glint.
            V lamp=spray?sunlight:sun;
            float l=clip(dot(reflection,lamp));
            float hi=fourth(fourth(l));
            float light=4.6f*fourth(hi)+.73f*hi;
            float spec=bell((q-.522f)/(.055f+a.aa*.50f))*(.16f+.84f*ramp(.52f,-.83f,up));
            float far=clip(dot(unit(-normal-ray*centre*1.84f),unit(lamp-ray)));
            float glints=light+.729f*spec+1.387f*fourth(fourth(far));
            if(!spray)bead*=1.f-.36f*bell((q-.673f)/(.054f+.116f*a.aa));
            bead+=C{.97f,1.18f,1.22f}*(glints*(a.kind==SPRAY&&c.shot==stage::AIR?.629f:1.f));
            bead=mix(small,bead,ramp(.90f,2.74f,a.radius));
            if(!spray) {
                float fog=ramp(2.8f,8.9f,a.d);
                bead=bead*mix(V(1,1,1),V(.53f,.746f,.829f),fog)+V(.002f,.032f,.064f)*fog;
                bead=bead*a.illumination+V(.003f,.041f,.092f)*(1.f-a.illumination);
            }
            if(shred){
                float rim=ramp(.081f,.947f,q);
                C body=mix(C{.043f,.249f,.318f},C{1.07f,1.318f,1.39f},
                            clip(.154f+a.seed*.76f+.133f*rim+.092f*normal.y));
                bead=mix(bead,body,.82f-.36f*rim)+C{.414f,.541f,.53f}*glints;
                alpha*=.76f+.24f*rim;
            }
            if(gas.outside){
                C cool{.037f,.122f,.158f};
                bead=bead*a.illumination+cool*(1.f-a.illumination);
            }
            colour=mix(colour,bead,alpha);
            if(alpha>.23f)focus=std::min(focus,a.d);
        }
        if(node>=0)colour=sheets.front.over(node,colour,limit,0.f,focus);
        return colour;
    }
    // The downstroke pulls air off the free surface. At first it is a
    // column. As the swimmer turns, pairs of counter-turning vortices
    // shed from her shoulders, leaving the heel of the column behind.
    void cavity(const Entry& e){
        float life=e.age;
        for(int i=0;i<300;i++){
            Random rng{uint32_t(668159+i*33103)};
            float u=(i+rng())/300.f;
            float at=.018f+1.45f*powf(u,1.23f);
            float elapsed=life-at;
            if(elapsed<=0)continue;
            milo::Dive b=milo::dive(milo::entry(e.who)+at);
            V shoulder=(b.shoulder[0]+b.shoulder[1])*.5f;
            V centre=mix(b.hips,shoulder,rng(.16f,.91f));
            if(centre.y>.14f)continue;
            V along=unit(b.cap-b.hips),across=unit(cross(Z,along)),out=cross(along,across);
            float side=rng()<.5f?-1.f:1.f;
            float speed=lerp(11.f,2.38f,ramp(.075f,.615f,at));
            float wet=ramp(.0f,.225f,elapsed);
            float breakup=1.f-expf(-2.38f*elapsed);
            float vorticity=side*(11.37f*at+4.37f*breakup+1.91f*sinf(8.88f*at)+.47f);
            float roll=vorticity+rng.normal()*.74f;
            float lift=.11f*elapsed;
            float width=(.055f+.181f*breakup)*(.79f+.21f*cosf(at*13.184f));
            float radius=width*rng(.41f,1.18f);
            V spine=centre+along*(speed*.052f*(1.f-expf(-7.1f*elapsed)));
            spine+=out*(side*(.039f+.055f*breakup))+Y*lift;
            spine+=V(.064f*sinf(12.87f*at+.54f*life),.044f*cosf(18.31f*at+1.72f*life),
                     .066f*sinf(9.4f*at-.31f*life))*breakup;
            // Alternate rolls drift out of the original dive plane. As
            // the body pitches horizontal the last roll follows a heel.
            float wave=turn*(.573f*at+.276f*life);
            float shear=.83f+.17f*cosf(9.441f*at+.946f*life);
            spine+=across*(.097f*breakup*sinf(15.661f*at+.937f*wave)*shear);
            spine+=out*(.11f*breakup*cosf(16.741f*at-.776f*wave));
            V core=spine+(across*cosf(roll)+out*sinf(roll))*radius;
            float amount=1.f-ramp(.31f,1.5f,at);
            float live=ramp(3.8f,1.61f,elapsed)*ramp(0.f,.034f,elapsed);
            int count=int(rng(27,67)*(amount*.91f+.09f));
            float spread=rng(.033f,.162f)*(.79f+breakup*.67f);
            for(int j=0;j<count;++j) {
                float theta=roll+rng.normal()*(.26f+.71f*breakup);
                float r=radius+spread*rng.normal();
                float chaos=rng();
                float a=rng();
                float size=.00061f+.0045f*a*a+.0109f*fourth(a)*fourth(a);
                if(j==0&&rng()<.48f)size+=rng(.003f,.011f);
                float rise=std::min(.283f,.30f*sqrtf(size/.0095f));
                float drift=elapsed*rise*(.76f+.41f*rng());
                V q=spine+(across*cosf(theta)+out*sinf(theta))*r;
                q+=along*(rng.normal()*spread*(1.15f+.97f*wet)) + Y*drift;
                q+=V(rng.normal(),rng.normal(),rng.normal())*(.058f*breakup*(.45f+chaos));
                q+=across*(.020f*breakup*sinf(16.f*life+turn*chaos));
                q+=out*(.019f*breakup*cosf(13.f*life+turn*a));
                float drift0=sinf(wave+9.18f*q.x+5.38f*q.y);
                float drift1=cosf(.788f*wave-7.29f*q.y+6.181f*q.z);
                q+=breakup*V(.061f*drift1,.044f*cosf(8.53f*q.x+3.81f*q.z+wave),.052f*drift0);
                float alpha=live*(.59f+.39f*rng());
                bubble(q,size,alpha,chaos,life);
            }
            if(core.y<-.074f) {
                for(int j=0;j<3;++j) {
                    V q=core+along*rng(-spread,spread)+Y*(.119f*elapsed);
                    drop(q,spread*rng(.48f,1.23f),live*amount*rng(.016f,.079f),rng(),FROTH);
                }
            }
        }
    }
    // Bubbles released individually along the outside of the ankle and
    // the back of the hand. The fingers describe two large, dissimilar
    // arcs, so the traces peel away in separate curls on the recovery.
    void trails(const Entry& e){
        float t=e.age;
        for(int i=0;i<405;i++){
            Random rng{uint32_t(713003+i*179)};
            float at=.287f+i*(3.065f/405)+rng(-.003f,.003f);
            float u=t-at;
            if(u<0||u>2.6f)continue;
            auto b=milo::dive(milo::entry(e.who)+at);
            float wake=ramp(2.28f,.91f,u)*ramp(.003f,.062f,u);
            for(int j=0;j<4;++j) {
                Random rs{uint32_t(8030309+i*631+j*107051)};
                int s=j&1;
                V p=j<2?mix(b.ankle[s],b.toe[s],rs(.48f,1.08f)):mix(b.wrist[s],b.finger[s],rs(.37f,1.f));
                float beat=sinf(10.61f*at-(s?3.13f:0.f)-.98f);
                float pull=ramp(.69f,1.22f,at)*ramp(2.58f,1.96f,at);
                float yield=(j<2?.58f+.37f*beat:.087f+.69f*pull);
                yield*=.52f+1.76f*ramp(1.31f,.41f,at);
                int count=int(yield*rs(1.93f,5.76f));
                for(int k=0;k<count;k++){
                    float a=rs(),r=.00067f+.0046f*a*a+.0043f*fourth(a);
                    float side=s*2.f-1.f;
                    V q=p+V(.143f*(1-expf(-u*4.73f)),u*rs(.094f,.40f),side*(.021f+.037f*sinf(8.1f*at+2.05f*u)));
                    float width=.036f+.114f*smooth01(u);
                    q+=V(rs.normal(),rs.normal(),rs.normal())*width;
                    q+=V(.013f*cosf(u*11.4f+at),.023f*sinf(.71f+14.36f*at+3.74f*u),.014f*sinf(11.17f*u+a*turn));
                    bubble(q,r,wake*rs(.43f,.92f),rs(),t);
                }
            }
        }
    }
    void breath(const Entry& e) {
        for(int i=0;i<244;++i){
            Random rng{uint32_t(1113893+i*269)};
            float period=.694f+i*.01044f+.006f*rng();
            float u=e.age-period;
            if(u<0.f||u>2.63f)continue;
            float puff=bell((period-1.04f)/.148f)+.91f*bell((period-1.85f)/.22f)+.758f*bell((period-2.52f)/.161f);
            if(rng()>puff)continue;
            auto b=milo::dive(milo::entry(e.who)+period);
            int n=int(rng(2,6));
            for(int j=0;j<n;j++){
                float noise=rng();
                float r=.0012f+.0061f*sqr(rng());
                if(!j)r+=.0046f*noise;
                float theta=turn*noise+u*8.31f;
                float drift=.0121f+.056f*u;
                V p=b.nose+V(-.019f,-.013f,-.014f);
                p+=V(.08f*(1.f-expf(-6.9f*u)),u*(.24f+.212f*noise),-.031f*ramp(0,.3f,u));
                p+=V(cosf(theta),.68f*rng.normal(),sinf(theta))*drift;
                p+=V(.038f*sinf(13.1f*period+.80f*u),.016f*rng.normal(),.037f*cosf(22.9f*period))*ramp(.0f,.23f,u);
                float alpha=ramp(0.f,.06f,u)*ramp(2.5f,1.4f,u);
                bubble(p,r,alpha*rng(.62f,.96f),rng(),e.age);
            }
        }
    }
    void stray(const Entry& e) {
        // Loose pockets from the circulation, well in front of the
        // plane of the dive. As we pass, the fainter ones slide quietly
        // across the distant tiles at quite another speed.
        struct Puff {V p;int n;float scale,spread;};
        constexpr Puff pockets[]={
            {{-4.86f,-3.06f,-2.59f},16,1.17f,.19f},
            {{-3.58f,-2.61f,-3.14f},7,.78f,.151f},
            {{-3.18f,-3.21f,-2.71f},15,.92f,.19f},
            {{-1.89f,-3.09f,-2.99f},10,1.12f,.21f},
            {{-1.52f,-2.36f,-2.57f},7,.94f,.17f}
        };
        float t=e.age-1.f;
        for(int j=0;j<5;j++){
            const auto& f=pockets[j];
            for(int i=0;i<f.n;i++) {
                Random rng{uint32_t(6153817+j*11357+i*353)};
                float energy=rng(),seed=rng();
                float size=(.00057f+.0057f*energy*energy)*f.scale;
                V p=f.p+V(rng.normal(),rng.normal()*1.09f,rng.normal())*f.spread;
                p+=V(.056f*t,(.138f+.167f*energy)*t,.029f*t);
                p+=V(.015f*sinf(5.5f*t+seed*turn),.004f*sinf(6.0f*t+seed),.024f*cosf(3.8f*t+seed*turn));
                bubble(p,size,rng(.25f,.46f),seed,t);
            }
        }
    }
    void suspended(const Entry& e) {
        for(int i=0;i<1650;i++){
            Random rng{uint32_t(1481737+127*i)};
            float a=rng()*turn;
            V p{rng(-10.f,2.2f),rng(-4.85f,-.015f),rng(-3.31f,3.91f)};
            p+=V(.041f*e.age,.068f*e.age,.036f*sinf(.49f*e.age+a));
            if(p.y>-.026f)continue;
            float r=.00034f+.00185f*sqr(rng());
            drop(p,r,rng(.048f,.35f),rng(),DUST);
        }
    }
    void make(const Cue& frame,const Entry& e){
        c=frame;lens.clear();active=false;sheets.clear();rain.clear();
        trail.set(e,c);gas.start(c,e.age);
        if(!e.impact.active&&(trail.present||c.shot==DEEP)){cavity(e);trails(e);breath(e);}
        if(c.shot==FOAM)suspended(e);
        if(c.shot==DEEP){suspended(e);stray(e);}
    }
};
} // namespace water::pool
