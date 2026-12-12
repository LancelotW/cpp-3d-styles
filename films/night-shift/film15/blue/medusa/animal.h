#pragma once
#include "../camera.h"

// A small halicreatid trachymedusa. Lengths are in metres, including the
// 42 mm bell. The rim carries one continuous row of unequal tentacles.
namespace blue::glass {
constexpr float radius=.021f;
inline V position(float t){
    // Absolute positions in the water column, crossing the path of the
    // descent. Tangents are continuous across the lateral displacement.
    struct Key{float s;V p;};
    static constexpr Key marks[]={
        {0.f,{7.4942093f, .2466523f,-5.2096925f}},
        {1.32f,{7.4978876f, .1525370f,-5.1839852f}},
        {2.46f,{7.5036802f, .1194853f,-5.1732526f}},
        {3.59f,{7.5005507f, .1134224f,-5.1464262f}},
        {4.67f,{7.4887676f, .0713599f,-5.1002293f}},
        {5.621f,{7.5031490f, .0150557f,-5.0477314f}},
        {6.71f,{7.5548258f,-.0363570f,-4.9884901f}},
        {7.951f,{7.6164846f,-.0758804f,-4.9371343f}},
        {9.45f,{7.6793656f,-.1263574f,-4.8862972f}},
        {10.95833f,{7.7126417f,-.1428936f,-4.8169808f}}
    };
    int i=0;while(i<8&&t>=marks[i+1].s)i++;
    Key a=marks[max(0,i-1)],b=marks[i],c=marks[i+1],d=marks[min(9,i+2)];
    float dt=c.s-b.s,u=(t-b.s)/dt,v=1-u;
    V p=b.p+(c.p-b.p)*(u*u*(3-2*u))+
               (c.p-a.p)*(u*v*v*dt/(c.s-a.s))-(d.p-b.p)*(u*u*v*dt/(d.s-b.s));
    p+=V(.00082f*sinf(2.15f*t),.00153f*sinf(1.829f*t+.85f),.00098f*cosf(2.241f*t));
    return p;
}
struct Body {
    float t;
    V origin,up,right,across,flow;
    float beat,spin,wind,lean;
    Body(float t):t(t),origin(position(t)){
        V f=un(V(-.392f,0,1)),r=un(cross(Y,f));
        wind=gaussian((t-4.703f)/.946f);
        lean=-.163f+.191f*cosf(.734f*t+.392f)-.671f*wind+.626f*ss(5.31f,9.831f,t);
        float tilt=.328f*cosf(.334f*t+.415f)-.266f*ss(1.71f,6.92f,t)-.228f*gaussian((t-7.81f)/1.96f)+.55f*ss(8.22f,11.71f,t);
        up=un((r*sinf(lean)+Y*cosf(lean))*cosf(tilt)+f*sinf(tilt));
        V radial=un(cross(up,f)),companion=un(cross(up,radial));
        spin=.317f+.123f*t+.184f*sinf(.688f*t-.34f)+.428f*ss(3.55f,7.1f,t);
        right=radial*cosf(spin)+companion*sinf(spin);across=un(cross(up,right));
        beat=TAU*(t*.358f+.057f*sinf(.914f*t)+.204f*ss(3.658f,5.632f,t));
        flow=r*(.017f-.061f*gaussian((t-4.162f)/.79f)+.018f*gaussian((t-5.71f)/1.55f)-.042f*ss(5.3f,8.5f,t))
              -Y*(.015f+.055f*wind+.004f*sinf(.68f*t)) +f*(.006f+.012f*sinf(.491f*t+.86f));
    }
    V dir(float angle)const{return right*cosf(angle)+across*sinf(angle);}
    V tangent(float angle)const{return across*cosf(angle)-right*sinf(angle);}
    float squeeze(float angle=0,float fraction=1)const{
        float phase=beat-1.376f*fraction+.119f*fraction*sinf(3*angle+.46f*t);
        return sq(.5f+.5f*cosf(phase+.241f*sinf(phase)));
    }
    // f measured from apex to lip. layer=0 exumbrella, 1 subumbrella.
    V bell(float angle,float f,float layer=0)const{
        float a=f*PI*.5f;
        float pulse=squeeze(angle,f);
        float u=sinf(a),h=cosf(a);
        float ribs=cosf(8*angle+.093f*sinf(3*angle-.7f));
        float crease=cosf(27*angle+1.117f*sinf(6.f*angle+f*4.72f)+.572f*sinf(11*angle+16*f-.71f*t));
        float ripple=.021f*sinf(3*angle-.73f*t)+.014f*cosf(5*angle+.76f*t)
                      +.0042f*crease*ss(.591f,.962f,f);
        float wall=(1-.167f*pulse*sq(f))*(1+.023f*ribs*sq(u)+ripple*u);
        float r=(.988f-.035f*ss(.81f,1.f,f))*u*wall;
        float plaque=.056f*gaussian((f-.706f)/.118f)*q4(.5f+.5f*ribs);
        float crown=.196f*gaussian(f/.116f)+.044f*gaussian(f/.27f);
        float outside=(.571f+.112f*pulse)*h+crown+plaque;
        float inside=(.231f+.146f*pulse)*h;
        float y=mix(outside,inside,layer);
        r*=1-layer*(.036f+.076f*h);
        y+=.017f*u*sq(u)*cosf(8*angle+.77f*f)+ripple*sq(u)*.769f;
        y+=.027f*u*cosf(angle+1.39f*t)+.033f*wind*sinf(2*angle+.43f)*sq(u);
        V center=up*y+dir(angle)*r;
        center+=right*(.045f*wind*h*h-.021f*h*h*sinf(.73f*t));
        return center*radius;
    }
    V rim(float angle)const{return bell(angle,1,.435f);}
    V surfaceNormal(float angle,float u,float layer)const{
        u=max(.002f,u);
        V tangent=bell(angle+.003f,u,layer)-bell(angle-.003f,u,layer);
        V slope=bell(angle,u+.0012f,layer)-bell(angle,u-.0012f,layer);
        return un(cross(un(slope),un(tangent)));
    }
    float canal(int k,float u)const{
        return k*TAU/8+.015f*sinf(k*1.981f+u*2.5f)+.009f*sinf(7.331f*u+k*.473f);
    }
};
struct Fiber {
    float angle=0,length=0,r=0,rod=0,id=0;
    int start=0,n=0;
    bool principal=false;
};
struct Knot {V p,v,d;};
struct Veil {
    vector<Fiber> lines;
    vector<Knot> nodes;
    int tick=-176;
    static constexpr int fps=96;
    Veil(){
        Body g(tick/float(fps));
        RNG r(34169782);
        constexpr int count=256;
        for(int i=0;i<count;i++){
            float ang=TAU*(i+r(-.243f,.243f))/count;
            int tier=(i%16==0)?0:(i%8==0)?1:(i%4==0)?2:(i%2==0)?3:4;
            float length[]={.103f,.058f,.034f,.0198f,.0107f};
            float widths[]={.000103f,.000091f,.000072f,.000049f,.000033f};
            Fiber f;
            f.angle=ang;f.length=length[tier]*r(.571f,1.393f);f.r=widths[tier]*r(.73f,1.22f);
            f.rod=r(.28f,.76f);f.id=r(0,TAU);f.principal=tier<=1;
            f.start=int(nodes.size());f.n=std::clamp(int(ceilf(f.length/.001248f)),8,86);
            V p=g.rim(ang),side=g.dir(ang);
            nodes.push_back({p,V(0),un(side-g.up)});
            for(int j=1;j<=f.n;j++){
                float u=float(j)/f.n;
                V bend=side*(.81f-.537f*u)-g.up*(.47f+.31f*u)+g.flow*(24*u);
                p+=un(bend)*(f.length/f.n);
                nodes.push_back({p,V(0),un(bend)});
            }
            lines.push_back(f);
        }
    }
    void step(){
        ++tick;
        float t=tick/float(fps),dt=1.f/fps;
        Body g(t);
        float pulse=g.squeeze(.1f,.969f);
        V drift=g.flow-g.up*(.0051f+.021f*pulse);
        V vortex=un(V(.107f,.379f,1));
        for(auto& line:lines){
            Knot* chain=nodes.data()+line.start;
            V radial=g.dir(line.angle),along=g.tangent(line.angle);
            float dl=line.length/line.n;
            V foot=g.rim(line.angle);
            chain[0].v=(foot-chain[0].p)*fps;chain[0].p=foot;
            float speed=1.142f*t+line.id;
            float fan=.017f+.0052f*cosf(11*line.angle+.787f*t)+.0043f*sinf(speed);
            V eddy=along*(.0091f*cosf(speed)+.0056f*sinf(.914f*t+5*line.angle));
            float curl=.183f*cosf(2*line.angle-.94f*t)+.279f*sinf(line.id+1.56f*t);
            V first=un(radial*(.691f+.22f*cosf(line.angle*7-t))-
                       g.up*(.917f+.087f*sinf(speed))+.282f*along*(.674f*cosf(speed)+.326f*line.rod)+drift*3.2f);
            // Transport tangents down an inextensible filament in the
            // viscous limit. Upwind advection, bending diffusion and drag
            // all evolve from the same previous state. Retaining the arc
            // lengths exactly avoids propagating a spurious snap at the tip.
            V prev=chain[0].d;chain[0].d=first;
            float driftSpeed=len(drift);
            float courant=min(.523f,(.024f+.293f*driftSpeed)*dt/dl);
            float relax=.061f+.831f*driftSpeed;
            float sqid=sin(line.id*1.624f);
            for(int j=1;j<=line.n;j++){
                Knot& a=chain[j];const Knot& parent=chain[j-1];
                float u=float(j)/line.n;
                float w=ss(.0001f,.024f,dl*j);
                float swirl=1.16f*sinf(speed-.81f-dl*j*67.1f)+.51f*cosf(1.181f*t+line.angle*5+u*5);
                V flow=drift+radial*(fan*(1-.62f*w))+eddy*(.37f+w*.631f);
                flow+=cross(vortex,a.p)*((curl+.341f*g.wind)*(.16f+.84f*w));
                float motion=.0197f*(.39f+.61f*ss(.002f,.028f,dl*j));
                flow+=g.up*(.0061f*(u-.51f)+motion*swirl*(.69f+.29f*sqid));
                flow+=radial*(.0043f*w*sinf(1.811f*t+dl*j*126.1f+line.id));
                flow+=along*(motion*(cosf(speed*1.312f+dl*j*59+line.rod)+.422f*swirl));
                V d=a.d,after=chain[min(j+1,line.n)].d;
                float distal=ss(line.rod,1.f,u);
                float diffuse=.074f+.115f*distal;
                V direction=d+(prev-d)*courant+(prev+after-d*2)*diffuse;
                float root=ss(.0081f,0,j*dl);
                direction=mix(direction,first,.236f*root);
                float drag=relax*(.69f+.31f*w)*(.783f+.217f*line.rod);
                flow-=Y*(.807f*soft(flow.y+.0092f,.0073f));
                float impedance=sqrtf(len2(flow)+sq(.0176f));
                V next=un(direction+flow*(drag/impedance));
                V p=parent.p+next*dl;
                a.v=(p-a.p)*fps;a.d=next;a.p=p;prev=d;
            }
        }
    }
    void seek(float t){int target=int(std::lround(t*fps));while(tick<target)step();}
};
}
