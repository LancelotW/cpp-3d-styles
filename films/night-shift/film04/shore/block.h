#pragma once
#include "stage.h"
#include "spiralPose.h"

// The queue, in centimetres and seconds from the start of the picture.
// There are six immutable objects, but only five occupants. No geometry is
// reparented at a cut, and each crossing has a short, deliberately naked beat.
namespace queuework {
constexpr float degree=3.141592654f/180.f;
constexpr float size[6]={2.45f,2.75f,3.43f,4.32f,5.34f,6.70f};
constexpr float body[5]={2.4f,2.75f,3.43f,4.32f,5.34f};
constexpr V mark[6]={{-13.12f,0,.19f},{-9.79f,0,-.40f},{-6.11f,0,-.36f},
    {-1.56f,0,.23f},{3.97f,0,1.05f},{10.55f,0,1.75f}};
constexpr float start[5]={62.05f,55.265f,52.835f,49.466f,44.908f};
constexpr float finish[5]={62.70f,55.735f,53.365f,50.034f,45.592f};
constexpr float thud[5]={63.2f,56.15f,53.874f,50.65f,46.15f};
constexpr float pull[5]={61.21f,54.19f,51.67f,48.398f,42.17f};
constexpr float reach[5]={59.235f,53.971f,50.514f,46.98f,32.185f};
inline float pulse(float t,float a,float b,float c,float d){return ss(a,b,t)*ss(d,c,t);}
inline float sinearch(float t){return sinf(PI*sat(t));}
inline float join(int i,float t){return sat((t-start[i])/(finish[i]-start[i]));}
inline float release(int i){return mix(start[i],finish[i],.30f);}
inline float grasp(int i){return mix(start[i],finish[i],.72f);}
inline V flat(V p){return V(p.x,0,p.z);}
inline float angle(float a,float b,float t){float q=b-a;return a+atan2f(sinf(q),cosf(q))*t;}
struct Beat{float t,x,z,yaw;};
struct Travel{V c;float yaw,speed;};
inline Travel path(float t,std::initializer_list<Beat> stops){
    auto a=stops.begin(),b=a+1,e=stops.end();
    if(t<=a->t)return {{a->x,0,a->z},a->yaw,0};
    for(;b!=e;++a,++b)if(t<b->t){
        float v=sat((t-a->t)/(b->t-a->t));
        float k=sm(v);
        V delta=V(b->x-a->x,0,b->z-a->z);
        return {V(a->x,0,a->z)+delta*k,angle(a->yaw,b->yaw,k),len(delta)*6.f*v*(1-v)/(b->t-a->t)};
    }
    return {{a->x,0,a->z},a->yaw,0};
}
inline Travel approach(int i,float t){
    switch(i){
    case 0:return path(t,{
        {0,-10,2.85f,.532f},{2.98f,-10,2.85f,.532f},{3.51f,-9.88f,2.60f,.509f},
        {4.41f,-9.31f,1.433f,.342f},{4.72f,-9.284f,1.37f,.57f},
        {6.03f,-8.573f,.161f,.74f},{8.32f,-6.873f,-1.554f,.972f},
        {9.01f,-6.815f,-1.574f,1.16f},{11.36f,-5.94f,-1.165f,1.387f},
        {14.03f,-4.718f,-.418f,1.35f},{15.65f,-4.129f,-.543f,1.015f},
        {16.501f,-4.042f,-.518f,1.42f},{18.23f,-2.916f,-.122f,1.772f},
        {18.682f,-2.746f,-.092f,1.532f},{20.15f,-.628f,.53f,1.425f},
        {21.323f,2.347f,.41f,1.551f},{22.917f,6.181f,.47f,1.972f},
        {23.353f,6.51f,.451f,2.01f},{25.97f,6.88f,.41f,1.989f},
        {26.752f,5.874f,-1.437f,1.052f},{27.84f,5.43f,-2.79f,.561f},
        {28.517f,5.371f,-2.792f,.781f},{29.361f,4.547f,-3.21f,1.623f},
        {30.301f,4.21f,-3.51f,1.934f},{31.319f,4.21f,-3.51f,1.934f},
        {31.94f,3.776f,-3.712f,-.66f},{34.124f,-1.724f,-4.38f,-1.183f},
        {35.744f,-6.37f,-4.119f,-1.428f},{37.82f,-12.65f,-2.837f,-1.963f},
        {38.61f,-13.69f,-.889f,-2.801f},{39.2f,-13.12f,.19f,.904f}});
    case 1:return path(t,{{28.01f,-26.24f,1.612f,1.23f},{32.13f,-18.631f,1.149f,1.397f},
        {34.739f,-13.361f,.297f,1.313f},{35.377f,-12.817f,.19f,1.12f},
        {37.143f,-10.203f,-.347f,.968f},{38.785f,-9.79f,-.40f,.878f}});
    case 2:return path(t,{{28.72f,-20.297f,3.109f,1.306f},{32.734f,-12.42f,2.119f,1.23f},
        {34.642f,-8.616f,1.277f,.967f},{36.829f,-6.444f,-.178f,.742f},
        {37.73f,-6.11f,-.36f,1.007f}});
    case 3:return path(t,{{28.178f,-15.21f,4.016f,1.078f},{31.841f,-8.64f,3.34f,1.211f},
        {34.437f,-3.893f,1.843f,.918f},{36.289f,-1.827f,.23f,.857f},{37.08f,-1.56f,.23f,.772f}});
    default:return path(t,{{24.15f,-13.32f,4.957f,.887f},{26.88f,-4.713f,3.118f,1.11f},
        {28.584f,-.789f,1.414f,.795f},{30.532f,2.506f,.674f,.738f},
        {31.127f,2.646f,.638f,1.064f},{32.997f,4.125f,1.153f,1.163f},
        {34.09f,3.97f,1.05f,.982f}});
    }
}
inline Travel departure(int i,float t){
    if(!i)return path(t,{
        {62.61f,-9.79f,-.40f,-1.131f},{63.393f,-9.65f,-.661f,-.532f},
        {64.214f,-9.203f,-1.373f,-.773f},{65.13f,-11.712f,-2.942f,-.806f},
        {66.373f,-15.027f,-2.458f,-.912f},{67.52f,-16.171f,.737f,-.659f},
        {67.976f,-15.8f,2.16f,-.416f},{68.189f,-15.8f,2.16f,-.248f},
        {68.536f,-15.8f,2.16f,-.248f},{69.976f,-15.8f,2.16f,-2.03f},
        {72.042f,-15.8f,2.16f,-2.03f},{77.531f,-15.8f,2.16f,-2.03f},
        {78.801f,-15.795f,1.935f,-.49f},{79.748f,-16.017f,-1.137f,.166f},
        {80.771f,-13.321f,-2.638f,.839f},{82.007f,-10.431f,-3.76f,1.257f},
        {82.472f,-10.032f,-4.006f,.923f},{84.628f,-5.297f,-6.472f,1.006f},
        {85.201f,-4.821f,-6.664f,1.142f},{88.481f,3.011f,-10.191f,1.136f}});
    float h=finish[i],d=body[i];V a=mark[i+1];
    constexpr V rest[5]={{0},{-4.13f,0,-9.381f},{2.117f,0,-12.913f},{9.27f,0,-9.706f},{15.92f,0,-15.729f}};
    // Stop short of cover. Each of the larger tenants waits for a gap in
    // the shade, giving the little runner time to catch the straggler.
    constexpr V cover[5]={{0},{-1.19f,0,-11.43f},{4.38f,0,-14.972f},{10.26f,0,-13.436f},{15.43f,0,-17.427f}};
    constexpr V end[5]={{0},{2.472f,0,-13.148f},{7.592f,0,-17.1f},{13.063f,0,-15.084f},{17.83f,0,-20.037f}};
    V b=rest[i],c=cover[i],q=end[i];
    return path(t,{
        {h-.126f,a.x,a.z,-1.091f},
        {h+.431f,a.x+.141f*d,a.z-.293f*d,-.329f},
        {h+1.911f,a.x+.617f*d,a.z-1.537f*d,.413f},
        {h+3.041f,a.x+.84f*d,a.z-1.921f*d,.196f},
        {h+7.32f,b.x-.281f*d,b.z+.416f*d,.611f},
        {68.156f+i*.39f,b.x,b.z,.982f-.309f*i},
        {71.93f+i*.31f,b.x+.021f*d,b.z-.281f*d,.742f-.238f*i},
        {75.04f+i*.537f,b.x+.247f*d,b.z-.094f*d,.578f},
        {79.328f+i*.339f,b.x+.114f*d,b.z-.21f*d,.071f*i-.34f},
        {82.49f+.269f*i,mix(b.x,c.x,.53f),mix(b.z,c.z,.719f),.477f-.171f*i},
        {84.091f+.317f*i,c.x,c.z,.485f-.164f*i},
        {88.16f,q.x,q.z,1.067f-.137f*i}});
}
struct Carry{
    V center;
    float yaw,pitch,roll,raised,hop;
};
inline Carry blend(const Carry&a,const Carry&b,float t){
    return {mix(a.center,b.center,t),angle(a.yaw,b.yaw,t),mix(a.pitch,b.pitch,t),
            mix(a.roll,b.roll,t),mix(a.raised,b.raised,t),mix(a.hop,b.hop,t)};
}
inline float hide(float t){
    return max(pulse(t,30.312f,30.487f,31.169f,31.856f),pulse(t,68.261f,68.437f,75.21f,76.893f));
}
inline Carry worn(int i,int j,float t,bool after){
    float D=body[i];
    Travel a=after?departure(i,t):approach(i,t);
    float idle=.012f*sinf(2.074f*t+i*1.732f)+.009f*sinf(4.47f*t+i*5.117f);
    float sway=t*(9.581f+i*.9361f)+2.116f*i;
    float pace=ss(.081f,1.374f,a.speed/D);
    float yaw=a.yaw+.039f*sinf(8.623f*t+i*1.772f)*pace+idle;
    float pitch=(-29.67f+.93f*i)*degree+idle*.531f;
    float roll=(i%2?.047f:-.041f)+.054f*pace*sinf(sway);
    float up=1;
    float hop=.014f*D*pace*sinf(sway*2+.268f);
    V center=a.c+V(.0083f*D*pace*sinf(sway),0,.006f*D*pace*cosf(sway));
    // The first owner guards a strip of bare sand between the lower
    // cutting edge of the large visitor's claw and the shrinking tenant.
    if(i==4&&!after)center.z+=1.09f*pulse(t,28.25f,29.821f,31.527f,32.591f);
    if(!i&&!after)center.z-=.522f*pulse(t,28.863f,29.875f,31.698f,33.18f);
    // Leave the old blue cap just to starboard on both passes.
    if(!i&&after)center.x-=.371f*pulse(t,78.611f,79.201f,79.461f,80.512f);
    float gather=pulse(t,34.011f,35.233f,reach[i]-.61f,reach[i]);
    if(!after&&i){
        float jot=gather*(.021f*sinf(t*3.766f+i*4.142f)+.019f*sinf(t*1.61f-1.73f*i));
        center+=V(jot*D,0,jot*.453f*D);
        yaw+=gather*(.067f*sinf(1.983f*t+i*1.38f)+.042f*sinf(4.934f*t-i*.83f));
        roll+=gather*.033f*sinf(t*4.05f+i*.919f);
    }
    if(!j){
        // The banded shell rolls toward the last customer. One involuntary
        // sidestep, then a feint back toward the empty room.
        float startle=pulse(t,55.776f,56.039f,56.263f,56.837f);
        center-=V(.166f,0,.086f)*startle;
        yaw-=.163f*startle;
        float lift=ss(3.069f,3.508f,t);
        float trial=ss(1.522f,2.516f,t)*ss(3.505f,3.063f,t);
        up=(lift+.347f*trial)*(1-hide(t));
        pitch=mix(-88.71f+4.71f*ss(1.129f,1.632f,t),-56.6f,up)*degree+.016f*lift*sinf(sway);
        roll=-.137f+.104f*pace*sinf(sway+.46f);
        // The first motion pivots about a partly buried rear flange. Do
        // not raise the body until the testing feet have taken the load.
        up=lift*(1-hide(t));roll=mix(-.079f,roll,lift);
        float knock=ss(3.066f,3.19f,t)*ss(3.443f,3.181f,t);
        hop+=knock*.112f;
        float turn=ss(30.19f,30.492f,t)*ss(31.813f,31.334f,t);
        pitch-=turn*.038f;
    }else if(!i&&after){
        float shelter=hide(t);
        pitch=mix(pitch,-.916f,shelter);
        roll=mix(roll,.147f,shelter);
        // The breaker rolls the occupied shell onto the broad plane
        // formed by its lip and last whorl. Keep the mouth shut until the
        // undertow passes, then lever off that plane on the first legs.
        float settle=pulse(t,68.627f,70.11f,75.249f,76.953f);
        pitch=mix(pitch,5.f*degree,settle);
        roll=mix(roll,-28.f*degree,settle);
        up*=1-shelter;
        hop-=settle*.0104f*size[j];
        float foam=pulse(t,68.564f,69.38f,70.036f,71.183f);
        center+=V(.063f*foam,0,-.209f*foam);
        roll+=.084f*foam*sinf(14.479f*t);
        yaw+=.107f*foam;
    }
    return {center,yaw,pitch,roll,up,hop};
}
inline Carry oldReady(int i,float t){
    Carry a=worn(i,i,t,false);
    float approachIn=ss(reach[i]-.863f,reach[i]+.244f,t);
    if(!i)approachIn=ss(57.13f,59.89f,t);
    float p=ss(pull[i]-.14f, start[i]-.135f,t);
    float f=body[i];
    constexpr float dx[]={.228f,.125f,.166f,.115f,-.002f};
    constexpr float dz[]={-.241f,.036f,.131f,.161f,.155f};
    V target=mark[i]+V(dx[i]*f,0,dz[i]*f);
    if(!i){
        float dance=pulse(t,59.357f,59.647f,61.31f,61.738f);
        target+=V(.061f*sinf(14.96f*t)*dance,0,.082f*cosf(11.76f*t)*dance);
        target-=V(.159f,0,.106f)*pulse(t,60.259f,60.55f,60.715f,61.018f);
    }
    float probe=(i==4?pulse(t,32.07f,32.87f,33.657f,35.314f):0.f);
    if(i==4){
        float wait=pulse(t,34.439f,35.136f,39.955f,40.55f);
        float impatient=wait*(.614f+.31f*sinf(2.013f*t)+.19f*sinf(5.44f*t));
        target+=V(-.356f,0,-.127f)*impatient;
        a.hop+=.078f*impatient;
    }
    float w=max(approachIn,probe);
    a.center=mix(a.center,target,w);
    a.yaw=angle(a.yaw,(i?1.442f:1.287f)+.043f*p+.031f*sinf(t*3.141f),w);
    a.pitch=mix(a.pitch,i?-.456f:-.969f,p);
    a.roll=mix(a.roll,i?.061f:-.131f,p);
    float tense=pulse(t,start[i]-.548f,start[i]-.309f,start[i]-.121f,start[i]+.094f);
    a.raised-=.354f*tense;
    a.hop+=f*(.015f*probe+.007f*w*sinf(5.19f*t)-.019f*tense);
    return a;
}
inline Carry landPose(int j){
    if(!j)return {mark[0]+V(-.60f,0,-.14f),1.452f,86.45f*degree,.079f,0,0};
    constexpr float pitch[]={0,5,8,9,12,7};
    constexpr float roll[]={0,-28,-25,-25,-22,-27};
    return {mark[j],-.839f+.063f*sinf(j*7.09f),pitch[j]*degree,roll[j]*degree,0,0};
}
inline Carry freed(int j,float t){
    Carry b=landPose(j),a=oldReady(j,release(j));
    float hit=thud[j],f=sat((t-release(j))/(hit-release(j)));
    // Once released each home slips under its own weight. A heavy conch
    // rolls on its flared lip and shoulder, then lands on the whorl. The
    // light cap pivots about the torn seal, goes over-centre and slaps
    // down onto its disc. It never crosses the singular vertical pole.
    float m=sat((f-(j?.131f+.016f*j:.072f))/(j?.869f-.016f*j:.928f));
    float tip=mix(sm(m),m*m*(2.115f-1.115f*m),j?.196f:.685f);
    Carry c=blend(a,b,tip);
    float D=size[j],free=ss(j?.203f:.158f,0.f,f);
    c.raised=a.raised*free;
    c.hop=a.hop*free+D*(j?.004f:.003f)*sinearch(f)-.009f*D*gaussian((t-hit)*20.4f);
    c.center=mix(a.center,b.center,ss(.015f,.974f,f));
    if(j){
        constexpr float recoil[]={0,.185f,.225f,.226f,.248f};
        c.center+=V(-D*.015f*sinearch(f),0,D*recoil[j]*sinearch(f));
        c.pitch+=degree*(9.13f+.596f*j)*sinearch(f);
        c.roll-=(.317f+.024f*j)*sinearch(f);
    }else{
        c.center+=V(-.061f,0,.036f)*sinearch(f);
        c.roll+=.119f*sinearch(f);
        c.yaw-=.133f*sinearch(f);
    }
    if(t>hit){
        float d=t-hit,rate=(j==0?15.7f:12.16f+1.09f*j);
        float r=sinf(rate*d)*expf(-(j?3.09f:3.621f)*d);
        c.roll+=r*(j?.292f:.128f);
        c.yaw+=r*(j?.158f:.201f);
        c.pitch+=r*(j?.136f:.052f);
        c.center+=V(.037f*D*r,0,.015f*D*r);
        c.hop+=max(0.f,r)*(j?.015f:.008f)*D;
    }
    return c;
}
inline Carry windfall(float t){
    Carry b=landPose(5);
    Travel a=path(t,{{13.65f,14.637f,13.919f,-1.676f},{15.201f,12.819f,7.491f,-1.381f},
        {16.44f,11.543f,3.264f,-1.164f},{17.151f,10.877f,2.241f,-.832f},
        {17.472f,10.827f,2.21f,-.866f},{18.151f,10.55f,1.75f,b.yaw}});
    float w=ss(14.119f,16.913f,t),s=ss(16.403f,18.151f,t);
    float froth=pulse(t,13.55f,14.27f,15.23f,16.674f);
    b.center=a.c;b.yaw=a.yaw;
    b.roll+=-3.94f*(1-w)-1.61f*(1-s)+.31f*sinf((t-16.64f)*7.41f)*sinearch(s);
    b.pitch+=.252f*(1-s)*sinf(5.733f*t);
    b.hop=.763f*froth+.23f*gaussian((t-17.936f)*11.94f);
    if(t>18.15f){
        float q=t-18.15f,r=sinf(q*13.34f)*expf(-3.777f*q);
        b.roll+=.397f*r;
        b.pitch+=.136f*r;b.center+=V(-.213f*r,0,-.074f*r);
    }
    return b;
}
inline Carry nextReady(int j,float t,Carry w){
    int i=j-1;
    float D=size[j],f=ss(pull[i],start[i]-.288f,t);
    float tug=f;
    if(i==4)tug=.537f*ss(41.48f,42.291f,t)*ss(43.84f,42.632f,t)+f;
    float brace=pulse(t,start[i]-.466f,start[i]-.279f,start[i]+.261f,finish[i]+.065f);
    float nudge=.017f*tug;
    w.center+=V(-nudge*D,0,-.094f*D*tug);
    w.yaw=angle(w.yaw,-1.081f-.044f*brace,tug);
    w.pitch=mix(w.pitch,-.149f,tug);
    w.roll=mix(w.roll,(j%2?.016f:-.139f)+.077f*brace,tug);
    w.hop+=D*(.004f*tug+.008f*brace);
    w.hop+=D*.008f*ss(0,.231f,t-pull[i])*sinf(t*12.37f);
    if(t>=grasp(i)){
        Carry n=worn(i,j,t,true);
        return blend(w,n,ss(grasp(i),finish[i]+.307f,t));
    }
    return w;
}
inline ShellPose object(int j,const Carry&a,float t,bool fast){
    ShellPose s;s.id=j;s.D=s.scale=size[j];s.visible=true;
    if(j==5)s.visible=t>=13.73f;
    else if(j==4)s.visible=t>=25.941f;
    else if(j>0)s.visible=t>=(j==3?29.283f:30.72f);
    s.yaw=a.yaw;s.pitch=a.pitch;s.roll=a.roll;
    s.p=a.center-flat(s.rot(spiralCenter(j)*s.D));
    int carrier=(j<5&&t<release(j))?j:(j>0&&t>=grasp(j-1)?j-1:-1);
    s.owner=carrier;
    float k=fast?.271f:spiralRest(j,s.pitch,s.roll),minY=k*s.D;
    float D=body[std::clamp(carrier<0?j:carrier,0,4)];
    float carried=max(.32f*D,minY+.033f*D);
    float y=mix(minY-.0081f*s.D,carried,sat(a.raised));
    s.p.y=ground(a.center.x,a.center.z)+max(minY-.01f*s.D,y+a.hop);
    if(!j&&t<3.11f)s.p.y-=s.D*(.014f+.019f*ss(1.29f,1.936f,t))*ss(3.064f,2.651f,t);
    if(j==1)s.p.y-=.011f*s.D*pulse(t,68.872f,70.14f,75.354f,76.725f);
    s.wet=j==5?1-.617f*ss(18,47,t):j==0?.624f-.381f*ss(4,30,t):.217f;
    if(j==1)s.wet+=.762f*pulse(t,68.291f,69.071f,72.62f,89.04f);
    if(!j)s.wet+=.614f*ss(85.76f,87.94f,t);
    return s;
}
inline void inside(ShellPose&cap,const ShellPose&prize,float t){
    if(t<=21.509f||t>=27.21f)return;
    float align=pulse(t,21.509f,23.178f,26.218f,27.21f);
    float dive=ss(23.357f,24.605f,t)*ss(26.527f,25.689f,t);
    float clack=gaussian((t-24.625f)*(t<=24.625f?7.61f:14.311f));
    float twist=pulse(t,24.755f,25.453f,25.671f,26.442f);
    V c=shellCenter(cap);
    float yaw=angle(cap.yaw,prize.yaw+PI-.157f-.586f*twist,align);
    float pitch=mix(cap.pitch,-.897f+.216f*dive+.251f*clack,align);
    cap.yaw=yaw;cap.pitch=pitch;cap.roll+=.157f*dive+.271f*clack-.513f*twist;
    V start=prize.at({.127f,-.682f,1.761f});
    V end=prize.at({.173f*twist-.079f+.14f*clack,-.049f+.409f*clack,-.481f-.216f*clack});
    // At the first tap the animal is planted in sand. It hoists itself
    // up over the threshold, strikes the upper nacre, then backs out.
    start.y=ground(start.x,start.z)+.323f*body[0]-.195f*cap.D*sinf(pitch);
    V goal=mix(start,end,dive);
    goal.y+=.097f*twist;
    V to=mix(c,goal,align);
    cap.p=to-cap.rot(spiralCenter(0)*cap.D);
    cap.p.y=max(cap.p.y,ground(to.x,to.z)+cap.D*(spiralRest(0,pitch,cap.roll)-.012f));
}
inline void expression(CrabPose&c,float t){
    int i=c.id;
    if(!i){
        float first=ss(1.351f,1.912f,t),eyes=ss(1.743f,2.485f,t);
        float legs=ss(2.147f,2.86f,t);
        float a=.078f*ss(2.186f,2.69f,t)+.922f*ss(3.056f,3.469f,t);
        c.feelers=first;c.eyes=eyes;c.legs=legs;c.emerge=a;
        c.emerge*=1-hide(t);
        c.feelers*=1-pulse(t,30.245f,30.418f,31.044f,31.493f);
        c.eyes*=1-pulse(t,30.295f,30.424f,31.147f,31.618f);
        c.legs*=1-pulse(t,30.32f,30.489f,31.211f,31.788f);
        c.feelers*=1-pulse(t,68.187f,68.324f,73.893f,74.74f);
        c.eyes*=1-pulse(t,68.219f,68.381f,75.108f,75.777f);
        c.legs*=1-pulse(t,68.238f,68.443f,75.417f,76.732f);
        float dive=pulse(t,23.847f,24.486f,26.157f,26.597f);
        c.legs*=1-.61f*dive;
        c.feelers*=1-.76f*dive;
        c.eyes*=1-.43f*dive;
        c.emerge*=1-.418f*dive;
    }
    c.withdrawal=1-c.emerge;c.extension=c.emerge;
}
inline float yawDelta(float b,float a);
#include "blockAlign.h"
inline void reachFor(CrabPose&c,const ShellPose&s,float t){
    int i=c.id;
    float enter=reach[i],pivot=start[i],pulseTime=pull[i];
    float contact=pulse(t,enter-.103f,enter+.47f,pivot+.27f,finish[i]+.125f);
    float heave=pulse(t,pulseTime-.631f,pulseTime+.024f,pivot+.21f,finish[i]-.027f);
    if(i==4){
        contact=max(pulse(t,31.81f,32.611f,33.436f,34.436f),pulse(t,40.488f,41.196f,45.281f,45.62f));
        heave=pulse(t,41.006f,41.479f,45.169f,45.468f);
    }
    if(!i)contact=max(pulse(t,59.875f,60.079f,60.21f,60.351f),pulse(t,60.921f,61.439f,62.298f,62.668f));
    float pick=.056f*sinf(11.42f*t+i*3.41f);
    c.tipBig=lipAt(s,5.401f+.211f*heave+.404f*pick);
    c.tipSmall=lipAt(s,(i?4.799f:4.896f)+.554f*pick);
    float releaseGrip=ss(.224f,.016f,join(i,t));
    c.bigWeight=heave*releaseGrip;c.smallWeight=contact*releaseGrip;
    c.aim=s.p;
    if(!i&&t<35.17f){
        float test=pulse(t,22.87f,23.29f,23.547f,23.873f);
        float face=pulse(t,22.31f,22.91f,23.611f,24.23f);
        c.yaw+=.429f*face;
        c.p+=facing(c.yaw)*(.026f*c.D*face);
        c.tipSmall=lipAt(s,4.409f);
        c.tipBig=lipAt(s,4.913f);
        c.smallWeight=test;c.bigWeight=.683f*test;
    }
    c.majorWeight=c.bigWeight;
    c.claw=c.bigWeight;c.reach=max(c.smallWeight,c.bigWeight);
}
inline Blocking core(float t,bool fast=false){
    Blocking b;
    for(int j=5;j>=0;j--){
        Carry a=j==5?windfall(t):(t<release(j)?oldReady(j,t):freed(j,t));
        if(j&&t>=pull[j-1]-.91f)a=nextReady(j,t,a);
        b.shells[j]=object(j,a,t,fast);
    }
    inside(b.shells[0],b.shells[5],t);
    for(int i=0;i<5;i++){
        CrabPose&c=b.crabs[i];
        c.id=i;c.D=c.scale=body[i];
        const ShellPose&old=b.shells[i],&next=b.shells[i+1];
        c.visible=old.visible;
        float h=join(i,t),w=ss(release(i),grasp(i),t);
        c.home=t<release(i)?i:t<grasp(i)?-1:i+1;
        const Pose&from=old,&to=next;
        c.aperture=from;
        c.yaw=angle(from.yaw,to.yaw,ss(.046f,.943f,h));
        c.aperture.yaw=angle(from.yaw,to.yaw,w);
        c.aperture.pitch=mix(from.pitch,to.pitch,w);
        c.aperture.roll=mix(from.roll,to.roll,w);
        c.twist=sinearch(ss(.085f,.884f,h));
        // The abdominal hook stays locked in the old mouth right up
        // to release, curls into daylight, then finds the next lip.
        V lipArc=i?V(.075f,-.013f,-.084f):V(0,.014f,-.129f);
        lipArc+=mix(from.f(),to.f(),w)*(i?.167f:.077f);
        c.attachment=mix(from.p,to.p,w)+lipArc*(c.D*sinearch(w));
        c.aperture.p=c.attachment;c.axis=c.aperture.f();
        V left=from.p+facing(from.yaw)*(.10f*c.D),right=to.p+facing(to.yaw)*(.10f*c.D);
        c.p=flat(mix(left,right,ss(.047f,.918f,h)))-Z*(c.D*.201f*c.twist);
        c.p.y=ground(c.p.x,c.p.z)+c.D*.036f*c.twist;
        if(!i&&t>=22&&t<27.21f)c.p.y+=max(0.f,c.attachment.y-.32f*c.D-c.p.y)*pulse(t,23.493f,24.201f,25.933f,26.379f);
        c.pitch=-.087f*c.twist;c.roll=(i%2?.187f:-.147f)*c.twist;
        expression(c,t);
        reachFor(c,!i&&t<35.17f?b.shells[5]:next,t);
        lineUp(c,old,next,t);
        // A pincer closes across a lip. Its rounded teeth project past the
        // tool point, farther on the massive defensive side. Reserve their
        // true thickness to let the hard pads meet the nacre.
        const ShellPose& sample=!i&&t<35.17f?b.shells[5]:next;
        constexpr float pad[5]={.022f,.018f,.017f,.012f,.010f};
        c.tipSmall+=sample.f()*(.0059f*c.D);
        c.tipBig+=sample.f()*(pad[i]*c.D);
        c.majorTarget=c.tipBig;c.smallTarget=c.tipSmall;
        if(i){
            // A half sidestep around the dropped shell. The legs clear
            // its descending rim before returning beneath the new home.
            float off=pulse(t,start[i]+.102f,grasp(i),finish[i]+.051f,finish[i]+.336f);
            c.p-=Z*(c.D*.112f*off);
        }
        if(!i)c.p.z-=c.D*.095f*pulse(t,62.064f,62.23f,62.417f,62.732f);
        // At walking speed both hind legs sweep clear of the carried lip.
        float backStep=(i?1.f-readyToProbe(i,t):0.f)+ss(finish[i]+.049f,finish[i]+.419f,t);
        c.p+=facing(c.yaw)*(c.D*.089f*backStep*ss(.12f,.956f,c.emerge));
        if(i||t<22||t>27.21f)c.p.y=ground(c.p.x,c.p.z)+c.D*.036f*c.twist;
        if(t>finish[i]+.3f)c.aim=c.p+facing(c.yaw)*(.736f*c.D)+Y*(.383f*c.D);
    }
    // Before levering, cant the old home toward the new aperture. This
    // lets the outside eye and the big hand clear the thick near shoulder
    // as the animal rotates into the probing posture.
    for(int i=1;i<5;i++){
        auto& old=b.shells[i];auto&c=b.crabs[i];
        float lean=readyToProbe(i,t)*ss(thud[i]-.217f,release(i),t);
        if(lean<=0)continue;
        constexpr float rotate[]={0,.386f,.612f,.625f,.469f};
        V shift=-facing(old.yaw)*(.083f*c.D*lean);
        old.p+=shift;old.yaw+=rotate[i]*lean;
        float w=ss(release(i),grasp(i),t);
        c.attachment+=shift*(1-w);c.aperture.p=c.attachment;
        // In this pose the hook can turn a fraction beyond half a
        // revolution. Preserve its chosen side of the shell throughout.
        c.aperture.yaw=mix(old.yaw,b.shells[i+1].yaw,w);
        c.axis=c.aperture.f();
    }
    // The hook takes the weight near the end of a turn. The new shell
    // follows a fraction of the stride as the tail coils into it, keeping
    // the vulnerable abdomen short while the outside foot is still braced.
    for(int i=1;i<5;i++){
        float load=pulse(t,mix(release(i),grasp(i),.47f),grasp(i),finish[i]+.024f,finish[i]+.377f);
        if(load<=0)continue;
        auto&c=b.crabs[i];auto& home=b.shells[i+1];
        V v=flat(c.p-c.attachment);float reach=len(v)/c.D;
        float extension=max(0.f,reach-.17f);
        V nudge=v*(load*extension/max(.01f,reach)*.746f);
        home.p+=nudge;c.attachment+=nudge*ss(release(i),grasp(i),t);
        c.aperture.p=c.attachment;
    }
    // The ragged safety seal stands proud of the cylindrical wall.
    // Yield by 0.35 mm on the test and 0.45 mm on the stronger tug.
    // The claws stay pinned to the cream lip as the blue cap gives.
    if(t>59.992f&&t<61.646f){
        float give=.035f*pulse(t,59.992f,60.122f,60.229f,60.352f)
                  +.045f*pulse(t,61.263f,61.394f,61.492f,61.646f);
        b.shells[0].p.x-=give;
        b.crabs[0].aperture.p=b.crabs[0].attachment=b.shells[0].p;
    }
    return b;
}
inline float yawDelta(float b,float a){
    float d=b-a;
    return atan2f(sinf(d),cosf(d));
}
// Integrate the foot path, including pivots. A cached time table makes
// phase continuous at edits and independent of frame order or render chunk.
using Phases=array<float,5>;
inline Phases gaitTable(float t){
    constexpr int rate=16,N=89*rate;
    static Phases table[N+1]{};
    static int last=0;
    static Blocking prev=core(0,true);
    float ft=clip(t*rate,0.f,N-.0001f);
    int stop=int(ft)+1;
    while(last<stop){
        ++last;Blocking b=core(float(last)/rate,true);
        for(int i=0;i<5;i++){
            auto &a=prev.crabs[i],&c=b.crabs[i];
            float d=len(flat(c.p-a.p))/c.D,rot=abs(yawDelta(c.yaw,a.yaw));
            // Swinging about a planted hind foot is cheaper than translating
            // the full length of the body. Keep emergency steps below 8 Hz.
            float step=(d+(.127f-.062f*c.twist)*rot)/.26f;
            table[last][i]=table[last-1][i]+min(step,7.83f/rate);
        }
        prev=b;
    }
    Phases out;
    for(int i=0;i<5;i++)out[i]=mix(table[stop-1][i],table[stop][i],fr(ft));
    return out;
}
}
inline Blocking block(float seconds){
    using namespace queuework;
    float t=clip(seconds,0,88.01f);
    Blocking b=core(t);
    constexpr float dt=1.f/88.f;
    Blocking a=core(t-dt,true),d=core(t+dt,true);auto phase=gaitTable(t);
    for(int i=0;i<5;i++){
        auto&c=b.crabs[i];c.velocity=(d.crabs[i].p-a.crabs[i].p)/float(2*dt);
        c.velocity.y=0;
        float turn=abs(yawDelta(d.crabs[i].yaw,a.crabs[i].yaw))/(2*dt);
        c.walk=c.gait=ss(.042f,.711f,len(c.velocity)/c.D+.17f*turn)*c.legs;
        c.phase=phase[i]+.21f*i;
    }
    return b;
}
