#pragma once
// A shaded shelf just below the valley guard. The runoff collects here
// before spilling down the face of the ravine. All heights tie back to the
// concrete apron, including the walk from the box drain to the spring.
namespace forest::wild {
inline void cobble(Scene&s,V p,float radius,int seed,bool brown=false){
    if(!s.visible(p,radius*1.68f))return;
    Random r(seed);
    V x=radial(r(0,TAU)),z=cross(x,UP);
    V skin=mix(rgb(0x3c3934),rgb(0x736951),r());
    if(brown)skin=mix(skin,rgb(0x72583a),r(.47f,.91f));
    Mat grey=mineral(skin*r(.66f,1.17f),BASALT,.61f);
    float scale=r(.53f,1.11f),rise=r(.42f,1.14f);
    V tip=UP*(rise*radius),tilt=(x*r(-.25f,.27f)+z*r(-.12f,.13f))*radius;
    int n=radius>.22f?9:6;
    V a0,b0,c0,N0,N1,N2;
    for(int i=0;i<=n;i++){
        float t=i==n?0.f:i*TAU/n;
        float weight=.88f+.28f*hash(i%n,seed,78);
        V ray=x*cosf(t)+z*(sinf(t)*scale);
        V lateral=ray*(radius*weight);
        V low=p+lateral*.83f-tip*.51f;
        V mid=p+lateral+tip*(.043f+.27f*hash(i%n,seed,74));
        V top=p+lateral*(.52f+.21f*hash(i%n,seed,91))+tip*(.69f+.17f*hash(i%n,seed,67))+tilt*.64f;
        V n0=norm(ray-UP*.31f),n1=norm(ray+UP*.24f),n2=norm(ray*.51f+UP*.83f);
        if(i){
            s.quad(a0,low,mid,b0,N0,n0,n1,N1,grey);
            s.quad(b0,mid,top,c0,N1,n1,n2,N2,grey);
            s.tri(c0,top,p+tilt+tip,N2,n2,UP,grey);
        }
        a0=low;b0=mid;c0=top;N0=n0;N1=n1;N2=n2;
    }
}
inline float nearBank(float z){
    return 6.41f+.253f*sinf(z*1.067f+.91f)+.16f*sinf(.583f*z-.68f)+.11f*sinf(1.94f*z-.61f)+.39f*smooth(-9.f,-16.f,z);
}
inline float farBank(float z){
    return std::max(nearBank(z)+.51f,8.13f+.52f*sinf(.45f*z-.33f)+.26f*sinf(z*1.1f+.83f)-.61f*smooth(-9.f,-15.f,z));
}
inline float pool(float z){return -.562f-.0068f*(z+6.f);}
inline float field(float x,float z){
    float h=pool(z),a=nearBank(z),b=farBank(z);
    float v=fb(x*1.61f,z*1.97f,1881),q=n2(x*6.23f,z*5.17f,1086);
    if(x<a){
        float e=sat((x-5.384f)/(a-5.384f));
        float slope=.34f*e+.66f*smooth(.09f,1.17f,e);
        return mix(.1265f,h-.131f,slope)+((v-.48f)*.38f+.087f*(q-.5f))*sinf(PI*e);
    }
    if(x<b){
        float t=(x-a)/(b-a);
        return h-.092f-.28f*sinf(PI*t)+.085f*(v-.45f);
    }
    float u=x-b;
    float lip=smooth(0,1.29f,u);
    float fall=std::max(0.f,u-1.3f);
    return h-.10f+(.38f+1.02f*(v-.5f)+.129f*(q-.5f))*lip-fall*(.87f+fall*.28f);
}
inline V bankPoint(float x,float z){
    float h=field(x,z);
    float end=1-interval(z,-28.f,22.f,7.5f);
    h-=end*smooth(5.384f,6.62f,x)*(2.13f+x*.16f);
    return {x,h,z};
}
inline void banks(Scene&s){
    constexpr int nx=31;
    constexpr float spacing=.25f;
    auto strip=[&](float z,std::array<V,nx>&r){
        for(int i=0;i<nx;i++){
            float t=i/float(nx-1);
            float x=5.384f+5.03f*t+4.42f*t*t*t;
            r[i]=bankPoint(x,z);
        }
    };
    std::array<V,nx> a,b,c,d;
    strip(-35.25f,a);strip(-35,b);strip(-34.75f,c);
    Mat moss=Mat(rgb(0x483c2c),.57f,0,.47f,V(),K_TERRAIN,SEDGE);
    Mat water=Mat(V(.005f,.011f,.0121f),.29f,.09f,.42f,V(),K_TERRAIN,SPRING);
    for(int j=0;j<264;j++){
        float z=-35.f+j*spacing;
        strip(z+2*spacing,d);
        if(s.visible(V(8,-.6f,z),4.4f)){
            auto normal=[&](const auto&l,const auto&row,const auto&r,int k){
                V along=r[k]-l[k],across=row[std::min(nx-1,k+1)]-row[std::max(0,k-1)];
                return norm(cross(along,across));
            };
            V A=normal(a,b,c,0),B=normal(b,c,d,0);
            for(int i=1;i<nx;i++){
                V C=normal(b,c,d,i),D=normal(a,b,c,i);
                s.quad(b[i-1],c[i-1],c[i],b[i],A,B,C,D,moss);
                A=D;B=C;
            }
            if(z>=-31.f&&z<25.f){
                auto ripple=[&](float z,float t){
                    float from=nearBank(z)-.29f,to=farBank(z)+.48f;
                    float x=mix(from,to,t);
                    return V(x,pool(z),z);
                };
                s.quad(ripple(z,0),ripple(z+spacing,0),ripple(z+spacing,1),ripple(z,1),water);
            }
        }
        a=b;b=c;c=d;
    }
}
inline void drifts(Scene&s){
    for(int i=0;i<227;i++){
        unsigned seed=hash32(i*0x71a9317u);
        Random q(seed);
        float z=-16.f+i*.18f+q(-.053f,.073f),a=nearBank(z),b=farBank(z);
        if(!s.visible(V(7.f,-.45f,z),3.81f))continue;
        float clump=n2(z*.287f,3.51f,94);
        // Beyond the far lip the slope folds into dense scrub. Keep the
        // highest shoots below the view from a frog's eye on the road.
        if(i%2==0){
            Random r(seed+713);
            for(int k=0;k<3;k++){
                V p=bankPoint(b+r(1.21f,3.74f),z+r(-.64f,.53f))-UP*.28f;
                float h=std::min(.39f-p.y,r(.67f,2.42f));
                if(h>.23f)tuft(s,p,h,h*r(.64f,1.17f),seed+3215+k);
            }
        }
        if(clump>.23f){
            Random l(seed+549);
            float x=l(5.39f,5.57f);
            V p=bankPoint(x,z+l(-.12f,.12f))-UP*.017f;
            if(l()<.67f)thicket(s,p,l(.061f,.241f),l(.091f,.26f),seed+874,7+(i%2));
            else cobble(s,p,l(.034f,.092f),seed+172,true);
        }
        if(z< -8.1f){
            V p=bankPoint(b+.43f,z)-UP*.091f;
            if(i%2==0)tuft(s,p,.67f,.77f,seed+814);
            if(i%3==0)rush(s,p,.49f,seed+273);
        }
        for(int k=0;k<3;k++){
            Random q(seed+17u*k);
            float x=k==0?q(5.427f,a+.06f):k==1?b+q(-.25f,.91f):q(5.55f,6.27f);
            float scatter=q(-.36f,.32f);
            V p=bankPoint(x,z+scatter)-UP*.036f;
            unsigned id=hash32(seed+163u*k);
            if(k==2||q()<.57f){
                float radius=k==2?q(.021f,.11f):q(.095f,.386f);
                cobble(s,p-UP*(radius*.32f),radius,id,k==2);
            }
            if(k==2)continue;
            float h=q(.18f,.69f)*(.53f+clump*.91f);
            if(p.y+h>.33f)h=std::max(.11f,.33f-p.y);
            if(q()<.33f+.48f*clump)rush(s,p,h,id+568);
            if(i%5==3&&p.y>pool(z)-.082f)fern(s,p,h*1.23f,id+4721);
            if(k==1&&i%2==0){
                V root=bankPoint(x+1.24f,z)-UP*.146f;
                float th=std::min(.41f-root.y,q(.57f,1.77f));
                if(th>.17f)thicket(s,root,th,q(.56f,1.13f),id+7214,5+(i%2),3);
            }
        }
        if(i%3==0&&q()>.17f){
            float x=q(a+.06f,b-.12f);
            float rad=q(.095f,.327f);
            V p(x,pool(z)-.44f*rad,z);
            cobble(s,p,rad,seed+57);
            if(q()<.31f)rush(s,p+V(rad*.83f,-.05f,0),rad*1.94f,seed+105);
        }
        if(i%4==0){
            Random r(seed+11);
            Mat leaf=Mat(mix(rgb(0x32291d),rgb(0x79502c),r()),.39f,.03f,.57f);
            for(int j=0;j<5;j++){
                float x=5.44f+r(.06f,.52f),u=z+r(-.34f,.29f),l=r(.043f,.11f);
                V dir=radial(r(0,TAU))*l,broad=cross(dir,UP)*r(.21f,.47f);
                auto tip=[&](V v){return bankPoint(x+v.x,u+v.z)+UP*.013f;};
                V A=tip(-dir),B=tip(dir),C=tip(broad),D=tip(-broad);
                s.tri(A,B,C,leaf);s.tri(A,D,B,leaf);
            }
        }
    }
}
inline void hillPatch(Scene&s){
    // Soft vegetation spilling over the uphill wall. The first half-metre
    // of soil is a nursery of shade ferns, moss and late-season leaves.
    for(int i=0;i<171;i++){
        unsigned seed=hash32(uint32_t(i)*0x28573e9u);
        Random q(seed);
        float z=-16.f+i*.215f+q(-.051f,.041f);
        RidgeForm a(z,-1);
        float d=a.ledge()+q(.287f,1.17f);
        V p=a.ground(d,-.131f);
        if(!s.visible(p,2.11f))continue;
        float clump=n2(z*.37f,d*.83f,618);
        if(q()<.61f)rush(s,p,q(.23f,.69f),seed+77);
        if(i%3==1&&clump>.16f)fern(s,p,q(.34f,.92f),seed);
        if(i%2==0)cobble(s,p,q(.097f,.377f),seed+511,true);
        if(q()<.67f){
            V root=a.wallAt(a.wall+.024f,-.333f);
            float height=q(.29f,.83f)*(.48f+.58f*clump);
            thicket(s,root,height,q(.18f,.56f),seed+19,5+(i%2),3);
        }
    }
}
inline void spring(Scene&s){
    if(dist2(s.cam.p,V(0,0,6))>sq(114))return;
    if(s.visible(V(7,-.6f,4),28.f)){banks(s);drifts(s);}
    if(s.visible(V(-6,1.6f,2),26.f))hillPatch(s);
}
} // namespace forest::wild
