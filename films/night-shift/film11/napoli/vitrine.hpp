#pragma once
#include "model.hpp"
#include "impression.hpp"
namespace salone {
// Herculaneum. The mesh, die, skin charts, cuts, blisters and individual
// fragments come directly from the bread in the bakery. We retain the
// seal's dense tessellation for the entire trip out into the room.
struct Original {
    baker::Request request=carbon();
    baker::Mesh bread;
    Basis bed=loafPose();
    void build(Scene& s){
        baker::bread(bread,request);
        s.object=51;
        std::vector<std::pair<V,V>> form;form.reserve(bread.verts.size());
        for(auto& v:bread.verts)form.emplace_back(bed.point(convert(v.p)*10),bed.dir(convert(v.n)));
        int j=0;
        for(auto& f:bread.tris){
            auto& a=form[f.i];auto& b=form[f.j];auto& c=form[f.k];
            s.tri(a.first,b.first,c.first,a.second,b.second,c.second,{V(.03f),.66f,0,K_COAL,j++});
        }
        s.loafLast=int(s.tris.size());
    }
    baker::Surface surface(const Hit& h,int n) const{
        auto f=bread.tris[n];auto& x=bread.verts[f.i];auto& y=bread.verts[f.j];auto& z=bread.verts[f.k];
        float a=1-h.u-h.v,b=h.u,c=h.v;
        baker::Vertex v{x.p*a+y.p*b+z.p*c,norm(x.n*a+y.n*b+z.n*c),x.a*a+y.a*b+z.a*c,x.b*a+y.b*b+z.b*c};
        float spread=std::min(2.1f,1.f/std::sqrt(.14f+std::abs(dot(h.view,h.n))));
        return baker::crust(v,request,h.pixel*.094f*spread);
    }
};
inline Mat graphite(){return Mat({.025f,.0307f,.0328f},.576f,.16f,K_SLATE);}
inline Mat aluminium(){return Mat({.307f,.342f,.355f},.39f,.8f,K_STEEL);}
inline Mat brass(){return Mat({.306f,.185f,.082f},.309f,.86f,K_BRASS);}
inline Mat inkMetal(){return Mat({.0181f,.0211f,.0233f},.38f,.49f,K_STEEL);}
inline Mat felt(){return Mat({.025f,.024f,.021f},.875f,0,K_FELT);}
inline void screw(Brush q,V p,float diameter,Mat finish,float direction=0){
    auto h=q.at(p).over(yaw(direction));
    h.disc(diameter*.5f,.0f,diameter*.21f,finish,22,diameter*.064f);
    h.solid({0,diameter*.106f,0},{diameter*.799f,diameter*.023f,diameter*.095f},inkMetal().dim(.14f));
}
inline void museumCard(Brush w){
    auto p=w.over(cardFace());
    Mat backing=paint(0x433431,K_BRASS,.499f,.622f);
    Mat spacer=paint(0x242526,K_FELT,.96f);
    Mat lip=brass().dim(.708f);
    float height=cardCentre.y-cardH*.5f*cardFace().u.y;
    w.s.object=52;
    // The powder-coated return is folded around a drilled shoe. It
    // anchors both the paper and its backing in the cabinet itself.
    auto foot=w.at(cardCentre.x,0,cardCentre.z);
    foot.bevel({0,1.22f,9},{165.7f,2.44f,41.2f},.64f,backing);
    foot.bevel({0,2.82f,5.1f},{164.3f,.76f,31.6f},.21f,spacer);
    float start=3.83f,span=height+.39f-start;
    foot.bevel({0,start+.5f*span,-1.6f},{155.4f,span,14.48f},.48f,backing);
    foot.bevel({0,3.66f,-10.3f},{161.32f,.93f,1.04f},.21f,lip);
    foot.bevel({0,3.49f,1.31f},{152.3f,.711f,8.12f},.072f,spacer);
    foot.bevel({0,2.06f,-9.78f},{155.72f,1.72f,6.98f},.441f,backing);
    foot.bevel({0,height-.28f,-1.8f},{167.9f,1.14f,12.46f},.369f,backing);
    for(int side:{-1,1}){
        float x=65.5f*side;
        p.bevel({x,-16.64f,4.81f},{10,67.9f,2.88f},.38f,backing);
        w.line(p(x,-10.77f,4.43f),foot(x,2.38f,24.8f),1.71f,backing);
        screw(foot,{x,2.47f,26.01f},4.62f,lip,1.27f*side);
    }
    p.bevel({0,-.04f,2.73f},{cardW+1.35f,cardH+1.31f,2.81f},.28f,backing);
    p.bevel({0,0,1.18f},{cardW+.16f,cardH+.16f,.303f},.035f,spacer);
    // Integral physical edge of the rag paper. No lens-dependent offset.
    p.bevel({0,0,.531f},{cardW,cardH,1.054f},.341f,paint(0xcebea0,K_PAPER,.879f));
    // Four pressed arrises. At normal incidence their tiny bevel and
    // the warm cut pulp are still visible without tipping the face.
    for(int side:{-1,1}){
        auto cut=paint(0xbdb198,K_PAPER,.854f);
        p.bevel({side*(cardW*.5f-.118f),0,.163f},{.231f,cardH-.267f,.284f},.107f,cut);
        p.bevel({0,side*(cardH*.5f-.112f),.178f},{cardW-.297f,.216f,.293f},.103f,cut);
    }
    auto q=p.at(0,0,-.018f);float x=cardW*.5f-.333f,y=cardH*.5f-.333f;
    q.quad({-x,y,0},{x,y,0},{x,-y,0},{-x,-y,0},Mat(V(.7f),.92f,0,K_LABEL));
    // Two unobtrusive retainers catch the lower edge without entering the text.
    p.bevel({0,-cardH*.5f-.27f,.8f},{cardW+.21f,.73f,3.64f},.156f,lip);
    for(int side:{-1,1}){
        auto clip=p.at(side*66.2f,-cardH*.5f,-.29f);
        clip.bevel({0,.418f,0},{5.17f,1.81f,.51f},.127f,lip);
    }
}
inline void cradle(Brush w){
    w.s.object=53;
    auto q=w.over(loafPose());
    q.at(0,-.5f,0).disc(73.3f,0,1.02f,felt().dim(.59f),144,.24f);
    q.disc(74.7f,-2.813f,3.66f,inkMetal(),144,.461f);
    q.ring(74.27f,-2.56f,.443f,graphite(),124,7);
    auto g=w.at(93,0,8).over(yaw(-.108f));
    g.disc(69.4f,1.85f,3.7f,inkMetal().dim(.42f),136,.458f);
    // Closed wedge underneath the tilted saddle, locked into the disk.
    g.fabric(128,2,inkMetal().dim(.72f),[&](float u,float v){
        V d={61.52f*cosf(TAU*u),0,61.52f*sinf(TAU*u)};
        d.y=mix(3.6f,21.46f+.2216f*d.z,v);return d;
    });
    Rand rnd{0x12ee71d1u};
    for(int i=0;i<91;i++){
        float a=rnd(0,TAU),r=rnd(96.2f,115.7f);
        V p={93+cosf(a)*r,.078f,8+sinf(a)*r};
        float size=rnd(.066f,.47f);if(i%13==3)size*=1.38f;
        w.ball(p,{size*.74f,size*.519f,size},felt().dim(rnd(.46f,1.07f)),6,4);
    }
}
inline void cabinet(Scene& s){
    Brush w{s,{}};
    museumCard(w);cradle(w);s.object=54;
    Mat suede=Mat({.024f,.0311f,.0328f},.75f,.09f,K_SUEDE);
    Mat charcoal=graphite(),trim=inkMetal(),edge=aluminium().dim(.447f),gap=felt().dim(.164f);
    w.bevel({-1,-2,0},{459.88f,4,334},1.36f,suede);
    w.bevel({-1,-5.81f,0},{468,3.62f,342},.641f,trim);
    w.bevel({-1,-8.36f,0},{479.8f,3.72f,353.87f},.646f,gap);
    w.bevel({-1,-13.34f,-1.5f},{502.48f,7.53f,382.9f},1.11f,charcoal);
    w.bevel({-1,-18.42f,-1.5f},{507.8f,2.85f,388.22f},.734f,edge);
    w.bevel({-1,-25.72f,-1.5f},{513.2f,12.4f,394.3f},1.56f,charcoal);
    w.bevel({-1,-35.69f,-1.5f},{503.34f,8.01f,384.32f},.52f,gap);
    w.bevel({-1,-44.31f,-1.5f},{500.61f,11.1f,382.3f},.85f,trim);
    w.bevel({-1,-555,-1.5f},{485.14f,1018.26f,368.66f},2.53f,Mat({.0291f,.0324f,.0352f},.664f,.04f,K_BASALT));
    w.bevel({-1,-1076,-1.5f},{453.15f,28.f,344.84f},1.83f,charcoal);
    auto rail=[&](Brush q,float length){
        q.bevel({0,-6.60f,-1.1f},{length,6.77f,9.48f},.54f,trim);
        q.bevel({0,-8.7f,-7.24f},{length,3.45f,2.91f},.34f,edge);
        q.bevel({0,-4.3f,8.29f},{length,10.57f,3.71f},.44f,trim);
        q.bevel({0,.72f,8.12f},{length,1.031f,3.42f},.207f,edge);
        q.bevel({0,-3.9f,12.75f},{length,4.037f,5.332f},.28f,charcoal);
        for(int i:{-1,1}){
            auto h=q.at((length*.5f-16)*i,0,-5.74f);
            h.bevel({0,-5.44f,0},{13.11f,8.63f,5.17f},.67f,inkMetal());
            screw(h.over(pitch(-PI*.5f)),{0,2.55f,-5.52f},4.28f,edge,.37f*i);
        }
    };
    rail(w.at(-1,0,front),496);
    rail(w.at(-1,0,back).over(yaw(PI)),496);
    rail(w.at(wallL,0,-1.5f).over(yaw(PI*.5f)),361);
    rail(w.at(wallR,0,-1.5f).over(yaw(-PI*.5f)),361);
    // Retaining corners. The laminated sheets, silicone joints and the
    // flint-green cut edges are evaluated optically, not painted here.
    s.shadow=false;
    for(float x:{wallL,wallR})for(float z:{front,back}){
        auto h=w.at(x,0,z);
        h.bevel({0,.85f,0},{4.57f,9.84f,4.7f},.38f,trim);
    }
    s.shadow=true;s.caseLast=int(s.tris.size());
}
}
