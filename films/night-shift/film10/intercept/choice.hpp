#pragma once
#include "../pass/pass.hpp"
// The pass unit's geography is kept in its original station space. A second
// clock controls only the cars, their sprung mass and the three insert lenses.
namespace choice {
inline constexpr float signal=52.096f,redStop=56.95f,whiteStop=57.43f,
                       alarm=53.102f,back=62.225f,backStop=66.49f,
                       forward=69.87f,gate=73.40f;
inline constexpr float whiteLine=1.647f,doorX=1.44f,doorZ=1.19f,doorAngle=1.338f,
                       whiteZ=-2.081f,retreat=9.36f,parkX=-2.119f,parkZ=-.62f;
inline float fast(float t,float a,float b,float c,float d){
 return smooth(a,b,t)*smooth(d,c,t);
}
inline float fall(float u){u=sat(u);return u*u*(3-2*u);}
inline float velvet(float u){u=sat(u);return u*u*u*(10+u*(6*u-15));}
inline float motion(float t,float t0,float t1,float p0,float v0,float p1,float v1,float weight=0){
 // A cubic in physical time fixes both positions and both velocities.
 // The skew term redistributes pedal effort without changing any endpoint.
 float T=t1-t0,u=sat((t-t0)/T),v=1-u;
 return mix(p0,p1,fall(u))+T*u*v*(v*v0-u*v1)+weight*sq(T*u*v)*(2*u-1);
}
inline float station(float t,int id){
 if(id){
  static const float coast=51.415f,p0=route::red(coast),v0=(route::red(coast+.04f)-route::red(coast-.04f))/.08f;
  if(t<=coast)return route::red(t);
  constexpr float jerk=-.41f;
  auto lift=[&](float a){return p0+a*(v0+.5f*jerk*a);};
  if(t<=signal)return lift(t-coast);
  return motion(t,signal,redStop,lift(signal-coast),v0+jerk*(signal-coast),doorZ,0,.463f);
 }
 if(t<=52.67f)return route::white(t);
 static const float at=route::white(52.67f);
 auto runway=[&](float a){return at+a*(31.6f-.41f*a);};
 if(t<alarm)return runway(t-52.67f);
 return motion(t,alarm,whiteStop,runway(alarm-52.67f),31.6f-.82f*(alarm-52.67f),whiteZ,0,-.485f);
}
inline float lane(float t,int id){
 if(t<=50)return route::lane(t,id);
 if(id){
  if(t<51.67f)return route::lane(t,id);
  // Unwind the overtaking line and let the follower out of the spray.
  if(t<53.48f)return motion(t,51.67f,53.48f,route::lane(51.67f,1),-.146f,-1.385f,0);
  // One sustained crossing. Its last half metre goes into the spin.
  return motion(t,53.48f,56.95f,-1.385f,0,doorX,0,-.19f);
 }
 if(t<51.42f)return motion(t,50,51.42f,route::lane(50,0),.366f,1.159f,0);
 if(t<52.05f)return mix(1.159f,1.035f,fall((t-51.42f)/.63f));
 if(t<53.58f)return mix(1.035f,1.798f,smooth(52.05f,53.58f,t));
 if(t<54.86f)return mix(1.798f,1.598f,smooth(53.58f,54.86f,t));
 return mix(1.598f,whiteLine,smooth(54.86f,56.92f,t));
}
inline float blink(float t){
 return std::max(fast(t,58.605f,58.686f,58.924f,59.04f),fast(t,59.366f,59.445f,59.68f,59.803f));
}
inline float reverseLamp(float t){return fast(t,62.041f,62.14f,66.65f,66.722f);}
inline float spring(float j,float phase=0){
 return j<0||j>1.21f?0:expf(-j*5.6f)*sinf(19.4f*j+phase);
}
struct Park {
 float x=whiteLine,z=whiteZ,yaw=0,steer=0,spin=0;
};
inline Park backing(float u){
 // Integrate the rear axle, then swing the nose about it. Heading is the
 // tangent to the actual path and steering comes from its signed curvature.
 Park p;
 constexpr float d=whiteLine-parkX;
 float a=TAU*u;
 float t=u-sinf(a)/TAU,dx=d*(1-cosf(a));
 p.yaw=atan2f(dx,retreat);
 p.x=whiteLine-d*t+1.2f*sinf(p.yaw);
 p.z=whiteZ-retreat*u+1.2f*(cosf(p.yaw)-1);
 float L=sqrtf(dx*dx+retreat*retreat);
 p.steer=atanf(-2.4f*d*TAU*sinf(a)*retreat/(L*L*L));
 // Arc length from the trapezoidal Fourier approximation at this radius.
 float d1=sq(d/retreat),o=1.5f*u-2*sinf(a)/TAU+.25f*sinf(2*a)/TAU;
 p.spin=-(u+d1*.5f*o*(1.f-.63f*d1))*retreat/.305f;
 return p;
}
inline Park manoeuvre(float t){
 if(t<forward)return backing(fall((t-back)/(backStop-back)));
 Park p=backing(1);
 const float q=fall((t-forward)/(gate-forward)),dist=parkZ-whiteZ+retreat;
 // White creeps toward the vacant lane then draws the nose across its mouth.
 float ft=sat((q-.33f)/.67f),dx=-.583f*ft*ft;
 float vel=-1.166f*ft/(.67f*dist);
 p.yaw=atanf(vel);
 p.z+=q*dist+1.2f*(cosf(p.yaw)-1);
 p.x+=dx+1.2f*sinf(p.yaw);
 p.steer=-.063f*smooth(.20f,.47f,q)-.092f*smooth(.91f,1,q);
 p.spin+=q*dist/.305f;
 return p;
}
inline Car drive(float t,int id){
 if(t<50)return ::drive(t,id);
 Car c=::drive(t,id);
 float stop=id?redStop:whiteStop;
 c.x=lane(t,id);c.station=station(t,id);
 Road a=road(c.station);
 float step=.026f;
 float dz=station(t+step,id)-station(t-step,id);
 float dx=lane(t+step,id)-lane(t-step,id);
 float velocity=t>=stop?0.f:sqrtf(dx*dx+dz*dz)/(.052f);
 float yaw=atan2f(dx,std::max(.033f,dz*(1-c.x*a.curve)));
 float laneAccel=(lane(t+.092f,id)+lane(t-.092f,id)-2*c.x)/sq(.092f);
 // Once Red has lost lateral grip, its trajectory no longer defines
 // steering lock. Carry the countersteer through the last loaded metre.
 float traction=id?1.f-smooth(54.62f,56.11f,t):1.f;
 c.steer=2.42f*a.curve+2.42f*laneAccel*traction/(velocity*velocity+9);
 if(id){
  float turn=smooth(53.57f,56.82f,t);
  static constexpr route::Key attitude[]={{53.40f,0},{53.87f,.043f},{54.49f,.202f},{55.21f,.553f},{55.875f,1.009f},{56.445f,1.329f},{56.79f,1.365f},{57.12f,doorAngle}};
  yaw=route::motion(t,attitude)+yaw*(1-turn);
  c.steer+=.110f*fast(t,53.325f,53.795f,53.927f,54.48f)
            -.391f*smooth(53.94f,55.31f,t)+.141f*smooth(56.21f,57.08f,t);
 }else{
  yaw-=.018f*fast(t,53.788f,54.14f,54.33f,54.84f);
  c.steer+=.073f*fast(t,54.54f,54.69f,54.82f,55.17f)-.067f*fast(t,54.019f,54.21f,54.29f,54.73f);
 }
 c.brake=id?fast(t,signal,signal+.051f,57.865f,58.25f):fast(t,alarm,alarm+.104f,62.069f,62.252f);
 c.pitch=(id?-.0305f:-.0372f)*smooth((id?signal:alarm)-.009f,(id?signal:alarm)+.27f,t);
 c.roll=std::clamp((laneAccel+a.curve*velocity*velocity)*.0045f,-.038f,.038f);
 if(id){
  c.pitch*=1-(1-.011f/.0305f)*smooth(54.08f,56.74f,t);
  c.roll*=1-smooth(55.08f,56.70f,t);
  c.roll+=.036f*smooth(54.194f,55.38f,t);
 }
 float j=t-stop;
 if(j>0){
  // Free rebound begins at precisely the last compression, at rest.
  float rebound=spring(j,PI/2)+(5.6f/19.4f)*spring(j);
  c.pitch=-(id?.011f:.0372f)*rebound;
  c.roll=(id?.036f:0.f)*rebound;
 }
 float wash=smooth(0,12,velocity);
 c.pitch+=.0013f*sinf(31.3f*t+id)*wash;
 c.roll+=.0015f*sinf(24*t+id)*wash;
 c.speed=velocity;
 c.spin=c.station/(id?.315f:.305f);
 if(id&&t>54.37f){
  // A locking rear pair loses angular speed progressively as the tail goes out.
  static const float pivot=station(54.37f,1);
  float u=sat((c.station-pivot)/(doorZ-pivot));
  c.spin=(pivot+(doorZ-pivot)*(u-.457f*u*u))/.315f;
 }
 if(!id&&t>=back){
  auto q=manoeuvre(t),u=manoeuvre(t-step),v=manoeuvre(t+step);
  c.station=q.z;c.x=q.x;yaw=q.yaw;c.steer=q.steer;c.spin=whiteZ/.305f+q.spin;
  c.speed=sqrtf(sq(v.x-u.x)+sq(v.z-u.z))/(2*step);
  a=road(c.station);
  c.brake=std::max(fast(t,65.208f,65.39f,69.43f,69.79f),fast(t,72.211f,72.36f,73.97f,74.22f));
  c.roll=-.009f*sinf(2*PI*smooth(back,backStop,t))-.0048f*fast(t,71.39f,72.21f,73.18f,73.55f);
  c.pitch=-.009f*fast(t,back,back+.34f,63.08f,64.21f)+.009f*fast(t,65.19f,65.72f,66.405f,66.7f)
          +.016f*fast(t,forward,forward+.31f,70.84f,71.88f)-.021f*fast(t,72.08f,72.68f,73.37f,73.53f)
          +.0095f*spring(t-backStop)+.014f*spring(t-gate);
  // Two brief transfers onto the rear springs as White catches the throttle.
  c.pitch+=.0058f*fast(t,70.59f,70.79f,70.85f,71.106f)
          +.0084f*fast(t,71.728f,71.945f,71.995f,72.20f);
 }
 c.yaw=yaw;c.f=a.f*cosf(yaw)+a.r*sinf(yaw);c.r=a.r*cosf(yaw)-a.f*sinf(yaw);c.u=a.u;c.p=a.point(c.x);
 return c;
}
}
inline Car act(float t,int id){return choice::drive(t,id);}
