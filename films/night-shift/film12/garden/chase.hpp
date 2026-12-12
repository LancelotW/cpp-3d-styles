#pragma once
#include "pigment.hpp"
namespace album {
struct Key{double t,q,v=0;};
inline double hermite(double t,Key a,Key b){
    double L=b.t-a.t,u=sat((t-a.t)/L),v=1-u;
    return a.q*v*v*(1+2*u)+b.q*u*u*(1+2*v)+L*(a.v*u*v*v-b.v*u*u*v);
}
inline double cue(double t,std::initializer_list<Key> keys){
   const Key* a=keys.begin();
   if(t<=a->t)return a->q;
   for(auto i=a+1;i<keys.end();i++){if(t<=i->t)return hermite(t,*a,*i);a=i;}
   return a->q;
}
constexpr double gait=956.25,unit=100,rball=11.75,fx=2115;
constexpr double stairS=2640,stairLen=1700,stairTop=stairS+stairLen;
constexpr double stair2S=4800,stair2Len=1510,roofS=stair2S+stair2Len;
constexpr double slope1=.523,slope2=.818;
constexpr int nStep1=51,nStep2=66;
const P land1={stairS+stairLen*cos(slope1),-stairLen*sin(slope1)};
const P head2={land1.x+stair2S-stairTop,land1.y};
const P crest={head2.x+stair2Len*cos(slope2),head2.y-stair2Len*sin(slope2)};
constexpr double endRoof=7975,cloud1=8222,last1=9000,cloud2=9215,last2=9770,cloud3=9987;
constexpr double h1=-6,h2=-81,h3=-34;
const double bounceA=(187.5+sqrt(sq(187.5)+4*(920./2.88)*(228./2.88-rball)))/(2*920./2.88);
const double bounceZ=16+(187.5-sqrt(sq(187.5)+4*(920./2.88)*(228./2.88-rball)))/(2*920./2.88);
inline double track(double t){
   if(t<=.45)return t*gait;
   if(t>=15.58)return 11900+(t-16)*gait;
   return cue(t,{{.45,.45*gait,gait},{1.5,1300,732},{2.50,1880,454},{3.10,2200,666},{3.75,2690,794},{5.90,4298,726},
         {6.62,4806,609},{8.9,6231,733},{10.20,7345,855},{11.22,8150,751},{12.32,8880,684},{13.70,9846,731},
         {14.8,10780,826},{15.58,11900-.42*gait,gait}});
}
inline double timeAt(double s){
   double a=0,b=16;for(int j=0;j<24;j++){double t=(a+b)*.5;if(track(t)<s)a=t;else b=t;}return .5*(a+b);
}
inline double terrace(double s){
    if(s<.5*(cloud1+endRoof))return 0;
    if(s<.5*(last1+cloud2))return h1;
    if(s<.5*(last2+cloud3))return h2;
    return h3;
}
inline P course(double s){
    if(s<stairS)return {s,0};
    if(s<stairTop)return P{stairS,0}+vec(-slope1)*(s-stairS);
    if(s<stair2S)return land1+P{s-stairTop,0};
    if(s<roofS)return head2+vec(-slope2)*(s-stair2S);
    return crest+P{s-roofS,terrace(s)};
}
inline P softCourse(double s){
   double k=77;
   P p=course(s);
   if(s>roofS+180){
      p.y=crest.y+h1*step(7810,8350,s)+(h2-h1)*step(8840,9350,s)+(h3-h2)*step(9630,10140,s);
      return p;
   }
   for(double a:{stairS,stairTop,stair2S,roofS}){
      if(abs(s-a)<k){
         double t=(s-a+k)/(2*k);
         P c=course(a);
         return mix(mix(course(a-k),c,t),mix(c,course(a+k),t),t);
      }
   }
   return p;
}
struct Grade{P foot;double x,y;int n;};
const Grade flights[2]={{{stairS,0},(land1.x-stairS)/nStep1,land1.y/nStep1,nStep1},
                        {head2,(crest.x-head2.x)/nStep2,(crest.y-head2.y)/nStep2,nStep2}};
inline double floorY(double x){
  if(x<stairS)return 0;
  if(x>crest.x)return crest.y+terrace(roofS+x-crest.x);
  for(auto f:flights){
     if(x<f.foot.x)return f.foot.y;
     if(x<=f.foot.x+f.x*f.n)return f.foot.y+round((x-f.foot.x)/f.x)*f.y;
  }
  return crest.y;
}
// The top of an actual tread or a stone. The garden has open water and
// the high road has gaps, so not every x on the course can carry a shadow.
struct Support{
    double x,y,lo=-1.e5,hi=1.e5;
    bool valid=true;
};
struct PoolStone {P centre;double scale;int seed;};
constexpr PoolStone stones[]={
    {{1899,0},1.23,761},{{1945,.6},.76,52},{{2320,.61},.91,84},{{2361,0},1.12,42}
};
inline Support underfoot(P a,bool sphere=false){
   double x=a.x;
   Support q={x,floorY(x)};
   if(x>fx-263.&&x<fx+263.){
        for(auto s:stones)if(abs(x-s.centre.x)<s.scale*22.3){
            q.lo=s.centre.x-s.scale*22.3;q.hi=s.centre.x+s.scale*22.3;
            return q;
        }
        q.valid=false;
   }
   for(auto f:flights){
        if(x<f.foot.x||x>f.foot.x+f.n*f.x)continue;
        int i=int(round((x-f.foot.x)/f.x));
        auto stepAt=[&](int k){
            q.lo=k>0?f.foot.x+f.x*(k-.5):-1.e5;
            q.hi=k<f.n?f.foot.x+f.x*(k+.5):1.e5;
            q.y=f.foot.y+k*f.y;
        };
        stepAt(i);
        // On the steeper flight the ball kisses the next nosing just
        // before its centre has passed over the riser.
        if(sphere&&i<f.n&&q.hi-x<rball&&
           sq(q.hi-x)+sq(q.y+f.y-a.y)<sq(q.y-a.y)){
            q.x=q.hi;stepAt(i+1);
        }
        return q;
   }
   if(x>=crest.x){
       double s=roofS+x-crest.x;
       struct Bank{double a,b;};
       for(Bank k: {Bank{roofS,endRoof},Bank{cloud1,last1},Bank{cloud2,last2},Bank{cloud3,16000}}){
           if(s>=k.a&&s<=k.b){
              q.lo=crest.x+k.a-roofS;q.hi=crest.x+k.b-roofS;
              return q;
           }
       }
       q.valid=false;
   }
   return q;
}
inline P tread(P p){
   for(auto f:flights){
      if(p.x<f.foot.x-.5*f.x||p.x>f.foot.x+f.x*f.n+.5*f.x)continue;
      int i=int(round((p.x-f.foot.x)/f.x));
      double x=f.foot.x+i*f.x;
      double l=x-.5*f.x+.45,r=x+.5*f.x-12.36;
      if(i==f.n)r=x+.5*f.x;
      return {std::clamp(p.x,l,r),f.foot.y+f.y*i};
   }
   return {p.x,floorY(p.x)};
}
struct Leap{double a,b,lo,hi,h,throwUp,fall;};
const Leap leaps[]={{1960,2450,0,0,107,.36,.29},{7937,8536,0,h1,152,.421,.344},
                    {8840,9386,h1,h2,106,.41,.30},{9630,10236,h2,h3,116,.336,.406}};
inline double ballAdvance(double t){
    if(t<.36)return (508.+245.*t)/2.88;
    if(t>15.62)return (508.+245.*(t-16))/2.88;
    return cue(t,{{.36,(508.+245.*.36)/2.88,245./2.88},{1.34,245,11},{2.13,276,0},{2.5,235,-165},{2.81,146,-206},{3.12,153,239},
       {3.96,287,32},{4.87,318,-10},{5.89,243,-74},{6.62,202,19},{7.59,252,33},{8.93,330,-2},{10.15,241,-56},
       {11.19,255,39},{12.09,268,-20},{13.5,216,11},{14.49,239,-9},{15.62,(508.-245.*.38)/2.88,245./2.88}});
}
inline double runningX(double t){return course(track(t)+ballAdvance(t)).x;}
struct Hop{double t,height;};
const Hop hops[]={
    {bounceA,76},{40/24.,66},{2.50,358},{96/24.,91},{110/24.,79},{122/24.,74},{135/24.,90},{149/24.,88},
    {162/24.,72},{174/24.,70},{185/24.,92},{200/24.,135},{219/24.,82},{235/24.,108},{253/24.,179},
    {276/24.,137},{301/24.,147},{328/24.,121},{348/24.,91},{364/24.,77},{bounceZ,0}
};
inline double ballX(double t){
    double x=runningX(t);
    if(t>3.75&&t<8.65){
       for(auto h:hops)if(abs(t-h.t)<.207){
           double p=runningX(h.t);
           for(auto f:flights){
              if(p<f.foot.x||p>f.foot.x+f.x*f.n)continue;
              double i=round((p-f.foot.x)/f.x);
              double front=f.foot.x+(i-.5)*f.x;
              double goal=front+(f.n==nStep1?6.7:-1.67);
              x+=(goal-p)*step(.207,.0,abs(t-h.t));
           }
       }
    }
    return x;
}
inline double support(double x){
   for(auto f:flights){
      if(x<f.foot.x||x>f.foot.x+f.x*f.n)continue;
      int i=int(round((x-f.foot.x)/f.x));
      double floor=f.foot.y+i*f.y-rball;
      double dx=max(0.,f.foot.x+(i+.5)*f.x-x);
      if(dx<rball&&i<f.n)floor=min(floor,f.foot.y+(i+1)*f.y-sqrt(rball*rball-dx*dx));
      return floor;
   }
   return floorY(x)-rball;
}
inline P marble(double t){
    double x=ballX(t);
    if(t<=bounceA||t>=bounceZ){
       double dt=t<=bounceA?t:t-16;
       return {x,floorY(x)-(228+540*dt-920*dt*dt)/2.88};
    }
    auto contact=[&](double q){if(q==2.5)return -75.;return support(ballX(q));};
    for(int i=0;i+1<int(std::size(hops));i++){
       auto a=hops[i],b=hops[i+1];
       if(t>=a.t&&t<=b.t){double u=(t-a.t)/(b.t-a.t);
          return {x,mix(contact(a.t),contact(b.t),u)-4*a.height*u*(1-u)};
       }
    }
    return {x,-79};
}
struct View{
   int frame=0;
   double t,s,z,g,flight=0,progress=0,theta=0,height=0;
   P root,aim,ball,center,subject;
   dog::Pose pet;
   P film(P p)const{return subject+(p-center)*z;}
   P world(P p)const{return center+(p-subject)/z;}
   Brush camera(double along=1,double vertical=1,P offset={0,0},double zoom=1)const{
       double k=z*zoom;
       return filmPlane().beneath(subject+offset-P{center.x*along,center.y*vertical}*k,{k,0},{0,k});
   }
   double left()const{return center.x-subject.x/z;}
   double right()const{return center.x+(1920-subject.x)/z;}
   double top()const{return center.y-subject.y/z;}
   double bottom()const{return center.y+(1080-subject.y)/z;}
   void set(int f){
       frame=f;timeL=t=f/24.;s=track(t);center=softCourse(s);root=course(s);flight=0;height=0;progress=0;
       double x=cue(t,{{0,831},{.30,831},{1.52,709,-31},{2.27,685},{3.25,851,24},{4.83,747},{5.98,801,43},
            {6.88,814},{7.90,769},{8.95,710},{10.5,881},{11.75,780,-88},{12.48,710},{13.65,826,94},{14.4,881},{15.65,831},{16,831}});
       double y=cue(t,{{0,792},{.30,792},{1.45,683},{2.62,802},{3.55,690,-74},{4.85,620},{5.98,668,60},
            {6.72,742},{7.95,678,-59},{8.93,610},{10,638,44},{11.45,711},{12.59,693},{13.84,759},{14.67,708},{15.65,792},{16,792}});
       g=cue(t,{{0,288},{.30,288},{1.36,182,-36},{2.04,165,-22},{2.77,135,-50},
          {4.58,78,-3},{4.95,78,3},{5.95,124,77},{6.59,163},{7.37,135,-53},{8.80,80},
          {9.59,101,45},{10.77,139,10},{11.61,145,-6},{12.21,136},{13.55,170,41},{14.60,210,46},{15.65,288},{16,288}});
       z=g*.01;subject={x,y};ball=marble(t);aim=film(ball);
       P tilt=softCourse(s+16)-softCourse(s-96);
       theta=s>roofS+181.?0.:atan2(tilt.y,tilt.x);
       for(auto j:leaps)if(s>=j.a&&s<=j.b){
          progress=(s-j.a)/(j.b-j.a);
          double u=progress;
          flight=step(0,.18,u)*step(1,.79,u);
          height=j.h*4*u*(1-u);
          root.y=(j.a>7000?crest.y:0)+mix(j.lo,j.hi,u)-height;
          theta+=step(0,.222,u)*step(1,.764,u)*mix(-j.throwUp,j.fall,u);
       }
       auto c=dog::chase(34+t);c.g=g;
       c.phase=36+s/425.+(s>=2200?2:0)+(s>=8100?2:0)+(s>=9050?2:0)+(s>=9880?2:0);
       c.angle=theta;P p=film(root);c.x=p.x;c.y=p.y;
       double play=step(.32,.83,t)*step(15.67,15.12,t);
       if(play>0){
          double liftJet=step(2.27,2.72,t)*step(3.73,3.1,t);
          c.pitch=play*(.041*sin(9*t)-.21*liftJet+.027*sin(4.9*t));c.lift=play*(.055*liftJet+.009*sin(4.1*t));
          c.ears=play*(.26*sin(3.8*t)+.28*liftJet);
          c.gaze=play*std::clamp((aim.y-p.y+g)/max(1.,g),-.99,.88);
       }
       // Fold before the push. On the two high landings the far white
       // forefoot is the first to find the next cloud, exactly at phase .085.
       for(auto jump:leaps){
          double sink=step(jump.a-89.,jump.a-26.,s)*step(jump.a+52.,jump.a-26.,s);
          double catchup=step(jump.b-37.,jump.b+34.,s)*step(jump.b+124.,jump.b+34.,s);
          if(sink+catchup>0){
             c.move=dog::Move::Duck;c.u=.241*sink+.201*catchup;
             c.pitch-=.087*sink;
          }
       }
        // His forefeet catch the far side of the pool just before the rear
        // foot finds the last stepping stone. The gallop begins again on the
        // opposite lead to the leap, so give the wrists their own paths.
        double landing=step(77.,79.,f)*step(86.,84.,f);
        if(landing>0){
            double recoil=step(79.,82.,f)*step(85.,82.,f);
            c.move=dog::Move::Duck;c.u+=.52*recoil;
            c.pitch-=.067*recoil;c.lift+=.054*recoil;
        }
       if(t<=.30)c=dog::match(1,t);
       if(t>=15.65)c=dog::match(2,t-16);
       if(flight>0){
           auto air=c;air.move=dog::Move::Leap;air.u=progress;
           // The drawing already has a planted phase, but the whole figure
           // is now above the ground. Only grounded paws leave a contact mark.
           pet=dog::blend(c,air,flight);
           for(bool& contact:pet.planted)contact=false;
       }
       else{
           pet=dog::pose(c);
           if(s>stairS-180&&s<roofS+250){
             double seat[4];
             for(int i=0;i<4;i++){
                auto paw=pet.paw[i],local=c.local(paw);P a=world(paw);
                P goal=tread(course(s+100*local.x));
                seat[i]=step(.16,.001,-local.y);
                // The leading foot starts to reach uphill before the chest
                // has rotated into the flight, so lift its swing in advance.
                if(i<2)for(auto f:flights)seat[i]=max(seat[i],step(.51,.001,-local.y)*step(145.,64.,abs(a.x-f.foot.x)));
                P target=goal+P{0,100.*local.y-.24};
                target=mix(a,target,seat[i]);
                c.pad[i]=c.local(film(target))-local;
             }
             pet=dog::pose(c);
             for(int i=0;i<4;i++)pet.rig.leg[i].toe-=theta*seat[i];
           }
       }
       if(landing>0){
           auto rig=pet.rig;
           for(int i=0;i<4;i++)rig.leg[i].planted=pet.planted[i];
           for(int j=0;j<2;j++){
               auto& l=rig.leg[j];
               // Fixed points on the paving. The far wrist rolls away first.
               double x=j?cue(f,{{77,2330,16},{79,2375,24},{81,2418,13},{81.89,2425.4},{82.52,2425.4},{83,2432,32},{84,2493,79},{85,2573,55},{86,2619,33}}):
                          cue(f,{{77,2359,27},{79,2400,23},{81,2441,15},{82,2450.6},{83.1,2450.6},{84,2484,63},{85,2562,65},{86,2620,45}});
               double y=j?cue(f,{{77,-117,20},{79,-80,19},{81,-32,31},{81.89,-.2},{82.52,-.2},{83,-9,-30},{84,-45,-24},{85,-54},{86,-27,38}}):
                          cue(f,{{77,-137,20},{79,-87,24},{81,-40,31},{82,-.2},{83.1,-.2},{84,-28,-29},{85,-52},{86,-43,16}});
               double roll=j?cue(f,{{79,.23},{81,-.017},{82,0},{83,.81},{84,1.1},{85,.51}}):
                             cue(f,{{79,.11},{81,-.04},{82,0},{83.1,0},{84,1.23},{85,.63}});
               double wrist=j?cue(f,{{78,.77},{81,1.17},{82,1.64},{83,2.43},{84,2.28},{85,.98}}):
                             cue(f,{{78,.63},{81,.93},{82,1.22},{83,1.69},{84,2.53},{85,1.29}});
               P seat=pet.c.local(film({x,y}));
               l.paw=mix(l.paw,seat,landing);
               l.ankle=mix(l.ankle,seat-vec(wrist-pet.c.angle)*.185,landing);
               l.toe=mix(l.toe,roll-pet.c.angle,landing);
               l.planted=y>=-.21;l.weight=l.planted?.79:0.;
           }
           pet=dog::finishPose(pet.c,rig);
       }
   }
} cam;
}
