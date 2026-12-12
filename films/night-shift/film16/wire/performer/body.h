#pragma once
#include "anatomy.h"
namespace wire::artist {
inline constexpr double thigh=.435,shank=.411,upper=.294,forearm=.249;
inline constexpr double reach=thigh+shank;
struct Cane {
 static constexpr double half=4.2672,hold=.301;
 V mid;
 Basis axis;
 double droop=.213,difference=0,ripple=0;
 V at(double x)const{
   // A steel cantilever on each side of the grip. This is the normalized
   // deflection of an end-free beam with its own distributed weight.
   double q=std::max(0.,(std::abs(x)-hold)/(half-hold));
   double bend=q*q*(2.+q*(q/3.-4./3.));
   double sag=(droop+sn(x)*difference)*bend;
   double correction=sn(x)*1.24*sag*sag/(2.*(half-hold)*std::max(.0001,q));
   return mid+axis.r*(x-correction)-axis.u*sag+axis.d*(ripple*bend);
 }
 V tangent(double x)const{return norm(at(x+.001)-at(x-.001));}
};
struct Actor {
 const Frame& f;
 const double t;
 Beat clock;
 Foot foot[2];
 V hips,hip[2],knee[2],shoulder[2],elbow[2],wrist[2],grip[2],upperChest;
 V lumbar,sternum,throat,ear,look,recoil{};
 Basis pelvis,torso,skull;
 double breath,wind=0,stoop=0,reachArm[2]={},reachLeg[2]={};
 double legPhase[2]={},kneeHeight=0;
 Cane pole;
 enum class Pass {figure,contacts};
 Actor(const Frame& frame,Pass pass=Pass::figure):f(frame),t(frame.t),clock(t){
    foot[0].fit(f,clock,0);foot[1].fit(f,clock,1);
    breath=.365*sin(t*2.114+.52)+.23*sin(t*1.53-.514)+.154*cos(t*3.877)
         +.753*beat(1.18,.308,t)+push(2.85,3.63,4.884,5.65,t)
         +.62*beat(51.16,.563,t)+.625*beat(61.497,.576,t)-.719*beat(68.984,.94,t)
         +.639*beat(71.786,.515,t)-.621*beat(74.354,.609,t)+.675*beat(80.226,.378,t)
         - .289*beat(112.121,.244,t)+.871*beat(115.102,.626,t)-.618*beat(119.909,.541,t);
    wind=.207+.149*drift(t*1.337)+.14*drift(t*.339)+.232*beat(17.746,.656,t)
       +.355*beat(33.276,1.671,t)+.521*beat(52.978,.793,t)+.273*beat(69.115,.736,t)
       +.614*beat(81.671,.5,t)+.452*beat(101.44,.75,t)+.213*beat(119.668,.857,t);
    support();
    if(pass==Pass::contacts)return;
    gather();upperBody();apparatus();
 }
 V balanceResponse(V now,double mean)const{
   // The rope shivers faster than his shoulders. Estimate that displacement
   // under him over the last few moments of support. Look back only in
   // time, at fixed stations. That leaves deliberate travel untouched.
   // A short, causal approximation to the impulse response of a damped joint.
   static constexpr double delay[]={.012,.025,.041,.058,.079,.104,.14};
   static constexpr double portion[]={.142,.198,.194,.167,.111,.069,.031};
   V lag{};
   for(int k=0;k<7;++k){
      double sample=t-delay[k];
      Load load=Beat(sample).load();
      V ac=cable(now.x+.077,sample,load),bc=cable(now.x-.077,sample,load);
      lag.y+=((ac.y+bc.y)*.5-mean)*portion[k];
      lag.z+=(cable(now.x,sample,load).z-now.z)*portion[k];
   }
   return lag;
 }
 void gather(){
   // His support changes much more quickly than his gaze. In the fast,
   // ascending passage he can read the coming step and bend into it slightly.
   // Estimate the broad line across a sixth of a second to either side.
   double strength=push(82.524,89.38,108.442,111.673,t);
   if(strength==0.)return;
   double height=hips.y+recoil.y;
   double ease=0.;
   for(double d:{-1.,1.})for(int i=0;i<3;++i){
      constexpr double lead[]={.045,.096,.142},w[]={.188,.127,.063};
      double when=t+d*lead[i];
      Frame sample{when,f.w,f.h,f.cam,f.sun,Beat(when).load()};
      Actor contact(sample,Pass::contacts);
      ease+=(contact.hips.y+contact.recoil.y-height)*w[i];
   }
   double desired=height+ease*strength;
   // Most is in the knees. A last few millimetres can be found in
   // straightening the back as the heel comes up under the shoulder.
   support(ease*strength*.741);
   recoil.y+=clamp(desired-(hips.y+recoil.y),-.0085,.011);
 }
 void support(double anticipation=0.){
   auto& q=clock;
   V forward=fore(q.yaw);
   double shift=dot(foot[right].ankle-foot[left].ankle,forward);
   double hingeYaw=shift*.261+.031*q.stride-.112*q.kneel;
   double tilt=-.031*q.stance-.011*q.osc-.018*q.kneel;
   pelvis=Basis{}.yaw(q.yaw+hingeYaw).roll(tilt);
   V c=cable(q.cx,f),ac=cable(q.cx+.077,f),bc=cable(q.cx-.077,f);
   double h=(ac.y+bc.y)*.5;
   hips={q.cx,h,c.z+q.cz+.017*drift(.53+t*1.143)+.012*wind-.008*q.stance};
   double lean=push(51.186,53.51,54.427,55.94,t);
   hips+=forward*(-.024+.01*lean-.017*beat(115.467,.331,t));
   double floor=h+.871+.031*q.strideRise-.044*q.plie-.012*lean-.01*beat(4.107,.27,t);
   // On the ascending wire the knee stays soft even as the other foot
   // sweeps past. The head should appear to travel almost on a rail.
   floor-=push(84.18,91.12,103.41,110.64,t)*(.010+.008*q.strideRise);
   floor+=anticipation;
   hips.y=floor;
   hip[0]=-pelvis.r*.083;
   hip[1]=pelvis.r*.083;
   V desired{};
   if(q.kneel>0.){
    // Find the intersection of the knee arc with the moving line. At
    // rest it is just the wool and the flesh over the knee that touch it.
    auto a=foot[left].ankle;
    double x=a.x+.373;
    for(int i=0;i<4;i++){
      desired=cable(x,f)+Y*(cableRadius+.0624);
      x=a.x+sqrt(std::max(.003,shank*shank-sq(desired.y-a.y)-sq(desired.z-a.z)));
    }
    hips.x=mix(hips.x,desired.x+.074-hip[left].x,q.knee);
    hips.z=mix(hips.z,desired.z+.011-.009*q.pitch,q.knee);
    double y=desired.y-hip[left].y+
       sqrt(std::max(0.,thigh*thigh-sq(hips.x+hip[left].x-desired.x)-sq(hips.z+hip[left].z-desired.z)));
    hips.y=mix(floor,y,q.kneel);
   }
   V response=balanceResponse(c,h);
   V fixed=hips;
   hips+=response*(.684*(1.-q.knee));
   // The rear leg limits the available height before every footfall.
   // Ease into the limit to keep the neck a calm line among the waves.
   for(int i=0;i<2;i++){
     auto a=foot[i].ankle;
     auto limit=[&](V p){
        double hLimit=a.y-hip[i].y+sqrt(std::max(.01,sq(reach-.00394)
                      -sq(a.x-p.x-hip[i].x)-sq(a.z-p.z-hip[i].z)));
        return blendLow(p.y,hLimit,.047);
     };
     hips.y=limit(hips);fixed.y=limit(fixed);
   }
   // A straight leg, or his one knee on the wire, passes a little more of
   // that impact to the spine. The remaining give comes from the chest.
   recoil=response*.947-(hips-fixed);

   for(int i=0;i<2;i++){
      int s=i==right?1:-1;
      hip[i]+=hips;
      auto a=foot[i].ankle;
      reachLeg[i]=len(a-hip[i]);
      V towards=norm(forward*.795+fore(foot[i].phase.yaw)*.205);
      double flare=.145+.294*sat(foot[i].phase.air/.061)+.14*q.plie;
      V bendToward=towards+rightOf(q.yaw)*(s*flare);
      if(i==left&&q.knee>0.)bendToward=mix(bendToward,norm(desired-hip[i]),q.knee);
      knee[i]=hinge(hip[i],a,thigh,shank,bendToward);
      legPhase[i]=acos(clamp(dot(norm(hip[i]-knee[i]),norm(knee[i]-a)),-1.,1.));
   }
   kneeHeight=knee[left].y-cable(knee[left].x,f).y-cableRadius;
 }
 void upperBody(){
   auto&q=clock;
   // The eyes lead, then the shoulders turn just a little. Only the
   // hips are entirely committed to the line.
   double glance=push(53.618,55.48,66.373,68.41,t)+.787*push(69.977,71.6,74.07,76.614,t);
   double meeting=push(77.283,79.443,81.528,83.241,t);
   double lookUp=glance+meeting;
   double flyBy=push(79.927,80.769,81.204,82.414,t);
   double fix=push(106.689,110.848,114.172,115.842,t);
   double through=push(115.017,116.527,118.608,120.531,t);
   double settle=weight(118.83,120.46,t)-weight(122.354,124.551,t);
   double flying=push(121.994,125.687,133.84,145.17,t);
   double inhale=push(60.675,61.76,62.178,63.592,t);
   double bow=q.pitch, dip=q.kneel;
   double load=clamp(.044*q.lilt-.017*q.stride,-.105,.105);
   double sk=q.yaw;
   double nearness=push(52.394,53.697,55.448,56.932,t);
   double curve=.032*q.stride-.017*drift(t*.67);
   double turnAhead=.198*through-.106*settle;
   double waist=sk+load*.769+.036*shiftTwist()+turnAhead*.553;
   double shoulderYaw=sk+.029*q.lilt+.022*q.osc-.051*shiftTwist()+turnAhead+
                   .139*glance-.222*meeting-.128*flyBy+.06*fix+.077*wind;
   double flex=.051+.024*q.strideRise+.038*nearness+.098*dip+.36*bow
              +.053*fix-.041*through-.084*flying-.076*lookUp-.027*inhale;
   double unbalance=.036*q.stance+.034*drift(t*.886)-.059*wind+.023*q.stride+.021*meeting;
   auto lower=Basis{}.yaw(waist).pitch(-.54*flex).roll(unbalance*.532);
   torso=Basis{}.yaw(shoulderYaw).pitch(-flex).roll(unbalance+curve);
   lumbar=hips+lower.u*.167+recoil*.244;
   sternum=lumbar+bisect(lower.u,torso.u)*(.184+.002*breath)+recoil*.321;
   upperChest=sternum+torso.u*(.154+.003*breath)+recoil*.326;
   for(int i=0;i<2;i++){
     double s=i?1.:-1.;
     this->shoulder[i]=upperChest+torso.at(.012,-.018+.003*breath,s*.174);
   }
   throat=upperChest+torso.at(.014,.044+.0014*breath,0);
   double watch=q.yaw+.076*fix+.57*through-.04*q.lilt-.039*settle+.031*wind;
   double nod=-.162+.066*weight(6.4,15.67,t)-.051*beat(52.552,.453,t)+.036*fix
              -.349*bow-.077*dip+.028*flying+.009*drift(2.31*t);
   if(lookUp>.000001){
       // Delayed focus in the approach. The second, close pass tempts
       // him to turn as far as the neck allows before letting it go.
       V point=birdAt(t-.127);
       V diff=norm(point-(throat+Y*.079));
       double direction=atan2(-diff.z,diff.x);
       double az=-blendLow(-blendLow(direction,1.295,.112),1.366,.138);
       double elev=asin(clamp(diff.y,-.75,.774));
       watch=mix(watch,az*.815+.071-.173*flyBy,lookUp);
       nod=mix(nod,elev*.821-.049+.0231*flyBy,lookUp);
   }
   double roll=-.036*q.stance-.018*wind+.087*beat(55.626,.933,t)+.13*fix-.087*through-.039*meeting;
   skull=Basis{}.yaw(watch).pitch(nod).roll(roll);
   ear=throat+bisect(skull.u,torso.u)*.099+torso.d*.019+recoil*.109;
   look=ear+skull.at(.091,.017,.028);
   stoop=flex;
 }
 double shiftTwist()const{return dot(foot[1].ankle-foot[0].ankle,fore(clock.yaw));}
 void apparatus(){
   auto&q=clock;
   double bow=q.pitch;
   // Moving flex is restrained by the inertia of the 45-pound pole. The
   // wrists lead its rolling correction, the two ends arrive a beat late.
   double departure=push(115.197,117.444,118.993,120.812,t);
   double point=sin(q.yaw);
   double deflect=.058*beat(52.772,.487,t)-.043*beat(53.624,.474,t)+.037*beat(68.27,.639,t)
     -.059*beat(81.468,.558,t)+.042*beat(82.087,.417,t)-.048*beat(102.781,.591,t);
   double rocking=.0176*sin(t*2.608-.533)+.0113*cos(t*4.32+.511)+.0057*drift(t*2.08)
                 -.018*q.osc+.005*q.lilt+.014*wind+deflect;
   double tilt=mix(rocking,.192-.009*cos(t*3.79),departure)+.017*point-.0314*q.kneel;
   double response=.126*push(115.646,116.77,117.57,118.719,t)
                    -.115*push(118.079,119.138,119.784,120.664,t);
   double yaw=q.yaw+.031*drift(t*.699)-.017*q.osc+.051*wind+response;
   pole.axis=Basis{}.yaw(yaw).roll(-tilt);
   double hands=.117+.011*breath+.008*drift(2.286*t)+.011*q.strideRise
                +.048*bow+.041*q.kneel-.056*beat(112.8,.913,t)+.019*departure;
   pole.mid=hips+recoil*.918+torso.d*.005+fore(yaw)*(.319+.017*q.kneel+.19*bow+
      .016*sin(t*2.07)+.017*wind)+Y*hands+rightOf(yaw)*(.014*drift(t*1.174)-.017*wind);
   pole.droop=.191+.015*sin(3.387*t+.279)+.007*drift(2.283*t)+.022*bow;
   pole.difference=.014*sin(t*5.73+.54)+.004*q.lilt+.017*wind+.017*deflect;
   pole.ripple=.026*wind+.013*drift(1.537*t);
   for(int i=0;i<2;i++){
      int s=i?1:-1;
      grip[i]=pole.at(s*Cane::hold);
      wrist[i]=grip[i]+pole.axis.at(-.083,.011+.004*breath,.008*s);
      reachArm[i]=len(wrist[i]-shoulder[i]);
      V fold=norm(-torso.d*.84-torso.u*.854+torso.r*(s*(.163+.049*q.kneel)));
      elbow[i]=hinge(shoulder[i],wrist[i],upper,forearm,fold);
   }
 }
};
}
