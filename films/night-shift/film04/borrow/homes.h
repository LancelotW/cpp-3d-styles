#pragma once
#include "weight.h"
namespace tenants {
// The queue bends around a damp trough. The three middle arrivals are
// quite unlike one another. One tucks in behind a larger animal, one
// overshoots the mark, turns to sea and only then edges into the gap.
inline cue::Travel arrivals(int i,float t){
    if(i==0&&t<31.6f)return cue::approach(i,t);
    if(i==0)return cue::path(t,{
        {31.28f,4.21f,-4.016f,1.934f},{31.94f,3.776f,-3.79f,-.66f},
        {33.701f,-1.083f,-4.801f,-1.149f},{35.32f,-5.186f,-6.17f,-1.583f},
        {35.683f,-5.73f,-6.407f,-1.30f},{36.572f,-8.408f,-6.713f,-1.648f},
        {37.081f,-10.69f,-5.083f,-1.928f},{37.68f,-13.033f,-3.476f,-2.194f},
        {38.516f,-13.914f,-.389f,-2.826f},
        {39.19f,-13.449f,.646f,.883f},{39.50f,-13.423f,.655f,1.105f},
        {40.61f,-13.414f,.655f,.923f},{52.55f,-13.414f,.655f,.923f},
        {53.629f,-13.353f,.535f,.795f},{54.803f,-13.118f,.166f,1.04f},
        {55.78f,-13.094f,.169f,.849f},{56.03f,-13.30f,.286f,.747f},
        {56.62f,-13.16f,.17f,.806f},{57.173f,-13.12f,.19f,.904f}});
    if(i==1)return cue::path(t,{
        {28.01f,-26.24f,1.612f,1.23f},{32.13f,-18.63f,.149f,1.306f},
        {34.235f,-14.342f,-.581f,1.641f},{35.696f,-11.724f,.156f,1.343f},
        {36.68f,-10.511f,-.345f,.553f},{37.282f,-10.448f,-.54f,.719f},
        {38.57f,-10.448f,-.54f,.693f},{38.724f,-10.236f,-.595f,1.002f},
        {38.895f,-10.478f,-.522f,.797f},{39.981f,-10.384f,-.468f,.981f},
        {44.23f,-10.384f,-.468f,.981f},{45.595f,-10.221f,-.393f,.716f},
        {49.57f,-10.221f,-.393f,.716f},{50.407f,-10.822f,-.222f,.823f},
        {52.714f,-10.836f,-.256f,.838f},{53.318f,-10.723f,-.264f,.831f}});
    if(i==2)return cue::path(t,{
        {28.72f,-20.297f,3.109f,1.306f},{32.734f,-12.42f,1.739f,1.17f},
        {34.642f,-8.217f,.368f,.763f},{36.129f,-6.691f,-1.37f,.391f},
        {36.543f,-6.56f,-1.816f,.755f},{36.966f,-6.784f,-1.67f,.667f},
        {37.512f,-6.779f,-1.697f,.685f},{37.897f,-6.645f,-1.581f,.993f},
        {40.456f,-6.649f,-1.64f,.89f},{42.9f,-6.649f,-1.64f,.89f},
        {43.517f,-6.517f,-1.459f,1.193f},{46.10f,-6.517f,-1.459f,1.193f},
        {46.51f,-6.559f,-1.586f,1.041f},{48.169f,-6.631f,-1.619f,.823f},
        {49.45f,-6.619f,-1.653f,.823f}});
    if(i==3)return cue::path(t,{
        {28.178f,-15.21f,4.016f,1.078f},{31.841f,-8.64f,3.34f,1.211f},
        {34.31f,-4.214f,1.222f,.976f},{35.317f,-2.957f,-.179f,.773f},
        {36.506f,-2.201f,-1.04f,1.115f},{36.927f,-2.176f,-1.031f,1.394f},
        {37.438f,-2.176f,-1.031f,1.394f},{37.721f,-2.044f,-1.031f,1.317f},
        {38.11f,-2.139f,-.887f,1.408f},{39.257f,-2.073f,-.831f,1.273f},
        {40.587f,-2.073f,-.831f,1.273f},{41.825f,-1.993f,-.756f,1.366f},
        {43.22f,-1.993f,-.756f,1.366f},{43.81f,-2.04f,-.886f,1.074f},
        {45.607f,-2.04f,-.886f,1.074f},{46.25f,-1.991f,-.668f,1.298f}});
    return cue::path(t,{
        {24.15f,-13.32f,4.957f,.887f},{26.88f,-4.713f,3.118f,1.11f},
        {28.584f,-.789f,2.088f,.795f},{29.51f,1.139f,2.34f,.919f},
        {30.18f,2.376f,2.341f,.831f},{30.532f,2.565f,2.106f,.755f},
        {31.127f,2.646f,1.84f,1.064f},{32.997f,3.758f,1.52f,1.201f},
        {34.09f,3.507f,1.394f,1.036f},{35.45f,3.524f,1.596f,1.317f},
        {36.97f,3.827f,1.614f,1.186f},{37.336f,3.603f,1.596f,1.137f},
        {38.646f,3.658f,1.701f,1.196f},{39.742f,3.731f,1.714f,1.23f}});
}
inline float examine(int i,float t){
    float entering=ss(reach[i]-.859f,reach[i]+.058f,t);
    if(i==2)entering=ss(50.172f,50.931f,t);
    if(i==1)entering=ss(53.393f,54.067f,t);
    if(i==4)entering=max(pulse(t,31.075f,32.231f,33.457f,34.747f),ss(39.654f,40.872f,t));
    return entering;
}
inline float testLip(int j,float t){
    const int i=j-1;
    float test=ss(pull[i],start[i]-.304f,t);
    if(i==4){
        test=.49f*pulse(t,41.474f,42.17f,42.286f,42.70f)+ss(42.842f,44.613f,t);
    }else if(i==3){
        test=.201f*pulse(t,47.713f,47.958f,48.047f,48.28f)+ss(48.372f,49.156f,t);
    }else if(i==2){
        test=.312f*pulse(t,51.19f,51.429f,51.49f,51.76f)+ss(51.845f,52.548f,t);
    }else if(i==1){
        test=ss(54.229f,54.961f,t);
    }
    return test;
}
inline ShellPose tested(int j,float t){
    auto s=keyPose(j);
    if(j<2)return s;
    float f=testLip(j,t);
    constexpr float nose[]={0,0,6.2f,6.9f,4.8f,6.61f};
    constexpr float bank[]={0,0,-6.13f,4.2f,-4.81f,3.47f};
    constexpr float pullBack[]={0,0,.073f,.044f,.083f,.068f};
    constexpr float yaw[]={0,0,-.141f,-.183f,-.101f,-.167f};
    // Turn on the loaded shoulder. The opposite edge can come up,
    // whilst the heavy last turn continues to plough through the sand.
    rotateAbout(s,pivot(j),s.yaw+yaw[j]*f,s.pitch+nose[j]*degree*f,s.roll+bank[j]*degree*f);
    s.p+=V(-pullBack[j],0,j==3?.030f:-.034f)*(f*s.D);
    return s;
}
inline V tool(const ShellPose& s,int who,bool larger,float t){
    constexpr float lip1[]={4.91f,5.317f,5.463f,5.34f,5.481f};
    constexpr float lip2[]={4.41f,4.77f,4.821f,4.66f,4.834f};
    float angle=larger?lip1[who]:lip2[who];
    float v=sinf(11.61f*t+who*2.f);
    angle+=(larger?.028f:.061f)*v*(1-testLip(s.id,t));
    if(!who)angle=larger?4.913f:4.409f;
    float room=(larger?(who==1?.0172f:who==3?.0151f:.0124f):.00633f)*body[who];
    auto edge=shellwork::RowSpec{0,.50f,0}.point(shellwork::Ring(s.id,0),angle);
    return s.at(edge*s.D)+s.f()*room;
}
inline V aim(const ShellPose& s,int i,float t){
    return mix(tool(s,i,true,t),tool(s,i,false,t),.503f);
}
inline float lean(int i,float t){
    return pulse(t,start[i]-.49f,start[i]-.247f,start[i]-.107f,start[i]+.16f);
}
inline ShellPose before(int i,float t,bool fast){
    auto q=arrivals(i,t);
    float w=phase(i,t);
    float pace=speedAt(q,i),ready=examine(i,t);
    if(i==1&&t>38.39f&&t<39.31f)
        pace=.39f*pace+.305f*(speedAt(arrivals(i,t-.049f),i)+speedAt(arrivals(i,t+.049f),i));
    float wait=pulse(t,33.22f,35.22f,reach[i]-.74f,reach[i]);
    if(i==4)wait=pulse(t,33.63f,34.88f,39.28f,40.61f);
    // The green shell rubs across a piece of grit. The pale owner
    // behind it tries to advance, checks and draws the hand back.
    float grit=i==3?pulse(t,37.44f,37.57f,37.64f,37.92f):0.f;
    float check=i==1?pulse(t,38.51f,38.71f,38.744f,38.93f):0.f;
    constexpr float front[]={0,-8.93f,-3.93f,-11.68f,-6.45f};
    constexpr float tilt[]={0,-33.12f,-29.72f,-35.72f,-31.94f};
    constexpr float yawBias[]={0,.037f,-.052f,.021f,.031f};
    float settle=wait*(.014f*sinf(t*1.56f+2*i)+.009f*sinf(3.83f*t+i));
    float pitch=front[i]*degree+.062f*pace*cosf(w+.481f)+.68f*settle-.077f*check;
    float bank=tilt[i]*degree+.067f*pace*sinf(w)+settle+.093f*grit*sinf((t-37.455f)*38);
    float yaw=q.yaw+yawBias[i]+.031f*pace*sinf(w-.93f)+1.43f*settle;
    auto s=make(i,q.c,yaw,pitch,bank);
    float lift=tread(i,t,pace)+body[i]*(.016f*grit+.017f*check);
    if(ready>0){
        auto target=tested(i+1,t);
        // Apertures face one another on the diagonal. A low brace on
        // both near legs leaves a space between them for the turn.
        constexpr float heading[]={0,1.85f,1.995f,1.626f,1.843f};
        constexpr float span[]={0,.652f,.702f,.684f,.694f};
        constexpr float oldTurn[]={0,1.304f,1.481f,1.147f,1.501f};
        float f=ss(pull[i]-.184f,start[i]-.167f,t);
        float load=lean(i,t);
        float pull=testLip(i+1,t);
        float direction=heading[i]-.088f*pull+.071f*load;
        V clamp=aim(target,i,t)-facing(direction)*(body[i]*(span[i]-.022f*f));
        // The carapace braces before the front foot advances. Do not
        // hoist the old house just because the new one is moving.
        auto a=make(i,{},oldTurn[i]+.137f*f+settle,
                    (front[i]+1.67f)*degree-.058f*f+.044f*load,
                    tilt[i]*degree+.093f*f-.039f*load);
        a.p=flat(clamp);
        s=arc(s,a,ready,pivot(i));
        lift=mix(lift,body[i]*(-.0118f+.005f*f-.005f*load),ready);
    }
    if(t>start[i]-.17f){
        constexpr float shove[]={0,.169f,.259f,.158f,.214f};
        float kick=ss(start[i]-.091f,release(i)+.037f,t);
        rotateAbout(s,pivot(i),s.yaw-shove[i]*kick,s.pitch+kick*.031f,s.roll-kick*.074f);
        s.p.z+=kick*.024f*s.D;
    }
    return seat(s,lift,fast);
}
inline float rockTime(int j){constexpr float v[]={0,.101f,.111f,.126f,.163f};return v[j];}
inline float aftershock(int j,float t){
    float dt=t-thud[j];
    float h=dt/rockTime(j);
    if(dt<=0||h>=6.f)return 0;
    return sinf(.5f*PI*h)*expf(-.51f*h)*ss(6.f,4.6f,h);
}
inline ShellPose fallen(int j,float t,bool fast){
    auto b=keyPose(j);
    float time=thud[j],u=sat((t-release(j))/(time-release(j)));
    float w=ss(.033f,.92f,u);
    auto q=b;
    if(u<1){
        auto a=before(j,release(j),fast);
        constexpr float onset[]={0,.073f,.116f,.049f,.097f};
        float v=ss(onset[j],1.f,u);
        constexpr float rolloff[]={0,.45f,-.237f,.52f,.26f};
        float sweep=v*(1.f+rolloff[j]*(1-v));
        q=arc(a,b,sweep,pivot(j));
        // The animal slips forwards. Its outgoing shell turns off the
        // soft abdomen, settling first on the side, then on the mouth.
        float knee=sinearch(v);
        q.p+=Z*(q.D*knee*(j==3?.119f:.065f));
        q.p.x-=q.D*(j%2?.041f:.015f)*knee;
        // The old house is pushed out behind the outside foot. It can
        // only fall back into the trough once the last knee has passed.
        constexpr float skip[]={0,.113f,.03f,.161f,.148f};
        float clear=pulse(u,.004f,.383f,.72f,1.f);
        q.p+=V(-1,0,.727f)*(skip[j]*clear*q.D);
        rotateAbout(q,pivot(j),q.yaw,q.pitch+degree*(j==2?7.11f:4.72f)*knee,
                    q.roll-degree*(j==3?9.1f:8.67f)*knee);
    }else{
        float r=aftershock(j,t);
        constexpr float shake[]={0,.217f,-.174f,.15f,.122f};
        rotateAbout(q,pivot(j),q.yaw+.107f*r,q.pitch+.098f*r,q.roll+shake[j]*r);
        q.p+=V(-.012f,0,.009f)*(r*q.D);
    }
    float lift=mix(-.0068f*q.D,-burrow(j),w)-q.D*.0062f*gaussian((t-time)*24.f);
    return seat(q,lift,fast);
}
inline ShellPose leaving(int i,float t,bool fast){
    int j=i+1;
    float dt=t-finish[i];
    auto a=tested(j,t);
    constexpr float rear[]={0,-10.38f,-15.54f,-8.21f,-14.32f};
    constexpr float roll[]={0,-34.41f,-29.187f,-31.13f,-36.106f};
    constexpr float take[]={0,.284f,.405f,.471f,.396f};
    float d=body[i],w=phase(i,t);
    float loaded=ss(grasp(i)+.071f,finish[i]+take[i],t);
    float up=pulse(t,grasp(i)+.05f,finish[i]+.15f,finish[i]+.22f,finish[i]+take[i]+.323f);
    float h=max(0.f,dt);
    // Stagger the sidesteps. The heavy animal checks the ground before
    // committing the full stroke. The little tenant darts off in one go.
    cue::Travel walk;
    if(i==4)walk=cue::path(h,{
        {0,0,0,-.653f},{.425f,.108f*d,-.104f*d,-.332f},
        {.841f,.327f*d,-.181f*d,.324f},{1.907f,1.047f*d,-.715f*d,.944f},
        {3.511f,1.329f*d,-1.914f*d,.376f}});
    else if(i==3)walk=cue::path(h,{
        {0,0,0,-.755f},{.293f,.058f*d,-.107f*d,-.486f},
        {.814f,.322f*d,-.307f*d,-.534f},{1.414f,.643f*d,-.699f*d,.271f},
        {3.361f,1.144f*d,-1.949f*d,.758f}});
    else if(i==2)walk=cue::path(h,{
        {0,0,0,-.448f},{.349f,.067f*d,-.112f*d,-.289f},
        {.602f,.24f*d,-.211f*d,.372f},{1.211f,.816f*d,-.649f*d,.904f},
        {2.823f,1.147f*d,-1.936f*d,.497f}});
    else walk=cue::path(h,{
        {0,0,0,-.742f},{.241f,.081f*d,-.074f*d,-.284f},
        {.687f,.508f*d,-.296f*d,.502f},{1.473f,1.124f*d,-1.066f*d,.577f},
        {2.651f,1.169f*d,-1.884f*d,.273f}});
    float walkAmt=speedAt(walk,i);
    V centre=flat(shellCenter(a))+walk.c;
    auto b=make(j,centre,walk.yaw+.03f*sinf(w)*walkAmt,
                rear[i]*degree+.047f*walkAmt*cosf(w)+up*.064f,
                roll[i]*degree+.071f*walkAmt*sinf(w)+up*.042f);
    auto home=arc(a,b,loaded,pivot(j));
    float heft=mix(-.009f*a.D,tread(i,t,walkAmt),loaded)+up*d*.029f;
    return seat(home,heft,fast);
}
inline ShellPose house(int j,float t,bool fast){
    ShellPose s;
    if(j<=4&&t<release(j))s=before(j,t,fast);
    else if(j<5&&t<thud[j]+.001f)s=fallen(j,t,fast);
    else if(j==1||t<pull[j-1]-(j==5?.92f:.971f)){
        if(j<5)s=fallen(j,t,fast);
        else s=honey::rest();
    }else if(t>=grasp(j-1))s=leaving(j-1,t,fast);
    else {
        float bite=testLip(j,t);
        auto a=j==5?honey::rest():fallen(j,t,fast);
        auto ref=tested(j,t);
        auto displaced=seat(ref,mix(-burrow(j),-.009f*ref.D,bite),fast);
        s=bite<=0?a:arc(a,displaced,ss(0.f,.122f,bite),pivot(j));
    }
    s.visible=j==5||t>=(j==4?25.941f:j==3?29.283f:30.72f);
    s.wet=j==5?1-.617f*ss(18.f,47.f,t):.199f+.026f*j;
    s.owner=j<5&&t<release(j)?j:j>=2&&t>=grasp(j-1)?j-1:-1;
    return s;
}
} // namespace tenants
