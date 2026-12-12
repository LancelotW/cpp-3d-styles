#pragma once
// Spring water on the clear glass ahead of a few exposed lenses. A bead
// intercepts part of the entrance pupil, much too close to make a sharp
// picture. Integrate a small bundle of its refracted rays over that pupil.
struct RainOnGlass {
 const Scene& s;const director::Lens& lens;Layer& image;
 Layer blur[3];
 bool active=false;
 float strength=1;
 RainOnGlass(const Scene& scene,const director::Lens& l,Layer& im):s(scene),lens(l),image(im){}
 void impact(float time,float u,float v,float diameter,float duration,float crosswind,uint32_t seed){
  float t=s.time-time;if(t<=0||t>=duration)return;
  float a=t/duration;
  float rise=smooth(0,.053f,t),life=rise*smooth(1.f,.65f,a);
  float rush=1-expf(-10*t);
  float slide=smooth(.08f,1.f,a);
  // The camera head sees a sharp crosswind, then gravity draws a clear
  // film down the glass. Smaller spots stay pinned longer to the surface.
  u+=crosswind*(.14f*rush+.86f*slide)+.0014f*sinf(a*9+seed);
  v+=.021f*rush+(.064f+.164f*rnd(seed+7))*slide;
  float X=u*image.w,Y=v*image.h;
  float pupil=.5f*lens.aperture;
  float distance=.108f+.045f*rnd(seed+19);
  float size=.0005f*diameter*(.92f+.08f*rise);
  float projection=std::min(lens.focal/distance,image.w*12.f);
  float rx=projection*(pupil+.91f*size);
  float ry=rx*(1+.09f*rnd(seed+13)+.21f*slide+.17f*(1-rush));
  if(X<-rx||Y<-ry||X>image.w+rx||Y>image.h+ry)return;
  if(!active){
   blur[0].shrink(image);blur[1].shrink(blur[0]);blur[2].shrink(blur[1]);active=true;
  }
  int left=std::max(0,int(X-rx-2)),right=std::min(image.w,int(X+rx+2));
  int top=std::max(0,int(Y-ry-2)),bottom=std::min(image.h,int(Y+ry+2));
  float aperture=std::min(.54f,sq(size/std::max(.0011f,pupil)));
  float phase=TAU*rnd(seed+17),tilt=.11f*sinf(phase);
  float gain=life*aperture*strength;
  float refract=std::min(.074f*image.w,lens.focal*.069f);
  float invX=1/std::max(.12f,rx),invY=1/std::max(.12f,ry);
  for(int y=top;y<bottom;y++)for(int x=left;x<right;x++){
   float j=(y-Y)*invY,i=(x-X)*invX+tilt*j;
   float dist=i*i+j*j;
   float radial=dist*(1+.091f*j+.094f*i*j);
   if(radial>1)continue;
   float coverage=smooth(1,.29f,radial);
   float weight=coverage*gain;
   float angle=refract*(.29f+.61f*dist);
   float px=x-angle*(i+.063f*j),py=y-angle*(j+.12f);
   float bokeh=rx*.37f;
   V ray=blur[1].sample(px*.25f-.38f,py*.25f-.38f)*.49f;
   ray+=blur[2].sample((px+bokeh)*.125f-.44f,(py-bokeh)*.125f-.44f)*.20f;
   ray+=blur[2].sample((px-bokeh)*.125f-.44f,(py+bokeh)*.125f-.44f)*.18f;
   ray+=blur[2].sample((X+angle*i)*.125f-.44f,(Y+angle*j)*.125f-.44f)*.13f;
   float highlight=bell((radial-.49f)/.211f)*sat(.33f-.56f*j+.57f*i);
   ray=ray*(.936f+.86f*highlight);
   V& dst=image.pixel[y*image.w+x];dst=mix(dst,ray,weight);
  }
 }
};
inline void clearFilter(const Scene& s,const director::Lens& lens,Layer& image){
 if(s.time>=58.f)return;
 RainOnGlass g(s,lens,image);
 if(const char* m=std::getenv("PASS_FILTER"))g.strength=std::clamp(float(atof(m)),0.f,2.f);
 if(g.strength<.01f)return;
 auto burst=[&](float time,float u,float v,float diameter,float life,float crosswind,int seed){
  g.impact(time,u,v,diameter,life,crosswind,seed);
  for(int i=0;i<6;i++){
   int k=seed+103*i;
   float x=rnd(k+3)-.5f,y=rnd(k+4)-.5f;
   g.impact(time+.105f*rnd(k+7),u+.263f*x,v+.484f*y,diameter*(.18f+.27f*rnd(k+5)),life*(.63f+.52f*rnd(k+18)),crosswind*(.63f+.34f*rnd(k+10)),k+69);
  }
 };
 if(s.shot=="pursuit"){
  burst(.34f,.736f,.705f,2.62f,1.25f,.061f,735);
  burst(2.26f,.128f,.748f,3.14f,1.38f,-.076f,632);
  burst(4.79f,.957f,.538f,2.53f,1.31f,.112f,1424);
 }else if(s.shot=="rubber"){
  burst(11.21f,.37f,.544f,1.68f,1.48f,-.162f,608);
  burst(12.46f,.142f,.183f,1.45f,1.14f,-.182f,573);
  burst(13.12f,.481f,.594f,2.03f,1.33f,-.226f,289);
  burst(13.25f,.756f,.718f,1.74f,1.57f,-.102f,955);
 }else if(s.shot=="pines"){
  burst(17.82f,.288f,.247f,5.33f,3.4f,.028f,951);
  burst(18.16f,.738f,.582f,6.94f,3.67f,-.012f,125);
  burst(18.31f,.564f,.839f,3.82f,4.37f,-.024f,909);
 }else if(s.shot=="slit"){
  burst(35.36f,.266f,.47f,2.92f,1.53f,-.121f,11);
  burst(36.73f,.796f,.636f,2.36f,1.74f,.065f,735);
  burst(37.88f,.242f,.524f,3.03f,1.45f,-.113f,1223);
 }else if(s.shot=="scarlet"){
  burst(50.92f,.214f,.622f,2.64f,1.35f,-.062f,264);
  burst(52.38f,.697f,.316f,2.84f,.94f,.081f,89);
 }else if(s.shot=="inches"){
  burst(42.49f,.528f,.876f,1.58f,1.19f,.014f,942);
 }else if(s.shot=="skid"){
  burst(54.37f,.656f,.695f,3.21f,1.98f,.052f,377);
 }
}
