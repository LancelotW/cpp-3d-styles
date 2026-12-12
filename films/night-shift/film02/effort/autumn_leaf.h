#pragma once
#include "lobby.h"
#include <array>
#include <initializer_list>
#include <utility>

namespace october {
constexpr float pi=3.14159265359f, tau=2*pi;
constexpr V Y{0,1,0},X{1,0,0},Z{0,0,1};

inline float sat(float t){return std::min(1.f,std::max(0.f,t));}
inline float unit(float t,float a,float b){return sat((t-a)/(b-a));}
inline float ease(float t){t=sat(t);return t*t*(3-2*t);}
inline float ease(float t,float a,float b){return ease((t-a)/(b-a));}
inline float sign(float x){return x>0?1:-1;}
inline float sq(float x){return x*x;}
inline float lerp(float a,float b,float f){return a+(b-a)*f;}
inline float frac(float x){return x-std::floor(x);}
constexpr float exposureStep=1.f/256;
template<class Sample> inline V velocity(float t,Sample sample){
    return (sample(t+exposureStep)-sample(t-exposureStep))*128.f;
}
inline void shutter(Scene&s,size_t begin,V v){
    if(dot(v,v)>.0009f)s.drift(begin,v);
}
inline float bell(float u){return std::exp(-u*u);}
inline float window(float t,float a,float b,float c,float d){return ease(t,a,b)*(1-ease(t,c,d));}
inline int channel(float x){return std::max(0,std::min(255,int(x+.5f)));}
inline int rgb(float r,float g,float b){return (channel(r)<<16)|(channel(g)<<8)|channel(b);}
inline int tint(int c,float k,float w=0){return rgb((c>>16)*k+w,((c>>8)&255)*k,(c&255)*k-w*.35f);}
inline int blend(int a,int b,float f){return rgb(lerp(a>>16,b>>16,f),lerp(a>>8&255,b>>8&255,f),lerp(a&255,b&255,f));}
inline V horiz(float a){return {std::sin(a),0,-std::cos(a)};}
inline V side(float a){return {std::cos(a),0,std::sin(a)};}
inline V upturn(V v){return norm(V(v.z,0,-v.x));}

struct Rng {
    uint32_t state;
    explicit Rng(uint32_t seed):state(seed+0x68bc21ebU){}
    uint32_t bits(){state=state*747796405u+2891336453u;uint32_t w=((state>>((state>>28u)+4u))^state)*277803737u;return (w>>22u)^w;}
    float f(){return (bits()>>8)*(1.f/16777216.f);}
    float f(float a,float b){return a+(b-a)*f();}
    float pm(){return 2*f()-1;}
    int i(int n){return int(f()*n);}
    V jitter(){return {pm(),pm(),pm()};}
};

struct Knot {float t;V p;};
// Time-parametrised Hermite with tangents limited at reversals and touchdowns.
// A leaf can tap and take off again without a cubic cutting through the floor.
inline V spline(float t,std::initializer_list<Knot> knots){
    const Knot *a=knots.begin(), *e=knots.end()-1;
    if(t<=a->t)return a->p;
    if(t>=e->t)return e->p;
    const Knot *b=a; while(b<e-1&&t>b[1].t)++b;
    auto slope=[&](const Knot*k){
        if(k==a||k==e)return V();
        V u=(k->p-k[-1].p)/(k->t-k[-1].t), v=(k[1].p-k->p)/(k[1].t-k->t);
        auto component=[](float u,float v){return u*v<=0?0.f:2*u*v/(u+v);};
        return V(component(u.x,v.x),component(u.y,v.y),component(u.z,v.z));
    };
    float dt=b[1].t-b->t,u=(t-b->t)/dt;
    return mix(b->p,b[1].p,ease(u))+(slope(b)*(1-u)-slope(b+1)*u)*(dt*u*(1-u));
}

struct UV{
    float x,y;
    UV operator+(UV p)const{return{x+p.x,y+p.y};}
    UV operator-(UV p)const{return{x-p.x,y-p.y};}
    UV operator*(float k)const{return{x*k,y*k};}
};
inline UV tween(UV a,UV b,float f){return a+(b-a)*f;}

// A maple is built around its ribs. The seven territories share their sinuses
// and the petiole. The broken, reflex teeth and the cupped lamina survive
// edge-on and on the floor, even when the camera catches a backlit underside.
struct Blade{
    Scene&s;
    V origin,across,along,normal;
    float r,phase,flex,asym,floor;
    int colour,detail,species;
    Rng random;
    struct Visor {V right,up,front;};
    const Visor* visor=nullptr;
    Blade(Scene& scene,V p,float radius,float yaw,float pitch,float roll,float curl,
          int pigment,int seed,int lod,int type=0,float ground=.001f)
        :s(scene),origin(p),r(radius),phase(frac(seed*.61803398875f)*tau),
         flex(curl),asym(std::sin(phase*3.1f)),floor(ground),
         colour(pigment),detail(lod),species(type),random(seed){
        V u=side(yaw),v=horiz(yaw);
        along=v*std::cos(pitch)+Y*std::sin(pitch);
        across=u*std::cos(roll)+cross(u,along)*std::sin(roll);
        normal=cross(across,along);
        if(p.y-floor<r*1.81f){
            float lowest=offset({0,0},0).y;
            auto test=[&](UV q){lowest=std::min(lowest,offset(q,0).y);};
            if(!species){
                for(float d:{-1.f,1.f}){
                    test({.712f*d,.696f});test({1.012f*d,-.075f});
                    test({.611f*d,-.727f});test({.288f*d,-.791f});
                    test({.39f*d,.186f});test({.45f*d,-.249f});
                    test({.66f*d,.203f});test({.087f*d,.494f});
                }
            } else for(float d:{-1.f,1.f}){
                float w=species==3?.32f:.581f;
                test({d*w,.13f});test({d*w*.77f,.592f});test({d*w*.74f,-.383f});
            }
            test({0,1.111f});test({0,-.623f});test({-.092f*asym,-1.23f});
            float contact=floor+.00051f-lowest;
            origin.y=std::max(p.y,contact);
            if(detail>=2)origin.y=lerp(contact,origin.y,ease(p.y-floor,.006f,.018f));
        }
    }
    inline V offset(UV uv,float relief) const{
        float u=uv.x, v=uv.y;
        float x=u*(1+asym*.068f*u)+.044f*asym*(v*v+.25f*v);
        float y=v*(1+.05f*std::cos(phase))+.073f*u*asym;
        float lift=.065f*std::abs(u)+.08f*v*v+.03f*std::sin(phase+u*4+v*3.3f)
                  +flex*(.31f*v*v+.24f*u*u+.16f*asym*u*v);
        if(detail>=1)lift+=.019f*std::sin(14*u+phase+3*v)*std::sin(6*v+u)
                               +.018f*std::sin(8*v+phase)*u;
        return (across*x+along*y+normal*(lift+relief))*r;
    }
    inline V point(UV uv,float relief=0) const{
        V p=origin+offset(uv,relief);
        if(visor){
            // The maple bends over the rolled edge. Constrain the paper,
            // then carry its raised veins through exactly the same fold.
            V d=p-origin-normal*(r*relief);
            float x=dot(d,visor->right), y=.0692f+dot(d,visor->up);
            float z=.055f+dot(d,visor->front);
            float front=std::max(0.f,z-.096f);
            float back=std::max(0.f,-.034f-z);
            float h=.0701f-5.66f*x*x-19.f*front*front-16.f*back*back;
            float gap=h-y;
            p+=visor->up*(.5f*(gap+std::sqrt(gap*gap+.00000225f)));
        }
        p.y=std::max(p.y,floor+.0001f);
        return p;
    }
    inline V surfaceNormal(UV q)const{
        if(visor){
            constexpr UV r{.002f,0},s{0,.002f};
            return norm(cross(point(q+r)-point(q-r),point(q+s)-point(q-s)));
        }
        float u=q.x,v=q.y;
        float a=14*u+phase+3*v,b=6*v+u;
        float ca=std::cos(a),sa=std::sin(a),cb=std::cos(b),sb=std::sin(b);
        float sc=std::cos(phase+u*4+v*3.3f);
        float du=.065f*sign(u)+.12f*sc+flex*(.48f*u+.16f*asym*v)
            +.019f*(14*ca*sb+sa*cb)+.018f*std::sin(8*v+phase);
        float dv=.16f*v+.099f*sc+flex*(.62f*v+.16f*asym*u)
            +.019f*(3*ca*sb+6*sa*cb)+.144f*u*std::cos(8*v+phase);
        V da=across*(1+.136f*asym*u)+along*(.073f*asym)+normal*du;
        V db=across*(.044f*asym*(2*v+.25f))+along*(1+.05f*std::cos(phase))+normal*dv;
        return norm(cross(da,db));
    }
    struct Tissue {UV u;V p,n;};
    static Tissue interpolate(const Tissue&a,const Tissue&b,float f){
        return {tween(a.u,b.u,f),mix(a.p,b.p,f),norm(mix(a.n,b.n,f))};
    }
    void bitten(Tissue a,Tissue b,Tissue c,UV centre,float radius,int paint){
        // Subtract an irregular dodecagon from the paper-thin tissue. All
        // intersections interpolate the actual triangle, including its normal.
        Tissue q[18],inner[18],discard[18];int count=3;
        q[0]=a;q[1]=b;q[2]=c;
        for(int i=0;i<12&&count>=3;i++){
            float theta=tau*i/12,co=std::cos(theta),si=std::sin(theta);
            float h=radius*(.931f+.085f*std::sin(4.13f*i+phase));
            auto plane=[&](UV u){return (u.x-centre.x)*co+(u.y-centre.y)*si-h;};
            int m=0,n=0;
            for(int j=0;j<count;j++){
                const auto&p=q[j];const auto&v=q[(j+1)%count];
                float x=plane(p.u),y=plane(v.u);
                if(x>0)discard[n++]=p;else inner[m++]=p;
                if((x>0)!=(y>0)){
                    auto cut=interpolate(p,v,x/(x-y));discard[n++]=cut;inner[m++]=cut;
                }
            }
            for(int j=1;j<n-1;++j){
                const Tissue&u=discard[0],&v=discard[j],&w=discard[j+1];
                UV mid=(u.u+v.u+w.u)*(1.f/3.f);
                float d=std::sqrt(sq(mid.x-centre.x)+sq(mid.y-centre.y));
                int col=blend(paint,0x762312,.79f*(1-ease(d,radius,radius+.023f)));
                s.smooth(u.p,v.p,w.p,u.n,v.n,w.n,Mat(col,.63f,0,0,LEAF));
            }
            for(int j=0;j<m;++j)q[j]=inner[j];count=m;
        }
    }
    // A translucent dried fleck with a burnt centre and a thin ochre rim.
    void freckle(V centre,V axis,float w,float seed,int paint){
        V u=norm(cross(axis,along))*w,v=cross(axis,u)*(.57f+.28f*std::cos(seed));
        for(int face:{-1,1}){
            V c=centre+axis*(face*r*.00124f),prev=c+u;
            for(int i=1;i<=7;i++){
                float q=tau*i/7;
                V p=i==7?c+u:c+(u*std::cos(q)+v*std::sin(q))*(1+.22f*std::sin(13.72f*q+seed));
                V a=mix(c,prev,.702f),b=mix(c,p,.657f);
                s.quad(a,b,p,prev,Mat(blend(paint,0xe4942c,.64f),.68f,0,0,LEAF));
                s.tri(a,b,c,Mat(blend(paint,0x652615,.83f),.74f,0,0,LEAF));prev=p;
            }
        }
    }
    inline void panel(UV a,UV b,UV c,int base){
        if(detail<2){s.tri(point(a),point(b),point(c),Mat(base,.55f,0,0,LEAF));return;}
        int n=detail==3?6:2;
        auto at=[&](int j,int k){return a+(b-a)*(float(j)/n)+(c-a)*(float(k)/n);};
        auto cut=[&](UV u,UV v,UV w){
            UV m=(u+v+w)*(1.f/3.f);
            float grain=std::sin(17*m.x-4*m.y+phase)*std::cos(13.43f*m.y+phase);
            float mottling=.042f*grain+.023f*std::sin(29*m.x+21*m.y+phase*2)
                           +random.pm()*.019f+.031f*m.y;
            float edge=ease(m.x*m.x+m.y*m.y,.425f,.985f);
            float spot=bell((m.x+.469f-.1f*asym)/.168f)*bell((m.y-.177f)/.184f);
            float spot2=bell((m.x-.576f)/.113f)*bell((m.y+.281f)/.087f);
            float erode=std::max(0.f,.39f*spot+.27f*spot2+.157f*edge+.04f*grain);
            int paint=blend(tint(base,1+mottling),0xffb52f,erode);
            float dark=ease(m.x*m.x+m.y*m.y+.137f*grain,.884f,1.202f);
            paint=blend(paint,0x712012,.61f*dark);
            V p=point(u),q=point(v),l=point(w);
            if(detail<3){s.tri(p,q,l,Mat(paint,.49f,0,0,LEAF));return;}
            V nu=surfaceNormal(u),nv=surfaceNormal(v),nw=surfaceNormal(w);
            float lo=std::min({u.x,v.x,w.x}),hi=std::max({u.x,v.x,w.x});
            float bottom=std::min({u.y,v.y,w.y}),top=std::max({u.y,v.y,w.y});
            const UV pits[]={{-.104f+.025f*asym,.413f},{.568f,-.196f+.018f*asym},{.718f,.437f}};
            for(int pit=0;pit<3;pit++){
                auto h=pits[pit];float radius=pit==2?.052f:pit==1?.031f:.023f;
                if(h.x+radius<lo||h.x-radius>hi||h.y+radius<bottom||h.y-radius>top)continue;
                bitten({u,p,nu},{v,q,nv},{w,l,nw},h,radius,paint);return;
            }
            s.smooth(p,q,l,nu,nv,nw,Mat(paint,.476f,0,0,LEAF));
            float salt=random.f();
            if(salt<.00387f+.013f*spot+.006f*edge){
                float extent=.0041f+.013f*sq(random.f());
                freckle((p+q+l)*(1.f/3.f),norm(nu+nv+nw),r*extent,phase+salt*275.f,paint);
            }
        };
        for(int j=0;j<n;j++)for(int k=0;k<n-j;k++){
            cut(at(j,k),at(j+1,k),at(j,k+1));
            if(k+j<n-1)cut(at(j+1,k),at(j+1,k+1),at(j,k+1));
        }
    }
    void vein(UV a,UV b,float w,int col,int n=2){
        UV d=b-a;float len=std::sqrt(d.x*d.x+d.y*d.y);
        if(len<.001f)return;
        UV crossway={-d.y/len,d.x/len};
        for(int i=0;i<n;i++){
            float u=float(i)/n,v=float(i+1)/n;
            auto path=[&](float f){return tween(a,b,f*.982f)+crossway*(.009f*std::sin(pi*f)*std::sin(5.2f*f+phase+7.f*a.x));};
            UV l=path(u),h=path(v),du=crossway*(w*(1-.79f*u)),dv=crossway*(w*(1-.79f*v));
            for(int face: {-1,1}){
                float z=face*(.0084f+w*.26f);
                Mat m(face>0?col:blend(col,0xcd792b,.42f),.53f,0,0,LEAF);
                s.quad(point(l-du,z),point(l+du,z),point(h+dv,z),point(h-dv,z),m);
            }
        }
    }
    void stem(UV a,UV b,float scale=1){
        V last=point(a);int n=detail>=2?7:1;
        float girth=r*(detail<2?.024f:.0165f)*scale;
        if(detail>0)last.y=std::max(last.y,floor+girth);
        for(int i=1;i<=n;i++){
            float f=float(i)/n;
            UV q=tween(a,b,f);q.x+=std::sin(f*pi)*asym*.073f;
            V p=point(q,.037f*std::sin(f*pi));
            if(detail>0)p.y=std::max(p.y,floor+girth);
            if(detail<1)s.tri(last+across*girth,last-across*girth,p,Mat(blend(colour,0x703418,.55f),.52,0,0,LEAF));
            else s.cone(last,p,girth*(1-.36f*(f-1.f/n)),girth*(1-.36f*f),
                Mat(blend(colour,0x67210f,.57f-.13f*f),.45f,0,0,LEAF),detail==1?3:6);
            last=p;
        }
        if(detail>=3)s.ball(last,V(girth*.86,girth*1.04,girth*.86),Mat(0xc28c42,.62),6,4);
    }
    void midrib(UV root,UV tip,float width){
        float ratio=species?.55f:.47f;
        UV mid=tween(root,tip,ratio);
        V trim=across*(width*r);
        int tone=blend(colour,0xffc466,.423f);
        for(float d:{-1.f,1.f}){
            V a=point(root,d*.013f),b=point(mid,d*.013f),c=point(tip,d*.004f);
            Mat m(tone,.65f,0,0,LEAF);
            s.quad(a-trim,a+trim,b+trim*.659f,b-trim*.659f,m);
            s.tri(b-trim*.659f,b+trim*.659f,c,m);
        }
    }
    void maple(){
        // Draw each half from the tip to the stalk. These contours are
        // deliberately asymmetric after point() bends and twists the blade.
        constexpr UV root{0,-.623f};
        static constexpr UV edge[]={
            {0,1.111f},{.081f,.812f},{.158f,.875f},{.137f,.659f},{.267f,.717f},{.205f,.464f},
            {.301f,.501f},{.231f,.186f}, // first deep sinus
            {.387f,.306f},{.44f,.491f},{.498f,.442f},{.712f,.696f},{.695f,.431f},
            {.841f,.474f},{.718f,.266f},{.912f,.272f},{.61f,.072f},{.50f,-.088f},
            {.696f,-.042f},{.749f,.049f},{.823f,-.069f},{1.012f,-.075f},{.841f,-.193f},
            {.935f,-.252f},{.728f,-.315f},{.797f,-.396f},{.509f,-.442f},{.259f,-.458f},
            {.405f,-.551f},{.466f,-.541f},{.476f,-.62f},{.603f,-.727f},{.361f,-.741f},
            {.288f,-.791f},{.172f,-.706f},{0,-.623f}
        };
        constexpr int breaks[]={0,7,17,27,35}, tips[]={0,11,21,31};
        constexpr UV hubs[]={{0,.346f},{.423f,.166f},{.567f,-.283f},{.27f,-.624f}};
        for(int side:{-1,1}){
            auto mirror=[&](UV p){return UV{p.x*side,p.y};};
            for(int lobe=0;lobe<4;lobe++){
                UV hub=mirror(hubs[lobe]);int first=breaks[lobe],last=breaks[lobe+1];
                int paint=tint(colour,1+.035f*std::cos(phase+1.45f*lobe+1.21f*side));
                if(lobe>0)panel(root,mirror(edge[first]),hub,tint(paint,.89f));
                if(lobe<3)panel(root,hub,mirror(edge[last]),tint(paint,.956f));
                for(int i=first;i<last;i++){
                    int c=tint(paint,1+random.pm()*(detail>=2?.035f:.063f));
                    panel(hub,mirror(edge[i]),mirror(edge[i+1]),c);
                }
                if(detail>=2){
                    UV tip=mirror(edge[tips[lobe]]);
                    int primary=blend(paint,0xfec36c,.58f),secondary=blend(paint,0xf6a44d,.38f);
                    if(lobe||side==1){
                        vein(root,hub,lobe?.0105f:.0145f,primary,7);
                        vein(hub,tip,lobe?.007f:.009f,primary,6);
                    }
                    if(detail==3&&lobe<3){
                        UV mid=tween(root,hub,.441f);
                        vein(mid,mirror(edge[last]),.0047f,secondary,4);
                        vein(tween(root,hub,.255f),tween(mirror(edge[last]),hub,.232f),.0035f,secondary,4);
                        if(lobe)vein(tween(root,hub,.554f),mirror(edge[first]),.0043f,secondary,4);
                    }
                    for(int i=first+1;i<last;i++){
                        if(i==tips[lobe])continue;
                        UV v=mirror(edge[i]),prev=mirror(edge[i-1]),next=mirror(edge[i+1]);
                        UV dv=v-hub;
                        auto sqd=[&](UV q){q=q-hub;return q.x*q.x+q.y*q.y;};
                        if(sqd(v)<sqd(prev)||sqd(v)<sqd(next))continue;
                        float u=sat(.10f+.61f*(dv.y+dv.x*.24f*side));
                        UV start=tween(hub,tip,u);
                        vein(start,v,.0065f,secondary,4);
                        if(detail==3){
                            UV m=tween(start,v,.52f);
                            vein(m,tween(v,prev,.69f),.0038f,secondary,2);
                            vein(tween(start,v,.32f),tween(v,next,.79f),.0032f,secondary,2);
                        }
                    }
                }
            }
        }
        if(detail<2)midrib(root,{0,.968f},.019f);
        stem(root,{-.092f*asym,-1.23f});
    }
    void elliptical(){
        // Alder, oak and a narrow willow in the lower part of the storm.
        int n=species==1?13:species==2?23:7;
        float w=species==1?.584f:species==2?.616f:.293f;
        UV a{0,-.79f};
        for(int i=0;i<n;i++){
            float f=float(i+1)/n,g=float(i)/n;
            UV b={.043f*asym*std::sin(f*4),- .79f+f*1.92f},a0={0,a.y},b0={0,b.y};
            auto size=[&](float t,int i){
                float p=std::max(0.f,std::sin(pi*t));
                float base=species==1?std::pow(p,.754f)*(1.26f-.514f*t):p*(.734f+.576f*t);
                float oak=.832f+.188f*std::cos(1.657f*i+phase*.26f);
                return w*base*(species==2?oak:species==1&&(i&1)?.928f:1);
            };
            for(int side:{-1,1}){
                UV edgeA={size(g,i)*side+a.x,a.y},edgeB={size(f,i+1)*side+b.x,b.y};
                Mat m(tint(colour,.976f+random.pm()*.049f+side*.041f),.55f,0,0,LEAF);
                if(i>0)s.tri(point(a0),point(edgeA),point(edgeB),m);
                if(i<n-1)s.tri(point(a0),point(edgeB),point(b0),m);
                if(detail>=2&&i>0&&i<n-1&&(species!=2||(i%2==0)))
                    vein({0,a.y-.114f},edgeB,.007f,blend(colour,0xd8a052,.65f),3);
            }
            a=b;
        }
        if(detail>=2)vein({0,-.77f},{0,1.113f},.015f,blend(colour,0xe7b75d,.6f),9);
        if(detail<2)midrib({0,-.785f},{0,1.067f},.017f);
        stem({0,-.79f},{.088f,-1.213f},.74f);
    }
    void draw(bool ao=true){
        if(species==0)maple();else elliptical();
        if(ao&&origin.z>-.04f&&origin.y<.48f){
            float k=std::exp(-std::max(.0f,origin.y-r*.06f)*15.f);
            float softness=r*(species==0?1.23f:1.f)+.33f*origin.y;
            s.shadow(origin,softness,softness*.91f,.54f*k);
            if(detail>=2&&k>.1f)s.shadow(origin,r*.62f,r*.67f,k*.22f);
        }
    }
};
}
