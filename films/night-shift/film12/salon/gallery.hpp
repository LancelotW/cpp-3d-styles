#pragma once
#include "neighbours.hpp"
struct Gallery{
 Gilt frame; Label label;Canvas pane;bays::Atelier collection;
 Illum light;
 Cues c;
 Picture screen;
 struct FloorSample{V base,n;float gloss;};
 inline static FloorSample wood(V p,float px){
   float x=p.x,z=p.z;
   // Quarter-sawn oak, each stave cut and finished separately.
   float U=(x*.70710678f+z*.70710678f+71.f)/87.f;
   float Vv=(z*.70710678f-x*.70710678f-114.f)/87.f;
   int i=floorf(U),j=floorf(Vv),odd=(i+j+16384)%14;
   bool across=odd<7;
   int I=across?i-odd:i,J=across?j:j-odd+7;
   float s=across?U-I:Vv-J,t=across?Vv-J:U-I;
   float seed=grainHash(I,J),sw=grainHash(I+111,J+27);
   float a=seed*707+s*1.61f,b=t*5.3f+sw*79;
   float q=fb(a*.66f,b*.77f);
   float lines=b*1.54f+.57f*q+.16f*sinf(1.47f*a+q*8)+.053f*sinf(a*7.f);
   float m=.067f*sinf(lines*19+.64f*noise(a*3,b*6))+.18f*noise(a*4.8f,lines*27.1f);
   float pore=noise(a*8.05f,lines*78.f);
   float scratch=ss(.46f,.51f,noise(a*.69f,b*145.15f));
   float split=87.f*min(min(s,7.f-s),min(t,1.f-t));
   float gap=ss(.55f-.58f*px,.66f+.49f*px,split);
   V plank=mix(hex(0x512b1a),hex(0x96633a),seed*.79f);
   plank*=.82f+.17f*sw+.28f*q+.84f*m+.124f*pore+.21f*scratch;
   plank*=.13f+.87f*gap;
   V edge;
   if(split<3.5f){
    V p1=across?V(1,0,1):V(-1,0,1),p2=across?V(-1,0,1):V(1,0,1);
    edge=(min(s,7-s)<min(t,1-t)?p1*(s<2?-.155f:.155f):p2*(t<.5f?-.155f:.155f))*ss(3.5f,.51f,split);
   }
   float wobble=.002f*noise(x*.018f,z*.017f)+.0045f*noise(x*.08f,z*.083f);
   V n=V(.0062f*pore+wobble,-1,.009f*m+.004f*(seed-.5f)+.78f*wobble)+edge;
   return {plank,n.unit(),(.718f+.32f*sw+.1f*q-.18f*pore)*gap};
 }
 V panel(V q,V D,float &z)const{
   V paint=pane.paint(c,q,D,c.cam.scale);return light.oil(paint,q,D,c.inPicture);
 }
 V gilt(V p,V view,float level=1)const{
    auto g=frame.norm(p);return light.gold(p,g.n,view,g.oc,g.patina,level);
 }
 V distantArt(V q,V D)const{
   // Only slivers of the neighbouring canvases enter the lens.
   float offset=q.x<1000?-2700.f:2700.f;
   V h=V(1000,750)+(q-V(1000+offset,572))*1.33f;
   float edge=max(abs(h.x-1000)-1000,abs(h.y-750)-750);
   if(edge<0){
     V paint=collection.sample(offset<0,h);
     float l=ss(-150,527,h.y)*ss(1671,754,h.y);
     float damper=.38f+.62f*ss(1,51,-edge);
     float lux=.53f+.49f*l;
     V lamps=light.museum*.86f+V(.879f,.684f,.441f)*light.spot*(offset<0?.511f:.457f)*lux;
     lamps+=light.day*V(.19f,.201f,.177f)*lux+V(.13f,.142f,.147f)*light.beam(q.x,q.y);
     return paint*lamps*damper+V(.0005f,.00079f,.00143f);
   }
   float hgt=frame.height(h.x,h.y);if(hgt>-60){
      h.z=hgt;auto g=frame.norm(h);
      return light.gold(q,g.n,-D.unit(),g.oc,g.patina)*.52f;
   }
   return V(-1);
 }
 const Cues& cues()const{return c;}
 V wallAndArt(V origin,V D,float &depth,bool reflection=false)const{
   V q=projectZ(origin,D,0);
   float dx=abs(q.x-1000.f)-1000.f,dy=abs(q.y-750.f)-750.f;float edge=max(dx,dy);
   V view=-D.unit();
   float displacement=max(abs(D.x),abs(D.y))/max(.001f,abs(D.z));
   if(!reflection&&edge>=-171.f*displacement-1.25f&&edge<266.f+180.f*displacement){
      V slope=D.xy()/D.z;
      float z=c.morning&&c.cam.zoom<660.f?frame.nearHit(q,slope):frame.hit(q,slope);
      if(z>Gilt::Void+5.f){
        V p=q+slope*z;p.z=z;depth=c.cam.dep(p);
        return gilt(p,view);
      }
   }else if(reflection&&edge>=0&&edge<285){
      float z=frame.height(q.x,q.y);if(z>Gilt::Void+.5f){q.z=z;return gilt(q,view,.42f);}
   }
   if(edge<0){
     depth=c.cam.dep(q);
     if(reflection)return square(pane.image.at(q.x,q.y))*(light.ambient+light.amount(q)*.77f);
     return panel(q,D,depth);
   }
   V bg=projectZ(origin,D,backZ);depth=c.cam.dep(bg);
   V wall=light.wall(bg);
   if(abs(q.x-1000)>1600.f){
      V a=distantArt(q,D);
      if(a.x>=0)return a;
   }
   if(abs(bg.x-1000.f)<202&&abs(bg.y-1860.f)<81){
      V mark=projectZ(origin,D,backZ+8.f);
      wall=label.surface(light,mark,view,wall);
   }
   return wall;
 }
 V reflection(V p,V D)const{
   if(D.z>-.012f){
    float a=.5f-.5f*D.y;
    return mix(hex(0x0b101f),hex(0xb09c72),.4f*a);
   }
   V q=projectZ(p,D,0);
   if(q.y< -580.f){
     float z=ss(-570,-3010,q.y);
     float panel=ss(.48f,.42f,abs(fract2(q.x/534.f)))*ss(.5f,.445f,abs(fract2(q.y/1007.f)));
     return mix(hex(0x2c3838),V(.56f,.75f,.99f)*panel,z);
   }
   float depth=0.f;return wallAndArt(p,D,depth,true);
 }
 V parquet(V p,V D)const{
  V view=-D.unit();float graz=sat(-view.y);
  auto ground=wood(p,max(.21f,1.f/c.cam.scale));
  V ray=reflect(-view,ground.n);
  V ref=reflection(p,ray);
  float fres=.046f+.7f*pow5(1.f-graz);
  V sun=light.amount(V(p.x,p.z,0));
  V direct=light.museum+sun*.56f+light.upper*.12f;
  float gradient=ss(-95.f,164.f,p.z);
  // Floor level, an oblique spill of high cold glass across the
  // warm practicals. Each stave warps the reflection separately.
  float u=p.x+.683f*p.z+ground.n.x*668.f,v=p.z-.196f*p.x+ground.n.z*319.f;
  float side=ss(2426.f,3739.f,u)+.77f*ss(-232.f,-1362.f,u);
  float slit=ss(.503f,.32f,abs(fract2(u/354.f)));
  float panel=ss(.496f,.39f,abs(fract2(v/526.f)));
  V silver=V(.111f,.164f,.24f)*(.39f+.72f*light.spot+.87f*light.day)*
    (.09f+.91f*slit*panel)*(.59f+.41f*ss(-81.f,668.f,p.z))*side;
  return (ground.base*direct*(.55f+.35f*ground.gloss)+ref*(ground.gloss*fres)+silver*ground.gloss)*(.4f+.6f*gradient);
 }
 void setup(const Cues& cue){
   c=cue;screen.fresh(c.cam.W,c.cam.H);light.set(c);
   if(!c.inPicture){frame.prepare(c.morning&&c.cam.zoom<543.f);label.make();}
   pane.draw(c);
 }
 void paint(){
   const Camera& cam=c.cam;
   for(int j=0;j<cam.H;++j)for(int i=0;i<cam.W;++i){
     V D=cam.ray(i,j),col;
     int k=i+j*cam.W;float dep=cam.focus;
     if(c.inPicture)col=panel(projectZ(cam.origin,D,0),D,dep);
     else{
       V q=projectZ(cam.origin,D,backZ);
       if(q.y>floorY&&D.y>0){
         V p=cam.origin+D*((floorY-cam.origin.y)/D.y);col=parquet(p,D);dep=cam.dep(p);
       }else{
         V q0=projectZ(cam.origin,D,0);
         float e=max(abs(q0.x-1000.f)-1000.f,abs(q0.y-750.f)-750.f);
         if(e<301.f&&e>-81.f||abs(q0.x-1000.f)>1627.f||q.y>1756.f){
           static const V aa[]={{-.318f,-.153f},{.153f,-.318f},{.318f,.153f},{-.153f,.318f}};
           col=V(0);
           if(c.morning&&cam.zoom<538){
             // The out-of-focus wall and gold cover whole discs on
             // the sensor. Keep three taps on the actual focal band.
             col=wallAndArt(cam.origin,D,dep);
             float pull=ss(100.3f,101.37f,c.t);
             float focus=cam.dep(mix(cam.aim,V(1360,1705,72),pull));
             float blur=.042f*cam.scale*abs(dep-focus);
             if(blur<1.47f){
               float weight=ss(1.47f,.25f,blur)*.397f;
               col*=1.f-2.f*weight;
               for(int s:{0,2}){
                 float dz=dep;
                 V ds=cam.ray(i+aa[s].x,j+aa[s].y);
                 col+=wallAndArt(cam.origin,ds,dz)*weight;
               }
             }
           }else if(c.morning&&cam.zoom<598){
            for(int s:{0,2}){V ds=cam.ray(i+aa[s].x,j+aa[s].y);col+=wallAndArt(cam.origin,ds,dep)*.5f;}
           }else for(int s=0;s<4;s++){V ds=cam.ray(i+aa[s].x,j+aa[s].y);col+=wallAndArt(cam.origin,ds,dep)*.25f;}
         }else col=wallAndArt(cam.origin,D,dep);
       }
     }
     screen.rgb[k]=col;screen.z[k]=dep;
   }
 }
};
