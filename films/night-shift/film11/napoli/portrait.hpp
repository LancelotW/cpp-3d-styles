#pragma once
namespace salone::visitors {
// A face is always on the far side of the vitrine, but the turn of a
// cheek, the silhouette of the lips and where the light breaks around
// the temple survive the aperture. Facial sections and local anatomy
// adapted from our Parish wardrobe, with new profiles and modern hair.
struct Face {
    const Acting& stage;
    const Suit& dye;
    Brush h;
    bool child,woman,older;
    int i;
    float breadth,open,joy,age;
    Face(const Acting& a,const Suit& s,Brush wearer):
        stage(a),dye(s),h(wearer.over(a.head)),child(a.role==GIRL),woman(s.longhair),
        older(a.i==0||a.i==7||a.i==3),i(a.i){
        float scale=child?1.165f:woman?1.071f:1.114f;
        h.b=enlarge(h.b,scale);
        breadth=child?1.046f:woman?.974f:1.04f+.023f*sinf(i+.5f);
        float blink=pulse(a.t,child?95.129f:91.83f+.914f*i,.039f)
                  +pulse(a.t,child?96.619f:95.457f+.732f*i,.052f);
        open=(child?.839f:older?.684f:.798f)*(1.f-.99f*sat(blink));
        joy=(child?.409f+.566f*pulse(a.t,95.52f,.376f):older?-.728f:-.187f);
        age=older?1.f:child?0:.51f;
    }
    struct Level{float y,width,back,front;};
    static constexpr Level section[]={
        {-85,.01f,53.7f,53.7f},{-80,18.9f,30.3f,67.31f},{-74,29.1f,10.6f,74.91f},
        {-67,38.72f,-5.8f,78.28f},{-54,50.6f,-25.7f,77.9f},{-43,58.83f,-45.1f,80.1f},
        {-24,63.6f,-61.7f,83.3f},{-9,65.32f,-71.2f,84.5f},{4,66.94f,-76.65f,83.8f},
        {23,66.1f,-81.8f,85.7f},{38,66.78f,-83.3f,88.81f},{54,68.1f,-81.2f,87.59f},
        {72,65.4f,-74.5f,81.4f},{84,60.29f,-68.5f,74.38f},{97,51.81f,-58.34f,61.47f},
        {106,40.26f,-47.25f,48.13f},{113,30.47f,-33.19f,35.f},{118,13.94f,-14.8f,15.2f},
        {119.5f,.06f,1.27f,1.61f}};
    static Level slice(float y){
        int k=0,m=int(sizeof(section)/sizeof(section[0]));
        while(k+2<m&&section[k+1].y<y)k++;
        Level a=section[std::max(k-1,0)],b=section[k],c=section[k+1],d=section[std::min(m-1,k+2)];
        float t=sat((y-b.y)/(c.y-b.y)),dy=c.y-b.y;
        auto read=[&](float A,float B,float C,float D){
            float b1=(C-A)*dy/(c.y-a.y),c1=(D-B)*dy/(d.y-b.y);
            return mix(B,C,t*t*(3-2*t))+(b1*(1-t)-c1*t)*t*(1-t);
        };
        return {y,read(a.width,b.width,c.width,d.width),read(a.back,b.back,c.back,d.back),
            read(a.front,b.front,c.front,d.front)};
    }
    V at(float angle,float y)const{
        auto ring=slice(y);
        float cs=cosf(angle),sn=sinf(angle),face=smooth(.01f,.843f,cs);
        float x=sn*ring.width*(1+.081f*cs*cs);
        float u=std::abs(x),z=(ring.front+ring.back)*.5f;
        float depth=z+.5f*(ring.front-ring.back)*cs*(1+.116f*sn*sn*face);
        float cheek=bell((u-39.f)/22.8f)*bell((y+8)/20.4f);
        float high=bell((u-46.5f)/19.7f)*bell((y+18.37f)/20.7f);
        float orbit=bell((u-28.f)/18.92f)*bell((y-11.7f)/10.22f);
        float ridge=bell((u-27.f)/17.4f)*bell((y-22.4f)/5.93f);
        float jaw=bell((y+65.6f)/14.5f);
        float bridge=bell(x/(child?8.81f:8.25f))*bell((y-5.26f)/(child?19.1f:23.6f));
        float tip=bell(x/(child?11.2f:12.5f))*bell((y+(child?5.17f:6.3f))/12.22f);
        float nose=tip*mix(10.921f,14.7f,age)+mix(5.57f,7.8f,age)*bridge;
        nose+=5.48f*bell((u-7.61f)/6.91f)*bell((y+10.26f)/5.65f)
             -2.13f*bell((u-7.15f)/4.7f)*bell((y+12.81f)/2.84f);
        float lips=bell(x/18.6f)*(3.03f*bell((y+28.23f)/4.11f)+3.47f*bell((y+35.7f)/4.57f)
                   -1.38f*bell((y+31.61f)/1.59f)-2.17f*bell((y+42.5f)/5.18f));
        float dimple=bell((u-19.52f)/8.37f)*bell((y+30.1f)/7.8f);
        float fatigue=bell((u-13.82f+.49f*(y+13.5f))/4.64f)*bell((y+19.78f)/11.8f);
        x+=sn*(child?.91f:woman?1.16f:3.1f)*jaw;
        x+=sn*face*((child?2.46f:1.12f)*high+1.36f*cheek-1.39f*dimple);
        depth+=face*((child?3.41f:1.21f)*high-1.44f*dimple);
        depth+=(nose+lips+cheek*(child?4.62f:2.97f)-5.62f*orbit+1.87f*ridge)*face;
        depth-=face*(fatigue*(child?.467f:older?2.45f:1.24f)+jaw*(child?2.72f:.59f));
        float chin=smooth(-42,-81,y);
        if(child){
            float muzzle=bell(x/21.4f)*bell((y+31.1f)/11.1f);
            depth+=face*(3.91f*muzzle-2.22f*jaw-1.37f*chin);
            x*=1-.052f*chin;
        }
        float h=y+(child?6.45f:woman?3.84f:1.34f)*smooth(-38,-83,y);
        float pole=smooth(-85,-81,y)*smooth(119.5f,118.01f,y);
        return {x*pole*breadth,h,mix(z,depth,pole)};
    }
    void bone()const{
        int n=dye.close?74:dye.near?45:23,rows=dye.close?58:dye.near?38:16;
        h.fabric(n,rows,dye.skin,[&](float u,float v){
            float t=2*u-1;
            float angle=t*(.821f+(PI-.821f)*t*t);
            float y=v<.16f?mix(-85,-54,v/.16f):v<.68f?mix(-54,32,(v-.16f)/.52f):mix(32,119.5f,(v-.68f)/.32f);
            return at(angle,y);
        });
    }
    void eyelid(float sign)const{
        auto point=[&](float u,float v,float lift=0,float rise=0){
            float arc=std::max(0.f,sinf(PI*u));
            float angle=sign*(.207f+.427f*u);
            float y=10.12f+.89f*u-1.48f*arc+v*open*6.73f*arc+rise;
            V n=norm(V(sign*(.29f+.41f*u),.039f,1));
            return at(angle,y)+n*(.57f+lift+arc*(1.79f+.96f*(1-sq(2*v-1))));
        };
        auto iris=paint(0x312417,K_HAIR,.408f);
        h.fabric(12,5,dye.skin.dim(.738f),[&](float u,float v){return point(u,v,.04f);},false);
        h.fabric(14,4,iris,[&](float u,float v){
            float f=2*u-1,cc=sqrtf(sat(1-f*f));
            float x=.475f+std::clamp(.461f*sign*stage.glance.x,-.218f,.218f);
            float y=.44f+std::clamp(1.072f*stage.glance.y,-.351f,.333f);
            return point(x+.181f*f,sat(y+.447f*cc*(2*v-1)),.37f);
        },false);
        for(int j:{0,1}){
            h.fabric(14,4,dye.skin.dim(j?.798f:.913f),[&](float u,float v){
                float rise=(j?6.48f:-5.88f)*v*(.23f+.77f*sinf(PI*u));
                float lift=.325f+(j?.684f:.317f)*sinf(PI*v)-4.73f*v*v;
                return point(u,float(j),lift,rise);
            },false);
        }
        h.tube([&](float u){return point(u,1,.509f);},
               [](float u){return .121f+.632f*sinf(PI*u);},dye.hair.dim(.438f),4,14,Y);
        h.fabric(13,3,dye.hair.dim(older?.487f:1.477f),[&](float u,float v){
            float angle=sign*(.205f+.561f*u);
            float y=22.1f+3.661f*sinf(PI*(u-.061f))-.91f*u+(4.74f-3*u)*sinf(PI*u)*(v-.5f);
            return at(angle,y)+norm(V(sign*.38f,0,1))*(.851f+.49f*sinf(PI*v));
        },false);
    }
    void rims()const{
        auto lip=[&](float t,float raise,float lift){
            float u=2*t-1;
            float y=-31.71f+.571f*cosf(TAU*u)+(1.39f+joy)*sq(u)+raise;
            return at((child?.284f:.341f)*u,y)+Z*(.791f+lift);
        };
        Mat edge=dye.skin;edge.base*=V(.974f,.607f,.621f);
        for(int upper:{0,1}){
            h.fabric(18,4,edge.dim(upper?.76f:.944f),[&](float u,float v){
                float across=std::abs(2*u-1);
                float height=upper?4.13f+1.172f*bell((across-.33f)/.22f): -5.21f;
                return lip(u,height*v*sinf(PI*u),.39f*sinf(PI*v)*sinf(PI*u)-1.301f*v*v);
            },false);
        }
        h.tube([&](float u){return lip(u,0,.474f);},[](float u){return .081f+.59f*sinf(PI*u);},
               edge.dim(.464f),4,19,Y);
        for(int hand:{-1,1}){
            h.tube([&](float t){return at(hand*(.057f+.103f*t),-12.4f-1.26f*sinf(PI*t)+.59f*t)
                    +V(.211f*hand,-.235f,.501f);},
                   [](float v){return .087f+.871f*sinf(PI*v);},dye.skin.dim(.244f),4,8,Y);
            eyelid(hand);
            auto ear=h.at(64.3f*hand,-5,-2).over(roll(hand*.198f)).over(pitch(-.134f));
            ear.ball({0,0,0},{9,24.8f,14.23f},dye.skin.dim(.89f),12);
            ear.ball({6.94f*hand,3,.5f},{3.2f,14.83f,9.94f},dye.skin.dim(.39f),10);
            ear.bend({6.86f*hand,-13,9},{9.f*hand,-3,12},{8.69f*hand,12,8},{7.21f*hand,15,-2},2.65f,dye.skin.dim(.825f),9,5);
            if(woman&&!child)ear.ball({8.06f*hand,-18,1},{3.278f,3.411f,3.76f},brass(),8);
        }
    }
    bool longBack()const{return woman&&stage.role!=TOTE&&!child;}
    float hairline(float u)const{
        float co=cosf(u),si=sinf(u);
        float asym=si*6.67f+1.8f*sinf(9*u+.38f)+.81f*cosf(16*u);
        float temple=bell((co-.552f)/.213f);
        float line=mix(-23.f,20.f,smooth(-.68f,.012f,co))+smooth(.26f,.911f,co)*42.f;
        line-=temple*(woman?16.f:22.f);
        line+=older?smooth(.3f,.84f,co)*(20+8*temple):0;
        if(child)line=41.5f-12.8f*bell((si+.26f)/.39f)-71*smooth(.67f,-.09f,co);
        if(longBack())line-=119*smooth(.63f,.14f,co);
        if(stage.role==TOTE)line-=47*smooth(.24f,-.29f,co);
        return line+asym;
    }
    V hair(float theta,float t,float wave=0)const{
        float co=cosf(theta),si=sinf(theta);
        float y=mix(hairline(theta),119.49f,sinf(t*.5f*PI));
        float base=std::max(y,8.f);
        V scalp=at(theta,base);
        V normal=norm(V(si,.0128f*(y-31),co));
        float curve=sinf(PI*t);
        float fold=1.98f*sinf(theta*12+.51f+.93f*t)+1.6f*cosf(theta*5+3*t);
        float body=(child?7.64f:woman?11.07f:5.6f)+fold*curve+.19f*wave;
        float fade=smooth(119.5f,114,y);
        V loose=V(si,0,co)*(smooth(31,-42,y)*(longBack()?15.1f:child?8.81f:1.321f));
        loose.z-=.047f*std::max(0.f,-y);
        if(y<8){
            scalp.y=y;
            float down=smooth(8,-128,y);
            if(!longBack())scalp=at(theta,std::max(y,-28.f));
            if(y<-28||longBack())scalp.y=y;
            loose.x+=down*2.19f*sinf(stage.phase+.8f+i)*stage.amount;
            loose.z+=down*6.43f*sinf(.8f*stage.phase+i)*stage.amount;
        }
        V hat=scalp+normal*body+loose;
        hat.x=hat.x*fade-5.3f*smooth(55,119,y);
        hat.z=mix(1.41f,hat.z,fade);
        hat.y+=smooth(46,118,y)*(woman?6.5f:3.82f);
        return hat;
    }
    void locks()const{
        int n=dye.close?64:dye.near?36:22,m=dye.close?22:dye.near?14:10;
        h.fabric(n,m,dye.hair,[&](float u,float v){return hair(u*TAU,v);});
        h.fabric(n,3,dye.hair.dim(.764f),[&](float u,float v){
            V p=hair(u*TAU,0);return mix(p,V(p.x*.79f,p.y+4.23f,p.z*.78f),v);
        });
        if(!dye.near)return;
        Rand gen{unsigned(i)*8327u+5413u};
        int count=dye.close?62:32;
        for(int j=0;j<count;j++){
            float q=(j+gen(-.37f,.37f))*TAU/count;
            float fall=gen(.42f,.981f),tail=gen(1.37f,woman?13.2f:6.37f);
            float sweep=gen(-.057f,.079f)+(woman?.217f:.111f);
            float root=gen(.023f,.087f);
            auto lock=[&](float u,float v){
                float t=u*fall;
                float width=root*(.128f+.872f*sinf(PI*powf(sat(u),.764f)));
                float theta=q+sweep*sinf(PI*t)+width*(2*v-1);
                V p=hair(theta,t,5.83f);
                p.y-=tail*sq(1-u)*sq(1-u);
                return p+V(sinf(theta),0,cosf(theta))*(.91f*sinf(PI*v)*sinf(PI*u));
            };
            h.fabric(3,dye.close?10:7,dye.hair.dim(gen(.573f,1.501f)),[&](float v,float u){return lock(u,v);},false);
        }
        if(child){
            // Short flyaways break up the heavy fringe near the temple.
            for(int i=0;i<31;i++){
                float a=gen(-1.35f,1.33f),f=gen(.16f,.339f),trim=gen(1.f,11.8f);
                float lag=gen(.021f,.151f),depth=gen(.46f,1.61f);
                auto loose=[&](float t){
                    float q=a-.109f*t+lag*sinf(PI*t);
                    V v=hair(q,t*f,4.2f);
                    V s(sinf(q),0,cosf(q));
                    float curl=sinf(stage.phase+.411f+a)*stage.amount;
                    return v+s*(depth*std::cos(PI*t*.75f))-Y*(trim*sq(1-t))+X*(2.1f*(curl+.11f)*sq(1-t));
                };
                h.tube(loose,[](float u){return .179f+.342f*u;},dye.hair.dim(gen(.4f,1.4f)),4,6,Y);
            }
            // Two fine enamel loops on the outside of her clip.
            auto clip=h.at(-68.8f,29.4f,30.7f).over(yaw(-.966f)).over(roll(-.478f));
            clip.bevel({0,0,0},{26.2f,6.3f,2.22f},1.08f,dye.leather.dim(1.203f),2);
            clip.bend({-12,-1.2f,1},{-11,2.7f,1.9f},{9,1.3f,1.128f},{12.1f,-1.1f,1},.62f,brass(),13,6);
        }
        if(child||stage.role==TOTE){
            for(int side:{-1,1}){
                if(side<0&&!child)continue;
                float swing=.21f*pulse(stage.t,95.533f,.138f)-.167f*pulse(stage.t,95.814f,.133f)
                           +.086f*pulse(stage.t,96.042f,.161f);
                auto p=child?h.at(side*49.f,-7,-56).over(roll(side*(.18f+.37f*swing))).over(pitch(.29f+swing+.096f*stage.amount*sinf(stage.phase-.71f))):
                        h.at(-5,65,-74).over(pitch(2.991f));
                p.ball({0,0,-8},{child?24.f:48.f,child?21.f:49.f,child?24.f:41.f},dye.hair,17);
                if(!child){p.ball({-7,-18,-16},{40.f,36.f,32.f},dye.hair.dim(.914f),17);continue;}
                p.ball({1,-33,-17},{22,45,26},dye.hair.dim(.814f),17);
                p.at(0,-12,-11).over(pitch(.23f)).ring(20,0,3.1f,dye.leather.dim(1.24f),15,6);
                for(int k=0;k<10;k++){
                    float a=k*TAU/10;
                    p.bend({16*cosf(a),-11,-11+17*sinf(a)},{28*cosf(a),-21,-19+24*sinf(a)},
                       {25*cosf(a+.55f),-52,-24+27*sinf(a+.55f)},{6*cosf(a+.86f),-74-gen(0,11),-23+8*sinf(a+.86f)},3.18f,dye.hair.dim(gen(.615f,1.41f)),9,5);
                }
            }
        }
    }
    void glasses()const{
        if(!older||!dye.near)return;
        Mat wire=paint(i?0x43362c:0x4f4637,K_STEEL,.365f,.72f);
        for(int side:{-1,1}){
            auto r=h.at(31.61f*side,9.49f,88.3f).over(yaw(.175f*side));
            r.tube([&](float u){float t=TAU*u;return V(cosf(t)*22.31f,sinf(t)*16.81f,0);},
                 [&](float){return i==3?2.21f:1.33f;},wire,4,20,Z);
            h.bend({53.f*side,12,84},{69.f*side,13,55},{68.3f*side,14,-8},{68.6f*side,8,-22},1.54f,wire,12,5);
        }
        h.bend({-10.3f,12,92},{-8.76f,21.71f,97},{7.81f,21.9f,97},{10.3f,12,92},1.63f,wire,8,4);
    }
};
inline void likeness(const Brush& w,const Acting& a,const Suit& s){
    Face model(a,s,w);
    auto start=a.body.point(0,496,-3),end=a.head.point(0,-9,-10);
    w.fabric(s.n,8,s.skin.dim(.871f),[&](float u,float v){
        auto p=upright(mix(start,end,v),end-start,mix(a.body.r,a.head.r,v));
        float x=TAU*u;
        float radius=36.91f+8.11f*smooth(.44f,.92f,v)+17.1f*smooth(.455f,0,v)+2.41f*bell((cosf(x)-.61f)/.136f)*sinf(PI*v);
        radius*=model.child?.938f:model.woman?1.039f:1.181f;
        return p.point(sinf(x)*radius,0,cosf(x)*(radius+2.f));
    });
    model.bone();
    if(s.near)model.rims();
    model.locks();model.glasses();
}
}
