#pragma once
#include "milo/together.h"
// A common negative for all 24 camera positions in the lido. Metering,
// focus and framing use full-size metre equivalents. The three towel shots
// intentionally have exactly the same lens and different eyeline heights.
namespace stage {
struct Card {const char*name;float start,end;};
constexpr Card slate[]={
 {"programme",0,3},
 {"lido",3,7},
 {"swan",7,11},
 {"deep",11,13.25},
 {"rosso",13.25,17.75},
 {"pike",17.75,21.75},
 {"oro",21.75,26.25},
 {"last",26.25,28.25},
 {"climb",28.25,33.25},
 {"walk",33.25,37.25},
 {"toes",37.25,39.75},
 {"milo",39.75,43.75},
 {"ready",43.75,46.5},
 {"reverse",46.5,49.5},
 {"withdraw",51,54.25},
 {"arithmetic",54.25,58},
 {"run",58,61.5},
 {"rules",61.5,63.5},
 {"gait",63.5,66.5},
 {"heels",66.5,68.25},
 {"band",68.25,71.25},
 {"plan",73.25,75.75},
 {"patent",75.75,77.25},
 {"arrival",77.25,80.75},
 {"azzurro",80.75,86.5},
 {"dry",86.5,93},
 {"fine",117,120},
 {"salt",49.5,51},
 {"patent2",66.5,68.25},
 {"cabin",71.25,73.25},
 {"rung",73.25,75.5},
 {"company",75.5,77},
 {"costume",77,81},
 {"giggles",81,83.5},
 {"courage",83.5,85.25},
 {"drop",85.25,86.625},
 {"knock",86.625,89},
 {"exchange",89,92},
 {"fingers",92,94},
 {"count",94,97},
 {"tandem",97,98.25},
 {"two",98.25,99.5},
 {"foam",99.5,101.5},
 {"air",101.5,104.5},
 {"sentinels",104.5,106.5},
 {"match",106.5,111.5},
 {"tuck",111.5,114.5},
 {"family",114.5,117},
};
struct Camera {
 Cue cue{};
 V o,d,r,u,target;
 int w,h,W,H;
 float scale,lens,focalPlane,aperture,exposure,roll;
 V world(float x,float y)const{return d+(r*(x-W*.5f)+u*(H*.5f-y))/lens;}
 V axis(V p)const{V a=p-o;return {dot(a,r),dot(a,u),dot(a,d)};}
 V point(V p)const{V s=axis(p);float k=lens/s.z;return {.5f*W+s.x*k,.5f*H-s.y*k,1.f/s.z};}
 void set(Shot shot,int width,int height,float frame,float ss){
   w=width;h=height;W=int(w*ss+.5f);H=int(h*ss+.5f);scale=float(W)/w;
   float a=slate[shot].start,b=slate[shot].end,t=a+frame/24.f,elapsed=t-a;
   float q=sat((t-a)/(b-a)),s=fade(q);
   cue={};cue.shot=shot;cue.t=t;cue.start=a;cue.end=b;cue.pose=t;cue.w=w;cue.h=h;cue.rasterW=W;cue.rasterH=H;
   roll=0;exposure=1;float fw=10,focusOffset=0;
   V upAxis=Y;auto snap=[&](V from,V there,float field,float ap){o=from;target=there;fw=field;aperture=ap;};
   V p=route(t);
   switch(shot){
   case LIDO:{
     if(t>=5.f){
        // Cut six frames before the whistle. We stay absolutely square
        // to the fifty faces. The turn goes through them in a wave.
        snap({0,1.73f,8.18f},{0,1.414f,12.52f},10.64f,.00099f);break;
     }
     float a=step(2.284f,6.49f,t);
     snap({28.73f-7.42f*a,7.03f-2.51f*a,-.007f},{-11.41f,3.895f+1.646f*a,0},39.22f-9.71f*a,.021f);break;
   }
   case SWAN:{
     // A strictly vertical fall for the lens. Hold the body still while
     // the hotel's seven storeys, then the bandstand, ascend behind it.
     float u=max(0.f,t-8.5f),splash=step(9.29f,10.084f,t);
     float h=10.997f+.688f*u-4.905f*u*u;
     float k=max(0.f,.959f-abs(h-.246f));
     float y=max(.246f,h)+k*k/(4*.959f);
     float x=-8.57f+1.87f*step(8.12f,10.185f,t);
     snap({x+.452f,y-.671f+1.719f*splash,-5.778f},{x,y,0},5.759f-.492f*s,.038f);break;
   }
   case DEEP:{
     snap({-3.82f+.77f*q,-2.56f+.24f*q,-3.93f},{-4.82f+4.67f*q,-3.17f-.56f*sinf(pi*q)+1.958f*q,-.04f},5.241f+1.739f*s,.006f);
     roll=.086f-.12f*s;break;
   }
   case ROSSO:case ORO:case AZZURRO:{
     bool blue=shot==AZZURRO;
     V f=blue?X:-Z,across=unit(cross(f,Y));
     V root=blue?V(-16.81f,.16f,0):V(10,.16f,8.54f);
     float head=shot==ROSSO?1.602f:(shot==ORO?1.501f:1.328f);
     float kiss=shot==ROSSO?16.125f:(shot==ORO?24.625f:84.375f);
     float bend=step(kiss-1.56f,kiss,t)*(1.f-(blue?.14f:1.f)*step(kiss+.43f,kiss+1.61f,t));
     float height=1.479f+(head-1.58f)*.41f-(1.76f-head)*bend*.42f;
     snap(root+across*1.06f+Y*(1.33f+(head-1.58f)*.29f)+f*3.68f,root+f*.162f+Y*(height-.067f),2.35f-.204f*bend,.016f);
     roll=blue?.043f-.013f*s:0;focusOffset=.027f;break;
   }
   case PIKE:{
     snap({-8.18f,4.87f,-18.72f},{-8.18f,5.755f,0},28.55f,.0012f);break;
   }
   case CLIMB:{
     float v=step(28.1f,33.27f,t);
     snap({-17.9f+1.857f*v,8.814f+2.352f*v,-4.76f},{-15.52f+.36f*v,8.391f+2.345f*v+.314f*(1-step(29.65f,31.83f,t)),.123f},4.63f-.87f*v,.024f);break;
   }
   case WALK:{
     float x=-14.644f+5.297f*step(33.0f,37.016f,t);
     snap({x+.59f,10.621f,-6.324f},{x+.59f,10.71f,0},3.922f,.024f);break;
   }
   case TOES:{
     upAxis=X;
     snap({-9.05f+.11f*s,11.489f+.14f*q,0},{-9.116f+.274f*s,9.982f,0},1.674f+.724f*s,.0036f);
     focusOffset=.07f+7.948f*step(37.67f,39.43f,t);break;
   }
   case MILO:{
     snap({-7.73f-.232f*s,11.157f+.032f*s,-.387f+.211f*s},{-9.294f,11.072f+.076f*step(41.f,42.575f,t),0},.742f-.137f*s,.007f);focusOffset=-.06f;break;
   }
   case READY:{
     snap({-8.51f,11.164f,.148f},{10,1.266f,8.54f},5.725f-.571f*s,.111f);break;
   }
   case REVERSE:{
     float v=step(46.57f,49.22f,t);
     snap({-6.38f,10.811f,-3.857f},{-9.344f,10.614f-.036f*v,0},3.26f-.29f*v,.013f);break;
   }
   case WITHDRAW:{
     snap({-7.58f-.192f*s,11.091f,-.032f},{-9.274f,11.10f,.011f},.721f-.093f*s,.0062f);focusOffset=-.048f;break;
   }
   case ARITHMETIC:{
     snap({8.479f+.38f*q,1.718f,6.307f},{9.94f,1.681f+.055f*s,8.33f},1.654f-.365f*s,.0136f);focusOffset=.036f;break;
   }
   case RUN:{
     float x=9.41f-4.61f*step(57.75f,61.47f,t);
     snap({x,1.17f,1.05f},{x,1.156f,8.05f},5.804f,.023f);break;
   }
   case RULES:{
     float x=3.401f+.97f*(1-step(61.46f,61.746f,t));
     snap({x,1.531f,5.364f},{x,1.513f,9.21f},2.528f,.0114f);break;
   }
   case GAIT:{
     float x=p.x-.426f;
     snap({x,1.098f,.35f},{x,1.126f,7.9f},4.806f,.033f);break;
   }
   case HEELS:{
     float h=4.818f-(t-66.5f)*.405f;
     snap({-16.229f,h-.247f,-1.872f},{-15.404f,h+.013f,0},1.422f,.014f);break;
   }
   case BAND:{
     float x=p.x-.382f;
     snap({x,1.22f,1.465f},{x,1.34f,7.9f},6.972f+.393f*s,.0175f);break;
   }
   case PLAN:{
     upAxis=Z; snap({-12.5f,27.46f,6.25f},{-12.5f,0,6.25f},21.31f-2.77f*s,.009f);break;
   }
   case PATENT:{
     snap({-18.451f,.292f,p.z-.035f},{-16.81f,.329f,p.z-.035f},1.304f,.0063f);break;
   }
   case ARRIVAL:{
     // First the soles, then one unbroken rise as he turns to find out
     // who has been waiting for him. Let the shot arrive before the cut.
     float v=step(78.202f,79.585f,t);
     snap({-17.736f,.474f+.674f*v,-1.791f+.57f*v},{-15.551f-.399f*v,.431f+.835f*v,0},1.725f-.653f*v,.012f);focusOffset=-.064f;break;
   }
   case DRY:{
     snap({-16.696f+.033f*s,1.399f+.022f*s,-2.384f+.139f*s},{-16.566f+.018f*s,1.386f+.038f*s,0},1.247f-.146f*s,.009f);focusOffset=-.068f;break;
   }
   case SALT:{
      snap({-8.863f,11.134f,-1.137f},{-9.202f-.036f*s,11.087f,.003f},.492f+.043f*s,.0041f);
      focusOffset=-.034f; break;
   }
   case PATENT2:{
      snap({p.x-.23f,.392f,5.695f},{p.x+.012f,.414f,p.z},1.54f,.012f);
      focusOffset=-.046f;break;
   }
   case CABIN:{
      snap({-14.062f,1.31f,7.78f},{-14.062f,1.442f,13.826f},5.81f,.015f);break;
   }
   case RUNG:{
      float y=6.65f+.9225f*elapsed;
      snap({-16.896f,y-.311f,-1.853f},{-15.397f,y+.030f,0},1.336f,.011f); break;
   }
   case COMPANY:{
      snap({-8.314f,10.331f,-.446f},{-9.472f,10.099f,.036f},1.41f,.005f);break;
   }
   case COSTUME:{
      // A portrait in the round against the last white vapour.
      snap({-6.054f-.39f*s,10.371f,-.84f},{-9.61f,10.964f+.122f*s,.184f},4.421f-.697f*s,.024f);break;
   }
   case GIGGLES:{
      snap({-8.472f,11.27f,.49f},{-9.295f,11.099f,-.322f},.769f+.128f*s,.00431f);
      focusOffset=-.037f;break;
   }
   case COURAGE:{
      float bow=step(84.30f,85.2f,t);
      snap({-7.76f-.148f*s,11.606f,.943f},{-9.343f+.10f*bow,11.669f-.081f*bow+.057f*step(84.18f,84.74f,t),.324f},.813f-.081f*s,.0077f);focusOffset=-.064f;break;
   }
   case DROP:{
      upAxis=X;float p=step(85.24f,86.62f,t);
      snap({-9.079f+.243f*p,11.621f+3.012f*p,.28f},{-7.92f+.47f*p,-.421f,0},5.21f+9.722f*p,.008f);break;
   }
   case KNOCK:{
      snap({-8.077f,10.468f,.134f},{-9.329f,10.514f,.347f},.887f,.007f);focusOffset=-.052f;break;
   }
   case EXCHANGE:{
      snap({-6.215f-.226f*s,11.422f,-.824f},{-9.297f,11.363f-.113f*s,.027f},1.957f+.332f*s,.008f);break;
   }
   case FINGERS:{
      auto p=milo::jumpAt(t);
      snap({-9.825f,11.21f,-.054f},mix(V(-9.226f,10.903f,.068f),p.clasp,.125f),.412f-.04f*s,.0031f);focusOffset=-.012f;break;
   }
   case COUNT:{
      snap({-3.806f+.188f*s,11.013f-.38f*s,-1.054f},{-9.359f,10.87f+.067f*s,.008f},4.328f+.12f*s,.019f);break;
   }
   case TANDEM:{
      auto p=milo::jumpAt(t);
      V aim=(p.milo.hip+p.dad.hip)*.50f+Y*.115f;
      snap(aim+V(5.79f,-1.01f+1.94f*s,-2.29f-.775f*s),aim,4.94f+3.6f*s,.008f);break;
   }
   case TWO:{
#ifdef BELLINI_FOLLOW
      // Reach the water a beat after they do. Begin the tilt high enough
      // to keep both heads in picture across the cut from the tower.
      float f=sat(1.f-elapsed/.382f);
      float sight=1.204f+2.7f*f*f*(2.57f-1.57f*f);
      snap({-1.282f,.301f+.116f*s,-2.2f},{-6.75f,sight,0},7.13f+.915f*s+.397f*f*f,.0084f);
#else
      float u=step(98.25f,98.592f,t);
      snap({-1.282f,.301f+.116f*s,-2.2f},{-6.75f,2.86f-1.656f*u,0},7.13f+.915f*s,.0084f);
#endif
      break;
   }
   case FOAM:{
      auto p=milo::jumpAt(t);
      V a=(p.dad.hip+p.milo.hip)*.5f;
#ifdef BELLINI_RECOVERY
      // Wait for the deeper swimmer before following the child up.
      a.y-=.495f*step(99.49f,100.281f,t)*step(101.446f,100.492f,t);
#endif
      snap({-.517f,-2.64f+.45f*q,-1.95f+.151f*s},mix(V(-5.714f,-2.013f,0),a,.501f),6.713f-.794f*s,.004f);
      roll=-.026f+.051f*s;break;
   }
   case AIR:{
      snap({-2.42f-.346f*s,.163f+.045f*s,.033f},{-4.998f,.133f,.013f},2.504f-.40f*s,.006f);break;
   }
   case SENTINELS:{
      snap({10,1.794f,6.18f},{10,1.043f,8.5f},3.86f,.012f);focusOffset=-.20f;break;
   }
   case MATCH:{
      // See the two sets of feet land between the towel and the rail.
      // Move in after the knee has taken the weight, not during the walk.
      float drift=step(106.94f,110.16f,t),bend=step(107.49f,109.28f,t);
      snap({5.317f+.417f*drift,1.429f-.127f*bend,5.501f+.16f*drift},
           {9.957f-.031f*drift,1.048f-.101f*bend,8.018f+.187f*drift},
           4.991f-.722f*drift,.0146f);break;
   }
   case TUCK:{
      snap({12.441f,1.361f,5.549f},{10.92f,1.334f,8.015f},1.512f-.069f*s,.006f);focusOffset=.076f;break;
   }
   case FAMILY:{
      // Give the girls a little more room behind their shoulders. Wait
      // on the exchanged look, then see all four pairs of feet bearing
      // the weight of the hug. At the end the moving lens comes to rest.
      float away=step(114.81f,116.94f,t);
      snap({9.995f+.019f*s,1.966f+.128f*s,9.783f+.609f*away},
           {9.996f+.010f*s,1.294f-.383f*away,8.237f+.043f*s},
           2.812f+.686f*away,.0144f);
      focusOffset=-.044f;break;
   }
   default:snap({0,3,-3},{0,1,0},4,.04f);
   }
   if(const char* e=getenv("LENS")){
     float x,y,z,a,b,c,w; if(sscanf(e,"%f,%f,%f,%f,%f,%f,%f",&x,&y,&z,&a,&b,&c,&w)==7){
      o={x,y,z};target={a,b,c};fw=w;aperture=0;roll=0;upAxis=Y;
     }
   }
   d=unit(target-o);r=unit(cross(upAxis,d));u=cross(d,r);
   r=r*cosf(roll)+u*sinf(roll);u=cross(d,r);float distance=len(target-o);
   focalPlane=distance+focusOffset;lens=W*distance/fw;
   cue.eye=o;cue.aim=target;cue.focal=w*distance/fw;cue.right=r;cue.up=u;cue.forward=d;
 }
} cam;
}
