#pragma once
#include "bone.h"

namespace reef {
struct Spinal{
    V p,t,u,w;
    float length,r,height;
    float chest,lower,tail;
    V at(float x,float y,float z)const{return p+t*x+u*y+w*z;}
};
inline Spinal frameAt(const Pose&p,int i){
    V c=vertebra(p,i),a=vertebra(p,max(0,i-1)),b=vertebra(p,min(52,i+1));
    float x=centres[i],length=(centres[min(52,i+1)]-centres[max(0,i-1)])*(i==0||i==52?1.f:.5f);
    float chest=ss(-2.44f,-1.34f,x)*ss(1.61f,.05f,x);
    float lower=ss(-1.27f,.91f,x)*ss(4.012f,2.17f,x);
    float caud=ss(2.731f,4.887f,x);
    float scope=old(p);
    float loosen=(.163f*scope+.044f*progress(p))*(.674f+caud);
    V t=un(b-a+V(0,h(i,511)-.5f,h(i,512)-.5f)*(length*loosen));
    float roll=p.roll+.091f*sinf(2.24f*x)-.095f+loosen*(h(i,578)-.5f);
    roll+=scope*(.162f*sinf(3.209f*x+.4f)+.087f*sinf(9.312f*x+1.5f)-.084f);
    roll+=scope*((i==26?.831f:i==28?-.58f:i==32?.61f:0.f)+.421f*caud*sinf(2.45f*x));
    roll+=scope*ss(3.16f,5.92f,x)*(.62f*cosf(x*3.31f)+1.296f*(h(i,445)-.5f));
    V U=axial(Y,t),W=un(cross(t,U));
    float r=width(x)*(.921f+.068f*chest+.103f*caud);
    return {c,t,revolve(U,W,roll),revolve(W,-U,roll),.435f*length,r,r*(.821f+.071f*caud),chest,lower,caud};
}
inline void centrumBody(Scene&s,const Spinal&f,int i,int detail){
    int id=790+i;
    int n=detail==2?20:detail?14:11;
    int slices=detail==2?16:detail?10:7;
    vector<Ring>body;body.reserve(slices+1);
    float A=f.length,R=f.r,H=f.height,offset=TAU*h(i,783);
    for(int j=0;j<=slices;j++){
        float t=-cosf(PI*j/slices),e=abs(t);
        float ring=.819f+.167f*ss(.22f,.81f,e)+.047f*gaussian((e-.843f)*12.f)-.082f*ss(.934f,1.f,e);
        float l=ring*(1+.047f*sinf(6*t+offset));
        V q=f.at(t*A,-H*.043f*(1-t*t),R*.028f*sinf(t*3.f+offset));
        body.push_back({q,f.w,f.u,R*ring,H*l});
    }
    loft(s,body,n,bone(id,centrum),id,.058f,false,false);
    for(int sign:{-1,1}){
        Ring r=sign<0?body.front():body.back();
        V N=f.t*sign;
        Mat cap=bone(id,joint,.873f);
        auto at=[&](int j,int ring){
            float t=TAU*(j%n)/n;
            float b=cosf(t),c=sinf(t);
            float erode=1+.041f*sinf(3*t+offset)+.027f*sinf(4*t-1.931f*i);
            float radius=ring==0?1.047f:ring==1?.886f:ring==2?.673f:.393f;
            float depth=ring==0?-.113f:ring==1?.062f:ring==2?-.012f:-.073f;
            V v=r.l*(b*r.a)+r.n*(c*r.b);
            V q=r.p+v*(erode*radius)+N*(depth*A);
            return dark::Vertex{q,un(N+un(v)*(ring==0?.744f:ring==1?.202f:-.11f)),{v.y,v.x,v.z}};
        };
        int rings=detail==2?3:2;
        for(int j=0;j<n;j++){
            for(int k=0;k<rings;k++){
                auto a=at(j,k),b=at(j+1,k),c=at(j+1,k+1),d=at(j,k+1);
                smoothPatch(s,a,b,c,d,k==0?bone(id+356,plate,1.089f):cap);
            }
            auto a=at(j,rings),b=at(j+1,rings);
            V v=r.p-N*(A*.096f);
            s.tri(a.p,b.p,v,a.n,b.n,N,cap);
        }
    }
}
inline void branches(Scene&s,const Spinal&f,int i,int detail){
    float x=centres[i],R=f.r,H=f.height,L=f.length;
    int id=i*37+631;
    float shortNeck=ss(-2.29f,-2.61f,x);
    float offset=.024f*sinf(x*4.11f)+.013f*sinf(11.62f*x);
    float deep=1.f-.741f*ss(2.35f,5.09f,x);
    float archHeight=(H*(1.57f+.43f*shortNeck))*(1.f-.315f*f.tail);
    int n=detail==2?10:detail?8:6;
    bool opening=i<36;
    if(opening){
        // One continuous neural arch. Keeping the two pedicles on a single
        // swept surface preserves the narrow canal all the way round the
        // bend and keeps an artificial cut out of the dorsal junction.
        float half=min(.086f,.877f*L);
        vector<Knot> loops;
        auto append=[&](int side){
            float k=side;
            V root=f.at(-.138f*L,.457f*H,k*.497f*R);
            V a=f.at(-.112f*L,.968f*H,k*(.693f+.049f*shortNeck)*R);
            V b=f.at(.006f*L,1.326f*H,k*(.642f+.031f*shortNeck)*R);
            V c=f.at(.139f*L,archHeight+.069f*R,k*.415f*R);
            if(side<0){
                loops.push_back({root,half,R*.29f});
                loops.push_back({a,half*.873f,R*.207f});
                loops.push_back({b,half*.808f,R*.173f});
                loops.push_back({c,half*.974f,R*.19f});
                loops.push_back({f.at(.217f*L,archHeight+.169f*R,0),half*1.079f,R*.221f});
            }else{
                loops.push_back({c,half*.993f,R*.185f});
                loops.push_back({b,half*.776f,R*.183f});
                loops.push_back({a,half*.841f,R*.219f});
                loops.push_back({root,half,R*.316f});
            }
        };
        append(-1);append(1);
        loftCurve(s,f.t,loops,detail==2?3:2,n+2,bone(id+3,shaft,.947f),id+3,.081f);
        if(i>0&&i<30)for(int side:{-1,1}){
            float k=side;
            int mark=id+side+6;
            V pedicle=f.at(.039f*L,1.192f*H,k*.671f*R);
            V hinge=f.at(-.212f*L,1.36f*H,k*.537f*R);
            V eye=f.at(-1.007f*L,archHeight*.894f,k*.643f*R);
            V axis=un(eye-hinge);
            float r=.189f*R;
            V palm=un(f.w*k-.32f*f.u);
            V P=axial(palm,axis),Q=un(cross(P,axis));
            loftCurve(s,P,{{pedicle,1.34f*r,r*1.07f},
                           {hinge,r,r*.779f},{mix(hinge,eye,.68f),r*1.12f,r*.695f},
                           {eye,r*.831f,r*.574f},{eye+axis*r*.273f,r*.38f,r*.241f}},
                      detail>=2?3:1,n,bone(mark,joint,.997f),mark,.101f);
            if(detail){
                V place=mix(hinge,eye,.688f)+P*.108f*r;
                heft(s,place,P*(r*1.093f),Q*(r*.668f),axis*(r*.961f),bone(mark+23,collar,.896f),mark+23,n,5);
            }
        }
    }
    if(i>1&&i<40){
        float reach=(.154f+.072f*f.lower+.105f*f.chest)*deep*(1-shortNeck*.612f);
        reach*=.87f+.221f*h(i,139);
        reach*=mix(.65f,1.f,ss(.16f,.68f,s.loss));
        if(i==12||i==26||i==32||i==21)reach*=1-.646f*exposed(s.pose);
        reach*=1-.259f*old(s.pose)*h(i,844);
        float shift=(.68f*L+.39f*reach)*(.667f+.51f*h(i,345));
        float half=min(.095f,.891f*L);
        V b=f.at(.135f*L,archHeight+.119f*R,0);
        if(i>=36)b=f.at(.021f*L,.687f*H,0);
        float depth=R*(.352f-.157f*f.lower);
        float twist=.181f*(h(i,319)-.5f),tip=.711f+.232f*h(i,821);
        bool cracked=(i==12||i==26||i==32||i==21);
        float trunc=cracked?ss(.448f,.91f,s.loss):0.f;
        vector<Ring> flap;
        int rings=detail==2?19:detail?13:9;
        for(int j=0;j<=rings;j++){
            float z=.5f-.5f*cosf(PI*j/rings);
            float turn=.259f*z+.741f*z*z;
            float up=(reach*(1.125f+.087f*tip)+.038f)*z-.038f;
            float u=.541f+.459f*ss(.183f,.023f,z)+.237f*ss(.313f,.847f,z);
            float radius=depth*(.471f+.541f*ss(.427f,.047f,z)+.183f*ss(.513f,.883f,z));
            float t=ss(.812f,1.f,z);
            float edge=mix(sqrtf(max(.014f,1.f-t*t)),.839f-.26f*t,trunc);
            float w=half*(u+.186f*gaussian((z-.804f)*8.39f))*edge;
            radius*=edge*(1.f+.102f*sinf(7.191f*z+i*.31f));
            float across=(.61f*z+.39f*turn)*shift+.098f*half*sinf(3.92f*z+2.286f*i)*sinf(PI*z);
            V p=b+f.u*up+f.t*across+f.w*(offset*deep*turn+.012f*sinf(i*9.72f)*z);
            float angle=twist*z;
            V U=revolve(f.t,f.w,angle),W=revolve(f.w,-f.t,angle);
            flap.push_back({p,U,W,w,radius,1.f+.461f*t});
        }
        loft(s,flap,n+2,bone(id+10,plate),id+10,.092f,true,true,cracked);
    }
    if(i<37){
        for(int side:{-1,1}){
            int jid=id+side+14;
            float k=side;
            float unjoint=old(s.pose)*ss(14.f,22.f,float(i));
            float sever=ss(.54f,.96f,s.loss)*((i==26&&side==-1)||(i==22&&side>0)||(i==15&&side>0)||(i==29&&side<0));
            float wing=(.187f+.071f*f.chest+.334f*f.lower)*deep*(.887f+.166f*h(i,side,661));
            if(i>=7&&i<=20)wing=.314f+.047f*sinf(.311f*i)+.143f*ss(18,20,float(i));
            if(i<7)wing=.259f-.027f*shortNeck;
            wing*=1.f+(.129f*h(jid,21)-.067f)*unjoint-.267f*sever;
            float residual=.067f+.23f*h(jid,225);
            float tip=.31f+.683f*h(jid,471);
            float bend=.108f*sin(7.34f*i+2.51f*side);
            float u0=.018f*sinf(i*3.71f+side);
            float width=min(.115f,L*1.026f);
            vector<Ring> brace;
            int rings=detail==2?18:detail?10:7;
            for(int j=0;j<=rings;j++){
                float z=.5f-.5f*cosf(PI*j/rings);
                float e=ss(.809f,.999f,z);
                float ball=gaussian((z-.763f)*8.41f);
                float taper=mix(sqrtf(max(.009f,1.f-e*e)),.92f-.35f*e,sever);
                float outer=.119f+.307f*tip;
                float r=(.581f+.431f*ss(.571f,.027f,z)+.253f*ball)*width;
                r*=taper*(1.f+.071f*cosf(8.72f*z+jid*.13f));
                float hh=R*(.128f+.182f*ss(.677f,.013f,z)+outer*.121f*ball)*taper;
                float tension=ss(.229f,.953f,z);
                float xx=.398f*L*z+(.032f*sinf(float(i)*3.613f)+unjoint*wing*.182f*(h(jid,981)-.5f))*tension;
                float yy=(.154f+.197f*sinf(z*PI))*H-.119f*f.lower*tension+
                         z*z*wing*unjoint*(h(jid,191)-.5f)*.312f;
                yy+=u0*(.59f+tip)*z*z+.009f*ball;
                float zz=k*mix(.414f*R,wing+.018f*tip-.023f*sever,z);
                V centre=f.at(xx,yy,zz);
                float theta=bend*z+.092f*sinf(4.184f*z+jid);
                V U=revolve(f.t,f.u,theta),V0=revolve(f.u,-f.t,theta);
                brace.push_back({centre,U,V0,r,hh,.86f+residual+taper*sever*.731f});
            }
            bool brokenWing=(i==26&&side==-1)||(i==22&&side>0)||(i==15&&side>0)||(i==29&&side<0);
            loft(s,brace,n+2,bone(jid,shaft,.947f),jid,.102f,true,true,brokenWing);
            if(i>=7&&i<32){
                V bed=f.at(.079f*L,.286f*H,k*.781f*R);
                heft(s,bed,f.t*(.708f*width),f.u*(.286f*R),f.w*(.293f*R),bone(jid+71,collar),jid+71,8,5);
            }
        }
    }
    if(i>=32&&i<45){
        float height=.196f*ss(5.56f,3.16f,x);
        V end=f.at(L*1.33f,-H*.881f-height,0);
        for(int side:{-1,1}){
            V a=f.at(.736f*L,-.646f*H,side*.437f*R);
            V b=f.at(.921f*L,-H*.889f-height*.37f,side*.311f*R);
            loftCurve(s,f.t,{{a,.232f*R,.18f*R},{b,.201f*R,.132f*R},{end,.244f*R,.141f*R}},1,6,
                       bone(id+side+26),id+side+26);
        }
    }
}
inline void spine(Scene&s){
    auto&p=s.pose;
    for(int i=0;i<53;i++){
        auto f=frameAt(p,i);
        if(!near(s,f.p,.87f))continue;
        int detail=(s.shot==dark::PARISH&&i>=9&&i<=31)||(s.shot==dark::VAULT&&i>=12&&i<=21)?2:
                    s.shot==dark::CITY||i>=39?0:1;
        centrumBody(s,f,i,detail);
        branches(s,f,i,detail);
        if(i<52){
            auto b=frameAt(p,i+1);
            V a=f.at(.79f*f.length,0,0),q=b.at(-.83f*b.length,0,0);
            float binding=1.f-.316f*old(p);
            float w=min(f.r,b.r)*binding;
            V u=axial(f.u,un(q-a)),v=cross(un(q-a),u);
            Mat disc=Mat(rgb(107,92,74)*(.87f+.271f*h(i,629)),.118f,code(rind,i+419),.81f);
            if(i<23||h(i,541)<.81f)loft(s,{{a,u,v,.763f*w,.837f*w},{mix(a,q,.5f),u,v,.733f*w,.831f*w},
                                           {q,u,v,.713f*w,.791f*w}},detail?11:7,disc,i+552,.119f);
        }
    }
}
}
