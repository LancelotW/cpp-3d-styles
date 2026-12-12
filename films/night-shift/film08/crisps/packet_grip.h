#pragma once
inline void packetGrip(const Glove &g,Rail* finger){
 const float gap=g.gap;
 const float j=g.pulse;
 const float t=g.fan*1.2f+.7f*g.breath;
 finger[0].piv={Knot{{.74f-.49f*j,8.93f+gap+.45f*j,1.3f},7.67f},Knot{{17.1f,16.91f+.84f*gap+2.31f*t,1.f},8.36f},
                Knot{{37.91f,16.89f+3.1f*t,2.96f},9.89f},Knot{{57.f,8.4f,3.04f},13.2f},Knot{{79.f,-8.8f,1.98f},10.87f}};
 finger[1].piv={Knot{{1.65f,-7.82f-gap,-.64f},6.49f},Knot{{10.1f,-19.46f-2.1f*g.fan-gap*.52f,1.21f},6.84f},
                Knot{{29.32f,-25.31f-4.5f*g.fan-1.2f*gap,8.f+.43f*t},7.72f},Knot{{52.2f,-10.41f,10.7f},8.67f},
                Knot{{75.5f,-6.31f,6.01f},10.26f}};
 for(int j=2;j<=4;j++){
   float a=j-2,w=1.06f-.095f*a,fal=g.fan*(1+.37f*a),little=(j==4?g.pinky:0.f);
   float u=j==2?0.f:j==3?.41f:1.f,v=(j-1)*16.17f;
   V root(51.f+7.8f*u,-9.8f-v+3.3f*u,8.64f-a*4.1f);
   V pip(26.f+11.5f*u-3.3f*fal,-36.3f-a*12.5f-2.f*fal-3.f*little,1.52f-2.79f*a);
   V dip(17.5f+12.67f*u-5.73f*fal,-33.3f-13.f*a-6.7f*fal-7.6f*little,-16.92f-2.03f*a+3.61f*fal);
   V tip(24.3f+14.2f*u-9.6f*fal-15.1f*little,-23.f-12.5f*a-8.73f*fal-17.5f*little,-25.71f-2.6f*a+6.3f*fal+7.4f*little);
   finger[j].piv={Knot{tip,6.41f*w},Knot{dip,7.21f*w},Knot{pip,7.82f*w},Knot{root,8.83f*w},
                 Knot{{74.3f+6.1f*u,-8.8f-v+5.f*u,4.76f-a*1.7f},9.7f*w}};
 }
}
