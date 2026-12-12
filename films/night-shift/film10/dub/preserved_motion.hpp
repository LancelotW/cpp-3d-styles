#pragma once
// One route, one clock. Stations are measured in metres from red's stopping point.
namespace route {
struct Key {float t,v;};
template <size_t N> inline float ease(float t,const Key(&a)[N]){
 if(t<=a[0].t)return a[0].v;
 for(size_t i=1;i<N;i++)if(t<a[i].t)return mix(a[i-1].v,a[i].v,smooth(a[i-1].t,a[i].t,t));return a[N-1].v;
}
// Monotone cubic Hermite segments remove the artificial stop at every
// measured gap while preserving the two Doppler and joint-crossing marks.
template<size_t N> inline float motion(float t,const Key(&a)[N],bool timing=false){
 if(t<=a[0].t)return a[0].v;
 auto tangent=[&](int i){
  if(i==0||i+1>=int(N))return 0.f;
  if(timing&&a[i].t==49.8f)return 1.7f;
  if(timing&&a[i].t==23.24f)return -3.31f;
  if(timing&&a[i].t==24.30f)return -2.26f;
  float l=(a[i].v-a[i-1].v)/(a[i].t-a[i-1].t), r=(a[i+1].v-a[i].v)/(a[i+1].t-a[i].t);
  return l*r>0?2*l*r/(l+r):0.f;
 };
 for(int i=1;i<int(N);i++)if(t<a[i].t){
  float dt=a[i].t-a[i-1].t,u=(t-a[i-1].t)/dt;
  return mix(a[i-1].v,a[i].v,u*u*(3-2*u))+dt*u*(1-u)*((1-u)*tangent(i-1)-u*tangent(i));
 }
 return a[N-1].v;
}
constexpr Key velocity[]={{-5,28.5f},{0,31.1f},{2.43f,34.2f},{2.72f,33.9f},{5.8f,35.f},{7.8f,29.5f},{10.3f,28.f},{13.f,31.5f},{15.4f,29.4f},{18.f,32.5f},{22.4f,35.5f},{24.8f,34.8f},{26.3f,28.1f},{28.4f,19.6f},{30.1f,15.5f},{32.7f,16.3f},{34.8f,22.6f},{37.4f,29.25f},{40.7f,32.4f},{43.8f,32.9f},{46.2f,27.8f},{48.3f,27.1f},{50.8f,31.35f},{52.67f,31.6f}};
inline float white(float t){
 constexpr float v=31.6f,d=57.58f-52.67f;
 if(t>=52.67f)return -.68f-.5f*v/d*sq(std::max(0.f,57.58f-t));
 double dist=.68+.5*v*d;
 for(int i=int(std::size(velocity))-1;i>0;i--){
  Key a=velocity[i-1],b=velocity[i];
  if(t>=b.t)break;
  double dt=b.t-a.t,x=std::max(0.,double(t-a.t)/dt);
  dist+=dt*(.5*(a.v+b.v)-x*(a.v+(b.v-a.v)*x*x*(1.-.5*x)));
 }
 return float(-dist+std::min(0.f,t-velocity[0].t)*velocity[0].v);
}
inline float red(float t){
 constexpr float v=35.6f,d=56.82f-52.33f;
 if(t>=52.33f)return -.5f*v/d*sq(std::max(0.f,56.82f-t));
 static const Key lead[]={{-3,-13.1f},{0,-10.6f},{2.43f,-8.2f},{3.9f,-8.7f},{6,-11.55f},{9.1f,-10.4f},{11,-9.3f},{13,-8.17f},{15,-10.8f},{17.84f,white(17.68f)-white(18.03f)},{18.03f,white(17.68f)-white(18.03f)},{19.82f,-7.37f},{21.45f,-3.81f},{22.57f,-1.43f},{23.24f,-2.76f},{24.30f,-6.42f},{25.63f,-7.8f},{27.5f,-6.67f},{29.4f,-7.3f},{31.8f,-6.2f},{33.52f,-5.84f},{35.5f,-8.64f},{37.44f,white(37.4f)-white(37.66f)},{37.66f,white(37.4f)-white(37.66f)},{39,-5.23f},{41.2f,-.036f},{42.7f,-.435f},{43.9f,-.33f},{45.67f,-1.16f},{47.62f,0},{49.8f,4.48f},{51.38f,6.37f}};
 float gap=motion(t,lead,true);
 if(t>49.8f){
  float dt=52.33f-49.8f,u=(t-49.8f)/dt,h=u*u*(3-2*u),a=4.48f,b=-.5f*v*d-white(52.33f);
  gap=a+(b-a)*h+1.7f*dt*u*sq(1-u)-4.f*dt*u*u*(1-u);
 }
 return white(t)+gap;
}
inline float lane(float t,int id){
 static constexpr Key w[]={{-2,-.1f},{.8f,-.81f},{2.43f,1.08f},{4.25f,1.41f},{6.57f,.42f},{8.71f,-1.37f},{10.72f,.71f},{13.f,-1.52f},{15.6f,-.35f},{17.68f,-1.38f},{19.97f,1.31f},{20.8f,.92f},{22.20f,.87f},{23.43f,-.21f},{24.9f,-1.18f},{27.4f,-1.61f},{28.85f,-1.48f},{31.13f,1.97f},{32.6f,2.08f},{35.04f,-1.16f},{36.06f,-.33f},{38.59f,-1.08f},{40.f,-1.19f},{41.34f,-1.06f},{43.14f,-1.035f},{44.2f,-.84f},{46.43f,-1.63f},{47.8f,-1.71f},{50.23f,-.47f},{52.54f,-.28f},{54.35f,-1.47f},{56.72f,-1.13f},{57.58f,-1.12f}};
 static constexpr Key r[]={{-2,-1.27f},{1.14f,.14f},{2.6f,.74f},{4.4f,-.95f},{6.83f,.59f},{8.95f,-1.06f},{10.97f,.44f},{12.2f,.86f},{13.42f,.28f},{15.3f,-.94f},{17.9f,-.42f},{19.7f,-1.35f},{21.08f,-1.52f},{22.25f,-1.64f},{23.44f,-2.5f},{24.97f,-.96f},{27.85f,-1.31f},{30.78f,-.73f},{32.53f,-.91f},{35.03f,-1.51f},{35.98f,-.85f},{37.3f,.85f},{38.30f,1.17f},{39.6f,1.22f},{41.2f,1.17f},{43.14f,1.065f},{44.1f,1.4f},{46.25f,1.34f},{47.78f,.92f},{49.64f,1.35f},{51.30f,1.23f},{52.41f,1.07f},{53.78f,.96f},{55.7f,1.13f},{56.82f,1.12f}};
 float press=smooth(42.21f,43.09f,t)*smooth(43.91f,43.09f,t);
 return id?motion(t,r)-.054f*press:motion(t,w)+.054f*press;
}
inline float station(float t,int i){return i?red(t):white(t);}
inline float heading(float s){
 // Turns are smoothly joined in station space; tight apex is a constant-radius bend.
 static const Key route[]={{-2000,-1.34f},{white(-2),-1.27f},{white(1.2f),-.57f},{white(4.42f),-1.41f},{white(6.07f),-.95f},{white(7.5f),-.27f},{white(9.73f),-1.47f},{white(11.52f),-.68f},{white(13.73f),-.99f},{white(15.91f),-.55f},{white(18.7f),-.89f},{white(22.56f),-1.19f},{white(25.67f),-.755f},{white(28.77f),-1.49f},{white(35.30f),1.22f},{white(38.47f),.94f},{white(41.5f),1.11f},{white(43.99f),1.15f},{white(50.77f),-.04f},{white(52.37f),0},{1000,0}};
 if(s<white(11.52f)&&s>=white(-2)){
  static const Key approach[]={{white(-2),-1.27f},{white(1.2f),-.639f},{white(4.42f),-1.242f},{white(7.42f),-.516f},{white(9.88f),-1.142f},{white(11.52f),-.68f}};
  for(int i=1;i<int(std::size(approach));i++)if(s<=approach[i].t){
   auto l=approach[i-1],r=approach[i]; float t=(s-l.t)/(r.t-l.t),k=.158f;
   float u=t<k?.5f*t*t/k:t>1-k?1-k-.5f*sq(1-t)/k:t-.5f*k;
   return mix(l.v,r.v,u/(1-k));
  }
 }
 float a=white(28.77f),b=white(35.30f);
 if(s>a&&s<b){float t=(s-a)/(b-a),entrance=.133f,exit=.381f,area=1-.5f*(entrance+exit);
  float u=t<entrance?.5f*t*t/entrance:t>1-exit?area-.5f*sq(1-t)/exit:t-.5f*entrance;
  return -1.49f+2.71f*u/area;}
 return ease(s,route);
}
inline float grade(float s){return -.048f*smooth(-62.f,-122.f,s);}
inline V direction(float s){float a=heading(s),g=grade(s);return norm(V(sinf(a),g,cosf(a)));}
struct Route {
 static constexpr int steps=4,origin=2100*steps,count=2900*steps;
 std::array<Road,count+1> grid;
 Route(){
  for(int i=0;i<=count;i++){
   float s=float(i-origin)/steps;Road& q=grid[i];q.f=direction(s);q.r=norm(cross(V(0,1,0),q.f));q.u=cross(q.f,q.r);
   q.curve=(heading(s+.375f)-heading(s-.375f))/.75f;
  }
  for(int i=origin-1;i>=0;--i)grid[i].p=grid[i+1].p-direction((float(i-origin)+.5f)/steps)/float(steps);
  for(int i=origin+1;i<=count;++i)grid[i].p=grid[i-1].p+direction((float(i-origin)-.5f)/steps)/float(steps);
 }
};
}
inline Road road(float station){
 static const route::Route data;
 using Grid=route::Route;float q=station*Grid::steps+Grid::origin;int i=std::clamp(int(q),0,Grid::count-1);float x=q-i;
 const Road& a=data.grid[i];const Road& b=data.grid[i+1];Road c;
 c.p=mix(a.p,b.p,x);c.f=mix(a.f,b.f,x);c.r=mix(a.r,b.r,x);c.u=mix(a.u,b.u,x);c.curve=mix(a.curve,b.curve,x);return c;
}
inline V track(float station,float x=0,float y=0){return road(station).point(x,y);}
inline Car drive(float t,int i){
 Car c;c.red=i;c.station=route::station(t,i);c.x=route::lane(t,i);
 Road a=road(c.station);c.p=a.point(c.x);float stop=i?56.82f:57.58f,panic=i?52.33f:52.67f;
 float ds=route::station(t+.04f,i)-route::station(t-.04f,i);c.speed=t>=stop?0.f:std::max(0.f,ds/.08f);
 float slip=smooth(29.3f,30.82f,t)*smooth(34.57f,32.9f,t)*(i?.153f:.117f)-smooth(45.3f,46.5f,t)*smooth(49.8f,48.3f,t)*(i?.029f:.017f);
 c.yaw=atan2f(route::lane(t+.04f,i)-route::lane(t-.04f,i),std::max(.18f,ds*(1-c.x*a.curve)))+slip;
 float ang=c.yaw;c.f=a.f*cosf(ang)+a.r*sinf(ang);c.r=a.r*cosf(ang)-a.f*sinf(ang);c.u=a.u;
 c.steer=2.42f*a.curve-slip*1.31f+.062f*(route::lane(t+.31f,i)+route::lane(t-.31f,i)-2*c.x);
 c.brake=std::max({(i?smooth(23.55f,23.72f,t)*smooth(24.61f,24.39f,t):0.f),smooth(24.95f,25.12f,t)*smooth(29.97f,29.55f,t),smooth(44.03f,44.24f,t)*smooth(46.04f,45.78f,t)*.79f,smooth(panic,panic+.063f,t)*smooth(58.2f,57.9f,t)});
 float jolt=(t-stop),shut=i?86.30f:88.05f;
 c.pop=1-smooth(shut+.10f,shut+.90f,t);c.lights=1-smooth(shut,shut+.27f,t);
 c.pitch=-.016f*c.brake-.024f*smooth(panic,panic+.28f,t)*smooth(stop+.08f,stop-.09f,t)+.005f*smooth(30.2f,33.f,t)*smooth(43.8f,39.4f,t);
 if(jolt>0)c.pitch=.028f*expf(-jolt*5.7f)*sinf(jolt*19.f-1.35f);
 c.roll=std::clamp(a.curve*c.speed*c.speed*.0033f,-.046f,.046f);
 float fl=smooth(1,12,c.speed);c.roll+=.002f*sinf(23*t+i)*fl;c.pitch+=.0012f*sinf(31.3f*t+i)*fl;
 c.spin=c.station/(i?.315f:.305f);return c;
}
