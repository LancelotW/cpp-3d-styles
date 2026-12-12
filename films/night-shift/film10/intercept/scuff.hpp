#pragma once
// The final braking area. Each tyre clears a separate strip of standing
// water. Once the red car turns round the strips are no longer parallel to
// its centre-line. Lay down wheel-centre segments on an absolute time grid
// and dissipate them back into the tar as the rain catches up.
namespace choice {
struct Scuff {
 struct Cell {float drained=0,bank=0;};
 static constexpr int step=74,W=step*9;
 int H=0;float base=0;
 std::vector<Cell> w;
 static V foot(const Car& c,int side,int axle){
  V a=road(c.station).local(c.point(side*(c.red?.758f:.747f),0,axle*(c.red?1.22f:1.20f)));
  return {a.x,c.station+a.z,0};
 }
 void strip(V p,V q,float wet,float radius){
  V d=q-p;float dd=dot(d,d);
  if(dd<.000001f||wet<.006f)return;
  constexpr float pad=.182f;
  int y0=std::max(0,int((std::min(p.y,q.y)-pad-base)*step));
  int y1=std::min(H-1,int((std::max(p.y,q.y)+pad-base)*step)+1);
  int x0=std::max(0,int((std::min(p.x,q.x)-pad+4.5f)*step));
  int x1=std::min(W-1,int((std::max(p.x,q.x)+pad+4.5f)*step)+1);
  float v=1.f/dd;
  for(int y=y0;y<=y1;y++){
   float z=(y+.5f)/step+base-p.y;
   for(int x=x0;x<=x1;x++){
    float a=(x+.5f)/step-4.5f-p.x;
    float u=sat((d.x*a+d.y*z)*v);
    float dist=sqrtf(sq(a-d.x*u)+sq(z-d.y*u));
    if(dist>pad)continue;
    float g=smooth(radius+.014f,radius-.013f,dist);
    float tread=1-.273f*smooth(.0108f,.0028f,fabsf(dist-.045f*floorf(dist/.045f)-.0225f));
    float shoulder=smooth(.032f,.006f,fabsf(dist-radius-.014f));
    auto& k=w[y*W+x];
    k.drained=std::max(k.drained,wet*g*tread);
    k.bank=std::max(k.bank,wet*shoulder);
   }
  }
 }
 void prepare(Scene& s,int shot){
  H=0;
  bool run=shot>=BARRAGE&&shot<=SHELTER||shot==REVERSE||shot==GATE||shot==PILGRIMS;
  if(!run||s.time>=76.85f)return;
  water::paving.animation=false;
  if(s.time>60.45f&&s.time<62.23f)return;
  base=floorf(std::min(s.car[0].station,s.car[1].station))-22.f;
  H=int((ceilf(std::max(s.car[1].station,s.car[0].station))+4.f-base)*step);
  w.assign(W*H,{});
  constexpr int hz=55;
  int last=int(floorf(s.time*hz));
  for(int id:{0,1}){
   if(id&&s.time>60.15f)continue;
   Car b=s.car[id];
   for(int j=0;j<=int(3.18f*hz);j++){
    float t=(last-j)/float(hz);
    auto a=act(t,id);
    float speed=.5f*(a.speed+b.speed);
    float slip=fabsf(sinf(a.yaw));
    float gain=smooth(3.11f,.19f,s.time-t)*smooth(.21f,4.72f,speed);
    float pressure=gain*(.761f+.194f*a.brake+.049f*slip);
    if(pressure>.005f&&a.station>base-4.f){
     for(int side:{-1,1})for(int axle:{-1,1}){
      float radius=(axle==1?.108f:.121f)+.008f*id-.022f*slip;
      float shard=.813f+.327f*water::noise(a.x+.75f*side,a.station*1.41f+axle,3723);
      strip(foot(a,side,axle),foot(b,side,axle),pressure*shard,radius);
     }
    }
    b=a;
   }
  }
 }
 V treatment(const Hit& h,V color)const{
  if(!H||h.pixel>.074f)return color;
  float u=(h.x+4.5f)*step-.5f,v=(h.station-base)*step-.5f;
  if(u<0||u>=W-1||v<0||v>=H-1)return color;
  int x=int(u),y=int(v);auto p=&w[y*W+x];
  float a=u-x,b=v-y;
  if(p->drained+p->bank+p[1].drained+p[W].drained+p[W+1].drained<.001f)return color;
  auto lerp=[&](float Cell::*f){
   return mix(mix(p[0].*f,p[1].*f,a),mix(p[W].*f,p[W+1].*f,a),b);
  };
  float dry=lerp(&Cell::drained),bank=lerp(&Cell::bank)*(1-dry);
  float rim=smooth(.073f,.131f,fabsf(h.x))*smooth(3.97f,3.61f,fabsf(h.x));
  float amount=(.29f+.71f*rim)*smooth(.074f,.029f,h.pixel);
  float polish=.68f+.63f*water::noise(h.x*91,h.station*27,3513);
  float head=std::max({color.x,color.y,color.z});
  float out=1-amount*(.346f+.14f*head/(head+.126f))*dry*polish;
  V light=h.spec/(.77f+std::max({h.spec.x,h.spec.y,h.spec.z}));
  return color*(out+.348f*bank*polish*amount)+(V(.008f,.013f,.018f)+light*.13f)*(amount*bank*polish);
 }
};
inline Scuff scuff;
}
