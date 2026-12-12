// The Last Stile | One performance, two surfaces and a real gilded edge.
#include "pair.h"
#include "../sea/footfalls.hpp"
#define main salon_main
#include ".study/salon/salon.cpp"
#undef main

namespace stile {
constexpr float inside=tide::rugEdge,farEdge=tide::sandEdge;
static vector<unsigned char> develop(const Picture&q){
  vector<unsigned char> out(q.w*q.h*3);
  for(int y=0;y<q.h;++y)for(int x=0;x<q.w;++x){
    int k=x+y*q.w;
    V c=q.rgb[k]*(1.f-.12f*(sq(float(x)*2/q.w-1.f)+sq(float(y)*2/q.h-1.f)));
    float d=grainHash(x,y)-.5f;
    auto sr=[&](float a){a=max(a,0.f);if(a>.68f)a=.68f+.32f*(1.f-expf(-3.125f*(a-.68f)));
      return uint8_t(clamp(int(1.2f+254.f*sqrtf(a)+d),0,255));};
    out[k*3]=sr(c.x);out[k*3+1]=sr(c.y);out[k*3+2]=sr(c.z);
  }
  return out;
}
// A soft offset shadow on the lip. A greyhound passes in front of the
// carving, while the two kinds of light stay in the canvases.
struct Trace{
 int w,h;
 vector<float> b,tmp;
 Trace(const Cross&c):w(c.w),h(c.h),b(w*h),tmp(w*h){
   for(int i=0;i<w*h;i++)b[i]=c.matte[i]/255.f;
   int r=clamp(int(c.scale*w/1920.*.021),1,27);
   for(int pass=0;pass<3;++pass){
     for(int y=0;y<h;y++){
       int row=w*y;float sum=0;
       for(int x=-r;x<w;x++){
         if(x+r<w)sum+=b[row+x+r];
         if(x-r-1>=0)sum-=b[row+x-r-1];
         if(x>=0)tmp[row+x]=sum/(2*r+1);
       }
     }
     for(int x=0;x<w;x++){
       float sum=0;
       for(int y=-r;y<h;y++){
         if(y+r<h)sum+=tmp[(y+r)*w+x];
         if(y-r-1>=0)sum-=tmp[(y-r-1)*w+x];
         if(y>=0)b[y*w+x]=sum/(2*r+1);
       }
     }
   }
 }
 float at(int x,int y) const{return x<0||x>=w||y<0||y>=h?0:b[x+y*w];}
};
struct GalleryRun{
 Gallery room;
 Rain rain;
 int w,h;
 bool made=false;
 GalleryRun(int W,int H):w(W),h(H){}
 // The flutes cross up to 65 pixels in one exposure. Integrate their
 // horizontal travel through a short shutter, leaving the tracked
 // silhouette untouched. The paper and gilt are on the same plane.
 void shutter(vector<uint8_t>& image,const Cross& e,float step){
   float radius=min(5.2f,float(fabs(e.sweep)*.066));
   if(radius<.22f)return;
   int r=int(ceil(radius)),limit=max(0,int((inside-e.left-54)/step));
   int end=min(w,int((farEdge-e.left+28)/step));
   if(limit>=end)return;
   vector<uint8_t> row(w*3);
   for(int y=0;y<h;++y){
     auto* line=image.data()+y*w*3;
     auto* actor=e.matte.data()+y*w;
     memcpy(row.data(),line,w*3);
     for(int x=limit;x<end;++x){
       int low=max(0,x-r),high=min(w-1,x+r);
       float total=0,red=0,green=0,blue=0;
       for(int i=low;i<=high;++i){
         if(actor[i]>3){total=0;break;}
         float weight=min(1.f,1.f+radius-abs(x-i));
         total+=weight;
         red+=row[3*i]*weight;green+=row[3*i+1]*weight;blue+=row[3*i+2]*weight;
       }
       if(total>0){
         line[x*3]=uint8_t(red/total+.5f);
         line[x*3+1]=uint8_t(green/total+.5f);
         line[x*3+2]=uint8_t(blue/total+.5f);
       }
     }
   }
 }
 // His two white feet compress the nap. Only a little moisture transfers
 // through it. The old print stays in carpet space as he lifts the paw.
 void damp(const Cross& e,float step){
   for(int foot=0;foot<4;foot++)for(auto mark:tide::prints().path[foot]){
     float X=tide::portraitX(mark.x),age=e.t-mark.b;
     if(X>inside||age<=0||age>.82f)continue;
     float opacity=ss(.0f,.051f,age)*ss(.82f,.15f,age)*ss(20.f,19.62f,e.t);
     float x0=(X-e.left)/step,y0=e.y*w/1920.+(foot%2?-1.5:1.5)/step;
     int reach=ceilf(64.f/step),height=ceilf(22.f/step);
     for(int j=max(0,int(y0)-height);j<min(h,int(y0)+height);++j)
      for(int i=max(0,int(x0)-reach);i<min(w,int(x0)+reach);++i){
        float x=(i+.5f-x0)*step,y=(j+.5f-y0)*step;
        float pad=.29f*gauss((x-7.f)/16)*gauss(y/5.7f);
        for(float toe:{-1.5f,-.5f,.5f,1.5f})
          pad+=.34f*gauss((x+22.f-5.f*toe*toe)/6.f)*gauss((y-4.f*toe)/2.5f);
        float fibre=.83f+.34f*noise((x+X)*.23f,y*.71f);
        auto& color=room.screen.rgb[i+j*w];
        color*=1.f-opacity*pad*fibre;
      }
   }
 }
 void take(int frame){
   Cross event(frame,w,h);
   const float mm=tide::shoulderMM/event.scale,mmPx=1920.f*mm/w;
   const float x0=event.left;
   const float shoulder=event.t>=17.59?float(event.world):float(event.left+event.x*mm);
   auto write=[&](const vector<uint8_t>&pix){if(fwrite(pix.data(),1,pix.size(),stdout)!=pix.size())std::exit(5);};
   if(x0>farEdge+54){write(event.inkwash);return;}
   Cues c;
   c.setup("return",frame-480,w,h);
   c.carpetY=1250;c.g=tide::shoulderMM;c.inPicture=true;
   auto a=event.dog.c;
   a.x=shoulder;a.y=1250.;a.g=tide::shoulderMM;
   c.p=dog::finishPose(a,event.dog.rig);c.a=a;c.ball=asPos(c.p.ball);c.carry=1;
   // The two pictures share only a line on the floor. All steps in
   // this lateral track come from the four contact curves of the beach.
   c.cam.set(w,h,V(shoulder+(960.-event.x)*mm,1250.+(540.-event.y)*mm),1920*mm,0,0,0,1.41f);
   if(getenv("BEATS"))fprintf(stderr,"%.4f shoulder %.1f | ball %.1f | paws %.1f %.1f %.1f %.1f | tail %.1f | field %.1f..%.1f\n",66+event.t,event.world,c.p.ball.x,c.p.paw[0].x,c.p.paw[1].x,c.p.paw[2].x,c.p.paw[3].x,c.p.tailTip.x,x0,x0+1920*mm);
   room.setup(c);room.paint();damp(event,mmPx);rain.exposure(room);
   optics::kernel(room.screen,c);optics::dust(room.screen,c,room.light);
   auto oil=develop(room.screen);
   if(x0+1920*mm<inside-15){write(oil);return;}
   if(!made){room.frame.prepare(false);made=true;}
   Trace shadow(event);
   auto out=event.inkwash;
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int k=y*w+x;
     float X=x0+(x+.5f)*mmPx,Y=1250.f-event.y*mm+(y+.5f)*mmPx;
     float far=X-farEdge,near=X-inside;
     if(far>46)continue;
     if(near< -54){memcpy(out.data()+k*3,oil.data()+k*3,3);continue;}
     float matte=event.matte[k]/255.f;
     float shade=shadow.at(x-lroundf(11.f/mmPx),y-lroundf(15.f/mmPx));
     float face=ss(inside+175.f,inside+4.f,X);
     // The broad moving shadow is offset from the carving. A second,
     // short shadow meets the actual pad when it bears weight on gold.
     if(fabsf(Y-1250.f)<26.f)for(auto paw:c.p.paw){
       float load=ss(38.f,0.f,1250.f-paw.y);
       shade=max(shade,.92f*load*gauss((X-paw.x+4.f)/31.f)*gauss((Y-1252.f)/6.8f));
     }
     float goldAlpha=0.f;
     V D=c.cam.ray(x,y),view=-D.unit(),strip(0.f);
     // Right mitre of the portrait. The lens is in front, never scaled
     // into a wipe. Perspective changes the exposed flank of each flute.
     float ny=750.f+(Y-990.f)*.69f;
     V q(2000+near,ny,0.f);
     if(near>=-34.f&&near<263.f){
        V slope=D/D.z;
        float z=room.frame.hit(q,slope);
        if(z>-5){
          q+=slope*z;q.z=z;
          strip=room.gilt(q,view,1.f);
          float fall=.45f+.72f*ss(1520.f,379.f,ny);
          strip=strip*(1.76f*fall)+V(.017f,.007f,.003f);
          goldAlpha=1.f;
        }
     }
     if(!goldAlpha&&near>=.0f&&far<=0){
       // Dark flocked gallery wall. A thin black lacquer slip and a
       // deckled, warm paper window hold the adjoining woodcut.
       float u=-far,nn=noise(.53f*X,.41f*Y);
       strip=room.light.wall(V(2335.f+near,Y,-91.f))*.63f;
       if(u<61.f){
         strip=hex(0x1c160f)*(.71f+.22f*nn+.64f*gauss((u-49)/3.1f));
         strip+=hex(0xb58643)*(.79f*gauss((u-56)/1.35f)+.42f*gauss((u-31)/1.5f));
         strip+=V(.12f,.09f,.056f)*gauss((u-38)/2.42f);
         if(u<27.f+nn*.72f)strip=hex(0xe9d8ac)*(.64f+.122f*nn-.36f*gauss((u-27)/3.f));
       }
       goldAlpha=1;
     }
     float border=(.84f+.16f*ss(0,41,near>=0?far:-near))*(1.-.36f*gauss((near>=0?far:near)/10.f));
     for(int j=0;j<3;j++){
       int n=k*3+j;
       float pic=near<0?oil[n]:event.inkwash[n];
       float dogColour=mix(float(event.inkwash[n]),float(oil[n]),face);
       float wood=j==0?strip.x:j==1?strip.y:strip.z;
       float cast=1.f-.61f*shade;
       float F=clamp(255.f*sqrtf(max(0.f,wood*cast)),.0f,251.f);
       float base=goldAlpha?F:pic*(border+(1.-border)*matte);
       float paint=goldAlpha?mix(base,dogColour,matte):base;
       out[n]=uint8_t(clamp(lroundf(paint),0L,255L));
     }
   }
   shutter(out,event,mmPx);
   write(out);
 }
};
}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),a=atoi(argv[5]),count=atoi(argv[6]);
 if(strcmp(argv[1],"crossing")||n!=480||a<359||a+count>480||w<16||h<16)return 3;
 stile::GalleryRun run(w,h);
 for(int i=a;i<a+count;i++)run.take(i);
 return ferror(stdout);
}
