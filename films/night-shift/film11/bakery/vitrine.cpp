#include "catalogue.h"
#include "visitors.h"
namespace pompeii {
void gallerySet(const Pen&world,const Beat&a){
    if(a.shot==NAME||a.shot==COAL)return;
    const Pen p=world.shift({-6.523f,0,0});
    stand(world);
    if(a.shot==CASE)people(world,a);
    M graphite({.0177,.0221,.0242},.061,.757,PLINTH),frame=M({.057,.061,.064},.77,.291,CASEBAR);
    M cavity({.0021,.0023,.0027},.1,.85,RAW),steel({.198,.211,.209},.826,.218,CASEBAR);
    // A low, padded mount. The pad and the dark channel both stop short of
    // the glass so the return of its second surface can be seen at the edge.
    p.shift(at({0,-.276,0})*rx(-pi*.5f)).bevel({},{37.414f,32.417f,.552f},.271f,.072f,graphite,graphite.dim(.86f));
    p.shift(at({0,-.736f,0})*rx(-pi*.5f)).bevel({},{38.417f,33.027f,.37f},.141f,.056f,frame,steel.dim(.17f));
    p.box({0,-1.189f,0},{41.418f,.554f,36.419f},graphite.dim(.478f));
    p.box({0,-1.82f,0},{45.92f,.777f,40.901f},cavity);
    p.box({0,-2.631f,0},{46.019f,.917f,40.973f},frame.dim(.611f));
    p.box({0,-3.161f,0},{44.657f,.319f,39.71f},cavity);
    p.box({0,-32.424f,0},{43.17f,58.271f,38.21f},M({.023,.024,.025},.235,.546,WALL));
    for(int s:{-1,1}){
        p.box({s*22.741f,-1.412f,0},{.431f,.371f,40.731f},frame);
        p.box({0,-1.413f,s*20.089f},{45.798f,.371f,.433f},frame);
        p.box({0,-1.281f,s*20.308f},{45.803f,.048f,.049f},steel);
        p.box({s*21.433f,-1.347f,0},{.263f,.291f,37.923f},frame.dim(.713f));
        p.box({0,-1.354f,s*18.789f},{43.131f,.277f,.239f},frame.dim(.751f));
        for(int t:{-1,1}){
            auto q=p.shift(at({s*22.169f,-.82f,t*19.919f})*ry((s+t)*pi*.5f));
            q.bevel({},{.784f,1.388f,.597f},.109f,.044f,frame,steel.dim(.37f));
            q.shift({0,.137f,.297f}).ring(.013f,.168f,0,.081f,steel.dim(.594f),28,.021f);
            q.shift(at({0,.137f,.329f})*rz(.73f*s-.38f*t)).box({},{.279f,.047f,.045f},cavity);
        }
    }
    Rand g{8269291};
    for(int i=0;i<163;i++){
        float t=g(-pi,pi),r=g(8.11f,13.951f),width=g(.003f,.037f);
        if(i%13==0)width*=2.318f;
        auto q=world.shift(at(ground(t)*r)*ry(t));
        q.bulb({},{width*1.42f,width*.784f,width},M({.027,.021,.016},.03,.796,GRIT).dim(g(.57f,1.81f)),5,4);
    }
    if(a.shot==RELIC){
        p.box({0,-44.8f,-8},{392,5.5f,417.3f},M({.0023,.0031,.0047},0,.984,WALL));
        p.box({0,34.12f,-69},{345,184,6},M({.003,.004,.005},0,.92,WALL));
        return;
    }
    const M room({.516,.419,.326},.014,.741,MARBLE),obelisk({.031,.038,.045},.13,.57,WALL);
    p.box({0,-68.69f,-71},{560,9.184f,411},room.dim(.712f));
    p.box({0,3.11f,-171.8f},{466,183.77f,15.8f},room.dim(.692f));
    auto wing=p.shift({-65.06f,-34.78f,-59.38f});
    wing.box({},{78.3f,58.642f,41.114f},obelisk);
    wing.box({0,29.618f,0},{80.937f,.891f,42.517f},frame);
    for(int k:{-1,1}){
        wing.box({38.1f*k,48.7f,19.733f},{.539f,38.6f,.577f},steel.dim(.691f));
        p.box({55.346f*k,-1.658f,-117.8f},{13.771f,132.877f,16.37f},room.dim(.518f));
        p.box({69.87f*k,7.97f,-97.13f},{5.24f,114.317f,2.129f},obelisk);
    }
    // A patch of high atrium daylight and the stone returns at the far end.
    p.box({-19.437f,11.926f,-154.8f},{37.881f,133.36f,3.114f},M({1.02,.893,.673},0,.81,SHADE,.893f));
    for(int i=0;i<5;i++)p.box({-37.1f+8.88f*i,11.92f,-151.119f},{.683f,92.14f,4.778f},frame.dim(.417f));
    for(int j=0;j<5;j++)p.box({-20.11f,-32.744f+19*j,-151.86f},{33.64f,.47f,4.777f},frame.dim(.527f));
    // Finer warm returns in the occupied room beyond the clear case.
    for(int i=0;i<2;i++){
        float cx=i?95.8f:26.1f;
        p.box({cx,14.4f,-145.56f},{22.913f,126.34f,5.44f},M({.926f,.797f,.588f},0,.88f,SHADE,.674f));
        for(float v:{-9.9f,1.12f,10.7f})p.box({cx+v,16.54f,-142.337f},{.941f,123.1f,1.98f},frame);
        for(int k=0;k<7;k++)p.box({cx,-47.f+17.125f*k,-142.391f},{22.924f,.569f,1.89f},frame);
    }
    for(float x:{-58.83f,3.25f,68.9f}){
        p.box({x,22.68f,-141.15f},{6.23f,136.32f,6.178f},room);
        p.box({x,22.49f,-137.872f},{7.211f,138.31f,1.08f},plaster.dim(.474f));
        p.box({x,23.049f,-136.481f},{1.779f,136.81f,.713f},brass.dim(.549f));
    }
    auto pedestal=p.shift({46.4f,-38.148f,-54.79f});
    pedestal.box({},{26.84f,53.563f,31.938f},obelisk);
    pedestal.box({0,27.702f,0},{29.371f,.843f,34.363f},frame);
    pedestal.box({0,27.963f,0},{27.433f,.639f,33.291f},room.dim(.631f));
    // Two neighbouring exhibits. Only the cut edges of their vitrines
    // and some out-of-focus shapes show up between the moving mullions.
    auto display=[&](V centre,float turn){
        auto d=p.local(at(centre)*ry(turn));
        const M earthen({.099f,.075f,.059f},.173f,.734f,WALL);
        const M paper({.439f,.45f,.437f},.02f,.91f,WALL);
        d.box({0,.207f,0},{13.83f,.414f,11.606f},room.dim(.493f));
        if(centre.x<0) {
            d.profile({{.02f,.429f},{2.317f,.422f},{2.374f,.844f},{2.044f,.961f},
                {2.191f,1.276f},{3.157f,1.476f},{4.617f,1.961f},{5.571f,2.957f},
                {5.624f,3.713f},{5.468f,4.113f},{5.76f,4.371f},{5.773f,4.603f},
                {5.653f,4.771f},{5.253f,4.692f},{5.182f,4.426f},{5.327f,3.881f},
                {5.286f,3.071f},{4.572f,2.219f},{2.673f,1.751f},{0,1.541f}},earthen,48,.029f);
            for(int q:{-1,1}){
                d.rope({q*5.016f,3.11f,1.361f},{q*7.877f,3.706f,2.77f},
                       {q*7.736f,3.917f,-2.381f},{q*5.337f,3.085f,-.982f},.176f,earthen,14,6);
            }
        }else{
            M patina({.046f,.065f,.059f},.348f,.496f,WALL);
            d.profile({{.03f,.417f},{2.448f,.417f},{2.511f,.701f},{2.282f,.849f},
               {3.462f,1.12f},{4.437f,1.872f},{4.518f,2.32f},{3.599f,2.607f},
               {2.734f,2.871f},{1.043f,2.931f},{.951f,2.716f},{.989f,2.086f},
               {.631f,1.715f},{.027f,1.633f}},patina,48,.035f);
            d.rope({3.056f,2.124f,0},{5.471f,2.77f,.107f},
                   {4.704f,6.913f,.092f},{1.994f,2.637f,.1f},.223f,patina,15,8);
            d.shift(ry(.271f)).bulb({-4.416f,1.811f,0},{2.088f,.623f,1.217f},patina,28,9);
        }
        auto stand=d.shift(at({.793f,1.163f,7.211f})*rx(-1.075f));
        for(float q:{-1.77f,1.77f})d.box({.793f+q,.539f,7.234f},{.089f,1.076f,1.378f},frame);
        stand.box({},{7.417f,2.533f,.143f},frame);
        stand.box({0,0,.091f},{7.288f,2.397f,.041f},paper);
        for(int l=0;l<5;l++){
            float width=6.356f-noise(l,87)*2.815f;
            stand.box({-3.142f+.5f*width,.742f-.341f*l,.122f},{width,l==0?.195f:.09f,.034f},obelisk);
        }
    };
    display({-43.936f,-4.705f,-52.697f},.144f);
    display({41.118f,-9.861f,-54.251f},-.347f);
    for(float z:{-39.63f,-77.93f}){
        wing.box({0,68.168f,z+59.38f},{77.46f,.246f,.281f},steel.dim(.631f));
        wing.box({0,30.106f,z+59.38f},{77.46f,.181f,.213f},steel.dim(.386f));
    }
    for(int side:{-1,1}) {
        pedestal.box({side*12.973f,43.14f,15.974f},{.262f,29.882f,.322f},steel.dim(.453f));
        pedestal.box({side*12.973f,43.14f,-15.974f},{.262f,29.882f,.322f},steel.dim(.453f));
    }
}
}
