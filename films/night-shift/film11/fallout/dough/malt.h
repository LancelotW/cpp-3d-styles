#pragma once
// A small plot of skin in material coordinates. Measure is centimetres.
// The same flecks of bran, blisters and gas holes move apart in the oven.
// A second, differently oriented pass resolves the much finer inclusions
// at the bottom of the mould on close approach.
namespace baker::dough {
inline uint32_t churn(uint32_t a){
    a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;a^=a>>16;return a;
}
inline float random2(int x,int z,uint32_t seed=1964){
    return float(churn(0x3c6ef35fu*uint32_t(x)+0x1715609du*uint32_t(z)+seed)>>8)*(2.f/16777216.f)-1.f;
}
inline float stain(float x,float z,uint32_t seed=1964){
    int i=int(floorf(x)),j=int(floorf(z));
    float u=x-i,v=z-j;u=u*u*(3-2*u);v=v*v*(3-2*v);
    return mix(mix(random2(i,j,seed),random2(i+1,j,seed),u),
               mix(random2(i,j+1,seed),random2(i+1,j+1,seed),u),v);
}
// The slow stains use the same four random lattice values on many pixels.
// Tabulate those values once, keeping the interpolation exact.
template<uint32_t seed>struct Wash{
    static constexpr int radius=104,n=2*radius+1;
    std::array<float,n*n> lattice;
    Wash(){
        for(int i=0;i<n*n;i++)lattice[i]=random2(i%n-radius,i/n-radius,seed);
    }
    [[gnu::always_inline]] float read(float x,float y)const{
        int i=int(floorf(x)),j=int(floorf(y));
        if(__builtin_expect(i< -radius||j< -radius||i>=radius||j>=radius,false))return stain(x,y,seed);
        float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);
        const float* p=lattice.data()+(i+radius)+n*(j+radius);
        return mix(mix(p[0],p[1],u),mix(p[n],p[n+1],u),v);
    }
};
struct Tones{Wash<1351> deep;Wash<367> light;Wash<544> trace;};
inline const Tones& washes(){static const Tones ink;return ink;}
struct Sequence{
    uint32_t seed;
    float q(){seed+=0x9e3779b9u;return (churn(seed)>>8)*(1.f/16777216.f);}
    float operator()(float a,float b){return a+(b-a)*q();}
    float signed1(){return 2*q()-1;}
};
struct alignas(16) Pigment{
    float h,du,dv,toast;
    float vesicle,pore,bran,chaff;
    Pigment operator+(Pigment m)const{
        return {h+m.h,du+m.du,dv+m.dv,toast+m.toast,vesicle+m.vesicle,pore+m.pore,bran+m.bran,chaff+m.chaff};
    }
    Pigment operator*(float q)const{
        return {h*q,du*q,dv*q,toast*q,vesicle*q,pore*q,bran*q,chaff*q};
    }
};
struct Skin{
    static constexpr int N=1024;
    static constexpr float extent=8.311f,delta=extent/N,unit=N/extent;
    std::array<std::vector<Pigment>,7> level;
    static int ix(int x,int y){return (x&(N-1))+N*(y&(N-1));}
    // Independent periodic fields of different grain sizes.
    static void sprinkle(std::vector<Pigment>&map,int pitch,float depth,float burn,float dust,uint32_t seed){
        int m=N/pitch-1;float k=1.f/pitch;
        for(int j=0;j<N;j++){
            int y=j/pitch;float t=(j%pitch)*k;t=t*t*(3-2*t);
            auto interp=[&](int x){return mix(random2(x&m,y,seed),random2(x&m,(y+1)&m,seed),t);};
            float a=interp(0),b=interp(1);
            for(int i=0;i<N;i++){
                int local=i%pitch;
                if(!local&&i){a=b;b=interp(i/pitch+1);}
                float r=local*k;r=r*r*(3-2*r);
                float p=mix(a,b,r);
                Pigment& s=map[i+j*N];s.h+=p*depth;s.toast+=p*burn;s.chaff+=p*dust;
            }
        }
    }
    enum Spot {BUBBLE,VENT,HULL};
    Skin(){
        auto& map=level[0];map.resize(N*N);
        sprinkle(map,128,.0107f,.301f,.151f,17);
        sprinkle(map,64,.0079f,.126f,-.192f,293);
        sprinkle(map,32,.0061f,-.217f,.111f,73);
        sprinkle(map,16,.0042f,.166f,.181f,51);
        sprinkle(map,8,.0021f,-.113f,.189f,9);
        sprinkle(map,4,.0018f,.143f,-.213f,7007);
        sprinkle(map,2,.0012f,.128f,.272f,960);
        Sequence rng{6191};
        for(int i=0;i<N*N;i++){
            auto& c=map[i];
            float q=rng.signed1();
            c.h+=q*.00073f;c.toast+=.109f*q;c.chaff+=.364f*rng.signed1();
        }
        auto spot=[&](Spot kind,float cx,float cy,float r,float ratio){
            float alpha=rng(-pi,pi),dx=cosf(alpha),dy=sinf(alpha);
            float angle=rng(.096f,.214f),tilt=rng.signed1()*.28f;
            float inv=1/r,asp=inv/ratio;
            float scale=rng(.66f,1.3f),pale=rng.q()>.69f?1.f:-1.f;
            bool burst=kind==BUBBLE&&rng.q()<.147f;
            int lim=int(1.42f*r+2);
            for(int y=int(cy)-lim;y<=int(cy)+lim;y++){
                for(int x=int(cx)-lim;x<=int(cx)+lim;x++){
                    float a=(x-cx),b=(y-cy);
                    float u=(a*dx+b*dy)*inv,v=(b*dx-a*dy)*asp;
                    float rr=sq(u)+sq(v);
                    if(rr>2.25f)continue;
                    auto&s=map[ix(x,y)];
                    float l=sqrtf(rr)+angle*(s.toast+.45f*s.chaff)+tilt*u*v;
                    if(l>=1.34f)continue;
                    float rad=r*delta*scale;
                    if(kind==BUBBLE){
                        float rise=smooth(1.06f,.14f,l),edge=smooth(.29f,.0f,fabsf(l-.937f));
                        float c=burst?smooth(.691f,.239f,l+.226f*v):0;
                        s.h+=rad*(.347f*rise-.064f*edge-.631f*c);
                        s.vesicle=max(s.vesicle,rise);
                        s.pore=max(s.pore,c*.946f);
                        s.toast+=.309f*rise*(1+.442f*v)-.118f*edge;
                    }else if(kind==VENT){
                        float hole=smooth(.918f,.213f,l),rim=smooth(.358f,0,fabsf(l-.934f));
                        s.h+=rad*(.097f*rim-.614f*hole);
                        s.pore=max(s.pore,hole);s.toast-=.084f*rim;
                    }else{
                        float hull=smooth(1.109f,.494f,l+.159f*u+tilt*v);
                        s.h+=min(.013f,rad*.179f)*hull*(.8f+.6f*u);
                        s.bran=mix(s.bran,pale*(.7f+.24f*s.chaff-.22f*v),hull);
                    }
                }
            }
        };
        for(int i=0;i<1058;i++){
            float r=2.2f+sq(rng.q())*(i<118?21:7.9f);
            spot(BUBBLE,rng.q()*N,rng.q()*N,r,rng(.665f,1.09f));
        }
        for(int i=0;i<3110;i++){
            float x=rng.q()*N,y=rng.q()*N,r=1.06f+sq(rng.q())*(i<294?8:3.16f);
            spot(VENT,x,y,r,rng(.473f,1.04f));
            if(r>3&&rng.q()<.473f)for(int k=0;k<4;k++)
                spot(VENT,x+rng(-12,12),y+rng(-9,9),rng(1,2.93f),rng(.48f,.99f));
        }
        for(int i=0;i<2014;i++)
            spot(HULL,rng.q()*N,rng.q()*N,rng(1.41f,i<507?8.39f:4.07f),rng(.21f,.862f));
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            auto& c=map[ix(i,j)];
            c.du=(map[ix(i+1,j)].h-map[ix(i-1,j)].h)*(.5f*unit);
            c.dv=(map[ix(i,j+1)].h-map[ix(i,j-1)].h)*(.5f*unit);
        }
        // Hairline breaks in the glaze. A blister can pull a little of the
        // skin free on one side. The flake curls up alongside a sunken line.
        for(auto& c:map)c.h=0;
        auto scratch=[&](float x,float y,float a,float b,float width,float depth){
            int i0=int(floorf(min(x,a)-3)),i1=int(ceilf(max(x,a)+3));
            int j0=int(floorf(min(y,b)-3)),j1=int(ceilf(max(y,b)+3));
            float dx=a-x,dy=b-y,g=1.f/(dx*dx+dy*dy+.01f);
            for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
                float u=i-x,v=j-y,t=clamp((u*dx+v*dy)*g);
                float dist=len(u-t*dx,v-t*dy)/(width+.486f);
                if(dist>2.18f)continue;
                auto &p=map[ix(i,j)];
                float line=smooth(1.29f,.046f,dist+.102f*p.chaff);
                float curl=(u*dy-v*dx<0)?.323f*bell((dist-1.36f)*2.49f):0;
                float h=depth*(line-curl);
                if(fabsf(h)>fabsf(p.h))p.h=h;
            }
        };
        for(int k=0;k<792;k++){
            float x=rng(0,N),y=rng(0,N),dir=rng(-pi,pi);
            float width=rng(.202f,.872f);
            int n=2+int(rng.q()*5);
            for(int j=0;j<n;j++){
                float l=rng(1.39f,6.768f);
                dir+=rng(-.794f,.761f);
                float a=x+l*cosf(dir),b=y+l*sinf(dir);
                float f=sinf(pi*(j+.5f)/n);
                scratch(x,y,a,b,width*f,rng(.589f,1.06f)*f);
                if(rng.q()<.185f)scratch(x,y,x+rng(-1.f,1.f)*l*sinf(dir),y+l*cosf(dir),width*.681f,f*.758f);
                x=a;y=b;
            }
        }
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            auto &p=map[ix(i,j)];
            p.du-=(map[ix(i+1,j)].h-map[ix(i-1,j)].h)*.226f;
            p.dv-=(map[ix(i,j+1)].h-map[ix(i,j-1)].h)*.226f;
        }
        for(int i=1;i<int(level.size());i++){
            int n=N>>i;auto& src=level[i-1];auto& dst=level[i];
            dst.resize(n*n);
            for(int y=0;y<n;y++)for(int x=0;x<n;x++){
                auto*p=src.data()+4*n*y+2*x;
                dst[n*y+x]=(p[0]+p[1]+p[2*n]+p[2*n+1])*.25f;
            }
        }
    }
    static Pigment blend(const Pigment&a,const Pigment&b,float t){
        return {mix(a.h,b.h,t),mix(a.du,b.du,t),mix(a.dv,b.dv,t),mix(a.toast,b.toast,t),
                mix(a.vesicle,b.vesicle,t),mix(a.pore,b.pore,t),mix(a.bran,b.bran,t),mix(a.chaff,b.chaff,t)};
    }
    [[gnu::always_inline]] Pigment sample(float u,float v,int l)const{
        int n=N>>l;
        float x=u*(n/extent)-.5f,y=v*(n/extent)-.5f;
        int i=int(floorf(x)),j=int(floorf(y));
        float a=x-i,b=y-j;
        int i0=i&(n-1),i1=(i+1)&(n-1),j0=n*(j&(n-1)),j1=n*((j+1)&(n-1));
        const auto&r=level[l];
        return blend(blend(r[j0+i0],r[j0+i1],a),blend(r[j1+i0],r[j1+i1],a),b);
    }
    Pigment at(float u,float v,float footprint)const{
        if(footprint<=delta*1.077f)return sample(u,v,0);
        float l=min(5.999f,log2f(footprint*(unit/1.077f)));
        int k=int(l);
        return blend(sample(u,v,k),sample(u,v,k+1),l-k);
    }
};
inline const Skin& skin(){static const Skin s;return s;}
}
