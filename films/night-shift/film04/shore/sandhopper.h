#pragma once
#include "stage.h"
namespace coast {
// A stranded amphipod immediately gives scale to the curious blue object. It
// forages in its own patch of sand until the first feeler makes it spring clear.
inline void amphipod(Stage&g){
    float t=g.s;
    if(t>=2.54f)return;
    float move=ss(.132f,.717f,t),second=ss(.62f,1.076f,t);
    float flight=ss(1.271f,1.54f,t),exit=ss(1.822f,2.417f,t);
    V foot=V(-11.48f,0,1.617f)+V(.32f,0,-.109f)*move+
           V(.119f,0,-.086f)*second+V(-1.17f,0,-.597f)*flight+V(-2.1f,0,-.379f)*exit;
    float leap=4*flight*(1-flight),rise=leap*.427f;
    foot.y=ground(foot.x,foot.z)+rise;
    float yaw=-.49f+.336f*move-1.03f*ss(.908f,1.192f,t)-1.841f*flight;
    float pitch=.048f+.043f*sinf(57*t)+leap*(1.27f-2.68f*flight);
    V dir=horizon(yaw),r=cross(dir,Y);
    V f=dir*cosf(pitch)+Y*sinf(pitch),u=cross(r,f);
    V p=foot+u*(.081f+.003f*sinf(59*t));
    auto anch=[&](float x,float y,float z){return p+f*x+u*y+r*z;};
    M amber(rgb(187,119,52),CHITIN,242,.321f,.52f),paleM(rgb(228,186,111),CHITIN,194,.45f,.62f);
    M knee(rgb(124,64,21),CHITIN,73,.462f,.38f),iris(rgb(9,5,2),EYE,211,.187f,.323f);
    for(int i=0;i<10;i++){
        float x=i/9.f;
        float span=.707f+.31f*sinf(PI*x)-.294f*ss(.637f,1,x);
        float lift=.046f*sinf(3.961f*x+.162f);
        V b=anch(.078f-.198f*x,lift-.012f,0);
        float a=.592f*cosf(3.84f*x+.261f);
        V tangent=f*cosf(a)-u*sinf(a),up=u*cosf(a)+f*sinf(a);
        M slab=amber;slab.c=mix(amber.c,paleM.c,.87f*x);
        g.oval(b,tangent*(.019f*span),up*(.043f*span),r*(.035f*span),slab,10,6);
        if(i<8)g.oval(b+tangent*(.008f*span),tangent*.0032f,up*(.044f*span),r*(.036f*span),amber,8,6);
    }
    V face=anch(.095f,.003f,0);
    g.oval(face,f*.0431f,u*.0378f,r*.0374f,paleM,13,8);
    for(float side:{-1.f,1.f}){
       V eye=face+f*.021f+r*(.028f*side)+u*.008f;
       g.ell(eye,V(.0116f),iris,10);
       V tip=face+f*.032f+r*(side*.012f),base=tip;
       for(int k=1;k<=8;k++){
            float a=k/8.f;
            V q=base+f*(.112f*a)+r*(side*.047f*a)+u*(.063f*sinf(a*2.89f)+a*.021f*sinf(11.9f*t+side));
            g.wire(tip,q,mix(.0042f,.0014f,a),knee);tip=q;
       }
       for(int i=0;i<5;i++){
            float phase=47.2f*t+side*1.571f+i*2.67f;
            V hip=anch(.061f-i*.0292f,-.012f,side*.0187f);
            V bend=hip+r*(side*(.028f+.0041f*i))+u*(.014f-.006f*i)-f*(.0071f*i);
            V toe=bend+r*(side*.021f)+f*(.032f*cosf(phase)-.0077f*i);
            toe.y=ground(toe.x,toe.z)+rise+.014f*max(0.f,sinf(phase));
            g.cyl(hip,bend,.0026f,amber,5,.00198f,false);
            g.cyl(bend,toe,.00198f,knee,5,.00113f,false);
       }
       V tail=anch(-.117f,-.04f,side*.01f);
       g.cyl(tail,tail-f*.043f+u*(.025f+.02f*sinf(7*t))+.018f*r*side,.011f,amber,6,.001f);
    }
}
}
