#pragma once
#include "../shore/api.h"
// Five is the unoccupied shell. Dimensions are centimetres, including the
// rolls of sand thrown up along the track. Angle convention is Pose in api.h.
namespace honey {
// Area * wall thickness from the mesh, including the rolled peristome.
constexpr V massCentre(1.0380f,1.1436f,-1.6216f);
constexpr V guide(1.0854f,.8107f,-1.9095f);
// At equilibrium the lip, the keel and the flank share a 5.57 square cm bed.
// We leave a little material above the compressed surface between the grains.
inline ShellPose rest(){
    ShellPose q;
    q.id=5; q.visible=true; q.owner=-1; q.D=q.scale=6.70f;
    q.wet=1-.617f*ss(18.f,47.f,20.f);
    q.yaw=-.888053775f;q.pitch=.130934611f;q.roll=-.454379022f;
    q.p=V(8.215858459f,1.908088446f,1.567520499f);
    return q;
}
inline float seat(float x,float z){
    if(x<6.52f||x>13.52f||z< -1.54f||z>4.27f)return 0;
    float dx=x-10.873f,dz=z-1.357f;
    float u=.627702f*dx-.778454f*dz,v=.778454f*dx+.627702f*dz;
    float r2=sq(u*.653f)+sq(v*1.133f);
    float weight=0;
    if(r2<3.5f){
        float shape=.91f+.23f*noise(8.76f*x,8.61f*z,412);
        weight-=.097f*ss(1.36f,.03f,r2);
        weight+=shape*.042f*gaussian((r2-1.39f)*2.63f)*ss(1.84f,.53f,dz);
    }
    float bowl=sq((x-9.112f)*1.41f)+sq((z-2.23f)*1.55f);
    weight-=.058f*ss(1.41f,.03f,bowl);
    dx=x-7.955f;dz=z-2.017f;
    float lip=sq((.937f*dx-.349f*dz)*1.39f)+sq((.349f*dx+.937f*dz)*2.061f);
    if(lip<3.4f)weight+=.022f*gaussian(3*(lip-1.32f))-.054f*ss(1.71f,.02f,lip);
    return weight;
}
inline float dent(float x,float z,float seconds=20.f){
    if(seconds<16.02f||x<5.7f||x>21.f||z< -1.65f||z>15.f)return 0;
    float r=ss(17.85f,18.158f,seconds)*seat(x,z);
    if(x<6.72f||x>14.06f||z< -1.5f||z>9.4f)return r;
    // The first loaded edge draws a scallop through waterlogged sand.
    // On the second shoulder the bearing reverses and fans the ridge out.
    if(z>1.73f&&z<8.6f){
        float a=z-3.f;
        float at=17.101f-a*(.202f-.0102f*a);
        float d=x-(9.191f+.901f*a-.0323f*a*a);
        float u=abs(d)/(.674f+.26f*ss(7.64f,4.61f,z));
        float time=ss(at-.104f,at+.086f,seconds);
        float g=ss(1.79f,3.24f,z)*ss(8.59f,7.39f,z)*time;
        if(u<2.38f)r+=g*(.047f*gaussian((u-1.049f)*4.53f)-.091f*ss(.994f,.123f,u));
    }
    if(x>7.17f&&x<13.53f&&z>.86f){
        float dx=x-9.35f;
        float e=z-2.79f+.243f*dx*dx;
        float dura=ss(17.09f,17.43f,seconds-.111f*dx);
        float g=ss(7.27f,8.92f,x)*ss(12.11f,10.29f,x)*ss(.87f,1.9f,z);
        r+=dura*g*(.064f*gaussian((e-.895f)*4.36f)-.051f*ss(.87f,.114f,abs(e)));
    }
    if(z<2.41f){
        float dx=x-11.09f;
        float e=z-.52f-.40f*dx*dx-.22f*dx;
        float time=ss(17.51f,17.83f,seconds-.086f*dx);
        float g=ss(-2.32f,-.43f,dx)*ss(2.42f,.74f,dx)*ss(2.39f,1.43f,z);
        float berm=.077f*gaussian((e+.813f)*5.37f)-.052f*ss(.843f,.02f,abs(e));
        r+=time*g*berm*(.84f+.28f*noise(5.85f*x,5.81f*z,617));
    }
    return r;
}
}
#include "route.h"
