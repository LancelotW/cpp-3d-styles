#pragma once
namespace forest {
inline V ravineAt(float chain,float lateral){
    Road r=road(chain);
    float span=smooth(-1457,-1416,chain)*smooth(-1225,-1271,chain);
    float lump=fb(chain*.041f,lateral*.04f,10871);
    float ledge=-5.4f-(22.f+17.f*lump)*span;
    float bank=std::max(0.f,-lateral-3.f);
    float gully=std::max(0.f,lateral-9.f);
    float y=ledge-1.29f*bank-.62f*gully+(lump-.5f)*7.84f;
    y-=smooth(26.f,44.f,bank)*(38.f+26.f*lump);
    return r.point(lateral,y);
}
inline void ravine(Scene&s){
    if(!between(s.car[0].station,-1607,-1064))return;
    // The crown of the crag breaks from under the road before the first
    // pier. Forest grows around the concrete feet, thinning on sheer rock.
    constexpr float offsets[]={-48,-38,-32,-26,-20,-17,-14,-11,-8,-5,-2,1,4,7,10,13,16,20,24,29,34,40,48};
    Mat earth=mineral(rgb(0x3c3932),BASALT,.27f);
    for(int a=-1461;a<-1218;a+=3){
        V l=ravineAt(a,offsets[0]),r=ravineAt(a+3,offsets[0]);
        for(size_t k=1;k<std::size(offsets);k++){
            float d=offsets[k];
            V l1=ravineAt(a,d),r1=ravineAt(a+3,d);
            if(s.visible((l+l1+r+r1)*.25f,16.f))s.quad(l,r,r1,l1,earth);
            l=l1;r=r1;
        }
    }
    for(int a=-1460;a<-1214;a+=3)for(int j=0;j<18;j++){
        Random random(int(uint32_t(a)*0x73115bdu+j*0x18ed4bu));
        float station=a+random(0,3);
        float lateral=j*3.6f+random(-34.f,-30.38f);
        float h=random(7.5f,19.4f);
        float clearance=fmodf(fabsf(station+1448.f),27.f);
        if(std::min(clearance,27.f-clearance)<3.1f&&fabsf(lateral)<6.7f)continue;
        V p=ravineAt(station,lateral)-UP*.42f;
        if(!s.visible(p+UP*(h*.51f),h*.69f))continue;
        float cap=road(station).p.y-p.y;
        if(fabsf(lateral)<9.f)h=std::min(h,cap-3.22f);
        if(lateral>0)h=std::min(h,cap+1.48f+std::min(lateral*.32f,5.14f));
        if(h<1.6f)continue;
        int seed=int(hash32(uint32_t(a)*1773137u+uint32_t(j)*211u));
        if(lateral<2&&random()<.14f)continue;
        cedar(s,p,h,random(.11f,.205f),seed,.076f,true);
    }
}

inline void spur(Scene&s){
    if(!between(s.car[0].station,-1720,-1070))return;
    const Road q=road(-1470.f);
    V r=q.r,f=norm(cross(r,UP));
    auto site=[&](float x,float z){
        float cut=std::max(0.f,z-13.3f);
        float slope=17.4f+x*.487f+cut*.61f;
        float ridges=fb(x*.067f,z*.039f,785);
        return q.p+r*x+f*z+UP*((ridges-.5f)*13.6f-slope);
    };
    Mat stone=mineral(rgb(0x423d32),BASALT,.32f);
    for(int z=-76;z<=60;z+=4){
        for(int x=17;x<=128;x+=4){
            V p=site(x,z);
            if(!s.visible(p,24.f))continue;
            s.quad(p,site(x+4,z),site(x+4,z+4),site(x,z+4),stone);
            int seed=int(hash32(uint32_t(x)*71993u+uint32_t(z)*0x7365321u));
            Random random(seed);
            float h=random(8.f,18.6f);
            V root=site(x+random(0,4),z+random(0,4))-UP*.66f;
            if(!s.visible(root+UP*h*.45f,h*.64f))continue;
            cedar(s,root,h,random(.12f,.23f),seed,-.02f,true);
        }
    }
}
} // namespace forest
