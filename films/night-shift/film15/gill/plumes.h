#pragma once
#include "whalebone.h"
namespace gill {
using Plant=rib_garden::Plant;
inline const Plant& named(int id){for(auto& p:landscape())if(p.id==id)return p;return landscape()[0];}

struct Organism{
    const Plant& a;V root,up,side,bow,tip;
    float s,stem,turnout,wobble;
    Organism(const Plant& p,const Calcite& bone,float time):a(p),s(time){
        root=bone.floor(a.v,a.u)-Y*.17f;
        up=unit(mix(bone.normal(a.v,a.u,.97f),Y,.26f));
        side=unit(flatten(radial(a.phase+.74f),up));
        float w=a.id*.721f;
        // There is no diaphragm. The trunk flexes under load, while each
        // plume has its own torsional recovery, drag and ciliary action.
        float v=1-.23f*bump(117.2f,117.83f,119.44f,s)*(a.id==27);
        stem=(a.stem+.349f)*v;
        float flow=tide(root,s,.055f);
        V sway=drift(root,s,.108f)*(.067f+.044f*sw(w+s*.91f))+.171f*side*sinf(w)+.070f*radial(w*.713f);
        tip=root+unit(up+sway)*stem;
        bow=side*((.057f*sinf(w*2)+.044f*sinf(w+.881f*s))*.77f*stem)-X*(.034f*flow*stem);
        turnout=.14f*sinf(w+1.17f*s)+.091f*cosf(w*1.74f+.46f*s);
        wobble=.041f*sinf(w*2.1f+s*1.77f);
    }
    V axis(float u)const{
        return mix(root,tip,u)+bow*(3.88f*u*(1-u))+
            side*(.060f*sinf(8.22f*u+a.phase)*sinf(PI*u));
    }
    float width(float u)const{
        return a.diameter*(.46f-.063f*ss(0,.49f,u)+.069f*ss(.57f,.924f,u)+.08f*bell((u-.041f)*13.f)+.042f*bell((u-.969f)*20))
            *(1+.031f*sinf(26.f*u+a.phase)+.017f*sinf(53.f*u-.81f*a.phase)+.024f*sinf(11.2f*u+a.phase*.814f));
    }
};
struct Palp{
    const Organism& o;
    int j,serial;float t0,tone,L,r,phase,curl,bias;
    V outward;
    static constexpr int samples=26;
    V path[samples+1];
    Palp(const Organism& worm,int index):o(worm),j(index){
        const Plant& a=o.a;
        serial=4*a.id+j;
        RNG rng{unsigned(serial)*34103u+998u};
        t0=a.phase+PI*.5f*j+.207f*rng.s()+o.turnout;
        phase=rng.range(.1f,6.23f)+.17f*a.phase;
        bias=rng.s();
        float spread=.178f+.324f*rng()+.076f*sinf(o.s*.717f+phase)+.061f*bias;
        curl=rng.range(.056f,.391f);
        float shortSide=(j%2?1.f:.84f+.1f*rng.s());
        if((a.id%3)==0)shortSide=.94f+.06f*rng.s();
        L=a.crown*shortSide*rng.range(.896f,1.032f);
        r=a.diameter*(.148f+.042f*rng())+.011f;
        tone=sat(a.tone+.115f*rng.s());
        outward=unit(flatten(radial(t0),o.up));
        V lateral=cross(o.up,outward);
        path[0]=o.axis(.953f)+outward*(a.diameter*.194f);
        float theta=.69f*sin(phase+o.s*.63f);
        for(int i=1;i<=samples;++i){
            float u=(i-.5f)/samples,lag=.076f+u*(L*.053f+.14f);
            V flow=drift(o.tip,o.s,lag);
            float glide=sinf(o.s*(1.681f+.208f*bias)+phase-3.3f*u);
            float feather=sinf(o.s*(3.63f-.44f*bias)+phase*3.41f-6.62f*u);
            float angle=.079f+spread*(.44f+.74f*u)+curl*sq(u)*(.46f+sinf(phase+o.s*.54f))+.08f*glide;
            float tip=ss(.68f,1,u);
            V dir=o.up*(1-.11f*tip-.258f*tip*curl)+outward*angle
                 +lateral*(.10f*bias+.117f*glide+.082f*feather*u+theta*u*.12f)
                 +flow*((.16f+.48f*u+.64f*u*u)*(.80f+.33f*sw(phase))+.18f*tip);
            // Relaxation curl travels down a palp after the change of current.
            dir+=outward*tip*(.37f+curl)*sinf(phase*1.2f+o.s*1.31f-2.11f*u);
            dir+=flow*(.081f*glide+.082f*sq(u)*feather);
            path[i]=path[i-1]+unit(dir)*(L/samples);
        }
    }
    V at(float u)const{
        float a=sat(u)*samples;int i=min(samples-1,(int)a);
        return mix(path[i],path[i+1],a-i);
    }
    float radius(float u)const{
        return r*(1-.41f*u-.36f*fourth(u*u))*(1+.057f*sinf(20.1f*u+phase)+.024f*cosf(47.f*u+2*phase));
    }
    Axes frame(float u)const{
        V up=unit(at(u+.023f)-at(u-.023f));
        V out=unit(flatten(outward,up));
        float torsion=.273f*sinf(phase+o.s*.70f-3.5f*u)+.38f*bias*u+.089f*sinf(phase*2.7f+o.s*1.77f-10.4f*u);
        out=turn(out,up,torsion);
        return {unit(cross(up,out)),up,out};
    }
    // Pinnules grow on the inner surfaces. Their two sides are offset by
    // roughly half an interval and narrow along the shaft. Cilia line the
    // edges. Each fine projection has a folded, blind-ended blood loop.
    int count()const{return max(21,int((6.94f+phase*.153f)*L));}
    struct Leaf {
        V a,b,c,d;float radius,tone,value,phase;
        V at(float u)const{return cubic(a,b,c,d,u);}
        float thick(float u)const{
            return radius*(1-.244f*u+.079f*sinf((u+.13f)*5.1f+phase)-.23f*ss(.81f,1,u));
        }
    };
    Leaf leaf(int side,int m)const{
        int id=(serial*127+2*m+(side+1)/2);
        RNG rng{unsigned(id)*15973u+742918u};
        float x=(m+.57f+.203f*rng.s()+.23f*side)/count();
        float u=.022f+.952f*x;
        Axes b=frame(u);
        float h=rng.s(),a=phase+u*6.77f+side*.62f;
        float v=.816f+.214f*sinf(phase+3.86f*u+side*.43f);
        float reach=((.164f+.652f*powf(max(0.f,sinf(3.11f*powf(x,1.28f))),.50f))*(.89f+L*.037f))*
                    (1+.092f*h+.067f*sinf(phase+29.3f*x))*v;
        float f=o.s*2.02f-6.74f*u+phase+side*.54f;
        float flex=.23f*sinf(f)+.079f*sinf(f*2.33f-.68f*x)+.17f*h;
        float curl=.15f+.297f*sw(phase*1.2f)+.189f*sinf(10.24f*u+o.s*1.71f-phase);
        V source=at(u);
        V direction=unit(b.a*float(side)-b.c*(.42f+.24f*sw(a)));
        V rear=direction*radius(u)*.64f;
        V root=source+rear+b.b*.014f;
        float rise=.126f+.643f*x+.26f*flex;
        V flow=drift(source,o.s,.095f+u*.51f);
        V P=unit(direction+b.b*(rise*.72f)+b.c*.21f);
        V Q=unit(direction*.9f+b.b*rise+b.c*(.12f-flex)+flow*.21f);
        V R=unit(direction*(.91f-curl)+b.b*(rise+curl)+b.c*(-.18f+.119f*side-curl-flex)+flow*(.4f+.14f*x));
        V mid=root+P*(reach*.332f),pre=mid+Q*(reach*.334f);
        float tip=.031f*sinf(18.1f*u+o.s*5.14f+phase+1.11f*side)+.017f*rng.s();
        V end=pre+R*(reach*.334f)+b.c*(tip*reach);
        float rad=r*(.241f+.052f*(1-u)+.025f*rng.s())*(1-.264f*powf(x,4.2f));
        return {root,mid,pre,end,rad,sat(tone+.094f*rng.s()+.053f*side),u,rng()*TAU};
    }
};
inline void trunk(Glass& g,const Organism& o){
    auto& a=o.a;
    int id=a.id;float diam=a.diameter;
    float ppm=g.c.size(o.tip);
    float size=ppm*diam;
    int n=size>36?32:size>15?22:12;
    std::array<Disk,64> shaft;
    for(int i=0;i<=n;i++){
        float u=.999f*i/n;
        shaft[i]={o.axis(u),o.width(u),u};
    }
    shaft[n+1]={o.tip+o.up*.129f,diam*.309f,1.01f};
    shaft[n+2]={o.tip+o.up*.196f,diam*.041f,1.03f};
    uint32_t t=tag(STEM,a.tone,id+671149);
    g.tubes(shaft.data(),n+3,t,o.side,size>55?26:size>18?14:9,.95f);
    // A thin uneven transparent sheath stays in the bore. The soft column
    // can move freely above it. Its rough rim occasionally catches floc.
    float top=.41f+.37f*sw(1.046f*id),theta=a.phase+o.turnout;
    int cuts=10;
    for(int i=0;i<=cuts;++i){
        float u=i/float(cuts),v=top*u;
        shaft[i]={o.axis(v)+o.bow*(.028f*u),o.width(v)+(.022f+.023f*bell(u*12-11.6f))*diam,u};
    }
    g.tubes(shaft.data(),cuts+1,tag(SHEATH,a.tone,id+40139),o.side,size>32?21:10,.968f,false);
    if(size>5){
        RNG r{unsigned(id+1)*4337u};
        int hairs=5+r.pick(13);
        for(int j=0;j<hairs;j++){
            float a=theta+r()*TAU;
            V d=unit(flatten(radial(a),o.up));
            float u=top-.14f*r();
            V p=o.axis(u)+d*(o.width(u)*1.01f),m=p+d*(.02f+r()*.04f)+o.up*(r()*.19f);
            V e=m+.06f*d+.044f*o.up+drift(p,o.s)*(.028f+r()*.116f);
            float rad=.006f+.012f*r();
            auto k=tag(HAIR,r(),id*199+j);
            g.cord(p,rad,m,rad*.83f,k,0,.42f,false);g.cord(m,rad*.83f,e,.001f,k,.42f,1,false);
        }
    }
    // The column is carried into four soft, unequal bases. The vascular
    // strips widen there into a scalloped wine-coloured respiratory collar.
    if(size>8.f){
        for(int j=0;j<4;j++){
            Palp p(o,j);
            V radial=p.outward;
            V start=o.axis(.798f)+radial*(diam*.114f),to=p.at(.083f);
            V knee=p.at(.012f);
            std::array<Disk,11> cuff;
            float tilt=.025f*sinf(a.phase*3.01f+j*1.89f);
            for(int m=0;m<=10;m++){
                float u=m*.1f;
                V x=cubic(start,o.axis(.943f+tilt)+radial*diam*.199f,knee+o.up*.063f,to,u);
                float r=diam*(.183f+.042f*bell((u-.42f)*4.66f)-.033f*sq(u));
                x+=radial*(.044f*diam*sinf(PI*u));
                cuff[m]={x,r,u};
            }
            g.tubes(cuff.data(),11,tag(COLLAR,p.tone,p.serial),radial,13,.968f,false);
        }
    }
    // Scattered fine longitudinal ridges of gel. They follow the collagen
    // spiral and break up at the margin around the exposed part of the worm.
    if(size>11.f){
        RNG rim{unsigned(id)*53773u+8571u};
        V a0=o.side,b0=cross(o.up,a0);
        for(int j=0;j<10;j++){
            float theta=TAU*(j+.281f*rim.s())/10.f,phase=rim()*TAU;
            float lo=.142f+.23f*rim(),hi=top+.079f*rim.s();
            V p;
            uint32_t stemTag=tag(CLEARMARGIN,rim(),id*87+j);
            for(int i=0;i<=14;i++){
                float u=mix(lo,hi,i/14.f);
                float a=theta+.091f*sinf(phase+11.2f*u)+.215f*u+.029f*sinf(phase*1.9f+38.8f*u);
                V x=o.axis(u)+(a0*cosf(a)+b0*sinf(a))*(o.width(u)+diam*.021f);
                if(i)g.cord(p,.0031f,x,.0027f,stemTag,(i-1)/14.f,i/14.f,false);
                p=x;
            }
        }
    }
    // A single slender, wavering oviduct between the four palps.
    auto k=tag(EGGDUCT,.31f+.4f*a.tone,id);
    V h=o.axis(.94f)+o.side*(.054f*diam);float old=.056f*diam;
    float len=a.crown*(.261f+.269f*sw(.21f*a.id));
    std::array<Disk,19> duct;
    duct[0]={h,old,0};
    for(int i=1;i<=15;i++){
        float u=i/15.f;
        V dir=o.up+o.side*(.31f*sinf(theta+7.4f*u+o.s*1.23f))+
            radial(4.931f*u+theta+o.s*.61f)*.31f+drift(h,o.s,u*.43f)*(.071f+.781f*u);
        V p=h+unit(dir)*(len/15.f);float r=.054f*diam*(1-.39f*u);
        if(g.q.shot!=BREATHE)g.cord(h,old,p,r,k,(i-1)/15.f,u,false);
        duct[i]={p,r*(1-.091f*ss(.81f,.99f,u)),u*.966f};
        h=p;old=r;
    }
    if(g.q.shot==BREATHE){
        V dir=unit(duct[15].p-duct[14].p);
        for(int i=1;i<=3;++i){
            float angle=i*(PI/6.f);
            duct[i+15]={h+dir*(old*sinf(angle)),max(.00021f,old*cosf(angle)),.966f+.034f*i/3};
        }
        g.tubes(duct.data(),19,k,o.side,14,.925f,false);
    }
}
inline void feather(Glass& g,const Palp& a){
    auto& q=g.q;
    V mid=a.at(.5f);float rmax=.59f*a.L+1.14f;
    bool visible=g.c.visible(mid,rmax);
    if(!visible&&!g.lamp.contains(mid,rmax))return;
    float size=g.c.size(mid)*a.r,blur=fabsf(g.c.blur(g.c.depth(mid)))/max(.25f,q.ratio);
    float detail=size/(1+.020f*blur);
    bool close=visible&&(q.shot!=BREATHE||g.c.depth(mid)<g.c.focus+16.f);
    unsigned mark=tag(SPINE,a.tone,a.serial+27591);
    if(close){
        std::array<Disk,Palp::samples+2> row;
        for(int i=0;i<=a.samples;++i){
            float u=float(i)/a.samples;
            row[i]={a.path[i],a.radius(u),u};
        }
        row[a.samples+1]={a.path[a.samples]+unit(a.path[a.samples]-a.path[a.samples-1])*a.r*.19f,.002f,1.f};
        g.tubes(row.data(),a.samples+2,mark,a.outward,detail>24?28:detail>5?14:8,.88f);
    }else{
        V last=a.path[0];float prev=a.radius(0);
        for(int i=2;i<=a.samples;i+=2){
            float u=float(i)/a.samples;
            g.cord(last,prev,a.path[i],a.radius(u),mark,(i-2.f)/a.samples,u);
            last=a.path[i];prev=a.radius(u);
        }
    }
    if(!visible)return;
    if(q.shot==BREATHE&&g.c.depth(mid)>g.c.focus+33.f)return;
    int n=a.count();
    for(int side:{-1,1})for(int i=0;i<n;i++){
        float u=(i+.53f)/n;
        V v=a.at(u);
        if(!g.c.visible(v,1.21f)&&!g.lamp.contains(v,1.1f))continue;
        Palp::Leaf leaf=a.leaf(side,i);
        int serial=a.serial*127+2*i+(side+1)/2;
        float screen=g.c.size(leaf.b)*leaf.radius;
        if(screen<.053f)continue;
        int steps=detail>22?8:detail>6?5:detail>2?3:2;
        bool nearest=q.shot==BREATHE&&length(g.c.look-leaf.b)<4.81f;
        if(q.shot==BREATHE&&detail<4.f)steps=2;
        if(q.shot==BREATHE&&detail>=4.f)steps=4;
        uint32_t id=tag(PINNA,leaf.tone,serial);
        V p=leaf.a;float r=leaf.thick(0);
        bool cast=(screen>.4f);
        if(nearest){
            // True flat, rounded lobes on the subject. Its vessel doubles
            // back in the tip. A submillimetre ribbon has a different
            // thickness when seen across and along the ciliated face.
            constexpr int cuts=18;
            std::array<Disk,cuts+5> line;
            float phase=leaf.phase;
            for(int j=0;j<=cuts;j++){
                float t=j/float(cuts);
                float rad=leaf.thick(t)*1.108f;
                float cell=1+.022f*sinf(19.27f*t+phase)+.032f*sinf(27.16f*t-3.72f*phase);
                line[j]={leaf.at(t),rad*cell,t*.932f};
            }
            V direction=unit(leaf.d-leaf.c);
            float tip=line[cuts].radius;
            for(int j=1;j<=4;j++){
                float w=j*(1.f/4),h=.5f*PI*w;
                line[cuts+j]={leaf.d+direction*(tip*sinf(h)*1.11f),max(.00021f,tip*cosf(h)),.932f+.068f*w};
            }
            V axis=unit(leaf.d-leaf.a),lateral=unit(flatten(a.frame(leaf.value).b,axis));
            lateral=turn(lateral,axis,.138f*sinf(phase)+.184f*sinf(a.phase+a.o.s*.53f-4.1f*leaf.value));
            g.tubes(line.data(),cuts+5,tag(LAMELLA,leaf.tone,serial),lateral,screen>11?18:12,.602f,cast);
            // Cells along the two ciliary bands. The wave is carried from
            // base to apex. A handful of longer cilia catch isolated glints.
            if(g.c.visible(leaf.b,.98f)&&screen>3.4f){
                RNG cell{(unsigned(serial)+7241u)*1059u};
                float f=a.phase*.54f;
                V binormal=unit(cross(axis,lateral));
                for(float row:{-1.f,1.f}){
                    int count=37+cell.pick(25);
                    for(int k=0;k<count;++k){
                        float t=(k+.15f+.52f*cell())/count;
                        float rock=sinf(t*20.3f+q.s*10.91f+f+row*.71f);
                        V tangent=unit(leaf.at(min(1.f,t+.035f))-leaf.at(max(0.f,t-.036f)));
                        V across=unit(cross(binormal,tangent))*row;
                        V dir=unit(across+binormal*cell.s()*.44f);
                        float rad=leaf.thick(t)*1.041f;
                        V start=leaf.at(t)+dir*rad;
                        float b=cell.range(.004f,.0167f)*(.84f+.26f*rock);
                        if(cell()<.067f)b*=1.84f;
                        V end=start+(dir*.96f+tangent*(.22f+.61f*rock+.29f*cell.s()))*b;
                        float dia=.00043f+.000531f*cell();
                        g.cord(start,dia,end,.00018f,tag(CILIUM,cell(),serial*157+k+(row>0?76:0)),0,1,false);
                    }
                }
            }
        }else{
            for(int j=1;j<=steps;j++){
                float w=float(j)/steps;
                V to=leaf.at(w);float next=leaf.thick(w);
                g.cord(p,r,to,next,id,(j-1.f)/steps,w,cast);
                p=to;r=next;
            }
        }
    }
}
inline void colony(Glass& g,const Calcite& bone){
    struct PlantAtDepth{float d;const Plant* plant;};
    vector<PlantAtDepth> order;order.reserve(landscape().size());
    for(auto& plant:landscape())
        order.push_back({g.c.depth(bone.floor(plant.v,plant.u)+Y*plant.stem),&plant});
    std::sort(order.begin(),order.end(),[](PlantAtDepth a,PlantAtDepth b){return a.d<b.d;});
    for(auto& candidate:order){
        const auto& p=*candidate.plant;
        V at=bone.floor(p.v,p.u)+Y*p.stem;
        if(g.q.shot==BREATHE&&g.c.depth(at)>g.c.focus+44.f)continue;
        if(!g.c.visible(at,p.crown+2.77f)&&!g.lamp.contains(at,p.crown+2.77f))continue;
        Organism a(p,bone,g.q.s);
        trunk(g,a);
        for(int i=0;i<4;++i)feather(g,Palp(a,i));
    }
}
} // namespace gill
