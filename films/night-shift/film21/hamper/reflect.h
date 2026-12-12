#pragma once
// The folds in a pencil of rays that has passed through the wavy
// surface of the pool. Reuse that same field on the underside of the
// ledge, as much cooler and more diffuse light.
namespace tremolo{
constexpr int A=512,B=256;
struct Wave{int x,y;float gain,rate,phase;};
constexpr Wave modes[]={{7,3,12.7f,1.09f,.29f},{-4,5,10.2f,-.83f,.3f},
 {15,-3,5.9f,1.43f,2.1f},{7,-8,3.4f,1.68f,4.7f},{-2,-4,7.8f,-1.44f,3.72f},
 {3,1,14.79f,-.66f,.2f},{19,7,1.53f,-1.91f,3.1f}};
inline int index(int x,int y){return ((y&(B-1))*A)+(x&(A-1));}
} // tremolo
void World::sunflecks(){
 using namespace tremolo;
 caustic.assign(A*B,0.f);
 int sample=draft?1:2;
 V dir[size(modes)];
 for(int k=0;k<int(size(modes));k++){
  auto m=modes[k];dir[k]=V(m.x,m.y*2.f).unit()*m.gain;
 }
 for(int y=0;y<B*sample;y++)for(int x=0;x<A*sample;x++){
   float u=(x+.5f)/(A*sample),v=(y+.5f)/(B*sample);
   V d;
   for(int k=0;k<int(size(modes));k++){
     auto m=modes[k];d+=dir[k]*sinf(2*pi*(m.x*u+m.y*v)+m.phase+m.rate*t);
   }
   float X=u*A+d.x*.645f,Y=v*B+d.y*.645f;
   int j=floorf(Y),i=floorf(X);
   float fx=X-i,fy=Y-j;
   float w=1.f/(sample*sample);
   caustic[tremolo::index(i,j)]+=w*(1-fx)*(1-fy);
   caustic[tremolo::index(i+1,j)]+=w*fx*(1-fy);
   caustic[tremolo::index(i,j+1)]+=w*(1-fx)*fy;
   caustic[tremolo::index(i+1,j+1)]+=w*fx*fy;
 }
 // A periodic five-tap filter. Give each scan line its own two-pixel
 // extension on either side, so the optical seam and interior use the
 // same interpolation and have no memory layout dependency.
 vector<float> scan(max(A,B)+4);
 for(int pass=0;pass<2;pass++){
   int columns=pass?A:B,length=pass?B:A,step=pass?A:1;
   for(int row=0;row<columns;row++){
    int origin=pass?row:row*A;
    for(int i=0;i<length;i++)scan[i+2]=caustic[origin+i*step];
    scan[0]=scan[length];scan[1]=scan[length+1];scan[length+2]=scan[2];scan[length+3]=scan[3];
    for(int i=0;i<length;i++)caustic[origin+i*step]=.392f*scan[i+2]+
      .244f*(scan[i+1]+scan[i+3])+.060f*(scan[i]+scan[i+4]);
   }
 }
}
float World::glimmer(V p,float freq)const{
 float u=(p.x+.28f*p.z+.12f*p.y)*freq+.9f*t;
 float v=(p.y+.39f*p.z-.11f*p.x)*freq-.27f*t;
 int x=floorf(u),y=floorf(v);
 float a=mix(caustic[tremolo::index(x,y)],caustic[tremolo::index(x+1,y)],u-x);
 float b=mix(caustic[tremolo::index(x,y+1)],caustic[tremolo::index(x+1,y+1)],u-x);
 return min(mix(a,b,v-y),6.5f);
}
void World::shadowPlay(){
 gull.d.clear();
 if(!first||f<5||f>43)return;
 gull.setup(sun,576,366,1220,V(0,0,88));
 for(int i=fixed;i<int(meshes.size());i++)if(meshes[i].mat==SHADOWONLY)raster<true>(meshes[i],gull);
 for(float&d:gull.d)d=d>-1000.f?1.f:0.f;
 vector<float> temp=gull.d;
 for(int i=0;i<6;i++){
    bool along=i&1;
    int columns=along?gull.h:gull.w,length=along?gull.w:gull.h,step=along?1:gull.w;
    int radius=i<2?5:4;
    for(int row=0;row<columns;row++){
      int k=along?row*gull.w:row;
      float value=0;
      for(int z=0;z<radius;z++)value+=gull.d[k+z*step];
      for(int j=0;j<length;j++){
       if(j+radius<length)value+=gull.d[k+(j+radius)*step];
       if(j>radius)value-=gull.d[k+(j-radius-1)*step];
       temp[k+j*step]=value/(2*radius+1);
      }
    }
    gull.d.swap(temp);
 }
}
float World::shadePass(V p)const{
 if(gull.d.empty())return 1.f;
 V q=gull.project(p);
 if(q.x<0||q.x>=gull.w-1||q.y<0||q.y>=gull.h-1)return 1.f;
 int x=q.x,y=q.y,i=x+y*gull.w;
 float a=mix(gull.d[i],gull.d[i+1],q.x-x),b=mix(gull.d[i+gull.w],gull.d[i+gull.w+1],q.x-x);
 return 1.f-.76f*sat(mix(a,b,q.y-y));
}
float Depth::visible(V p,V n,float bias,float radius)const{
 V q=project(p);float nl=n.dot(dir);
 float ca=1.f/(scale*max(.28f,nl)),gx=-n.dot(x)*ca,gy=-n.dot(y)*ca;
 if(q.x<0||q.x>=w-1||q.y<0||q.y>=h-1)return 1.f;
 int u=clamp(int(q.x+.5f),0,w-1),v=clamp(int(q.y+.5f),0,h-1);
 float top=d[v*w+u]-q.z;
 // A fixed, stratified pupil avoids swimming shadows between exposures.
 static constexpr V rays[]={{.128f,-.066f},{-.34f,.12f},{.125f,.367f},{.328f,-.389f},
  {-.534f,-.35f},{-.297f,.49f},{.64f,.148f},{.079f,-.73f},{-.73f,.21f},
  {.52f,.67f},{.78f,-.4f},{-.17f,.89f},{-.87f,-.23f},{-.565f,-.797f},{.255f,.924f},{-.77f,.602f}};
 float pupil=(radius+min(max(top,0.f)*.013f,1.7f))*scale;
 float acc=0;
 int count=radius>2.19f?7:12;
 for(int j=0;j<count;j++){
  float a=q.x+rays[j].x*pupil,b=q.y+rays[j].y*pupil;
  int x=int(a+.5f),y=int(b+.5f);
  if((unsigned)x>=unsigned(w)||(unsigned)y>=unsigned(h)){acc+=1;continue;}
  float other=d[y*w+x]-(q.z+gx*(x-q.x)+gy*(y-q.y));
  float tolerance=bias+.04f*fabsf(gx*(x-q.x)+gy*(y-q.y));
  acc+=ss(tolerance*1.45f,tolerance*.48f,other);
 }
 return acc/count;
}
float World::contact(int x,int y,V p,V n)const{
 // Projected short-range visibility of a local patch. Folds attenuate
 // the sky and pick up a little of the warm colour of the wicker.
 constexpr int count=8;
 static constexpr int dx[]={3,-2,-6,9,-12,4,20,-19},dy[]={-1,4,-3,3,5,-15,13,-8};
 float sum=0;
 for(int j=0;j<count;j++){
  int u=x+dx[j],v=y+dy[j];
  if((unsigned)u>=unsigned(W)||(unsigned)v>=unsigned(H))continue;
  V a=sample[v*W+u].p-p;
  float d2=a.dot(a);
  if(d2>3500)continue;
  sum+=max(0.f,(n.dot(a)-.18f)/sqrtf(.12f+d2))*(1.f-.00028f*d2);
 }
 return max(.47f,1.f-sum*.174f);
}
