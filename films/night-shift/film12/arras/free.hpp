#pragma once
#include "field.hpp"
#include "cable.hpp"
#include "magpie.hpp"

namespace arras {
// When its retaining stitch goes, a length can rise off the ground weave.
// Build three plies in depth order along the changing axis of the thread.
inline void wool(const Brush& b,const P& p,float width,C color,float air=1,int key=0,float rotation=0,float taper=0,Register fed={}){
    if(p.size()<2||!b.on(p,width*3)||width*b.scale<.2f)return;
    Length d(p);if(d.total<.5f)return;
    unsigned k=hash(b.seed+key);
    floatingCord(b,p,width,color,air,k,rotation,taper,fed);
    if(width*b.scale<3.15f)return;
    float pitch=max(4.2f,(fed.pitch>0?fed.pitch:width)*.877f);
    float span=fed.step>0?(p.size()-1)*fed.step:d.total;
    int first=int(ceilf(fed.first/pitch)),end=int((fed.first+span)/pitch);
    for(int i=first;i<=end;i++){
        float u0=pitch*i-fed.first;
        float v=u0;
        if(fed.step>0){
            float k0=u0/fed.step;int j=std::clamp(int(k0),0,int(p.size())-2);
            v=lerp(d.d[j],d.d[j+1],clamp(k0-j));
        }
        float w=width*(1-ease(1-taper,1.0001f,v/d.total)*.866f);
        V spine=d.at(v),axis=unit(d.at(v+pitch*.26f)-d.at(v-pitch*.26f)),n=perp(axis);
        if(!b.on(spine,2*w))continue;
        for(int j:{-1,1}){
            unsigned key=k+i*1177+j*91;
            if(rnd(key+133)<.42f)continue;
            V x=spine+n*(j*w*.427f),y=spine+axis*(w*.28f)+n*(j*w*(.47f+.16f*rnd(key+518)));
            V z=y+axis*(w*(.09f+.38f*rnd(key+314)))+n*(j*w*.17f*wig(key+58));
            b.one(x,y,tint(color,.31f),min(1.49f,w*.08f),i+325,.77f);
            b.one(y,z,tint(color,.15f),min(1.12f,w*.07f),i+132,.62f);
        }
    }
}
inline void frayed(const Brush& b,const P& p,float width,C c,float air,int seed,float angle=0,int n=7){
    if(p.size()<2)return;
    wool(b,p,width,c,air,seed,angle,.16f);
    V tip=p.back(),d=unit(tip-p[p.size()-2]),v=perp(d);
    for(int i=0;i<n;i++){
        float z=i/float(n-1)-.5f;V from=tip-d*width*.61f+v*(z*width*.62f);
        V end=tip+width*(d*(1.07f+2.1f*rnd(seed+87*i))+v*(1.97f*z+.27f*wig(seed+i*37)));
        P p=P{from}.c(tip+d*width*.26f,end-width*d*.87f+v*(z*width),end,6);
        b.stem(p,dye(c,.11f*wig(seed+i*41)),width*(.052f+.086f*rnd(seed+377*i)),width*.39f,i*31);
    }
}
// The source piece is still recognisable at the edge. Each couch, eye,
// seam and feather has its own two endpoints, retaining holes and release.
struct Slip:Tease {
    const Brush& b;const Movement& m;float f,loosen;
    Slip(const Brush& b,const Movement& m):b(b),m(m),f(m.front()),loosen(ease(catchTime,7.77f,m.t)){}
    float progressAt(V p,unsigned k)const{
        float r=(f-p.x+31*noise(277,p.y*.013f)+.088f*(p.y-264.f)+7.5f*wig(k+92))/(536+90*loosen);
        return ease(-.14f,1.f,r)*ease(catchTime,7.13f,m.t);
    }
    V peel(V p,float u,float dyeGroup)const{
        float h=p.y/554.f;
        float stretch=sin(pi*u);
        float bob=48*sin(m.t*7.62f-1.9f*u+dyeGroup*.32f);
        float rise=lerp(139.f,-89.f,loosen)+31*dyeGroup+bob;
        float tx=p.x-213*u+81*stretch*(h-.55f);
        V x{lerp(p.x,tx,u),lerp(p.y,rise,u)};
        x.x+=stretch*(-51.f+37.f*sin(m.t*4.9f-3*h)-34*h);
        x.y+=stretch*(-73.f+35.f*cos(m.t*6.27f+h*3.2f)-63*h);
        return x;
    }
    bool lift(V& a,V& z,float& w,C& c,unsigned k,float& alpha)override{
        V x=b.tr.inverse(a),y=b.tr.inverse(z);

        float u=progressAt(x,k),v=progressAt(y,k),h=(u+v)*.5f;
        if(h<.0002f)return true;
        if(rnd(k+539)<.055f&&h>.36f){
            float d=std::clamp(w*.8f,.25f,max(.26f,6*b.scale));b.F->stain(a,a,d,.19f);b.F->stain(z,z,d,.128f);
        }
        if(min(u,v)>.995f)return false;
        float family=(c.x-c.z)*.0052f;
        V x1=peel(x,u,family),y1=peel(y,v,family);
        // A satin run crossing the lifting edge bends instead of becoming a
        // long chord between the last two punctures in the unpicked shape.
        if((len(y-x)>47&&abs(v-u)>.065f)||len(y1-x1)>87){
            auto* link=b.F->unpick;b.F->unpick=nullptr;
            int count=min(24,max(3,int(max(len(y-x),len(y1-x1))/21+.5f)));
            V prev=b.tr(x1);float ph=0.f;
            for(int i=1;i<=count;i++){
                float r=i/float(count);
                V loc=lerp(x,y,r);
                float f=progressAt(loc,k);
                V next=b.tr(peel(loc,f,family));
                float a=alpha*(1-ease(.78f+.19f*rnd(k+17),.997f,f));
                b.F->strand(prev,next,w*(1-.55f*f),dye(c,.09f*sin(pi*f)),k,a,ph,.72f);
                ph+=len(next-prev)*.76f/max(.1f,w);prev=next;
            }
            b.F->unpick=link;return false;
        }
        float tw=1-.55f*h;
        a=b.tr(x1);z=b.tr(y1);w*=tw;
        float l0=.78f+.14f*rnd(k+17);
        alpha*=1-ease(l0,1,h);c=dye(c,.095f*sin(pi*h));
        return alpha>.06f;
    }
};
inline void punctures(const Brush& b,float a,float z,float y,int seed){
    for(float u=ceilf(a/23)*23;u<z;u+=23){
        unsigned i=seed+int(u);
        float k=rnd(i+52);if(k<.11f)continue;
        V p{u+2.8f*wig(i),y+stepLine(u)+1.41f*wig(i+71)};
        b.hole(p,7,.33f*k);b.one(p+V{-2,2.5f},p+V{2.2f,2.4f},pale,1.54f,75+i,.83f);
        if(k>.88f)b.stem({p,p+V{-6,1},p+V{-8,-3.9f}},i%2?green:gold,1.8f);
    }
}
inline P runningLine(float a,float z,float t,float gap=17,float step=24){
    P p;for(float s=a;s<z;s+=step)p.push_back(contact(s,t)+perp(polar(ride.angle(s)))*gap);
    p.push_back(contact(z,t)+perp(polar(ride.angle(z)))*gap);return p;
}
inline void brokenGround(const Brush& b,const Movement& m){
    if(m.t<catchTime)return;
    float arc=ride.start;float f=ease(9.93f,11.66f,m.t);
    // Keep the top of the cord, not its centre, tangent to the contacting
    // pads. The three separated hanks give way while all four paws are up.
    float w=17.76f+15.41f*f;
    float release=ease(stretchTime,7.356f,m.t);
    if(m.q<ride.end+4300){
        float x0=arc-177;
        float bow=ease(catchTime,stretchTime,m.t);
        V knot{m.catchX+94*bow,ruleY+110*bow};
        P ground,blue,red;
        for(int i=0;i<=73;i++){
            float u=i/73.f;float s=lerp(x0,ride.end,u);
            V a=lerp(V{x0,ruleY},knot,u);
            a.y=lerp(ruleY,knot.y,ease(.42f,1.f,u));
            float braid=ease(arc,ride.end,s);
            V n=perp(polar(ride.angle(s)));
            V c=ride.at(s)+n*lerp(ruleY,w*.5f,braid);
            V p=lerp(a,c,release),v=unit(lerp(V{0,1},n,release));
            ground.push_back(p);
            blue.push_back(p-v*lerp(17.5f,.8f,release*braid));
            red.push_back(p+v*lerp(18.f,10.9f,release*braid));
        }
        wool(b,blue,6.68f,woad,release*.35f,801);
        wool(b,red,6.79f,clay,release*.43f,871);
        wool(b,ground,w,gold,.27f*release,819,1.84f*bow);
        if(m.t<7.29f){
            Brush sewing=b;sewing.alpha=1-ease(catchTime+.105f,7.29f,m.t);
            braid(sewing,ground,16.4f,honey,gold,peat);
        }
        if(release>.02f&&release<.99f){
            V point=ground.back();V d=unit(ground.back()-ground[ground.size()-2]);
            frayed(b,P{point-d*23,point,point+d*54.f},12,gold,.47f,35);
        }
    }
    if(m.t>=stretchTime){
        constexpr float step=24;
        float lo=ride.end+max(0.f,floor((m.q-5742-ride.end)/step))*step;
        float hi=lo+ceilf((m.q+5750-lo)/step)*step;
        if(hi<lo)return;
        auto track=runningLine(lo,hi,m.t,w*.5f,step);
        float air=f*(1.32f+.51f*sin(m.t*3.14f))+.055f;
        // The red and blue selvedges stay down on the cloth. Gold pulls
        // free of both, leaving the last few turns, and then naked linen.
        if(m.t<12.89f)for(int j=0;j<2;j++){
            float stop=progress(11.38f)+j*176,stick=progress(10.58f)+j*145;
            float stop1=lo+ceilf((stop-lo)/step)*step;
            if(stop1<=lo)continue;
            float sway=sin(m.t*4.81f+j);
            P end;
            for(float s=lo;s<=min(hi,stop1);s+=step){
                float v=ease(stick,stop1,s);
                float gap=j==0?22.f+11*f:35+20*f;
                V a=contact(s,m.t)+perp(polar(ride.angle(s)))*gap;
                float curl=clamp((s-stop1+508)/508);
                V z=ride.at(stick)+V{s-stick,0};
                z.y+=gap+24*v+v*(54.f+17*sway)*sin(9*v+j*.96f);
                z.x+=curl*curl*(-127.f+39*sway);
                z.y+=curl*curl*(47.f+j*40+37*sin(4*m.t+j));
                end.push_back(lerp(a,z,ease(stick-103,stick+632,s)));
            }
            float wd=j?6.58f:8.4f;
            C col=j?clay:woad;
            wool(b,end,wd,col,.08f+.14f*(1-f),j?19:98,.31f*m.t,.016f,{lo,step,wd});
            if(hi>=stop1&&end.size()>=2){
                V d=unit(end.back()-end[end.size()-2]),n=perp(d);
                for(int k=0;k<4;k++){
                    V a=end.back()-d*3;
                    V v=a+d*(wd*(1.72f+.52f*k))+n*((k-1.5f)*wd+1.43f*sway);
                    b.stem(P{a}.q(a+d*11+n*(k*1.42f),v,7),dye(col,.13f*wig(k+111)),1.76f,4,k+491);
                }
            }
        }
        wool(b,track,w,tint(gold,.065f),air,23,.057f*m.t,0,{lo,step,28.92f});
        if(m.q<ride.end+3600){
            V splice=ride.at(ride.end)+V{0,12.f};
            for(int i=0;i<4;i++){
                auto g=b.sub(splice+V{float(i*8-10),0},1,.18f+i*.04f);
                g.stem(P{{-2,-9}}.q({-6,4},{-2,21}),i%2?woad:peat,6.7f,10);
                g.one({-3,-5},{-4,13},i%2?straw:gold,3.92f,91+i);
            }
        }
    }
}
inline void looseEnds(const Brush& b,const Movement& m){
    if(m.t<catchTime||m.t>12.5f)return;
    float q=m.t,front=m.front(),uptake=ease(catchTime,stretchTime,m.t);
    constexpr float lastEye=25*period,unbind=11.0833f;
    // The three colours part company at the last securing stitch. A
    // travelling bend runs back from each free end in quick succession.
    auto whip=[&](P& line,float lag,float count,bool fine=false){
        float age=q-unbind-lag;
        if(age<0)return;
        for(int n=0;n<(int)line.size();n++){
            float s=n/float(line.size()-1);
            float u=ease((fine?.056f:.34f)*s,.77f+(fine?.071f:.19f)*s,age);
            float snap=sin(pi*u);
            float beat=(u-s*(fine?.185f:.63f))*9.417f+count*.78f;
            line[n].x+=-1175*u-193*snap+sin(beat)*188*snap;
            line[n].y+=-1527*u+snap*(157*cos(beat)-141+68*count);
            line[n].y-=1937*ease(11.42f,12.04f,q);
        }
    };
    float excite=bell(q,9.135f,9.49f,9.81f,10.139f);
    // The ground roll of the gold line goes one way and a transverse
    // wave lifts the three free ends at the other side of his ears.
    float loft=shape(q,{{7.84f,0},{8.45f,31},{8.68f,29},{9.13f,93},{9.316f,91},
                        {9.52f,9},{9.89f,17},{10.16f,128},{10.301f,96},{10.65f,0}});
    float kick=bell(q,7.076f,7.266f,7.424f,7.863f);
    float up=ease(10.29f,11.4f,q);
    float lift=bell(q,7.086f,7.299f,7.538f,8.225f);
    float a=sin(q*6.26f),k=sin(q*5.17f),z=cos(q*5.94f);
    V anch{min(front,lastEye),ruleY},knot{m.catchX+94*uptake,ruleY+110*uptake};
    if(q<stretchTime+.107f){
        P rope=P{knot}.q({knot.x+.58f*(front-knot.x),ruleY},anch,12);
        if(q>=stretchTime)rope.front()=lerp(knot,anch,ease(stretchTime,stretchTime+.107f,q));
        wool(b,rope,17.3f,gold,uptake*.76f,76);
    }
    Margot thief(b,m);
    if(q<=stretchTime+.012f){
        float a=ease(6.69f,6.845f,q);
        V start=anch+V{0,-16};
        V tip=lerp(start,thief.bill,a);
        P link=P{start}.c(start+V{-78*a,-2},tip+V{64*a,-81*a},tip,12);
        float h=q<7.1f?.36f:.83f;
        wool(b,link,8.82f,woad,h,419);
    }
    if(q<stretchTime)return;
    for(int j=0;j<3;j++){
        float v=j-1,lag=j*.078f;
        float active=j==0?ease(stretchTime,7.56f,q):ease(stretchTime+lag*.11f,7.397f+lag*.33f,q);
        if(active<.0001f)continue;
        V start=anch+V{0,v*15};
        V H={m.root.x+294+119*v,121+52*k+v*(39+16*a)+125*excite-308*up-442*lift-loft};
        V D={m.root.x-861-217*v,27+a*173+v*93-523*up-391*lift-loft*1.16f};
        V hook={m.root.x-993-283*v,-249-k*143+v*71-415*up};
        V end={m.root.x-1828-273*v,201+v*84+194*z-224*up};
        P line=P{start}.c(start+V{-241.f,-2.f},H+V{352,-286-43*v},H,28)
            .c(H+V{-228.f,152+61*a},D+V{185.f,-361+84*k},D,29)
            .c(D+V{-131.f,318+71*a},hook+V{-276.f,361+90*a},hook,24)
            .c(hook+V{189,-397+37*z},end+V{340,-451+122*k},end,22);
        for(V& x:line)x=lerp(start,x,active);
        if(j==0){
            float follow=1-ease(8.681f,9.124f,q);
            V tip=lerp(H,thief.bill,follow);
            V back=lerp(tip,D-V{0,81*lift},active),fold=lerp(tip,hook,active),freeEnd=lerp(tip,end,active);
            line=P{start}.c(start+V{-179*active,-7},tip+V{157*active,-121*active},tip,21)
                .c(tip+V{-137*active,127*active},back+V{231*active,-224*active},back,28)
                .c(back+V{-132*active,247*active},fold+V{-249*active,387*active},fold,21)
                .c(fold+V{189*active,-262*active},freeEnd+V{326*active,-312*active},freeEnd,21);
        }
        if(j>0&&kick>0)for(int i=1;i<(int)line.size();i++){
            line[i].y-=kick*242.f*(1-active)*ease(0,24,i);
        }
        line.front()=start;
        float w=j==1?18.4f:j==0?10.8f:8.71f;
        C dye0=j==1?gold:j==0?woad:rust;
        float tug=ease(unbind+lag,unbind+lag+.119f,q);
        whip(line,lag,v);
        frayed(b,line,w,dye0,.84f+active*.82f,j*176+133,1.7f*q+j);
        if(tug>0){
            V tip=line.front(),d=unit(line[0]-line[1]);
            for(int k=-3;k<=3;k++){
                float z=k/3.f;float w0=w*tug;
                V v=perp(d);
                V e=tip+d*w0*(1.46f+1.17f*wig(k+231))+v*w0*z;
                V mid=lerp(tip,e,.53f)+v*w0*(.37f*z+.24f*sin(q*18+k));
                b.stem(P{tip-d*3.4f}.q(mid,e,7),dye(dye0,.13f*wig(13*k+388)),1.3f+.44f*tug,6,281*k+100);
            }
        }
    }
    // Clothing fibres follow the course of the last stitches one by one.
    Slip path(b,m);
    int count=9;
    for(int j=0;j<count;j++){
        float h=(j+.27f)/count;unsigned code=j*633+15;
        float offset=rnd(code+4);
        float turn=ease(7.225f+.103f*offset,7.522f+.148f*offset,q);
        if(turn<.018f)continue;
        V start={front-125-91*sin(q*5.47f+offset*tau),66+h*464};
        V x=path.peel(start,path.progressAt(start,code),wig(code));
        float cap=min(front,lastEye+.75f*(front-lastEye)*ease(unbind,unbind+.31f,q));
        V tip={cap-(694+offset*487),-73+wig(code+36)*154+93*sin(q*8.44f+h*5.14f)-411*up-178*kick};
        V knee=lerp(x,tip,.64f)+V{37*wig(code+14),-231*offset-75*wig(code+13)-81*kick};
        P p=P{x}.c(x+V{-279*turn,-110*turn},knee+V{77,-35},knee,10)
                .q(lerp(knee,tip,.56f)+V{-53,91*sin(q*4.34f+5*h)},tip,12);
        for(auto& a:p)a=lerp(x,a,turn);
        whip(p,.027f+.104f*offset,h*2-1,true);
        C down[]={clay,sage,straw,woad,cream,moss};
        frayed(b,p,(3.4f+3*rnd(code+722))*sqrt(turn),down[j%6],.26f+offset*.46f,code,q*2,3);
    }
}
inline void lowerearth(const Brush& b,const Movement& m){
    auto ex=bounds(b);if(ex.base<-102&&m.t<6.5f)return;
    float f=m.front(),split=m.catchX-118;
    int lo=int(floor(ex.l/period))-1,hi=int(floor(ex.r/period))+2;
    if(m.t<12.78f){
        Slip hot(b,m);
        for(int i=lo;i<hi;i++){
            float x=i*period;bool active=m.t>=catchTime&&i>=int(split/period)&&x-130<f+235;
            if(i>=25||(active&&x+period+300<f-693))continue;
            if(active)b.F->unpick=&hot;
            float look=bell(f-x,-634,-266,47,580)*ease(6.17f,6.88f,m.t);
            look=max(look,.73f*bell(m.root.x-x,-576,-32,524,983)*ease(6.41f,5.71f,m.t));
            panel(b,i,m.t,0,1,baseY-16,look);
            b.F->unpick=nullptr;
        }
        if(m.t<catchTime){
            longRule(b,lo,hi,0,ruleY,1,true);
            longRule(b,lo,hi,0,baseY,1,false);
        }else{
            float edge=ride.start-177;
            for(int i=lo;i<hi;i++){
                float a=i*period,z=a+period;
                if(a<edge)rule(b,a,min(z,edge),ruleY);
                if(z>f&&a<25*period)rule(b,max(a,f),min(z,25*period),ruleY);
                if(a<ride.at(ride.end).x)rule(b,a,min(z,ride.at(ride.end).x),baseY,1,false);
            }
            punctures(b,max(ex.l,edge),min(ex.r,f-101),ruleY,8195);
        }
    }
    brokenGround(b,m);looseEnds(b,m);Margot(b,m).draw();
}
inline void catchLoops(const Brush& b,const Movement& m){
    if(m.t<catchTime-.02f||m.t>7.35f)return;
    float a=ease(catchTime,stretchTime,m.t),r=ease(stretchTime+.04f,7.35f,m.t);
    V x=m.ball;
    V left=x+V{-42,32-49*a},right=x+V{42,31-17*a};
    V knot=x+V{12,28};
    P p=P{left}.c(x+V{-48,-47*a+30},x+V{-23,-59*a+30},knot).q(x+V{36,35},right);
    for(auto& v:p)v=lerp(v,V{m.front(),ruleY},r);
    frayed(b,p,6.5f,tint(gold,.13f),.2f,913);
}
}
