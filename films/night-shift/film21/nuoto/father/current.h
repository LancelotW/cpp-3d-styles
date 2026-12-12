#pragma once
namespace father {
// The sternum meets the water after his feet. For part of the descent
// the hips are still falling while his shoulders are already going over.
// The round of the abdomen and the toes are the last things to follow.
inline void turnUp(Frame& f){
    float q=f.t-milo::landfall;
    if(q<=0)return;
    float level=step(.132f,.461f,q)*step(3.46f,2.85f,q);
    float bend=wave(.17f,.974f,1.183f,1.826f,q);
    float point=wave(1.159f,1.636f,1.891f,2.391f,q);
    float second=wave(1.81f,2.251f,2.456f,2.997f,q);
    float breath=wave(.929f,1.217f,1.354f,1.727f,q);
    float yaw=follow(q,{{.13f,0},{.755f,7.43f},{1.34f,-8.37f},
                 {1.927f,9.61f},{2.463f,-6.74f},{2.951f,3.17f},{3.471f,0}});
    float roll=follow(q,{{.129f,0},{.711f,4.16f},{1.097f,-7.61f},
                 {1.493f,-5.41f,22.f},{1.921f,7.91f},{2.456f,-6.3f},{2.979f,4.1f},{3.549f,0}});
    float pitch=-9.61f*bend+5.61f*point-3.19f*second;
    float reach=.018f*point-.0187f*bend-.0073f*second;
    float weight=follow(q,{{.174f,0},{.731f,-.047f},{1.191f,-.071f},
            {1.777f,.042f,.107f},{1.976f,.053f},{2.411f,-.031f},{2.968f,.016f},{3.402f,0}});
    float fore=follow(q,{{.16f,0},{.819f,-.091f},{1.217f,-.064f,.154f},
            {1.82f,.086f},{2.459f,-.029f},{2.881f,.024f},{3.389f,0}});
    V drift{(.023f+.021f*bend)*level,weight,fore};
    Axis before=f.coat;
    f.coat=f.coat.sub(Axis({},yaw,pitch,roll));f.coat.p+=drift;
    f.pelvis=f.pelvis.sub(Axis({},-.61f*yaw-5.47f*bend,19.391f*bend-6.3f*point+7.91f*second,-.83f*roll));
    f.pelvis.p+=drift;
    V delta=f.coat(0,.531f+reach,0)-before(0,.531f,0);
    f.shoulder+=delta;
    f.breath=dot(f.shoulder-f.coat.p,f.coat.y)-.531f;
    f.head.p+=delta+(f.coat.y-before.y)*.117f-f.coat.z*(.011f*bend-.0071f*point);
    f.head=f.head.sub(Axis({},.471f*yaw-5.17f*breath,
            6.113f*breath-4.97f*bend+7.871f*point+4.73f*second,.67f*roll));
    f.sight+=delta;
    f.twist=follow(q,{{0,0},{.155f,.746f},{.431f,.371f},{.946f,-.391f},
             {1.161f,-.691f},{1.822f,.41f},{2.361f,-.316f},{2.799f,.19f},{3.39f,0}});
    f.bank=roll*.133f;
    f.puff+=-.37f*bend-.31f*breath+.19f*point;
    f.lid+=.217f*point;
}
// A slow, heavy kick against the first brake of the water followed by
// two different flutter strokes. The knee opens before the heel wheels
// out. The inboard foot stays closer to the middle of his own lane.
inline void frogKick(Frame& f,Sole& leg,int side,V& pole){
    float s=side,q=f.t-milo::landfall;
    if(q<=.099f)return;
    float timing=wave(.16f,.541f,2.191f,2.847f,q);
    float u=q+.078f*s*timing;
    float load=step(.099f,.504f,q);
    float upper=follow(u,{{.08f,4},{.418f,17.21f,45.3f},{.756f,39.52f,78.16f},
              {1.241f,79.49f},{1.431f,69.73f,-117.f},{1.794f,3.31f,-83.1f},
              {1.978f,-7.17f},{2.417f,37.63f},{2.876f,-7.37f},{3.491f,14.21f},{4.181f,6.13f}});
    float flex=follow(u,{{.11f,8},{.449f,21.4f,63.1f},{.911f,77.2f,131.41f},
              {1.273f,113.7f},{1.496f,93.11f,-186.14f},{1.846f,17.41f,-87.6f},
              {1.983f,10.13f},{2.489f,68.31f},{2.884f,19.43f},{3.716f,31.47f},{4.3f,24.1f}});
    float thighOut=follow(u,{{.143f,3.1f},{.938f,16.3f},{1.341f,22.13f},
              {1.771f,8.3f,-46.f},{1.96f,.471f},{2.411f,13.91f},{2.943f,3.91f},{3.97f,7.13f}});
    float shinOut=follow(u,{{.13f,2.f},{.767f,7.1f},{1.217f,-1.78f},{1.574f,25.18f},
              {1.823f,11.31f,-103.18f},{2.007f,.39f},{2.461f,9.46f},{2.845f,1.7f},{3.981f,5.71f}});
    float foot=follow(u,{{.1f,46},{.641f,21.3f},{1.371f,-8.64f},{1.608f,10.5f,161.f},
              {1.93f,45.7f},{2.41f,11.6f},{2.911f,39.56f},{3.914f,27.78f}});
    float turn=wave(.793f,1.36f,1.55f,1.997f,u);
    float strength=step(1.974f,2.649f,q)*(1-.41f*step(3.451f,4.161f,q));
    float flutter=8.371f*q+.47f*sinf(3.871f*q+.41f);
    float beat=s*sinf(flutter+.23f*s),heel=s*sinf(flutter-1.021f+.31f*s);
    float narrow=side<0?.58f:1;
    upper+=strength*(19.21f*beat-7.41f*heel);
    flex+=strength*(9.17f*heel+11.3f*max(0.f,beat));
    float dir=horiz(f.pelvis.z)+s*(3.21f+7.31f*turn)*narrow;
    Axis femur({},dir,upper,s*(thighOut*narrow+2.31f*beat*strength));
    Axis tibia({},dir,upper-max(flex,7.71f),s*(shinOut*narrow+1.24f*heel*strength));
    Axis toes=tibia.sub(Axis({},s*(5.41f+22.3f*turn),-foot+6.17f*heel*strength,s*(3.91f+10.71f*turn)));
    // Both lengths are fixed. During the transition the direction of
    // flexion is inherited from the old leg, never from a global axis.
    V knee=leg.hip-femur.y*.45f;
    V want=knee-tibia.y*.434f;
    V line=unit(want-leg.hip);
    V out=normalTo(knee-leg.hip,line);
    V aim=mix(leg.ankle,want,load);
    leg.ankle=leg.hip+limit(aim-leg.hip,.88321f);
    V y=unit(mix(leg.boot.y,toes.y,load));
    V x=normalTo(mix(leg.boot.x,toes.x,load),y);
    leg.boot=Axis(leg.ankle-y*.077f,x,y,unit(cross(x,y)));
    pole=unit(mix(pole,out,load));
    leg.air=1;
}
} // namespace father
