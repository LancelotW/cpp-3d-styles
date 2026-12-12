#pragma once
#include "core.hpp"

enum class Surface : unsigned {
 sky, runway, snow, granite, salt, rock, roadMetal, roadGlass, marker, stripe,
 paint, edge, casting, steel, stain, zinc, wire, rubber, glass, ice, droplet
};
struct Hit {
 V normal;
 float inv=0.f, state=0.f;
 Surface kind=Surface::sky;
};
struct Vertex {V p,n;float a=0.f;};
struct Triangle {Vertex a,b,c;Surface kind;};
struct Section {float r,y,smooth=0.f,wear=0.f;};
struct Mesh{
 vector<Triangle> triangles;
 void tri(Vertex a,Vertex b,Vertex c,Surface mat){
  triangles.push_back({a,b,c,mat});
 }
 void quad(Vertex a,Vertex b,Vertex c,Vertex d,Surface mat){
  tri(a,b,d,mat);tri(b,c,d,mat);
 }
 void flat(V a,V b,V c,Surface mat,float tag=0.f){
  V normal=unit(cross(b-a,c-a));
  tri({a,normal,tag},{b,normal,tag},{c,normal,tag},mat);
 }
 void face(V a,V b,V c,V d,Surface mat,float tag=0.f){
  flat(a,b,c,mat,tag); flat(c,d,a,mat,tag);
 }
 // Piecewise turned profiles are in mm. A hard edge makes two separate
 // shading normals. A rolled lip interpolates the adjacent tangent planes.
 void lathe(const vector<Section>&profile,Surface mat,int steps=128,V base={},V axis=Y,
            float start=0.f,bool polygon=false){
  axis=unit(axis);
  V right=unit(abs(axis.x)<.86f?cross(Z,axis):cross(axis,Y));
  V tangent=cross(axis,right);
  vector<V> circle(steps+1);
  for(int i=0;i<steps;i++){
   float a=start+tau*float(i)/steps;
   circle[i]=right*cosf(a)+tangent*sinf(a);
  }
  circle[steps]=circle[0];
  int count=int(profile.size())-1;
  vector<V> slope(count);
  for(int k=0;k<count;k++){
   auto p=profile[k],q=profile[k+1];
   slope[k]=unit(V{q.y-p.y,p.r-q.r,0.f});
  }
  for(int k=0;k<count;k++){
   Section p=profile[k],q=profile[k+1];
   V s=slope[k],t=s;
   if(k>0&&p.smooth>0)s=unit(mix(s,unit(s+slope[k-1]),p.smooth));
   if(k+1<count&&q.smooth>0)t=unit(mix(t,unit(t+slope[k+1]),q.smooth));
   auto point=[&](V u,V v,Section a,V deriv){
    return Vertex{base+axis*a.y+u*a.r,v*deriv.x+axis*deriv.y,a.wear};
   };
   for(int j=0;j<steps;j++){
    V a=circle[j],b=circle[j+1],u=a,v=b;
    if(polygon)u=v=unit(a+b);
    quad(point(a,u,p,s),point(b,v,p,s),point(b,v,q,t),point(a,u,q,t),mat);
   }
  }
 }
 void rod(V a,V b,float r,Surface mat,int steps=12,float other=-1.f,bool cap=true){
  float height=(b-a).len();
  if(height<.001f)return;
  if(other<0.f)other=r;
  vector<Section> data={{r,0},{other,height}};
  if(cap){data.insert(data.begin(),{0,0});data.push_back({0,height});}
  lathe(data,mat,steps,a,b-a);
 }
 void ellipsoid(V p,V size,Surface mat,int steps=10,int rings=6,float twist=0.f,float tilt=0.f,float state=0.f){
  auto vertex=[&](float lon,float lat){
   auto rot=[&](V a){return roundY({a.x*cosf(tilt)+a.y*sinf(tilt),a.y*cosf(tilt)-a.x*sinf(tilt),a.z},twist);};
   V a=turn(lon)*cosf(lat)+Y*sinf(lat);
   return Vertex{p+rot(a*size),rot(unit(a/size)),state};
  };
  for(int j=0;j<rings;j++){
   float v=pi*(float(j)/rings-.5f),b=v+pi/rings;
   auto first=vertex(0,v),second=vertex(0,b);
   for(int i=1;i<=steps;i++){
    float u=tau*float(i)/steps;
    auto a=vertex(u,v),c=vertex(u,b);
    quad(first,a,c,second,mat);
    first=a;second=c;
   }
  }
 }
 void tube(const vector<V>&path,float radius,Surface mat,int sides=9){
  int n=int(path.size());if(n<2)return;
  V old=Y;
  vector<Vertex> prev(sides),ring(sides);
  for(int i=0;i<n;i++){
   V axis=unit(path[min(i+1,n-1)]-path[max(0,i-1)]);
   if(i==0&&abs(dot(axis,old))>.94f)old=X;
   V q=unit(cross(axis,old)),r=cross(q,axis);
   old=r;
   for(int j=0;j<sides;j++){
    float theta=tau*j/sides;
    V dir=q*sinf(theta)+r*cosf(theta);
    ring[j]={path[i]+dir*radius,dir};
   }
   if(i)for(int j=0;j<sides;j++){
    int k=(j+1)%sides;
    quad(prev[j],prev[k],ring[k],ring[j],mat);
   }
   prev.swap(ring);
  }
 }
};
struct Filmback {
 const Camera&cam;
 vector<Hit> pixel;
 Filmback(const Camera&c):cam(c),pixel(c.w*c.h){}
 void draw(const Mesh&m){
  for(auto&t:m.triangles){
   V a=cam.project(t.a.p),b=cam.project(t.b.p),c=cam.project(t.c.p);
   if(min(a.z,min(b.z,c.z))<=0.f)continue;
   float xmin=min(a.x,min(b.x,c.x)),xmax=max(a.x,max(b.x,c.x));
   float ymin=min(a.y,min(b.y,c.y)),ymax=max(a.y,max(b.y,c.y));
   if(xmax<.5f||ymax<.5f||xmin>cam.w-.5f||ymin>cam.h-.5f)continue;
   int x0=max(0,(int)ceilf(xmin-.5f)),x1=min(cam.w-1,(int)floorf(xmax-.5f));
   int y0=max(0,(int)ceilf(ymin-.5f)),y1=min(cam.h-1,(int)floorf(ymax-.5f));
   if(x1<x0||y1<y0)continue;
   V u=b-a,v=c-a;
   float det=u.x*v.y-v.x*u.y;
   if(abs(det)<.000001f)continue;
   float scale=1.f/det;
   float dx1=v.y*scale,dx2=-u.y*scale,dy1=-v.x*scale,dy2=u.x*scale;
   for(int y=y0;y<=y1;y++){
    float yoff=y+.5f-a.y;
    float ws=yoff*dy1,wt=yoff*dy2;
    auto row=pixel.data()+size_t(y)*cam.w;
    for(int x=x0;x<=x1;x++){
     float xoff=x+.5f-a.x;
     float e=ws+xoff*dx1,f=wt+xoff*dx2,g=1-e-f;
     if(min(g,min(e,f))<-.000012f)continue;
     e*=b.z;f*=c.z;g*=a.z;
     float d=e+f+g;
     if(d<=row[x].inv)continue;
     V n=t.a.n*g+t.b.n*e+t.c.n*f;
     row[x]={unit(n),d,(t.a.a*g+t.b.a*e+t.c.a*f)/d,t.kind};
    }
   }
  }
 }
};
