// Follow the missed peg with focus before following it with the camera.
// The sweep out of the frame catches the camera looking the wrong way.
void bendOver(World &w,float f){
 float s0=ss(106,126.5f,f),s1=ss(128,170.f,f),s2=ss(184.7f,214.1f,f),s3=ss(213.6f,243.68f,f);
 float s4=ss(240.5f,271.9f,f),s5=ss(301.8f,329.6f,f),s6=ss(341.9f,369.8f,f);
 float back=ss(106.f,109.f,f);
 float t=mix(f,107.46f,back);
 V at(38.27f,-9.f,81.6f-55.f*ss(97.f,119.f,t));
 float span=412.41f,drift=ss(0,191,t);
 float tilt=mix(-29.51f,-11.7f,drift)-35.8f,pan=mix(-15.53f,-4.8f,drift)+7.4f;
 float roll=-3.71f,dist=690.f;
 auto look=[&](float x,V where,float wd,float pitch,float turn,float dutch,float d){
  at=mix(at,where,x);span=mix(span,wd,x);tilt=mix(tilt,pitch,x);pan=mix(pan,turn,x);roll=mix(roll,dutch,x);dist=mix(dist,d,x);
 };
 look(s0,{47.6f,4.34f,81.9f},421.48f,-52.38f,-2.93f,-3.94f,697);
 look(s1,{38.6f,-7.7f,24.4f},357.3f,-41.24f,-8.74f,-4.15f,676);
 float follow=ss(193.2f,214.91f,f);
 look(s2,{16.f,-18.3f,12.61f},503.4f,-28.2f,2.18f,-1.85f,743);
 at+=V(62.3f,-17.1f,-.5f)*follow;
 at+=V(-.56f,.45f,-1.85f)*rockTable(f-.57f);
 look(s3,{9.08f,-3.2f,4.89f},427.1f,-16.63f,-2.94f,-.91f,763);
 look(s4,{26.31f,-9.51f,9.18f},366.f,-22.15f,7.98f,-1.68f,728);
 look(s5,{54.32f,-6.4f,33.44f},363.f,-32.66f,15.2f,-2.31f,716);
 look(s6,{-5.21f,-3.42f,5.72f},363.f,-11.7f,-4.8f,-3.71f*.31f,745);
 w.cam.set(w.W,w.H,at,span,tilt,pan,dist,roll);
 float watch=ss(106,120,f)*(1-ss(142.f,164.2f,f));
 V focal=mix(pegSeat+V(0,3,16),apprehend(min(f,177.f)).p+V(-2,-2,13),watch);
 focal=mix(focal,V(54,-18,deck),ss(181.3f,202.f,f));
 focal=mix(focal,V(18,-9,deck),ss(214,233,f));
 // As the wrist flattens, hold the narrow plane where thumbnail and
 // tissue meet, then follow the newly stained side up off the table.
 float rubbing=ss(247,267,f)*(1-ss(304,316,f));
 focal=mix(focal,V(57+8*rubbing,-18+17*rubbing,deck+.8f+11.9f*rubbing),s4);
 focal=mix(focal,V(154.8f,22.3f,93.3f),ss(307.64f,323.16f,f));
 focal=mix(focal,V(11.6f,-31.f,deck),ss(339,359,f));
 w.focus=(w.cam.eye-focal).dot(w.cam.z);
 w.blur=.091f+.032f*s1-.013f*s2+.052f*s4-.044f*s6-.035f*(ss(309,323,f)-ss(339,355,f))-.021f*rubbing;
 w.exposureTarget=V(0,0,23);w.shadowRange=574.f;
}
