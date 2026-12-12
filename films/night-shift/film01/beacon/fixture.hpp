#pragma once
#include "mesh.hpp"

namespace Fixture {
using S=Surface;
inline const vector<Section>& optic(){
 // A thick centre belt between two sets of pressed beam-forming prisms.
 // Radii fall off rapidly near the crown.  Keep the arrises slightly rounded.
 static const vector<Section> profile={
 {75.3f,276},{78.4f,277.8f,.55f},{79.2f,279.5f,1},{79.5f,282.7f,.4f},
 {80.1f,283.3f,1},{80.3f,285.7f,1},{79.6f,286.4f,1},{76.9f,287.1f},
 {77.1f,288.f,.5f},{83.9f,294.9f,.25f},{84.1f,295.9f,1},{83.4f,296.6f,.65f},
 {78.6f,297.4f,.25f},{78.6f,298.1f,.3f},{85.2f,305.6f,.4f},{85.35f,306.6f,1},
 {84.95f,307.25f,.65f},{79.7f,308.1f,.18f},{79.9f,309.1f,.25f},
 {86.7f,317.65f,.45f},{86.92f,318.8f,1},{86.58f,319.52f,.45f},
 {82.7f,320.4f,.2f},{82.75f,321.25f,.32f},{86.18f,328.4f,.87f},
 {86.7f,330.2f,1},{86.76f,331.38f,1},{86.18f,332.2f,.5f},{85.f,332.6f,.31f},
 {85.f,333.68f,.65f},{85.93f,339.f,1},{86.34f,344.7f,1},{86.28f,350.7f,1},
 {85.7f,356.4f,1},{84.79f,360.6f,.79f},{84.7f,361.3f,.68f},
 {85.42f,361.9f,.7f},{86.2f,362.51f,.86f},{86.5f,363.52f,.7f},
 {86.11f,365.04f,.72f},{81.3f,372.5f,.28f},{81.28f,373.3f,.32f},
 {84.95f,373.6f,.4f},{85.25f,374.1f,.7f},{85.1f,375.5f,.83f},
 {78.48f,383.25f,.12f},{78.4f,383.92f,.1f},{81.23f,384.24f,.37f},
 {81.44f,384.96f,.72f},{80.79f,386.1f,.71f},{73.3f,393.9f,.27f},
 {73.2f,394.65f,.27f},{75.8f,395.05f,.6f},{75.93f,395.87f,.58f},
 {74.61f,397.92f,.84f},{70.11f,401.93f,.73f},{61.24f,407.24f,1},
 {54.9f,410.61f,1},{46.2f,414.13f,1},{40.69f,415.81f,1},
 {38.4f,416.4f,.7f},{37.4f,417.47f,.76f},{35.7f,417.91f,1},
 {34.12f,417.59f,.28f},{31.46f,418.15f,1},{22.4f,419.48f,1},
 {12.5f,420.54f,1},{4.1f,420.96f,1},{0.f,421.f,1}};
 return profile;
}
inline float lensRadius(float y){
 const auto&v=optic();
 auto hi=std::lower_bound(v.begin(),v.end(),y,[](Section a,float y){return a.y<y;});
 if(hi==v.end())return 0;
 if(hi==v.begin())return hi->r;
 auto lo=hi-1;
 return mix(lo->r,hi->r,ramp(lo->y,hi->y,y));
}
inline void bolt(Mesh&m,V a,V axis,float scale,float spin){
 auto profile=[&](vector<Section> p,S k,int sides,bool flat=false){
  for(auto&v:p){v.r*=scale;v.y*=scale;}
  m.lathe(p,k,sides,a,axis,spin,flat);
 };
 profile({{9.7f,-.41f},{10.42f,.31f,.35f,1},{10.42f,1.34f,0,.7f},
         {9.91f,1.8f,.31f,1},{3.5f,1.8f}},S::zinc,32);
 profile({{7.6f,1.76f},{7.95f,2.12f,0,1},{7.95f,3.f},{7.6f,3.17f,0,1},{4.f,3.17f}},S::stain,24);
 profile({{6.8f,3.16f},{7.94f,3.94f,0,1},{7.94f,8.44f,0,.4f},{6.62f,9.27f,0,1},
          {5.7f,9.33f,.33f,1},{5.52f,9.2f},{0,9.2f}},S::steel,6,true);
 profile({{2.9f,9.17f},{2.95f,9.35f,0,.6f},{2.8f,9.54f,.54f,1},{2.42f,9.54f},{2.28f,9.21f}},S::stain,20);
}
inline void rib(Mesh&m,float angle){
 // Tapered gussets cast into the head, tucked under each of the clamping ears.
 struct Slice{float r,y,half;};
 constexpr Slice lip[]={{48,174,6},{52,181,7},{66,207,8},{90,225,10},{105,235,12},
                        {105,244,15},{83,244,15},{55,218,10},{41,178,7}};
 auto pos=[&](int k,int side){return roundY({side*lip[k].half,lip[k].y,-lip[k].r},angle);};
 for(int k=0;k<8;k++)
  m.face(pos(k,-1),pos(k,1),pos(k+1,1),pos(k+1,-1),S::casting,.29f);
 for(int side:{-1,1})for(int k=1;k<8;k++)
  m.flat(pos(0,side),pos(k,side),pos(k+1,side),S::casting,.18f);
}
inline void clasp(Mesh&m,float angle,int side){
 // Bent retaining wire, two pierced ears and a split cotter through the pin.
 V d=turn(angle),r=roundY(X,angle);
 auto at=[&](float x,float y,float z){return d*z+Y*y+r*x;};
 for(float x:{-11.f,11.f}){
  m.rod(at(x-2,249.6f,114.9f),at(x+2,249.6f,114.9f),7.8f,S::casting,24);
  m.rod(at(x-2.1f,249.6f,115.9f),at(x+2.1f,249.6f,115.9f),5.58f,S::stain,24);
  m.rod(at(x-2.5f,287.6f,84.2f),at(x+2.5f,287.6f,84.2f),5.71f,S::zinc,24);
  vector<V> points;
  for(auto yz:{V{250.4f,121.f,0},V{256.52f,119.24f,0},V{270.f,113.6f,0},V{274.3f,110.7f,0},
               V{282.4f,94.1f,0},V{288.8f,88.1f,0},V{290.f,85.f,0},V{288.3f,81.5f,0}})
    points.push_back(at(.8f*x,yz.x,yz.y));
  m.tube(points,1.315f,S::wire);
 }
 m.rod(at(-19.6f,249.6f,115.9f),at(19.6f,249.6f,115.9f),3.2f,S::steel,20);
 m.rod(at(-15.f,287.6f,84.2f),at(15.f,287.6f,84.2f),2.1f,S::stain,18);
 m.rod(at(-18.4f*side,249.6f,115.9f),at(-20.1f*side,249.6f,115.9f),4.62f,S::zinc,20);
 vector<V> bent;
 for(int i=0;i<=11;i++){
  float t=5.2f*i/11.f-1.06f;
  bent.push_back(at(side*(17.3f+1.97f*cosf(t)),250.3f+1.17f*sinf(t),121.9f+2.f*sinf(t)));
 }
 bent.push_back(at(side*16.83f,247.5f,114.4f));bent.push_back(at(side*14.42f,241.82f,110.f));
 m.tube(bent,.54f,S::wire,7);
}
inline void frost(Mesh&m){
 // Wind-packed kernels of snow in the recesses. A shallow, eroded skin
 // bridges a few of the grains along the lee of the painted flange.
 Dice dice{701};
 auto cornice=[&](float a,float radius,float y,float span,float width,float lift){
  constexpr int A=63,B=15;
  V v[A+1][B+1]{};
  for(int i=0;i<=A;i++){
   float t=2.f*i/A-1.f;
   float theta=a+t*span/radius;
   float center=radius+width*.23f*noise(31.14f,4.98f*theta);
   float w=width*(.63f+.15f*noise(theta*12.f,7.8f)+.19f*noise(theta*46.f,13.15f));
   for(int j=0;j<=B;j++){
    float s=2.f*j/B-1.f,r=center+s*w;
    V p=turn(theta)*r;
    float g=fractal(p.x*.211f,p.z*.219f+41.5f,3),b=noise(p.x*1.071f,p.z*1.06f);
    float mound=max(0.f,1.f-sq4(t)-s*s+.34f*g+.071f*b);
    p.y=y-.91f+lift*mound*(.78f+.43f*g+.17f*b);
    v[i][j]=p;
   }
  }
  Vertex row[B+1],last[B+1];
  for(int i=0;i<=A;i++){
   for(int j=0;j<=B;j++){
    V dx=v[min(i+1,A)][j]-v[max(i-1,0)][j],dz=v[i][min(j+1,B)]-v[i][max(j-1,0)];
    V n=unit(cross(dx,dz));
    row[j]={v[i][j],n,noise(v[i][j].x*.93f,v[i][j].z*.81f)};
    if(i&&j)m.quad(last[j-1],row[j-1],row[j],last[j],S::ice);
   }
   std::copy(row,row+B+1,last);
  }
 };
 cornice(-.954f,101.3f,261.43f,49.7f,18.1f,6.61f);
 cornice(-.442f,103.2f,261.49f,36.7f,11.9f,5.3f);
 cornice(.163f,94.61f,261.49f,20.1f,8.43f,3.11f);
 cornice(.859f,104.7f,261.51f,18.4f,13.1f,3.73f);
 cornice(1.37f,107.1f,261.01f,14.1f,9.4f,5.83f);
 cornice(-.71f,83.1f,282.91f,38.5f,7.1f,3.63f);
 cornice(.27f,83.4f,282.97f,21.1f,5.2f,3.1f);
 for(int k=0;k<396;k++){
  float theta=dice(-2.06f,1.86f);
  if(theta>-.03f&&dice()<.58f)continue;
  float r=dice(92.71f,115.71f);
  float b=sq(dice())*2.18f+.32f;
  V p=turn(theta)*r+Y*(261.17f-.011f*(r-101));
  m.ellipsoid(p,{1.32f*b,.74f*b,b},S::ice,6,4,theta,dice(-.5f,.5f),dice(-1,1));
 }
 // Melt hangs beneath the painted lip and below a few of the rusted
 // fasteners. The tiny beads remain here while the camera passes them.
 for(int k=0;k<143;k++){
  float theta=dice(-1.8f,1.92f);
  float height=dice(252.7f,257.2f);
  float b=.23f+1.29f*sq(dice());
  V p=turn(theta)*117.52f+Y*height;
  m.ellipsoid(p,{b,1.2f*b,b*.74f},S::droplet,7,5,theta,0,dice());
 }
 for(float angle:{-.88f,-.806f,-.35f,-.321f,.264f,.47f,1.24f,1.49f}){
  float sz=dice(.83f,2.19f);
  float drop=sz*dice(1.7f,2.6f);
  V p=turn(angle)*dice(109.7f,113.8f)+Y*(237.99f-.69f*drop);
  m.ellipsoid(p,{sz,drop,sz},S::droplet,12,9,angle,.06f,dice());
 }
}
inline void assemble(Mesh&m){
 m.triangles.reserve(66000);
 // Grooved breakaway post. The lower socket is largely buried.
 m.lathe({{66,4},{66,69},{63,76,.86f,1},{56,79,.72f},{55,86},
          {53,89,.74f,1},{43,89},{42,158},{53,162,.42f,1},{54,166,.7f},
          {54,171},{50,174,.7f},{49,195},{56,211,.8f,1}},S::paint);
 m.lathe({{43.2f,89.4f},{44.1f,90.38f,1,1},{44.1f,95.6f},{42,96.4f,0,.7f}},S::rubber);
 m.lathe({{42,110},{44.1f,111.4f,.21f,.83f},{44.1f,121},{43.7f,121.71f,1,1},{42,122}},S::zinc);
 for(int i=0;i<3;i++){
  auto n=turn(.25f+i*tau/3.f);
  bolt(m,n*48.1f+Y*184.f,n,.83f,.85f+i*1.243f);
 }
 m.lathe({{48.2f,182},{55,201,.39f},{59,205,1,.55f},{72,213,.62f},
          {88,222,.43f},{95,228,1,.56f},{99,235,.9f},{99,240},{106,242,.27f,1}},S::casting,176);
 for(int i=0;i<8;i++)rib(m,.31f+i*tau/8);
 m.lathe({{80,237},{105,237.1f,.33f},{112.3f,237.4f,1,.28f},{116.2f,238.7f,1,1},
          {117.33f,241.1f,1,.86f},{117.4f,246.6f,.34f,.46f},{116.13f,247.51f,.9f,1},
          {112.53f,247.7f,.7f},{110,248.4f,0,.45f}},S::paint,192);
 m.lathe({{111,247.6f},{114.5f,247.8f,0,.25f},{114.5f,250.21f},{111,250.31f}},S::rubber,176);
 m.lathe({{105,250.03f},{116.6f,250.22f,0,.82f},{117.8f,251.5f,.7f,1},
          {117.8f,258.48f,.48f,.45f},{116.9f,260.02f,1,.93f},{114.95f,260.87f,.53f,.74f},
          {93.42f,261.42f,.28f,.13f},{92.37f,262.61f,1,.38f},{91.42f,268.61f,.57f},
          {90,271.4f,.9f,1},{86.3f,272.7f,1,.7f},{75.8f,273.78f,.24f}},S::paint,192);
 m.lathe({{81,272},{88.5f,272.55f,0,.57f},{88.7f,275.42f,.51f},{86.55f,276.13f,.41f,.51f},
          {77.5f,276.2f}},S::rubber,168);
 m.lathe({{85,275.86f},{88.4f,276.4f,0,.94f},{88.4f,280.9f,.18f,.4f},
          {87.7f,282.36f,1,1},{84.9f,282.95f,1,.51f},{80.1f,283.1f,.37f,.89f},{79,281.41f}},S::zinc,192);
 for(int i=0;i<10;i++){
  float a=.31f+i*tau/10.f;
  V n=turn(a);
  bolt(m,n*104.6f+Y*261.2f,Y,1.f,1.25f+float(i)*1.1734f);
  if(i%2==0){
   m.lathe({{8.95f,0},{9.6f,.55f,0,1},{9.6f,2.42f},{8.f,3.1f,0,1},{6.4f,3.1f}},S::zinc,26,
           n*104.6f+Y*237.44f,-Y);
   m.lathe({{6.8f,3.1f},{7.41f,3.81f,0,1},{7.41f,8.55f},{6.7f,9.15f,0,1},{0,9.15f}},S::steel,6,
           n*104.6f+Y*237.44f,-Y,1.4f*i,true);
   m.rod(n*104.6f+Y*229.5f,n*104.6f+Y*225.88f,3.54f,S::stain);
  }
 }
 for(int i=0;i<4;i++)clasp(m,-.614f+i*pi*.5f,(i&1)?-1:1);
 m.lathe(optic(),S::glass,320);
 frost(m);
}
}
