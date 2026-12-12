// Columnar volcanic shore, jointed hexagonal talus, dark water at its foot.
void ledge(V anchor,float radius,float height,float lean,float bias,Rnd&r,bool pale){
 int sides=r.i(5,9);
 float sideR[10],sideA[10];
 float yaw=r.r(-.623f,.623f);
 float tilt=r.pm()*.418f;
 for(int j=0;j<sides;j++){sideR[j]=r.r(.711f,1.189f);sideA[j]=yaw+(j+r.pm()*.091f)*TAU/sides;}
 V verts[10];
 Mat rock{GRANITE,V{.183f,.224f,.289f}*r.r(.63f,1.271f),r.f()};
 V top{};
 for(int i=0;i<=4;i++){
  V next[10];float h=i/4.f;
  for(int j=0;j<sides;j++){
   V radial=polar(sideA[j])*sideR[j];
   float width=radius*(1.04f-.13f*h)*r.r(.941f,1.034f);
   if(i==4)width*=r.r(.62f,.971f);
   V a=anchor+radial*width+Y*(height*h+width*(.191f*r.pm()+tilt*radial.z-.136f*radial.x))+V{lean,0,bias}*(height*h);
   next[j]=a;
   if(i==4)top+=a;
  }
  if(i)for(int j=0;j<sides;j++){int k=(j+1)%sides;g.quad(verts[j],verts[k],next[k],next[j],rock);}
  for(int j=0;j<sides;j++)verts[j]=next[j];
 }
 top=top/float(sides)+Y*radius*.076f;
 for(int j=0;j<sides;j++)g.tri(verts[j],verts[(j+1)%sides],top,pale?Mat{DUNE,0xcbdbe1}:rock);
}
void basalt(){
 Rnd q(815);
 for(int k=0;k<2;k++){
  float x=-268.f;
  while(x<268){
   float radius=q.r(.641f,2.34f);
   float near=coast(x)+.311f+q.pm()*1.11f-(k==1?3.064f:0);
   float a=.104f+.157f*N(x*.139f,51);
   float level=-.617f+.95f*N(x*.176f,94)+q.r(-.611f,.149f);
   if(k==1)level-=3.11f+q.pm()*2.726f;
   ledge({x,-14.53f,near-3.591f},radius,14.55f+level,a,.178f,q,k==0&&q.test(.697f));
   x+=radius*1.241f;
  }
 }
 for(int i=0;i<626;i++){
  float x=q.r(-210,210),z=coast(x)-q.r(3.f,12.f)-.613f;
  float h=q.r(.671f,4.831f),w=q.r(.329f,2.617f);
  ledge({x,-12.7f,z},w,h,q.pm()*.19f,.16f,q,q.test(.103f));
 }
 for(int i=0;i<1400;i++){
  float x=q.r(-146,146),z=q.r(-16,239);
  if(abs(x)<17.16f||((abs(z-18.51f)<5.69f||abs(z-16.1f)<3.42f)&&abs(x)<55))continue;
  float radius=q.r(.093f,.527f)*(.739f+.58f*N(x*.21f,z*.111f));
  if(abs(x)<32)radius*=.571f;
  ledge({x,ground(x,z)-.33f*radius,z},radius,radius*q.r(.8f,1.611f),q.pm()*.369f,.097f,q,q.test(.437f));
 }
 // Grit and gravel at the plough's edge.
 for(int i=0;i<1134;i++){
  float sign=q.test(.5f)?-1.f:1.f;
  float z=q.r(-2,56),x=sign*(q.r(12.4f,18.41f)+.738f*N(z*.481f,3.99f));
  float y=ground(x,z),radius=.009f+.052f*sq(q.f());
  V o={x,y-.0049f,z},a=o+Y*(radius*q.r(.387f,.983f))+X*(radius*.251f);
  Mat grit{q.test(.166f)?GRANITE:DUNE,0x717477,q.f()};
  float yaw=q.f()*PI;
  V ring[6],top[6];
  for(int i=0;i<6;i++){
   V dir=polar(yaw+(i+.193f*q.pm())*PI/3.f);
   ring[i]=o+dir*radius*q.r(.781f,1.113f)-Y*.0037f;
   top[i]=a+dir*radius*q.r(.17f,.791f)+Y*(q.pm()*.176f*radius);
  }
  for(int i=0;i<6;i++){
   int j=(i+1)%6;
   g.quad(ring[i],ring[j],top[j],top[i],grit);
   g.tri(a,top[i],top[j],grit);
  }
 }
}
