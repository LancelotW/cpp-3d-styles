#pragma once
#include "timeline.hpp"
#include "annals.hpp"

namespace arras {
struct Patrol {float pass,lane,mag,velocity,phase;int color,id;Role task;int stunt=0;};
inline constexpr Patrol hunt[]={
    // Two retainers seen in the gaps in the last charge.
    {4.687f,-608,1.391f,917,.087f,7,35,Role::Lance},
    {5.298f,-613,1.34f,990,.542f,4,36,Role::Lance},
    {-.31f,-232,2.13f,1300,.07f,1,17,Role::Falcon},
    {.276f,-175,2.246f,1365,.428f,3,29,Role::Sword,3},
    {.833f,-260,1.902f,1254,.44f,2,8,Role::Lance,4},
    {1.391f,-391,1.714f,1345,.55f,6,11,Role::Banner},
    {1.938f,-340,1.611f,1237,.765f,1,5,Role::Falcon,4},
    {2.441f,-406,1.62f,1037,.91f,4,27,Role::Sword},
    {2.985f,-122,2.031f,1211,.475f,3,13,Role::Lance,2},
    {3.738f,-311,1.825f,1235,.525f,6,3,Role::Trumpet,4},
    {4.383f,-346,1.718f,1193,.475f,5,6,Role::Banner},
    {5.01f,-226,1.934f,1000,.31f,2,19,Role::Sword,2},
    {5.612f,-521,1.5f,991,.69f,0,18,Role::Lance},
    {7.414f,-633,1.68f,1078,.35f,7,14,Role::Falcon,1},
    {7.945f,-583,1.81f,1021,.01f,0,7,Role::Banner,2},
    {8.618f,-607,1.61f,1031,.93f,2,24,Role::Lance},
    {9.024f,-513,1.934f,983,.52f,5,15,Role::Sword,1},
    {9.728f,-491,1.82f,958,.64f,3,26,Role::Trumpet},
    {10.49f,-375,1.72f,1071,.38f,4,7,Role::Falcon},
    {11.22f,-302,1.865f,889,.53f,6,38,Role::Banner,1}
};
// The second and seventh horses leap. Three more check and fold their
// knees as the two white paws stretch out toward them.
inline float checkStride(const Patrol& k,float dt){
    if(k.stunt==2)return bell(dt,-.424f,-.112f,.108f,.411f);
    if(k.stunt==3)return .69f*bell(dt,-.311f,-.101f,.067f,.26f);
    if(k.stunt==4)return .311f*bell(dt,-.387f,-.176f,.113f,.335f);
    return 0;
}
inline void troop(const Brush& world,const Movement& m,int near){
    if(m.t>12.5f)return;
    for(auto k:hunt){
        int depth=(k.id==29||k.id==13)?2:k.lane>-329?1:0;
        if(depth!=near)continue;
        float dt=m.t-k.pass;
        V ctr={at(k.pass).x-dt*k.velocity,k.lane};
        auto b=world.sub(ctr,k.mag,0,1,k.id*3135);
        if(!b.on({0,-323},679))continue;
        float phase=k.phase+dt*k.velocity/(688*k.mag);
        float surprise=bell(dt,-.731f,-.178f,.193f,.479f);
        float glance=bell(dt,-.711f,-.34f,.051f,.482f);
        float jump=checkStride(k,dt);
        auto h=Horse(b,k.color,k.task,k.id,m.t,phase,glance,jump,surprise*(k.stunt==0?.31f:.97f));
        knight(h);
    }
    if(near==1)m.hit.draw(world,m.t);
}
inline void trefoil(const Brush& b,float r,C a,C c,float flutter){
    for(int j=-1;j<=1;j++){
        V d=polar(-pi*.5f+j*.76f+flutter,r*(j==0?1.08f:.85f));
        b.lay(leaf({},d,r*.36f,j*r*.13f),j==0?c:a,ang(d),5,ink,4.5f,j+41);
        b.stem({{},d*.78f},j==0?pale:gold,4.47f);
    }
}
inline void tree(const Brush& world,V root,float size,int id,float t){
    auto b=world.sub(root,size,0,id%2?-1:1,id*31);
    if(!b.on({0,-378},539))return;
    float d=sin(t*2.85f+.37f*id);
    C a=id%3?green:woad,c=id%3==1?sage:straw;
    P bark=P{{-78,14}}.q({-48,-16},{-36,-95}).c({-17,-237},{-56,-431},{-27,-670})
           .l({16,-665}).c({18,-467},{-2,-184},{30,-61}).q({31,-21},{67,11});
    b.lay(bark,id%2?clay:moss,1.51f,6.47f,ink,5.5f,3);
    b.stem(P{{-44,-17}}.c({2,-261},{-35,-431},{-7,-640}),straw,8.1f,24);
    for(int i=0;i<3;i++){
        V base={-13.f,-186.f-145*i};
        for(int j:{-1,1}){
            float x=(217.f-18.f*i)*j;
            V end={x,base.y-122.f+14*d+i*3.f+21.f*j};
            P limb=P{base}.c(base+V{76.f*j,-9},end+V{17.f*j,120},end);
            b.stem(limb,ink,24.1f,31);b.stem(limb,a,16.3f,27);
            b.stem(limb,straw,4.61f,17);
            auto cl=b.sub(end,1,j*.57f+d*.069f,1,28*i+j);
            trefoil(cl,84.f-i*5,a,c,.16f*d);
            V fruit=Length(limb).at(139);
            b.stem(P{fruit}.q(fruit+V{12,35},fruit+V{-5,56}),green,6.2f);
            b.eye(fruit+V{-6,58},21,23,madder,ink,4.7f);b.eye(fruit+V{-12,51},6,7,straw);
        }
    }
    trefoil(b.sub({-9,-653}),112,c,clay,.13f*d);
    for(int i=0;i<3;i++)b.stem(P{{-91.f,-8.f+11*i}}.q({3,-16.f+11*i},{91,3.f+11*i}),i==1?straw:green,8.7f);
}
inline float stepLine(float x){
    return 2.84f*noise(133,x*.0017f)+1.23f*noise(665,x*.0087f)+.63f*noise(93,x*.031f);
}
inline void rule(const Brush& b,float left,float right,float y,float mag=1,bool primary=true){
    if(right-left<=.45f)return;
    float step=49*mag;
    P p,q,r,s;
    auto knot=[&](float x){
        float u=y+stepLine(x)*mag*.86f;
        p.push_back({x,u});q.push_back({x,u-mag*17.5f});r.push_back({x,u+mag*18});s.push_back({x,u+mag*9});
    };
    knot(left);float first=step*float(int(floor(left/step))+1);
    for(float x=first;x<right;x+=step)knot(x);knot(right);
    b.stem(q,primary?woad:madder,6.6f*mag);
    b.stem(r,primary?clay:green,6.8f*mag);
    b.stem(s,peat,5.3f*mag);
    braid(b,p,mag*16.4f,primary?honey:sage,primary?gold:straw,peat);
}
inline void longRule(const Brush& b,int lo,int hi,float shift,float y,float mag,bool primary,float cutoff=-1e7f,float saved=-1e7f){
    for(int i=lo;i<hi;i++){
        float left=shift+period*i*mag,right=left+period*mag;
        if(right<=cutoff)right=min(right,saved);else if(left>=saved)left=max(left,cutoff);
        if(right-left>1)rule(b,left,right,y,mag,primary);
    }
}
struct Bounds{float l=-1e9f,r=1e9f,top=-1e9f,base=1e9f;};
inline Bounds bounds(Brush b){
    Bounds m={1e9f,-1e9f,1e9f,-1e9f};
    for(V c:{V{},V{float(b.F->W),0},V{0,float(b.F->H)},V{float(b.F->W),float(b.F->H)}}){
        V k=b.tr.inverse(c);m.l=min(m.l,k.x);m.r=max(m.r,k.x);m.top=min(m.top,k.y);m.base=max(m.base,k.y);
    }
    return m;
}
inline void upper(const Brush& world,const Movement& m){
    auto extent=bounds(world);
    constexpr float y=-1659,sc=.795f;
    if(extent.top<y+52){
        int lo=floorf(extent.l/(period*sc))-1,hi=floorf(extent.r/(period*sc))+2;
        // The final bestiary panel lies beyond the high crest. The
        // second hill is run on the bare linen past the pictorial field.
        hi=min(hi,37);
        longRule(world,lo,hi,0,y,sc,false);
        for(int i=lo;i<hi;i++)panel(world,i+31,m.t,-31*period*sc,sc,y-23,0);
        longRule(world,lo,hi,0,y-437,sc,false);
    }
    if(extent.top<-1390)titulus(world);
    tree(world,{-336,-470},1.26f,0,m.t);
    tree(world,{2480,-494},1.252f,1,m.t);
    lodge(world,{5226,-635},1.156f,m.t);
    tree(world,{10978,-528},1.182f,4,m.t);
    blossom(world,{6977,-1558},42,7,green,clay,ink,27);
    blossom(world,{1929,-1471},37,6,woad,straw,ink,31);

}
struct StitchedDog {
    dog::Pose pose;std::vector<dog::Plate> plates;
    StitchedDog(const Movement& m){pose=m.run();plates=dog::plates(pose,dog::Style::Wool);}
    static P polygon(const dog::Plate& s){
        P p;p.reserve(s.points.size());for(auto v:s.points)p.emplace_back(float(v.x),float(v.y));return p;
    }
    void paint(const Brush& world,const Movement& m)const{
        auto g=world.sub(m.root,1,m.tilt,1,2196);
        using Part=dog::Part;
        for(auto& s:plates)if(!s.detail&&s.alpha>.38){
            P p=polygon(s);if(p.size()>2){p.push_back(p.front());g.shadow(p,{2.2f,3.2f},13,.18f);}
        }
        for(auto &s:plates){
            if(s.alpha<.01||s.points.size()<3)continue;
            P p=polygon(s);C c=rgb(s.rgb);Part k=s.part;
            bool paleArea=k==Part::Sock||k==Part::Blaze;
            bool hardware=k==Part::Collar;
            bool special=k==Part::Eye||k==Part::Detail||k==Part::Tongue;
            bool outer=k==Part::Body||k==Part::Leg||k==Part::Tail;
            if(paleArea)c=mix(c,rgb(0xfff2d8),.23f);
            float w=outer?(s.detail?6.25f:7.11f):s.detail?3.14f:special?3.62f:hardware?4.4f:6.35f;
            float angle=float(s.grain);
            if(k==Part::Body&&s.rgb==0x111a23)angle-=.50f;
            if(k==Part::Body&&s.rgb==0x344758)angle+=.21f;
            float outline=s.detail?0:k==Part::Eye?0:hardware?2.32f:k==Part::Sock?2.3f:3.68f;
            C thread=paleArea?tint(c*.68f,.13f):hardware?peat:mix(c,rgb(0x171623),.53f);
            g.alpha=clamp(float(s.alpha));
            g.lay(p,c,angle,w,outline==0?none:thread,outline,87*s.id,(!s.detail||outer)&&!special&&!hardware);
        }
    }
};
inline void theBall(const Brush& world,const Movement& m){
    float z=.93f+(.07f-.11f*m.shock+.043f*m.bend);
    auto b=world.sub(m.ball,1,m.t*3.6f,1,18);
    V shade=world.tr.dir({2.8f,4.6f});
    b.F->stain(b.tr({})+shade,b.tr({})+shade,bead*2.5f*b.scale,.38f);
    C red=rgb(dog::red);
    P ball=oval({},bead*z,bead/z,0,56);
    b.lay(ball,red,.31f,5.45f,rgb(0xb52b1f),2.22f,931,false);
    auto top=world.sub(m.ball,1,0,1,73);
    top.stem(P{{-26,-10}}.q({-22,-23},{-6,-26}),rgb(0xff8859),3.6f,9);
    top.stem(P{{1,29}}.q({22,26},{28,9}),rgb(0xdf2414),4.2f,9);
}
}
