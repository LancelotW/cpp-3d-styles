#pragma once
// Three separate illuminants and an intermittent guard's torch, all at
// gallery scale. The narrow daylight enters from high rectangular panes.
struct Illum {
 float t=0,spot=0,day=0,sky=0,torch=0,travel=0;
 V key,ambient,upper,lower,museum,torchPos;
 bool alcove=false;
 void set(const Cues& c){
   t=c.t;day=c.dawn;spot=c.switchOn;torch=c.torch;
   travel=(c.home?ss(89.8f,92.75f,t):c.freedom?1.f-ss(8.5f,11.3f,t):1.f);
   sky=c.closing?ss(6.43f,7.89f,t):1.f;
   alcove=c.inPicture;
   key=V(-.47f,-.76f,.516f).unit();
   ambient=mix(V(.145f,.219f,.323f),V(.345f,.398f,.468f),day);
   upper=V(1.23f,.86f,.52f)*spot+V(.49f,.74f,1.f)*(.17f+.23f*sky)+V(1.f,.827f,.58f)*day;
   lower=V(.19f,.071f,.024f)*(.21f+.79f*spot+.4f*day);
   museum=V(.051f,.106f,.207f)+spot*V(.12f,.097f,.069f)+day*V(.165f,.184f,.188f);
   float k=sat((t-3.04f)/2.98f);
   torchPos={-1706+5080*k,740+292*sinf(k*2*pi-.47f)+423*k};
 }
 float beam(float x,float y)const{
   if(torch<.001f)return 0;
   float u=x-torchPos.x,v=y-torchPos.y;
   float q=len((u+v*.69f)*.00278f,v*.00145f);
   q*=1.f+.01f*sinf(u*.009f+v*.017f);
   return torch*(1.23f*ss(1.155f,.892f,q)+.57f*gauss(q*.68f)+.51f*gauss((q-.846f)*7.45f));
 }
 float sunlight(float x,float y,float z)const{
   float term=x-y*.617f+z*.4f+(t-96.f)*18.f;
   float bare=ss(-1440,-1170,term)*ss(1280,1060,term);
   float a=1.f-.76f*ss(51.f,6.6f,fabsf(fract2((term-75.f)/740.f)*740));
   float b=1.f-.68f*ss(58.f,9.f,fabsf(fract2((y+x*.31f+z*.97f)/786.f)*786));
   return day*bare*a*b;
 }
 V amount(V p)const{
   float hot=0;
   if(spot>.0f)hot=spot*(.072f+1.36f*expf(-(sq((p.x-894.f-p.y*.13f)/1088.f)+sq((p.y-790.f)/1297.f))));
   float sun=day>.0f?sunlight(p.x,p.y,p.z):0;
   float sash=ss(-90.f,410.f,p.x+.42f*p.y)*ss(2400.f,1770.f,p.x+.42f*p.y);
   float moon=sky*(1.f-day)*(1.f-spot)*(.12f+.34f*sash);
   return V(.39f,.6f,.91f)*moon+V(1.03f,.813f,.602f)*hot+V(.937f,.846f,.725f)*beam(p.x,p.y)+V(1.03f,.842f,.555f)*sun;
 }
 V backdrop(V p)const{
   float x=p.x,y=p.y;
   float tone=1.f+.067f*noise(.23f*x,.18f*y)+.113f*noise(.021f*x,.017f*y);
   float sel=frac(x/184.f),row=frac(y/236.f);
   float u=abs(fract2(sel+.5f*floorf(y/236.f)))*2.f,v=2*row-1;
   float blade=sin(pi*(v*.5f+.5f));
   float a=gauss((u-.67f*blade)*29.f)+.72f*gauss((u-.53f*blade)*23.f);
   float b=gauss((u-.3f*blade)*10.f)*(.64f+.36f*cosf(v*33.f-7.f*u));
   float diamond=gauss((1.1f*(u+fabsf(v))-.86f)*48.f);
   float veins=powf(sat(1.f-fabsf(u-.43f*sinf(5.6f*v))*.99f),11.f);
   tone+=.089f*a+.116f*b+.041f*diamond+.06f*veins;
   V color=hex(0x345345)*tone;
   // Narrow carved wood fillets framing each bay.
   float bx=abs(x-1000.f),line=abs(bx-1540);
   if(line<76){
     color=hex(0x273931)*(.76f+.24f*cosf(.15f*line));
     if(line<2.25f||abs(line-50.f)<2.f||abs(line-60)<1.2f)color=hex(0x93682c);
     if(line<44)color=hex(0x1b2f29)*(.806f+.23f*cosf(line*.08f));
   }
   if(y>1922){
     float Y=y-1922.f;
     float groove=max(abs(fract2((x-1000)/765.f))-.414f,abs((y-2113.f)/330.f)-.365f);
     float age=(.81f+.12f*fb(x*.002f,y*.072f)+.1f*sinf(y*.56f+2.f*noise(x*.009f,y*.132f)));
     color=hex(0x34251c)*age;
     if(Y<59){
        color=hex(0x523423)*(age*(.85f+.54f*cosf(Y*.233f)));
        if(Y<5||(Y>21&&Y<25)||(Y>49&&Y<51))color=hex(0xb68341);
     }else if(Y<297){
       if(groove<.0f)color=hex(0x2f231e)*age;
       if(abs(groove)<.026f)color=hex(0x543a2a)*age*(.7f+.65f*sinf(groove*155));
       if(abs(groove+.021f)<.003f)color=hex(0x7c5930);
     }else if(Y>305.f){
       color=hex(0x201814)*(1.f+.18f*cosf(Y*.16f));
       if(Y>312&&Y<316)color=hex(0x976839);
     }
   }
   return color;
 }
 V wall(V p)const{
   V c=backdrop(p);
   float x=p.x,y=p.y;
   float shadow=sdrect(x-1057,y-832,1210,971,18);
   float ao=ss(-38,218,shadow);
   float rb=ss(-177,683,shadow);
   float sideRise=gauss((abs(x-1000)-2260.f)/659.f);
   float fall=gauss((y-821.f)/2050.f);
   float sunlight0=day>.01f?sunlight(x,y,p.z):0;
   float torch0=beam(x,y);
   V practical=V(1.29f,.88f,.52f)*spot*(.43f+.43f*sideRise)*fall;
   V window=V(1.49f,1.19f,.872f)*sunlight0;
   V c1=c*((practical+window)*(.08f+.91f*ao)+V(.86f,.89f,1.f)*(torch0*.84f)+museum*(.28f+1.11f*rb));
   return c1*(.33f+.67f*ss(2299,2203,y));
 }
 V oil(V col,V p,V dir,bool inside)const{
   float x=p.x,y=p.y;
   bool crossing=!inside&&t>86.f&&t<91.43f;
   V inner;
   if(inside||crossing){
     float night=.88f-.51f*travel;
     float action=ss(9,12.5f,t)*ss(90.94f,89.63f,t);
     V blue=mix(V(.52f,.699f,.91f),V(1.13f,1.064f,.952f),action);
     inner=col*blue*(.99f+.045f*night)+V(.0007f,.0017f,.0031f);
     if(inside)return inner;

   }
   float rim=min(min(x,y),min(2000.f-x,1500.f-y));
   float self=ss(-3,27,rim);
   float edge=1.f-.31f*ss(132.f,3.f,rim);
   float focus=gauss((x-1111)/971.f)*gauss((y-858)/1006.f);
   V a=amount(p);
   V cool=ambient*(.51f+(.65f+.63f*sky)*focus);
   V shine=a*(.0018f+.012f*gauss((dir.x+.46f+dir.y*.64f)/.077f));
   V c=col*(cool+a*(.18f+.97f*self))*edge+shine;
   V material=c*(.55f+.45f*self)+V(.0009f,.0014f,.0026f);
   // As we emerge, bring the same edge shadow, craquelure and oblique
   // varnish reflection in over the living interior of the painting.
   return crossing?mix(inner,material,ss(89.72f,91.43f,t)):material;
 }
 V gold(V p,V n,V view,float occ,float wear,float quality=1.f)const{
   float x=p.x,y=p.y,z=p.z;
   float rough=noise(x*.619f,y*.572f);
   float wearB=wear+.136f*rough+.047f*(noise(x*.076f,y*.083f)+noise(y*.11f,x*.098f));
   float leafLine=max(ss(.455f,.5f,abs(fract2((x+.35f*y)/91.f))),ss(.476f,.5f,abs(fract2((y-.1f*x)/83.f))));
   V gold=mix(hex(0x63311a),hex(0xe7ae55),ss(.08f,.44f,wearB));
   gold=mix(gold,hex(0xc36429),ss(.73f,.879f,wearB)*.8f);
   gold*=.86f+.29f*rough+.18f*wearB-.125f*leafLine;
   n=(n+V(rough,noise(.83f*y,x*.71f),0)*(.062f*quality)).unit();
   V r=reflect(-view,n);
   float facing=sat(n.dot(view)),nl=sat(n.dot(key));
   float edgeFade=ss(-.65f,.61f,n.z);
   V hot=amount(p);
   float fres=pow5(1.f-facing);
   V metal=mix(gold,V(1.f,.841f,.49f),fres*.52f);
   float test=-.426f*r.x-.75f*r.y+.506f*r.z;
   float spec=expf(33.f*(test-1.f))*.81f+expf(124.f*(test-1.f))*1.56f;
   // Reflection of a high north window, the thin bands of the
   // gallery cornice and two warm conservation lamps.
   float pane=gauss((r.y+.58f+.18f*r.x)/.22f)*ss(-.51f,-.07f,r.z);
   float cornice=gauss((r.y+.086f-.17f*r.x)/.07f);
   float arc=gauss((r.y-.25f-.13f*r.x)/.082f)*ss(-.11f,.54f,r.z);
   float sun=gauss((r.y+.83f)/.122f);
   V aniso=upper*(pane*.94f+cornice*.166f+sun*.396f)+lower*(.61f*sat(r.y)+.52f*arc);
   float ao=occ*(.62f+.38f*occ);
   V c=metal*(aniso*(.26f+1.15f*edgeFade)+ambient*(.13f+.14f*edgeFade)+hot*(.111f+.275f*nl+.139f*edgeFade+.078f*r.y));
   c+=mix(metal,V(1),.34f)*hot*(.032f*pow5(nl)+spec);
   c*=ao*(.61f+.41f*ss(-.018f,.52f,n.z));
   c+=gold*lower*(1.f-ao)*.51f;
   return c;
 }
};
struct Label{
 Bitmap print;
 static constexpr float x=1000.f,y=1860.f;
 void make(){
  if(print.w)return;
  print.setup(1272,328,-159,-41,4);
  auto g=print.g;
  ink(g,0xffffff);CGContextFillRect(g,{-159,-41,318,82});
  // A single engraved title, the same as the coda.
  CTFontRef font=CTFontCreateWithName(CFSTR("Baskerville-Italic"),44,nullptr);
  const void *keys[]={kCTFontAttributeName};const void *values[]={font};
  CFDictionaryRef attr=CFDictionaryCreate(nullptr,keys,values,1,nullptr,nullptr);
  CFAttributedStringRef str=CFAttributedStringCreate(nullptr,CFSTR("Fetch"),attr);
  CTLineRef line=CTLineCreateWithAttributedString(str);
  CGFloat ascent=0,descent=0;
  float ww=CTLineGetTypographicBounds(line,&ascent,&descent,nullptr);
  CGContextSaveGState(g);ink(g,0x000000);
  CGContextSetTextMatrix(g,CGAffineTransformMakeScale(1,-1));
  CGContextSetTextPosition(g,-ww*.5f,14.75f);
  CTLineDraw(line,g);CGContextRestoreGState(g);
  CFRelease(line);CFRelease(str);CFRelease(attr);CFRelease(font);print.finish();
 }
 V surface(const Illum& light,V p,V v,V bg)const{
  float a=p.x-x,b=p.y-y;
  float d=sdrect(a,b,159,41,2.6f);
  if(d>0)return bg*(1.f-.66f*ss(10.f,2.f,sdrect(a-2,b-6,159,41,3.6f)));
  V n(0,0,1);
  float rim=ss(-4,-.16f,d);
  float axis=abs(a)-159.f>abs(b)-41.f;
  n=(n+V(axis?copysignf(.81f,a):.0f,axis?.0f:copysignf(.86f,b),0)*rim).unit();
  float age=.49f+noise(a*.043f,b*.083f)*.27f+noise(a*.015f,b*1.47f)*.14f;
  V c=light.gold(p,n,v,1.f,age)*.69f;
  float m=abs(a)-146,t=abs(b)-28;
  float screw=len(m,t);
  if(screw<4.35f){
   V sn=V(m/4.35f,t/4.35f,sqrtf(sat(1.f-sq(screw/4.35f))));
   float cut=ss(.81f,.20f,abs(m+.56f*t))*ss(4.1f,2.8f,screw);
   return light.gold(p,sn,v,.95f,.48f)*(.87f-.76f*cut);
  }
  float text=print.at(a,b).x;
  return c*(.098f+.9f*text);
 }
};
