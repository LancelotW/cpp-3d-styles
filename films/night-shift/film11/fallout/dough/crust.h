#pragma once
namespace baker::dough {
// Shallow bands where flour was lifted from the dough before the die touched it.
inline float fingertip(float x,float y,float drift,float granule){
    float r2=x*x+1.671f*y*y;
    if(r2>1.09f)return 0;
    float r=x+.059f*drift+.141f*y*y+.014f;
    float h=y*1.133f+.305f*sq(x)+.013f*drift;
    float ridges=len(r*.779f,h+.086f*sqrtf(.018f+fabsf(x+.51f*y)))+.27f*h;
    float forks=atan2f(h-.093f,r+.24f)-atan2f(h-.168f,r+.196f);
    float phase=ridges*134.1f+3.19f*drift+.471f*granule+atan2f(h,r)+forks;
    float thumb=smooth(1.077f,.192f,r2)*smooth(.061f,.19f,ridges);
    return thumb*(.303f+.697f*smooth(-.81f,.667f,sinf(phase)))*smooth(-.58f,.433f,granule+.31f);
}
struct Coating {
    Pigment skin,tooth;
    static Coating read(float x,float z,float f){
        const auto &s=dough::skin();
        Pigment p=s.at(x,z,f),a=s.at(2.354f*x+3.06f*z+.316f,2.354f*z-3.06f*x+.61f,f*3.86f);
        float u=a.du;
        a.du=.611f*u-.792f*a.dv;a.dv=.792f*u+.611f*a.dv;
        return {p,a};
    }
    float dx()const{return skin.du+tooth.du*.793f;}
    float dy()const{return skin.dv+tooth.dv*.793f;}
    void add(const Coating& c,float t){
        skin=Skin::blend(skin,c.skin,t);tooth=Skin::blend(tooth,c.tooth,t);
    }
};
inline V maillard(float roast){
    V straw(.684f,.368f,.121f),honey(.486f,.18f,.036f),russet(.257f,.064f,.011f),burnt(.077f,.012f,.0037f);
    V c=mix(straw,honey,smooth(-.14f,.493f,roast));
    c=mix(c,russet,smooth(.296f,.763f,roast));
    return mix(c,burnt,smooth(.704f,1.038f,roast));
}
inline V bump(V n,float u,float v,float dx,float dy){
    float g=1.f/sqrtf(u*u+v*v+.000001f);
    float a=u*g,b=v*g;
    V radial=norm(cross(V(b,0,-a),n));
    V circum=cross(n,radial);
    return norm(n-radial*(dx*a+dy*b)-circum*(dx*b-dy*a));
}
}
namespace baker::dough {
enum Finish {DOUGH,RISING,BROWN,CARBON};
template<Finish stage>
static inline Surface finish(Vertex v,const Request&r,float footprint){
    constexpr bool oldCrust=stage==CARBON;
    float u=v.a.x,y=v.a.y,t=v.a.z;
    float wafer=bell((t-16.f)/1.967f);
    float ditch=clamp(v.b.x),stamp=clamp(v.b.y),letter=clamp((v.b.y-1)*1.476f);
    float peel=oldCrust&&t<10.8f ? 0.f : clamp(v.b.z);
    float damage=oldCrust?clamp(v.b.z):0.f,old=oldCrust?1.f:0.f;
    float q=stage==DOUGH?0.f:stage==RISING?clamp(r.bake):1.f;
    float seed=(r.hero-1)*19.711f;
    // Warp the patch on the dough, before baking, so that a coherent skin
    // survives the large oven spring and the later loss of water.
    auto& wash=washes();
    float blot=wash.deep.read(u*.616f+.132f*y+seed,y*.667f-.136f*u);
    float cloud=wash.light.read(u*.361f-.269f*y,y*.39f+.257f*u-seed);
    float mottling=wash.trace.read(1.488f*u+.209f*blot,1.36f*y+.337f*cloud+seed);
    float x=u+seed+.061f*blot+.052f*mottling;
    float z=y+.082f*cloud-.044f*mottling;
    Coating crust=Coating::read(x,z,footprint);
    float du=crust.dx(),dv=crust.dy();
    float bank=smooth(.739f,.246f,fabsf(v.n.y))*smooth(12.44f,10.669f,t);
    V steep;
    // Texture a vertical fracture across its banks, independent of the flat
    // chart. The side of an impressed letter has its own very thin skin.
    if(bank>.001f){
        Rise rise(r);
        float u0=v.p.x/rise.sx+.038f*blot,v0=v.p.z/rise.sx-.083f*mottling;
        float h=v.p.y/rise.sy-.103f*cloud+.024f*mottling;
        float f=1.159f*footprint;
        float w=smooth(.16f,.813f,fabsf(v.n.x)/(fabsf(v.n.x)+fabsf(v.n.z)+.001f));
        Coating left{},right{};
        if(w>.0001f)left=Coating::read(v0*.971f+.267f,h+.829f,f);
        if(w<.9999f)right=Coating::read(u0*1.09f-2.989f,h+2.983f,f);
        steep=V(right.dx(),right.dy(),0)*(1-w)+V(0,left.dy(),left.dx())*w;
        right.add(left,w);
        crust.add(right,bank);
    }
    const auto&p=crust.skin;const auto&d=crust.tooth;
    float fineScale=smooth(.059f,.013f,footprint);
    float grit=p.chaff+.634f*d.chaff+.317f*d.toast;
    float domes=p.vesicle+.64f*d.vesicle;
    float pore=clamp(p.pore+d.pore*.916f)*(.204f+.714f*q)*(1-.427f*stamp*(1-q));
    if constexpr(oldCrust){
        float broken=smooth(.381f,.641f,d.chaff*.873f+.578f*d.toast+.744f*p.pore+.419f*domes);
        pore=clamp(pore+damage*(.67f*broken+1.173f*d.pore));
    }
    float bran=p.bran+.623f*d.bran;
    float crumb=.436f*mottling+.733f*p.toast+.339f*d.toast+.204f*grit;
    auto strike=(r.hero==1&&q>.001f)?lines().read(u,y):Fissures::Split{};
    float fissure=strike.shadow,split=q*q*(.187f+.813f*old);
    float bake=smooth(.037f,1.004f,q+(.078f*blot+.117f*mottling+.079f*crumb)*q*(1-q)*4);
    float open=clamp(ditch+.351f*wafer+.524f*damage+.941f*peel);
    // A film of stretched dough shines through the flour in interrupted
    // bands. Stretch is strongest where the air has pushed through a score.
    float scatter=0,pulled=0,crumbFace=0,film=0,wrinkle=0,lightGrain=0;
    if constexpr(!oldCrust){
        float pressure=wash.deep.read(.793f*u-.57f*y+4.46f,
                             .694f*y+.459f*u+.047f*crumb);
        float fingertips=wash.light.read(.389f*u+.48f*y+.033f*blot,
                                   1.163f*y-1.53f*u+.123f*mottling);
        float brush=wash.trace.read(1.084f*u-.523f*y+.12f*pressure,
                                    4.83f*y+2.6f*u+.167f*mottling+.09f*cloud);
        float skin=smooth(-.109f,.538f,.439f*cloud-.474f*blot+.318f*mottling+.131f*pressure);
        scatter=.281f*pressure+.265f*fingertips+.137f*brush+.193f*grit+.111f*domes;
        float flourBank=clamp(.68f*skin+.66f*smooth(.117f,.696f,scatter+.47f*cloud-.07f*blot));
        float veil=smooth(-.25f,.73f,flourBank+.053f*d.toast+.24f*p.chaff+.17f*brush);
        film=clamp((1-veil)*(.37f+.56f*smooth(-.64f,.711f,fingertips+.25f*pressure))+
                      .28f*stamp+.26f*domes)*(1-.55f*bank);
        pulled=clamp(.49f*peel+.411f*ditch+.28f*wafer+.437f*(.51f*peel+.54f*ditch)*brush);
        float apron=smooth(.309f,.652f,wafer+.204f*blot+.143f*mottling+.14f*p.toast);
        float breach=clamp(.48f*apron+1.142f*peel+.353f*ditch);
        float fresh=clamp(breach*(.91f+.331f*pressure+.317f*cloud+.414f*mottling+.281f*brush+.131f*grit));
        crumbFace=smooth(.023f,.767f,fresh)*smooth(.066f,.57f,bake);
        float fiber=smooth(.131f,.64f,.526f*p.toast+.717f*p.vesicle+.592f*d.toast+.361f*brush+.338f*grit);
        wrinkle=crumbFace*clamp(fiber+.46f*domes);
        lightGrain=smooth(.069f,.69f,scatter+.115f*p.chaff+.151f*p.toast+.352f*veil+.378f*cloud);
        pore=clamp(pore*(1+.54f*crumbFace)+.55f*wrinkle*fiber);
    }
    float micro=(.51f+.576f*bake+.291f*old)*(.94f-.289f*stamp+.296f*open+.34f*wrinkle);
    micro*=1-.231f*film*(1-bake);
    // The lifted rim casts a warm, thin shadow on sheltered crumb. In the
    // open furrow, a bubble is a hollow with a few bright flakes at its edge.
    float caps=0,pocket=0,lip=0;
    if constexpr(!oldCrust&&stage!=DOUGH){
        if(q>.019f&&bank<.999f){
            auto bubble=airPockets().read(u+seed,y-.719f*seed,footprint);
            float set=smooth(.138f,.779f,q+.109f*blot-.068f*mottling)*(1-.719f*stamp)*(1-.64f*bank);
            float lid=smooth(.21f,.84f,.329f*blot+.4f*mottling+.323f*p.toast+.217f*grit+.481f);
            float sun=.736f-.231f*smooth(14.1f,19.75f,t)+.204f*lid;
            float face=set*(.793f+.257f*mottling-.104f*cloud)*sun;
            caps=bubble.curve*face;
            lip=clamp(bubble.rim*set);
            pocket=clamp((bubble.hole*(.353f+.536f*sun)+.714f*crumbFace*bubble.curve)*set);
            float direction=set*(1.021f-1.879f*crumbFace);
            du+=direction*bubble.du;
            dv+=direction*bubble.dv;
            pore=clamp(pore+(.327f+.438f*crumbFace)*pocket);
        }
    }
    if constexpr(oldCrust){
        // A broken blister still has a thin, glossy carbon rim. The same
        // pockets once seen in the oven are now visible under their skins.
        auto bubble=airPockets().read(u+seed,y-.719f*seed,footprint);
        float bare=clamp(damage+.671f*ditch+.32f*wafer+.381f*fissure);
        float film=(1-.822f*stamp)*(1-.66f*bank);
        float breakage=smooth(.091f,.784f,.371f*grit+.36f*crumb+.417f*blot+.79f*bare);
        float cracked=film*(.457f+.542f*breakage);
        caps=clamp(bubble.curve*cracked);
        pocket=clamp((bubble.hole+.621f*breakage*bubble.curve)*cracked);
        lip=clamp(bubble.rim*film*(.46f+.538f*breakage));
        float direction=film*(.446f-.781f*breakage);
        du+=direction*bubble.du;
        dv+=direction*bubble.dv;
        pore=clamp(pore+.617f*pocket);
    }
    // The fine banks of a crack bridge the gaps between the vertices.
    float slope=split*(.131f+.278f*fineScale);
    V n=bump(v.n,u,y,du*micro-strike.dx*slope,dv*micro-strike.dy*slope);
    if(bank>.001f){
        V side=norm(v.n-(steep-v.n*dot(steep,v.n))*(micro*1.317f));
        n=norm(mix(n,side,bank));
    }
    float ambient=1-.361f*ditch-.304f*wafer-(.176f+.147f*(1-q))*letter-.092f*stamp-.344f*peel;
    ambient*=1-.473f*pore-.11f*damage;
    ambient*=1-.673f*fissure*split;
    if constexpr(!oldCrust){
        // The shallow belt is cloth-compressed skin. Openings in it scatter
        // warm light back across the split instead of drawing a black ring.
        ambient=clamp(ambient+(.151f+.113f*(1-bake))*wafer+.157f*peel+.124f*crumbFace+.14f*(1-bake)*letter);
    }
    ambient=max(.109f,ambient);
    if constexpr(oldCrust){
        float body=.346f*p.toast+.196f*mottling+.229f*blot+.169f*cloud;
        float ash=smooth(.341f,.941f,.513f*grit+.431f*p.toast+.261f*mottling-.113f*blot+.62f*bran);
        float flake=smooth(.267f,.819f,.347f*crumb+.762f*domes+.577f*bran);
        float coal=(.898f+.496f*body+.213f*grit+.113f*bran-.233f*damage+.021f*stamp);
        float grainBreak=(.581f*p.h+.363f*d.h)*(.779f-.217f*stamp+.237f*damage);
        coal=max(.243f,coal)*(1-.419f*pore-.352f*fissure)*(1-grainBreak);
        V c=mix(V(.0241f,.0218f,.0199f),V(.0387f,.0319f,.0236f),smooth(.141f,.617f,body*.76f+cloud*.211f));
        c=mix(c,V(.067f,.0673f,.063f),ash*.829f);
        c=mix(c,V(.041f,.0392f,.0371f),flake*.631f);
        float gloss=.748f+.071f*grit-.069f*body-.158f*domes-.149f*flake+
                    .084f*fissure+.063f*damage+.143f*grainBreak;
        float chips=clamp(.53f*lip+.32f*caps+.28f*flake+.19f*damage);
        float hard=smooth(.271f,.797f,.364f*crumb+.33f*grit+.616f*bran+.244f*damage);
        coal*=1-.169f*pocket-.096f*caps+.047f*ash;
        coal*=.941f+.073f*stamp+.117f*hard;
        c=mix(c,V(.071f,.067f,.061f),chips*(.29f+.673f*hard));
        gloss-=.166f*chips+.073f*hard;
        return {c*coal,n,min(.964f,max(.316f,gloss)),ambient};
    }
    float powder=.369f*cloud+.223f*blot+.441f*mottling+.533f*p.chaff+.434f*d.chaff-.189f*p.toast;
    float hand=0,starch=0,moist=0,sheet=0;
    if(q<.41f&&r.hero==1&&t<10.5f&&y>4.8f&&footprint<.029f){
        float dx=u-1.68f,dy=y-8.774f;
        hand+=.741f*fingertip(.738f*dx-.675f*dy,.675f*dx+.738f*dy,mottling,grit);
        dx=u+1.716f;dy=y-5.918f;
        hand+=fingertip(.817f*dx+.577f*dy,.577f*dx-.817f*dy,mottling,grit);
        hand*=smooth(.029f,.011f,footprint)*smooth(.41f,.149f,q)*(1-stamp);
        // Powder collects in the damp fold thrown up by the pressure plate.
        // The little directional streaks dry last, in the lee of the metal.
        float px=(u+.083f)*.899f,pz=(y-7.39f)*.917f;
        float edge=cutout(px,pz-.029f,2.642f,.916f,.14f);
        float ridge=bell((edge-.247f-.063f*blot-.057f*mottling)/.184f);
        float bare=bell((edge+.021f-.097f*blot-.022f*p.toast)/.101f);
        float warp=wash.deep.read(4.866f*px+1.951f*pz,2.092f*pz+.619f*px);
        float line=wash.light.read(1.723f*px+.563f*pz,13.91f*pz+4.77f*px+.776f*mottling);
        float drift=clamp(.579f+.45f*scatter+.262f*blot+.344f*warp+.271f*line);
        float slope=smooth(.31f,.09f,q)*smooth(.029f,.019f,footprint);
        starch=ridge*drift*slope;
        sheet=slope*clamp(.11f+.73f*ridge+.26f*stamp)*smooth(.084f,.679f,grit+.114f*warp);
        moist=slope*clamp(.421f*bare+.871f*(1-drift)*ridge+.297f*stamp*(.79f-.478f*line));
        film=clamp(film+.42f*moist-.39f*starch);
    }
    float flour=smooth(-.396f+.616f*bake,.359f+.387f*bake,
                 powder-.113f*ditch+.078f*blot-.306f*stamp+.329f*scatter+.198f*lightGrain);
    flour=clamp(.871f*flour+.136f*lightGrain+.069f*domes-.534f*hand+.528f*starch+.168f*sheet-.294f*moist);
    // Rolling the loaf onto a floured slab sweeps the underside clean in
    // broad curves. The powder left inside the creases sets paler than the
    // exposed, damp skin. It fractures in the same direction in the oven.
    float belt=smooth(9.23f,13.38f,t);
    float swept=0;
    if(belt>.001f||bake>.001f){
        float radius=len(u,y);
        float drift=radius+.158f*blot+.083f*mottling+.08f*cloud-.093f*u;
        float cross=wash.light.read(.423f*u-.279f*y+.17f*blot+seed,
                     5.918f*drift+.391f*cloud+.34f*mottling);
        float rake=wash.deep.read(.294f*u+.201f*y+.136f*cloud+.184f*mottling,
                     1.631f*drift-.366f*u+.097f*y+.238f*mottling+seed);
        swept=.538f*rake+.43f*cross+.127f*grit+.089f*bran;
        float filmDust=smooth(-.65f,.763f,.237f*powder+.847f*swept+.13f*peel+.129f*ditch-.204f*stamp);
        flour=mix(flour,filmDust,belt*.462f*(1-bake));
        film=clamp(film+belt*(.206f-.363f*flour+.162f*swept)*(1-bake));
    }
    float base=1-.122f*stamp-.047f*letter;
    V raw=V(.633f,.488f,.329f)*(base+.041f*blot+.079f*crumb+.053f*grit+.071f*lightGrain-.079f*moist);
    raw=mix(raw,V(.985f,.941f,.874f)*(1.f+.076f*grit),.918f*flour);
    raw*=1-.172f*hand;
    float browning=.531f+.216f*blot-.139f*cloud+.197f*crumb+.181f*domes-.046f*stamp-.037f*swept;
    browning-=pulled*(.37f-.216f*crumb);
    browning+=.237f*caps+.074f*lip+.151f*pocket;
    browning+=.118f*smooth(19.38f,22.721f,t);
    browning+=.087f*smooth(.31f,.657f,grit+.53f*domes+.416f*crumb)*(1-crumbFace);
    browning+=.157f*bell((t-13.89f)/1.819f)*(.681f-.297f*mottling);
    V hot=maillard(browning);
    V bakedDust=V(.728f,.512f,.302f)*(1+.191f*grit);
    V soft=V(.829f,.587f,.287f)*(1+.264f*grit-.327f*wrinkle-.309f*pore);
    hot=mix(hot,soft,.914f*crumbFace);
    float dry=smooth(-.287f,.726f,swept+.146f*grit+.17f*lightGrain-.141f*stamp);
    float dust=clamp(flour*(.257f+.373f*dry)+.074f*open*smooth(.011f,.623f,grit)+
                      .12f*smooth(.39f,.922f,swept+.19f*blot+.117f*crumb));
    hot=mix(hot,bakedDust,dust*max(.34f,1-.47f*caps-.427f*lip-.67f*pocket));
    hot*=max(.43f,1-.103f*caps-.091f*lip-.2f*pocket);
    float smoke=smooth(.45f,.913f,domes+.183f*crumb+.157f*blot-.241f*peel);
    hot*=1-.29f*smoke-.186f*p.h-.114f*d.h;
    hot*=1-.045f*bell((t-8.47f)/3.31f)+.081f*swept*crumbFace;
    V body=mix(raw,hot,bake);
    float fleck=clamp(-1.24f*bran)*(.641f+.359f*q);
    body=mix(body,V(.207f,.074f,.017f)*(.947f-.46f*bake),fleck*.763f);
    body=mix(body,mix(V(.84f,.696f,.477f),V(.733f,.408f,.124f),bake),clamp(bran)*.677f);
    body*=max(.31f,1.f-(.454f+.283f*bake)*pore+.041f*grit-.41f*fissure*split);
    float rough=.615f-.059f*bake+.216f*flour+.138f*open-.153f*domes+.069f*grit;
    rough-=film*(.417f-.391f*bake)+.151f*caps-.073f*lip+.166f*moist;
    return {body,n,min(.963f,max(.147f+.116f*bake,rough)),ambient};
}
}
namespace baker {
Surface crust(Vertex v,const Request&r,float footprint){
    using namespace dough;
    if(v.b.z<-.49f)return chaff(v,r.charred);
    if(r.charred)return finish<CARBON>(v,r,footprint);
    if(r.bake<=0)return finish<DOUGH>(v,r,footprint);
    if(r.bake>=1)return finish<BROWN>(v,r,footprint);
    return finish<RISING>(v,r,footprint);
}
}
