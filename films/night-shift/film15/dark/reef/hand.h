#pragma once
#include "bone.h"
namespace reef {
// The ordering runs from the anterior (radial) edge of the flipper to
// the ulnar edge. Counts include the metacarpal. The long internal rays
// extend almost to the end of the paddle. The two outer rays end early.
constexpr int digitSize[4]={3,8,7,4};
constexpr float digitLengths[4][8]={
 {9.f,10.f,7.25f}, {12.5f,11.25f,9.5f,7.5f,6.f,4.25f,3.f,1.625f},
 {9.f,9.625f,9.f,7.375f,5.375f,3.5f,2.25f}, {5.25f,5.375f,4.375f,2.25f}
};
constexpr float rayBegin[4]={.406f,.414f,.414f,.404f};
constexpr float rayEnd[4]={.648f,.975f,.941f,.616f};
inline float rayChord(float t,int j,float end){
    constexpr float starts[]={.193f,.366f,.537f,.696f},ends[]={.135f,.339f,.613f,.779f};
    return mix(starts[j],ends[j],ss(.39f,end,t));
}
inline V knuckle(const Pose&p,int j,float t,int side,float radius){
    float e=rayEnd[j],v=rayChord(t,j,e);
    float age=old(p),k=progress(p);
    float q=ss(.4f,e,t);
    v+=k*(.019f+.018f*age)*sinf(17.f*t+1.08f*j)*q;
    V a=arm(p,t,v,side);
    a.y=mix(a.y,soil(a)+radius*(.641f+.275f*sinf(23.7f*t+2.04f*j))-.0081f*age,k);
    return a;
}
// A cetacean hand bears weight along its span in cartilage, not on its
// knuckles. The exposed pieces are flattened, with unequal heads, lateral
// grooves and a torsion from one joint to the next. Wear acts from one
// margin at a time. The short, nearly buried end pieces are independent.
inline void phalanx(Scene&s,V a,V b,V edge,float r,float h0,int id,int j,int i,bool tip,int side){
    V T=un(b-a),U=axial(edge,T),V0=un(cross(T,U));
    if(V0.y<0)V0=-V0;
    float age=old(s.pose),length=len(a-b);
    const int sides=(side<0?16:11),steps=(side<0?16:11);
    float theta=(.46f*h(id,312)-.23f)+.167f*age*(h(id,52)-.5f);
    float slope=(h(id,212)-.49f)*.315f,bevel=(h(id,211)-.5f)*.262f;
    float hook=(h(id,134)-.47f)*.61f+(1.35f-j)*.174f;
    float ageBend=(h(id,245)-.59f)*.187f;
    float flat=.756f+.232f*h(id,177);
    float grind=.58f+.32f*h(id,11);
    int bite=h(id,104)>.394f?1:-1;
    V n[17][16];
    Vertex p[17][16];
    auto pt=[&](int k,int l)->Vertex&{return p[k][(l+sides)%sides];};
    for(int k=0;k<=steps;k++){
        float u=.5f-.5f*cosf(PI*k/steps);
        float phi=theta*(u-.33f)+.086f*sinf(PI*u)*bite;
        float dome=std::min(r,length*.236f)*sinf(PI*u);
        V waist=mix(a,b,u)+U*(dome*(hook+.16f*(.36f-u)))+
              V0*(dome*(.176f+ageBend-.115f*(u-.3f)));
        float wide=mix(.722f,.575f,ss(.1f,.77f,u));
        wide+=(.273f+.11f*h(id,734))*gaussian((u-.073f)*6.96f)+(.287f+.164f*h(id,173))*gaussian((u-.903f)*5.31f);
        float broad=.812f+.087f*cosf(u*TAU)+.155f*gaussian((u-.133f)*6.4f);
        float round=mix(.597f,1.f,ss(0,.115f,min(u,1-u)));
        if(tip)round*=1.f-.342f*ss(.336f,.993f,u);
        float shape=sinf(PI*u);
        for(int l=0;l<sides;l++){
            float ang=TAU*l/sides;
            float x=cosf(ang),y=sinf(ang);
            float notch=.2f*ss(.5f,.961f,x*bite)*gaussian((u-grind)*10.78f);
            float growth=.043f*sinf(3*ang+2.38f*u+i*8.13f)+.034f*cosf(5.f*ang-4.f*u+j*4.7f);
            float abrasion=.046f*(h(k,l,id)-.5f)+.051f*(h(l,id,371)-.5f);
            float keel=.109f*gaussian((x-.183f)*5.7f)*shape;
            float flute=gaussian((y+.061f)*4.f)*shape*(.137f+.139f*age);
            float level=1.f+growth+abrasion-notch*(.491f+age*.629f)-flute+keel;
            float dx=r*wide*round*(x*level+.097f*sinf(PI*u)*y);
            float dy=h0*broad*flat*round*(y*(level+.061f*sinf(PI*u)*x));
            dy+=h0*.129f*(1.f-shape)*abs(x);
            float toe=ss(.519f,1.f,u)-ss(.473f,0.f,u);
            float bias=(x*mix(slope,bevel,u)+toe*.206f*(x*x-.414f)+.078f*y);
            float dz=min(length*.19f,r)*(bias*(1-.84f*shape));
            V radial=revolve(U,V0,phi)*dx+revolve(V0,-U,phi)*dy;
            auto&v=pt(k,l);
            v.p=waist+T*dz+radial;
            v.uv=V(u*length,dx,dy);
            n[k][l]=radial;
        }
    }
    for(int k=0;k<=steps;k++)for(int l=0;l<sides;l++){
        V g=pt(k,l+1).p-pt(k,l-1).p;
        V q=pt(min(steps,k+1),l).p-pt(max(0,k-1),l).p;
        V v=un(cross(g,q));if(dot(v,n[k][l])<0)v=-v;
        pt(k,l).n=v;
    }
    Mat base=bone(id,jawplate,1.24f),end=bone(id,collar,1.181f);
    for(int k=0;k<steps;k++)for(int l=0;l<sides;l++)
        smoothPatch(s,pt(k,l),pt(k,l+1),pt(k+1,l+1),pt(k+1,l),k==0||k+1==steps?end:base);
    for(int k:{0,steps}){
        V norm=k?T:-T,centre=(k?b:a)+norm*(.011f*min(r,length));
        for(int l=0;l<sides;l++){
            auto&p0=pt(k,l),&p1=pt(k,l+1);
            s.tri(p0.p,p1.p,centre,un(norm+p0.n*.317f),un(norm+p1.n*.317f),norm,end);
        }
    }
}
inline void digits(Scene&s,int side){
    const auto&p=s.pose;
    for(int j=0;j<4;j++){
        int n=digitSize[j];
        float full=0;
        for(int i=0;i<n;i++)full+=digitLengths[j][i];
        float a=rayBegin[j],end=rayEnd[j];
        for(int i=0;i<n;i++){
            int id=3311+77*j+5*i+side;
            float L=digitLengths[j][i];
            float w=(end-rayBegin[j])*(L/full*.883f+.117f/n);
            float b=a+w;
            float sixth=i/float(n-1);
            float thick=(j==0?.048f:j==1?.051f:j==2?.037f:.025f)*(1.f-.592f*sixth*sixth);
            float radius=(j==0?.074f:j==1?.064f:j==2?.055f:.042f)*(1.f-.471f*sq(sixth));
            float margin=min(.00223f,w*.046f)*(.717f+.641f*h(id,71));
            V base=knuckle(p,j,a+margin,side,thick),tip=knuckle(p,j,b-margin,side,thick);
            if(!near(s,mix(base,tip,.5f),len(base-tip))) {a=b;continue;}
            V across=un(arm(p,(a+b)*.5f,.71f,side)-arm(p,(a+b)*.5f,.27f,side));
            float play=(.015f+(.043f+.038f*sixth)*old(p))*progress(p);
            V delta=across*(play*(h(j,i,811)-.5f));
            V off=across*(play*(h(j,i,816)-.5f));
            if(i+1==n&&j==2)off+=across*(.046f*old(p));
            float slip=old(p)*thick*(.478f*h(id,156)-.251f);
            delta.y+=slip;
            off.y+=slip*.7f+old(p)*thick*(h(id,823)-.5f)*.24f;
            phalanx(s,base+delta,tip+off,across,radius,thick,id,j,i,i+1==n,side);
            a=b;
        }
    }
}
inline void paddle(Scene&s,int side){
    const auto&p=s.pose;
    int id=496+side;
    float k=progress(p);
    auto q=[&](float t,float w,float thick){
        V a=arm(p,t,w,side);a.y=mix(a.y,soil(a)+thick,k);return a;
    };
    V humerus=q(.012f,.371f,.152f),joint=q(.135f,.397f,.109f);
    V u=un(q(.112f,.8f,0)-q(.112f,.22f,0)),T=un(joint-humerus);
    V y=un(cross(u,T));
    if(y.y<0)y=-y;
    if(near(s,joint,1.1f)){
        // The head is ball-shaped. Its lesser and greater tuberosities
        // remain distinct after the joint has dropped out of the glenoid.
        limb(s,humerus,joint,u,.176f,.105f,id,16,.89f,shaft,1.14f);
        heft(s,humerus+Y*.016f,u*.147f,y*.145f,T*.144f,bone(id,collar),id,13,8);
        heft(s,mix(humerus,joint,.28f)-u*.106f+y*.071f,u*.061f,y*.073f,T*.162f,bone(id+16,shaft),id+16,11);
        for(int i:{-1,1}){
            int v=id+5+i;
            V a=q(.144f,.411f+i*.137f,.089f);
            V b=q(.354f,.434f+i*.166f,.074f);
            V c=mix(a,b,.48f)+u*(i*.033f);
            float radius=i<0?.105f:.097f;
            loftCurve(s,u,{{a,radius*.81f,.061f},{mix(a,c,.18f),radius,.079f},{c,radius*.70f,.054f},
                           {mix(c,b,.829f),radius*1.11f,.079f},{b,radius*1.1f,.064f}},
                       4,12,bone(v,shaft,1.121f),v,.049f);
            if(i>0)limb(s,a-u*.011f,a+u*.096f-T*.046f,T,.059f,.046f,v+23,10,.36f,collar);
        }
        for(int row=0;row<2;row++){
            int total=row?4:3;
            for(int j=0;j<total;j++){
                int v=id+61+j*3+row;float u0=(j+.5f)/total;
                V c=q(.367f+.027f*row,.146f+.587f*u0,.042f+.013f*h(v,42));
                c+=T*((h(v,17)-.5f)*.025f);
                float f=.85f+.196f*h(v,32);
                heft(s,c,u*((row?.056f:.072f)*f),y*.043f,T*.054f,bone(v,collar,1.13f),v,10,6,.734f);
            }
        }
    }
    digits(s,side);
}
// Broad, high and roughly triangular, without the conspicuous acromion of
// many other rorquals. Twist the blade from the cup towards the dorsal edge.
inline void scapula(Scene&s,int side){
    const auto&p=s.pose;
    float late=progress(p),age=old(p),k=float(side);
    int id=5801+side;
    V base=arm(p,0,.338f,side)-X*.061f;
    if(!near(s,base,1.85f))return;
    V socket=base+V(.017f,.074f,-.037f*k);
    V dorsal=p.section(-2.13f).at(.667f,k*.564f);
    V fallen=base+V(-.442f,.171f,k*.788f);
    fallen.y=soil(fallen)+(side>0?.037f:.054f);
    V back=mix(dorsal,fallen,late);
    V mid=mix(socket,back,.57f)+V(-.036f,.107f*late,k*.172f*(1-late));
    V chord=un(back-socket);
    V U=axial(un(X+Z*(.21f*k*late)),chord);
    V N=un(cross(U,chord));
    if(dot(N,mix(Z*k,Y,late))<0)N=-N;
    Mat m=bone(id,plate,.997f);
    auto point=[&](float t,float d,float sign){
        V c=mix(mix(socket,mid,t),mix(mid,back,t),t);
        float wing=.128f+.551f*powf(max(.01f,t),1.08f)-.061f*sinf(t*PI);
        float bowl=.139f*t*sq(d)*(.941f+.057f*sinf(9.f*d));
        float flare=(.056f+.053f*d)*ss(.23f,.981f,t)*sq(d);
        float tip=.179f*ss(.5f,1.f,t)*(1-.336f*d)*sq(d);
        float edge=.049f*ss(.817f,1.f,abs(d))+.041f*ss(.89f,1.f,t);
        float thick=.022f+.107f*sq(1-t)+.201f*edge;
        float nubs=.012f*sin(9*d+1.6f*t+side)+.0034f*sinf(36*d-2.17f*t);
        float ridge=.039f*gaussian((d-.063f+.163f*t)*6.21f)*ss(1.f,.46f,t);
        V v=c+U*(wing*d+flare)-chord*(tip+.079f*age*ss(.822f,1.f,d)*ss(.61f,.98f,t));
        v+=N*(ridge+.296f*bowl+sign*thick+nubs);
        return v;
    };
    int rows=16,cols=25;
    for(int sideFace:{-1,1}){
        int stride=cols+1;vector<dark::Vertex>mesh(size_t(stride)*(rows+1));
        for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
            float t=j/float(rows),a=2.f*i/cols-1.f;
            V q=point(t,a,sideFace);
            V v=un(cross(point(t,a+.005f,sideFace)-q,point(t+.005f,a,sideFace)-q));
            if(dot(v,N)*sideFace<0)v=-v;
            mesh[i+j*stride]={q,v,{t,a,0}};
        }
        for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
            int k=i+j*stride;
            smoothPatch(s,mesh[k],mesh[k+1],mesh[k+1+stride],mesh[k+stride],m);
        }
    }
    for(int sideEdge:{-1,1}){
        for(int j=0;j<rows;j++){
            float a=float(j)/rows,b=float(j+1)/rows;
            s.quad(point(a,sideEdge,-1),point(a,sideEdge,1),point(b,sideEdge,1),point(b,sideEdge,-1),bone(id,collar));
        }
        float edge=sideEdge<0?0.f:1.f;
        for(int i=0;i<cols;i++){
            float a=2.f*i/cols-1,b=2.f*(i+1)/cols-1;
            s.quad(point(edge,a,-1),point(edge,a,1),point(edge,b,1),point(edge,b,-1),bone(id,collar));
        }
    }
    heft(s,socket,U*.168f,N*.109f,chord*.102f,bone(id+61,collar,.91f),id+61,14,7,.763f);
    limb(s,socket+U*.071f,socket-U*.178f+N*.076f,N,.049f,.033f,id+111,9,.17f,collar);
}
inline void flippers(Scene&s){
    for(int k:{-1,1}){scapula(s,k);paddle(s,k);}
}
}
