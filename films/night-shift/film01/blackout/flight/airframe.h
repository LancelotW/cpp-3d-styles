#pragma once
#include "scene.h"
struct Twin:Unit{
    const Action& act;
    M enamel=M(rgb(231,228,211),SKIN,1), ox=M(rgb(201,33,32),SKIN,2),black=M(rgb(36,38,43),SKIN,3),joint=M(rgb(106,111,109),PANEL), bright=M(rgb(159,157,147),METAL),rubber=M(rgb(29,28,29),TYRE), soot=M(rgb(22,24,25),PANEL), tar=M(rgb(54,57,56),PANEL), glass=M(rgb(28,43,48),WINDOW);
    Twin(Stage&st,const Action&ac):Unit{st,ac.ship},act(ac){}
    struct Rib{float z,x,lo,hi,p;};
    static constexpr Rib body[]={
        {-7.99f,.049f,2.30f,2.5f,.92f},{-7.51f,.199f,2.14f,2.69f,.91f},{-6.7f,.355f,1.99f,2.77f,.94f},{-5.6f,.57f,1.72f,2.86f,.92f},{-4.4f,.77f,1.32f,3.007f,.82f},{-3.5f,.909f,1.03f,3.09f,.718f},{-2.4f,.987f,.905f,3.156f,.699f},{-.6f,1.018f,.866f,3.17f,.68f},{2.8f,1.007f,.875f,3.16f,.68f},{3.93f,.983f,.912f,3.15f,.69f},{4.51f,.935f,.95f,3.098f,.716f},{4.83f,.903f,.965f,2.995f,.765f},{5.77f,.817f,1.023f,2.31f,.88f},{6.3f,.748f,1.085f,2.25f,.923f},{6.87f,.646f,1.193f,2.169f,.932f},{7.35f,.475f,1.306f,2.03f,.96f},{7.69f,.23f,1.447f,1.85f,1.f},{7.79f,.009f,1.626f,1.65f,1.f}};
    static float pp(float x,float p){return copysignf(powf(abs(x),p),x);}
    static V point(Rib r,float angle){
        float d=(r.hi-r.lo)*.5f;
        return {r.x*pp(cosf(angle),r.p),r.lo+d+d*pp(sinf(angle),r.p),r.z};
    }
    static Rib section(float z){
        for(int i=1;i<sizeof(body)/sizeof(*body);i++)if(body[i].z>=z){
            auto l=body[i-1],r=body[i];float t=sat((z-l.z)/(r.z-l.z));
            return {z,mix(l.x,r.x,t),mix(l.lo,r.lo,t),mix(l.hi,r.hi,t),mix(l.p,r.p,t)};
        }
        return body[sizeof(body)/sizeof(*body)-1];
    }
    static V side(float d,float z,float y,float dis=.009f){
        Rib r=section(z);
        float k=(2*y-r.lo-r.hi)/(r.hi-r.lo);
        float x=r.x*powf(max(0.f,1-powf(abs(k),2/r.p)),.5f*r.p);
        return {d*(x+dis),y,z};
    }
    template<typename Func>void shell(int nu,int nv,Func surface,M mat,bool wind=false){
        struct VertexPN{V p,n;};
        vector<VertexPN> v((nu+1)*(nv+1));
        auto at=[&](int i,int j)->VertexPN&{return v[(nu+1)*j+i];};
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)at(i,j).p=a.at(surface(i/float(nu),j/float(nv)));
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
            V p=at(i,j).p;
            V t=at(i==nu?1:i+1,j).p-at(i==0?nu-1:i-1,j).p;
            V b=at(i,min(nv,j+1)).p-at(i,max(0,j-1)).p;
            at(i,j).n=un(cross(t,b))*(wind?-1.f:1.f);
        }
        mat.seed|=1024;
        for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
            auto A=at(i,j),B=at(i+1,j),C=at(i+1,j+1),D=at(i,j+1);
            V n=un(A.n+B.n+C.n+D.n);
            if(dot(g.cam.p-A.p,n)<-.042f)continue;
            V t=ortho(n),b=cross(n,t);auto p=[&](VertexPN k){return Node{k.p,dot(t,k.n),dot(b,k.n)};};
            Node q[]={p(A),p(B),p(C),p(D)};
            g.poly(q,4,mat,0,0,n);
        }
    }
    void cabinWindow(float d,float z,float y,float w,float h,int idx,bool hatch=false){
        auto perimeter=[&](float t,float pad,float depth,float radial){
            float width=w*.5f+pad,height=h*.5f+pad;
            return side(d,z+radial*width*pp(cosf(t),hatch?.21f:.49f),y+radial*height*pp(sinf(t),hatch?.21f:.49f),depth);
        };
        int steps=hatch?80:44;
        for(int j=0;j<steps;j++){
            float t0=TAU*j/steps,t1=TAU*(j+1)/steps;
            for(int k=0;k<3;k++){
                float a=(hatch?.014f:.051f)-(hatch?.009f:.022f)*k;
                float b=(hatch?.014f:.051f)-(hatch?.009f:.022f)*(k+1);
                float dep=hatch?.021f:.024f;
                M m=hatch?(k==0?joint:k==1?tar:joint):(k==0?joint:k==1?soot:tar);
                quad(perimeter(t0,a,dep,1),perimeter(t1,a,dep,1),perimeter(t1,b,dep,1),perimeter(t0,b,dep,1),m);
            }
            if(!hatch)for(int k=0;k<4;k++){
                float r0=k*.25f,r1=(k+1)*.25f;
                float add=-.013f;
                quad(perimeter(t0,add,.023f,r0),perimeter(t1,add,.023f,r0),perimeter(t1,add,.023f,r1),perimeter(t0,add,.023f,r1),M(rgb(23,41,43),CABIN,idx));
            }
        }
    }
    void cockpit(){
        for(float d:{-1.f,1.f}){
            // Flush wipers along the lower edge of the raked front glass.
            V foot={.057f*d,2.335f,5.765f},elbow={.293f*d,2.542f,5.471f};
            line(foot,elbow,.023f,black);
            line(elbow-Y*.013f,elbow+V(.279f*d,-.111f,-.023f),.023f,black);
            // Door break, recessed catch, two steps and an iced pitot.
            V pts[]={side(d,3.51f,1.18f),side(d,3.51f,2.88f),side(d,4.47f,2.863f),side(d,4.94f,2.56f),side(d,4.89f,1.19f),side(d,3.51f,1.18f)};
            for(int i=0;i<5;i++)line(pts[i],pts[i+1],.011f,tar);
            line(side(d,3.66f,1.92f,.029f),side(d,3.89f,1.92f,.028f),.027f,bright);
            for(float y:{.59f,.87f}){
                box({1.045f*d,y,4.03f},{.23f,.032f,.48f},joint);
                for(float z:{3.813f,4.245f})tube({1.04f*d,y,z},{.71f*d,1.19f,z},.023f,joint,7);
            }
            V t=side(d,6.49f,1.97f,.022f);line(t,t+V(.124f*d,.049f,.31f),.021f,bright);line(t+V(.124f*d,.049f,.31f),t+V(.124f*d,.049f,.51f),.015f,black);
            V p=side(d,5.88f,1.66f,.019f);
            oval(p,{.047f,.079f,.141f},soot,8,6);
            oval(p+X*d*.016f,{.046f,.058f,.093f},M(0,LIGHT,0,0,0,V(1,.63f,.27f)*.7f),10,6);
        }
        tube({0,2.333f,5.756f},{0,2.943f,4.921f},.028f,enamel,7);
    }
    void hull(){
        shell(64,17,[&](float u,float v){return point(body[int(v*17+.5f)],u*TAU);},enamel);
        for(float d:{-1.f,1.f}){
            cabinWindow(d,-2.48f,1.977f,1.09f,1.616f,0,true);
            cabinWindow(d,-1.31f,1.977f,1.07f,1.646f,0,true);
            for(int j=0;j<6;j++){
                float z=-2.455f+j*1.054f;
                cabinWindow(d,z,2.307f,.554f,.611f,j);
            }
            for(float l:{-3.03f,-1.94f,-.75f})for(float y:{1.39f,2.63f})
                tube(side(d,l,y-.048f,.028f),side(d,l,y+.048f,.028f),.017f,joint,7);
            line(side(d,-.922f,1.952f,.033f),side(d,-1.126f,1.94f,.034f),.031f,tar);
            // A rear emergency egress stair and pull lip.
            for(float z:{-1.73f,-.947f})tube(side(d,z,1.17f),{.996f*d,.93f,z},.019f,joint,6);
            line({.996f*d,.93f,-1.73f},{.996f*d,.93f,-.947f},.041f,soot);
            // Ice rub strips around the belly, small static dischargers.
            for(int j=0;j<9;j++){
                float z=j*.72f-3.11f;
                line(side(d,z,1.091f,.007f),side(d,z+.719f,1.091f,.007f),.009f,joint);
            }
        }
        for(float z:{-4.75f,-4.61f,1.74f,2.07f}){
            float y=section(z).hi;
            line({0,y-.02f,z},{0,y+(.25f+.079f*z),z-.122f},.024f,tar);
        }
        line({0,3.115f,3.33f},{0,3.71f,3.21f},.027f,soot);
        line({0,3.674f,3.2f},{0,5.067f,-6.87f},.009f,tar);
        box({0,3.163f,3.12f},{.14f,.067f,.45f},enamel);
        tube({0,2.223f,-7.164f},{0,1.738f,-7.789f},.035f,bright);
        tube({0,1.724f,-7.777f},{0,1.711f,-7.984f},.049f,rubber);
        cockpit();
    }
    void fin(){
        V pts[]={{0,2.628f,-3.716f},{0,2.987f,-4.747f},{0,3.317f,-5.214f},{0,5.611f,-6.737f},{0,5.775f,-6.969f},{0,5.765f,-7.963f},{0,5.67f,-8.09f},{0,2.347f,-8.143f},{0,2.237f,-6.731f}};
        for(float d:{-1.f,1.f}){
            auto pos=[&](V p){return p+X*(d*(.16f-.028f*(p.y-2.54f)));};
            V middle=pos({0,3.281f,-6.66f});
            for(int j=0;j<9;j++){V p=pos(pts[j]),q=pos(pts[(j+1)%9]);tri(middle,p,q,M(ox.c,FIN));if(d>0)quad(p,q,q-X*(q.x*2),p-X*(p.x*2),ox);}
            for(float y:{2.81f,3.28f,4.03f,5.17f}){
                line(pos({0,y,-7.54f}),pos({0,y,-7.62f}),.018f,tar);
            }
            line(pos({0,2.37f,-7.52f}),pos({0,5.683f,-7.577f}),.023f,tar);
            line(pos({0,3.38f,-5.29f}),pos({0,5.591f,-6.768f}),.039f,black);
        }
        for(float d:{-1.f,1.f}){
            V a={.08f*d,2.677f,-6.301f},b={d*3.36f,2.787f,-6.798f},c={3.39f*d,2.747f,-7.923f},f={.064f*d,2.617f,-8.02f};
            quad(a,b,c,f,enamel);quad(a-Y*.153f,b-Y*.09f,c-Y*.033f,f-Y*.023f,tar);
            quad(a,b,b-Y*.09f,a-Y*.153f,black);quad(b,c,c-Y*.045f,b-Y*.11f,ox);
            quad(f,c,c-Y*.038f,f-Y*.037f,joint);
            line(mix(a,f,.715f)+Y*.006f,mix(b,c,.715f)+Y*.006f,.027f,tar);
            for(int k=0;k<7;k++)line(mix(c,f,.06f+.072f*k),mix(c,f,.06f+.072f*k)-Z*.112f,.009f,tar);
        }
        float p=.12f+2.28f*q8(max(0.f,cosf(act.s*7.016f)));
        oval({0,5.802f,-7.766f},{.071f,.086f,.071f},M(0,LIGHT,0,0,0,V(1,.02f,.003f)*p));
        dotlight({0,5.862f,-7.756f},V(1,.017f,.003f)*p*9,.065f);
        dotlight({0,2.628f,-8.18f},V(1,.72f,.45f)*6,.044f);
    }
    void wing(float d){
        auto wingPos=[&](float s,float t,float ud){
            float ch=2.487f-.207f*s-.143f*ss(.936f,1,s);
            float z=1.51f-s*.157f-t*ch;
            float y=3.197f+s*.22f-.114f*t*t+.074f*sinf(t*PI);
            float k=1.31f*(.2969f*sqrtf(t)-.126f*t-.3516f*t*t+.2843f*t*t*t-.1015f*t*t*t*t)*ch;
            return V((.28f+s*9.66f)*d,y+ud*k,z);
        };
        shell(48,18,[&](float u,float v){float a=TAU*u;return wingPos(v,.5f+.5f*cosf(a),sinf(a)<0?-1.f:1.f);},M(enamel.c,SKIN,4),d<0);
        for(int i=0;i<32;i++)tri(wingPos(1,.37f,0),wingPos(1,.5f+.5f*cosf(TAU*i/32),i<16?1:-1),wingPos(1,.5f+.5f*cosf(TAU*(i+1)/32),i<16?1:-1),ox);
        for(float y:{-1.f,1.f}){
            for(int j=1;j<13;j++){
                float t=j/13.f;
                line(wingPos(t,.742f,y)+Y*(y*.005f),wingPos((j+1)/13.f,.742f,y)+Y*(y*.005f),.018f,tar);
            }
            for(float t:{.15f,.317f,.558f,.682f,.93f})
                line(wingPos(t,.744f,y),wingPos(t,1,y),.018f,tar);
        }
        for(int i=0;i<6;i++){
            float t=.135f+.152f*i;
            V p=wingPos(t,.762f,-1);
            tube(p,p-Y*.088f-Z*.53f,.036f,joint,8,.022f);
            line(p-Y*.079f-Z*.51f,wingPos(t,.934f,-1),.034f,tar);
        }
        // Twin airfoil-section, drag-braced wing strut.
        V p=side(d,.905f,1.219f),q=wingPos(.568f,.287f,-1.f);
        tube(p,q,.068f,enamel,10,.052f);
        tube(p-Z*.086f,q-Z*.087f,.051f,joint,8,.048f);
        tube(p,p+(q-p)*.069f,.087f,joint);
        tube(q,q+(p-q)*.055f,.089f,bright);
        V light=wingPos(1.f,.069f,.03f);
        V c=d>0?V(.027f,1,.43f):V(1,.026f,.004f);
        oval(light,{.063f,.052f,.117f},M(0,LIGHT,0,0,0,c*5),10,6);
        dotlight(light+X*d*.054f,c*16,.073f);
        float flash=blink(act.s,1.146f,.12f,.031f);
        dotlight(light-Z*.36f+X*.046f*d,V(.72f,.865f,1)*flash*37,.118f);
        V l=wingPos(.416f,.0f,0);
        oval(l,{.195f,.112f,.092f},soot);
        for(float j:{-.085f,.085f}){
            V p=l+V(j,-.004f,.078f);
            oval(p,{.077f,.077f,.033f},M(V(.116f),LIGHT,0,0,0,cWarm*(.02f+act.beam*11.8f)));
            float face=sat(dot(un(g.cam.p-a.at(p)),a.f));
            dotlight(p+Z*.064f,cWarm*(.021f+act.beam*(17+193*q4(face))),.098f);
        }
        engine(d);
    }
    void engine(float d){
        float x=3.118f*d;
        constexpr int N=10;float z[N]={-1.42f,-1.06f,-.53f,.48f,1.43f,2.09f,2.55f,2.78f,2.92f,2.998f};
        float radius[N]={.049f,.237f,.384f,.461f,.479f,.476f,.454f,.422f,.341f,.191f};
        float offset[N]={3.136f,3.096f,3.048f,2.984f,2.928f,2.895f,2.906f,2.93f,2.972f,3.025f};
        shell(48,N-1,[&](float u,float v){int j=int(.5f+v*(N-1));return V{x+radius[j]*cosf(TAU*u),offset[j]+radius[j]*1.206f*sinf(TAU*u),z[j]};},M(ox.c,SKIN,5));
        for(int j:{3,5,7})for(int i=0;i<40;i++){
            auto p=[&](int k){return V{x+(radius[j]+.003f)*cosf(TAU*k/40),offset[j]+(radius[j]*1.206f+.003f)*sinf(TAU*k/40),z[j]};};
            line(p(i),p(i+1),.014f,tar);
        }
        // Intakes, exhaust under both nacelles, boot, service grilles.
        oval({x,2.68f,2.843f},{.244f,.13f,.104f},black,20,10);
        oval({x,2.671f,2.917f},{.183f,.085f,.057f},soot,18,10);
        for(float s:{-1.f,1.f}){
            V p={x+s*.415f,2.768f,2.117f},q=p+V(s*.267f,-.12f,-.273f);
            tube(p,q,.112f,bright,16,.13f);tube(q,q+V(s*.01f,0,-.01f),.106f,soot,16);
            for(int j=0;j<7;j++)line({x+s*.476f,2.851f,1.29f+.041f*j},{x+s*.471f,2.995f,1.26f+.041f*j},.022f,tar);
        }
        V hub={x,3.008f,3.02f};
        tube(hub-Z*.072f,hub+Z*.092f,.215f,black,24,.222f);
        oval(hub+Z*.081f,{.203f,.203f,.392f},bright,28,14);
        tube(hub+Z*.405f,hub+Z*.494f,.117f,ox,20,.017f);
    }
    void wheel(float x,float y,float z,float radius,float width,bool front){
        V p(x,y,z);
        shell(48,16,[&](float u,float v){
            float b=TAU*v;
            float hi=.716f+.291f*pp(sinf(b),.73f);
            V t=p+V(.5f*width*pp(cosf(b),.603f),radius*hi*cosf(TAU*u),radius*hi*sinf(TAU*u));
            if(act.take==LAND||act.take==ANSWER){
                float height=a.at(t).y;
                if(height<0)t.y-=height/a.u.y;
            }else t.y=max(t.y,-.008f+act.bump);
            return t;
        },rubber,true);
        tube(p-X*width*.342f,p+X*width*.342f,radius*.521f,tar,28);
        for(float s:{-1.f,1.f}){
            V o=p+X*s*width*.346f;
            rim(o,Y,Z,radius*.471f,.028f,bright,28);
            tube(o,o+X*s*.014f,radius*.363f,joint,20);
            double hit=Rescue::axle(front),t=max(hit,double(act.s));
            double slip=(front?.033:.063),skid=slip*Rescue::speed(hit)*(1.-exp(-(t-hit)/slip));
            float travel=act.take==LAND?float(Rescue::downstrip(t)-Rescue::downstrip(hit)-skid):act.take==ANSWER?(act.ship.o.z-394.2f):0.f;
            // Seven bolt holes become a soft annulus when the swept angle
            // during one exposure is larger than the distance between holes.
            float swept=act.take==LAND?float(Rescue::speed(t)*(1.-exp(-(t-hit)/slip))*.41/(24.*radius)):0;
            if(swept>.57f){
                rim(o+X*s*.016f,Y,Z,radius*.267f,radius*.068f,M(mix(joint.c,soot.c,.39f),PANEL),28);
            }else for(int j=0;j<7;j++){
                float a=TAU*j/7+travel/radius;
                V b=o+(Y*cosf(a)+Z*sinf(a))*radius*.267f;
                tube(b,b+X*s*.023f,radius*.066f,soot,8);
            }
            tube(o,o+X*s*.056f,radius*.141f,bright,12);
        }
        if(!front)for(float d:{-.19f,.19f}){
            if(act.take!=LAND&&act.take!=ANSWER){rim(p+X*width*d,Y,Z,radius*.999f,.012f,soot,36);continue;}
            V last;
            for(int j=0;j<=48;j++){
                float angle=j*TAU/48;
                V q=p+X*width*d+(Y*cosf(angle)+Z*sinf(angle))*(radius*.999f);
                q.y+=max(0.f,.005f-a.at(q).y)/a.u.y;
                if(j)line(last,q,.012f,soot);
                last=q;
            }
        }
    }
    void gear(){
        for(float d:{-1.f,1.f}){
            V t=act.hub(int(d));
            wheel(t.x,t.y,t.z,.384f,.301f,false);
            V top=side(d,-.663f,1.112f);
            tube(top,t-X*d*.117f,.113f,enamel,12,.087f);
            tube(top+Z*.14f,t-X*d*.15f+Z*.05f,.12f,joint,12,.064f);
            tube(side(d,-1.935f,1.176f),t-X*d*.114f,.062f,tar,10,.047f);
            tube(t-X*d*.164f,t-X*d*.274f+Y*.19f,.078f,bright,10);
            line(side(d,-.952f,1.139f,.045f),t-X*d*.118f+Z*.027f,.026f,soot);
            oval(top,{.235f,.184f,.393f},enamel,20,10);
        }
        V t=act.hub(0);
        wheel(t.x,t.y,t.z,.284f,.189f,true);
        for(float d:{-1.f,1.f}){
            V p=V(d*.115f,.642f,5.207f);
            tube({d*.115f,t.y,t.z},p,.028f,bright,8,.038f);
            tube(p,{d*.13f,1.134f,4.68f},.039f,joint,7);
        }
        tube({0,.53f,5.192f},{0,1.163f,5.317f},.052f,bright,10,.113f);
        box({0,.963f,5.109f},{.379f,.082f,.812f},tar);
    }
    void build(){hull();fin();for(float d:{-1.f,1.f})wing(d);gear();}
};
