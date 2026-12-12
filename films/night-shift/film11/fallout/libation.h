#pragma once
#include "loaf.h"
namespace pompeii {
// Surface height above the foot ring of the terra sigillata bowl.
constexpr float fillHeight=4.117f,lipHeight=4.378f,fluidRadius=4.676f;
constexpr M claret({.093,.0041,.0067},.008,.075,WINE);
inline float wineHeight(float x,float z,const Beat&a){
    float t=a.t;float r=sqrtf(x*x+z*z);
    float h=fillHeight+.055f*sq(smooth(4.403f,4.686f,r));
    if(a.shot==TABLE){
        float v=t-43.25f;
        if(v>0){
            float d=sqrtf(sq(x-.437f+.117f*sinf(2.31f*z))+sq(z+.472f+.089f*sinf(1.71f*x))),u=d-9.573f*v;
            float env=smooth(.01f,.089f,v)*expf(-max(0.f,v-.49f)*1.071f);
            h+=env*(.081f*sinf(3.781f*u+.488f*v)*peak(u,2.34f)
                  +.038f*sinf(5.317f*(u+.773f*v)-.436f)*peak(u+2.3f,3.11f)
                  +.026f*sinf(6.992f*u+.624f)*peak(u-1.43f,1.98f)
                  +.081f*sinf(4.107f*(d+8.163f*v))*peak(d+8.163f*v-9.7f,2.021f)
                  +.033f*sinf(r*3.24f+t*15.37f)*smooth(-2,2,v));
        }
    }else{
        float q=(a.shot==BLAST?-.13f*x+.991f*z:x*.6721f+z*.74047f)/fluidRadius;
        float k=(x*.741f-z*.6721f)/fluidRadius;
        float amp=.064f+.047f*smooth(65.f,67.2f,t)+.051f*pulse(t,69.37f,.314f);
        float s=a.shot==BLAST?t-81.83f:t-67.65f;
        float pour=smooth(-.088f,.076f,s)*(1-smooth(.111f,.226f,s));
        float slosh=.591f*pour-.183f*pulse(s,-.192f,.076f)-.312f*pulse(s,.369f,.147f);
        float phase=sin(10.738f*t)+.533f*sinf(16.11f*t+.971f);
        float left=amp*phase*(1-.782f*pour);
        float down=.204f*smooth(-.015f,.48f,s);
        if(a.shot==BLAST)down=.204f+.391f*smooth(-.018f,.686f,s);
        h-=down;
        h+=q*(left+slosh)+k*amp*.648f*cosf(9.223f*t);
        h+=amp*(.30f*sinf(1.648f*r-9.673f*t)+.293f*cosf(.917f*x+.282f*z-12.39f*t)
          +.237f*sin(2.97f*k+3.32f*q+.407f*r-10.81f*t)+.131f*sinf(3.114f*r-15.3f*t));
        if(a.shot==BLAST)h+=.411f*q*powf(smooth(81.49f,82.297f,t),2.f)*sinf(t*8.2f);
        if(a.shot==BLAST&&t>81.21f&&t<82.267f){
            for(const Strike& m:a.wineMarks){
                float age=t-m.t;
                if(age<0||age>.249f)continue;
                float dist=sqrtf(sq(x-m.x)+sq(z-m.z)),d=dist-21.83f*age;
                float lift=m.gain*smooth(0.f,.016f,age)*smooth(.248f,.036f,age);
                h+=lift*(.137f*fall(d,.696f)*sinf(d*6.94f)-.174f*fall(dist,.258f)*fall(age,.044f));
            }
        }
        float active=smooth(-.018f,.023f,s)*(1-smooth(.148f,.223f,s));
        float throat=active*smooth(.932f,.994f,(a.shot==BLAST?.112f*x+.993f*z:.572f*x+.82f*z)/max(.014f,r));
        float up=smooth(4.041f,4.677f,r);
        h=lerp(h,min(h,4.29f)+throat*(.185f+.095f*pour+max(0.f,4.29f-h)),up);
        if(s<0&&r>4.42f)h=min(h,4.376f);
    }
    return h;
}
inline void wine(const Pen&b,const Beat&a){
    if(a.shot==BLAST){
        for(const Strike&m:a.wineMarks){
            float time=float(a.t)-m.t;
            if(time<0||time>.143f)continue;
            Rand g{hash(unsigned(m.t*2400.f)+687331)};
            for(int j=0;j<5;j++){
                float tau=time-g(.002f,.012f),r=g(.022f,.085f)*m.gain;
                V p=V(m.x,3.96f,m.z)+(ground(g(-pi,pi))*g(4.36f,12.6f)+V(4,0,2))*tau;
                float vy=g(36.1f,60.7f)*sqrtf(m.gain);
                p.y+=tau*(vy-490.45f*tau);
                if(tau<.002f||p.y<3.90f||sq(p.x)+sq(p.z)>21.4f)continue;
                b.bulb(p,V(.932f,1.3f+.663f*abs(vy-980.f*tau)*.026f,.919f)*r,claret,7,4);
            }
        }
    }
    constexpr int rays=182,rows=61;
    V line[rays+1],nrm[rays+1];
    float step=.021f;
    for(int j=0;j<=rows;j++){
        V p0,n0;
        for(int i=0;i<=rays;i++){
            float angle=i*tau/rays;
            V dir=ground(angle);
            float radius=fluidRadius*j/rows;
            float edge=wineHeight(dir.x*fluidRadius,dir.z*fluidRadius,a);
            radius+=std::clamp(edge-fillHeight,-.57f,.41f)*.516f*sq(sat(j/float(rows)));
            float x=dir.x*radius,z=dir.z*radius;
            V p{x,wineHeight(x,z,a),z};
            float dx=wineHeight(x+step,z,a)-wineHeight(x-step,z,a),dz=wineHeight(x,z+step,a)-wineHeight(x,z-step,a);
            V n=norm({-dx,2*step,-dz});
            if(j&&i){
                b.smooth(line[i-1],line[i],p,p0,nrm[i-1],nrm[i],n,n0,claret);
                if(j==rows)b.quad(p0,p,p-Y*.817f,p0-Y*.817f,claret.dim(.37f));
            }
            if(i){line[i-1]=p0;nrm[i-1]=n0;}
            if(i==rays){line[i]=p;nrm[i]=n;}
            p0=p;n0=n;
        }
    }
}
// An overturned tongue of watered wine. Samples along a jet correspond to
// separate departure times. The irregular edge arrives on the table
// before the stream breaks at the lip. Units are centimetres and seconds.
inline float jetFront(double t){return float(t-(t<75?67.65:81.83));}
inline void runnel(const Pen&p,const Beat&a){
    float t=jetFront(a.t);
    if(a.shot==TABLE||t<0||t>.591f)return;
    constexpr float g0=980.66f;
    const M falling({.094,.009,.018},.045,.068,POUR);
    for(int k=0;k<3;k++){
        float start=k==0?0.f:k==1?.0467f:.0274f;
        float centre=k==0?.947f:k==1?.681f:1.176f;
        float run=k==0?.248f:k==1?.118f:.139f;
        bool second=a.shot==BLAST;
        if(second){centre+=.488f;run*=.573f;}
        constexpr float flight=.112f;
        auto point=[&](float u,float w){
            float age=flight*max(0.f,u),clock=t-start-age;
            float flow=smooth(-.034f,.034f,clock)*(1-smooth(run*.517f,run,clock));
            float strength=.019f+sqrtf(max(.0f,flow));
            float spread=k==0?.163f:k==2?.026f:.016f;
            float curl=.019f*cosf(36.7f*clock+2.22f*k)+.012f*sinf(23.3f*clock+.42f*k);
            float vel=(k==0?17.31f:k==1?21.83f:8.37f)*(.846f+.127f*sinf(8.31f*w+clock*33.1f)
                      +.17f*cosf(w*9.58f-25.36f*clock))*(.572f+.508f*flow);
            if(second)vel*=1.23f;
            float aperture=k==0?(.829f-.241f*u+.119f*sinf(u*6.91f)):1-u*.413f;
            float angle=centre+spread*w*strength*aperture+curl+.053f*sinf(4*u+k*2.41f);
            float span=4.572f+.689f*smooth(0,.161f,u)+vel*max(age-.013f,0.f);
            span+=smooth(.013f,.216f,u)*(.041f*sinf(13*w+18*clock+u*4.17f)+.069f*sinf(w*8.31f-clock*54+u*8.91f));
            float y=4.446f+flow*.162f+age*(6.662f+2.719f*flow+2.93f*cosf(7.418f*w+k))-.5f*g0*age*age;
            y+=.079f*flow*sinf(4.135f*w-32.111f*clock);
            y-=.291f*smooth(.84f,1.f,abs(w))*(1-.84f*smooth(.2f,.92f,u));
            return ground(angle)*span+Y*max(.018f,y);
        };
        float u0=max(0.f,(t-start-run)/flight),u1=min(1.f,(t-start)/flight);
        if(u1<=u0)continue;
        constexpr int steps=46,sectors=38;
        V previous[sectors+1],normals[sectors+1];
        for(int j=0;j<=steps;j++){
            float u=lerp(u0,u1,float(j)/steps);
            V last,normal0;
            for(int i=0;i<=sectors;i++){
                float v=i*2.f/sectors-1;
                V pt=point(u,v);
                V n=norm(cross(point(u+.003f,v)-point(u-.003f,v),point(u,v+.011f)-point(u,v-.011f)));
                float breakup=smooth(.292f,.934f,u)*(fall(v+.369f,.121f)+.62f*fall(v-.517f,.162f));
                bool broken=k==0&&breakup>.512f+.368f*sinf(39.f*(t-u*flight)+13.f*v+3.117f*u);
                if(k==1&&u>.36f+.283f*sinf(31*t+11*u+6*v))broken=true;
                if(j&&i&&!broken)p.smooth(previous[i-1],previous[i],pt,last,normals[i-1],normals[i],n,normal0,falling);
                if(i){previous[i-1]=last;normals[i-1]=normal0;}
                if(i==sectors){previous[i]=pt;normals[i]=n;}
                last=pt;normal0=n;
            }
        }
    }
    Rand g{27135};
    for(int i=0;i<127;i++){
        float delay=g(.007f,.245f),u=t-delay,theta=g(.411f,1.516f),v=g(8,31),rise=g(1,22.71f);
        float radius=g(.013f,.074f);
        if(a.shot==BLAST){theta+=.488f;u+=.413f*delay;}
        if(u<0)continue;
        V q=ground(theta)*(5.078f+u*v)+Y*(4.497f+u*rise-.5f*g0*u*u);
        if(q.y>=.033f){
            V direction=ground(theta)*v+Y*(rise-g0*u);
            V extent{radius,radius*.841f,radius*(1+.0171f*length(direction))};
            p.shift(along(q,direction)).bulb({},extent,falling,9,6);
        }
    }
}
inline void wetOak(const Pen&set,const Beat&a,bool second){
    float start=second?81.83f:67.65f;
    float t=float(a.t)-start;
    if(t<.096f)return;
    // Wine that has already landed moves with the table and remains there
    // when the bowl slips farther in the next shot.
    auto moment=cues(second?BLAST:TREMOR,double(start)+.111);
    auto p=set.local(a.desk*relative(moment.desk,moment.cup));
    float u=smooth(.096f,.342f,t),soak=smooth(.312f,4.687f,t);
    V anchor=ground(second?1.419f:.969f)*(second?6.117f:6.437f)+Y*.0121f;
    M gloss=M({.115f,.008f,.003f},0,.146f,WET);
    int edges=123;
    for(int i=0;i<edges;i++){
        float t0=i*tau/edges,t1=(i+1)*tau/edges;
        auto spot=[&](float r,float s){
            float radius=.729f+.179f*sinf(3*r+1.1f)+.25f*noise(5.1f*cosf(r),5.1f*sinf(r));
            float expand=(1+.1f*soak)*s*u;
            return anchor+V(cosf(r)*(second?3.726f:2.875f),0,sinf(r)*2.267f)*radius*expand+Y*(.053f*(1-s*s)*(1-.773f*soak));
        };
        V ridge=spot(t0,.893f),next=spot(t1,.893f);
        p.tri(anchor+Y*(.032f*(1-.67f*soak)),ridge,next,gloss);
        p.quad(ridge,next,spot(t1,1),spot(t0,1),gloss);
    }
    Rand g{second?611372u:123581u};
    for(int i=0;i<136;i++){
        float radius=g(.017f,.161f);
        float age=t-.103f-g(0,.281f),theta=g(.308f,1.668f);
        float path=g(5.413f,9.362f);
        float speed=g(.36f,1.854f);
        if(age<0)continue;
        V q=ground(theta+(second?.481f:0.f))*(path+speed*smooth(0,.203f,age));
        float bounce=sq(sinf(25.1f*age))*1.22f*expf(-12.66f*age);
        q.y=.011f+bounce;
        p.bulb(q,{radius*1.16f,radius*.457f+.062f*bounce,radius},gloss,8,4);
    }
}
inline void kylix(const Pen&p,const Beat&a){
    auto q=p.local(a.cup);
    M bowl=M({.308f,.082f,.039f},.021f,.337f,KYLIX);
    q.profile({{.01f,.18f},{1.436f,.248f},{1.693f,.146f},{1.742f,.031f},{1.891f,0},{2.04f,.042f},{2.06f,.151f},
        {1.93f,.234f},{1.874f,.386f},{1.87f,.519f},{2.12f,.681f},{2.389f,.729f},{2.792f,.896f},{3.226f,1.18f},
        {3.918f,1.805f},{4.362f,2.39f},{4.771f,3.11f},{4.988f,3.736f},{5.041f,4.08f},{5.093f,4.182f},
        {5.147f,4.309f},{5.112f,4.381f},{4.971f,4.419f},{4.818f,4.397f},{4.745f,4.316f},{4.697f,4.205f},
        {4.487f,3.591f},{4.387f,3.207f},{3.991f,2.673f},{3.472f,2.006f},{2.971f,1.536f},{2.093f,1.13f},{.2f,.754f},{0,.752f}},bowl,176,.0053f);
    auto ring=q.shift(rx(-pi*.5f));
    ring.torus(1.965f,.149f,.0871f,bowl.dim(.628f),144,10);
    ring.torus(5.036f,4.019f,.031f,bowl.dim(.46f),154,8);
    ring.torus(5.067f,4.078f,.038f,bowl.dim(1.284f),154,8);
    ring.torus(4.884f,4.395f,.026f,clay.dim(.793f),139,6);
    ring.torus(4.915f,3.561f,.017f,clay.dim(.578f),154,7);
    // A thumbprint under the handle and a rounded strap folded onto itself.
    for(int sign:{-1,1}){
        float k=sign;auto s=q.shift(ry(-.056f*k));
        V a{4.113f*k,2.11f,.514f},b{5.119f*k,3.723f,-.083f};
        s.rope(a,{6.747f*k,1.75f,.858f},{7.116f*k,4.46f,.337f},b,.259f,bowl.dim(.811f),32,13);
        s.bulb(a,{.421f,.514f,.414f},bowl.dim(.913f),24,14);
        s.bulb({4.97f*k,3.703f,-.061f},{.379f,.344f,.389f},bowl,26,13);
    }
    wine(q,a);runnel(q,a);
    if(a.shot!=TABLE)wetOak(p,a,false);
    if(a.shot==BLAST)wetOak(p,a,true);
}
}
