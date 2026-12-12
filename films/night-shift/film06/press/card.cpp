// FIFTY-SEVENTH. A rostrum camera on ink, a rather fast clock, and an adding machine.
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <cmath>
#include <vector>
using real=double;
const real P=M_PI;
enum Ink {bone=0xF7ECD1, sun=0xFFC44D, flame=0xF35030, track=0xE43A25, pink=0xE62372, blue=0x1842A1, plum=0x241A48, deep=0x151328, field=0x008E80, fir=0x024D46,brick=0x94222A, grey=0xCBBE9E};
static real limit(real a){return std::clamp(a,0.,1.);}
static real mix(real a,real b,real k){return a+(b-a)*k;}
static real smooth(real a,real b,real t){real u=limit((t-a)/(b-a));return u*u*(3-2*u);}
static real quit(real a,real b,real t){real u=1-limit((t-a)/(b-a));return 1-u*u*u*u;}
static real roundst(real t,int freq=12){return floor(t*freq+.005)/freq;}
struct Screen {
 CGContextRef c; CGColorSpaceRef rgb; int W,H;
 std::vector<uint8_t> plate,buf;
 Screen(int w,int h):W(w),H(h),plate(w*h*4),buf(w*h*3){
  rgb=CGColorSpaceCreateDeviceRGB();
  c=CGBitmapContextCreate(plate.data(),w,h,8,w*4,rgb,uint32_t(kCGImageAlphaNoneSkipLast)|uint32_t(kCGBitmapByteOrder32Big));
  CGContextTranslateCTM(c,0,h); CGContextScaleCTM(c,w/2000.,-h/1000.);
  CGContextSetShouldSmoothFonts(c,false);CGContextSetLineJoin(c,kCGLineJoinRound);CGContextSetLineCap(c,kCGLineCapButt);
 }
 ~Screen(){CGContextRelease(c);CGColorSpaceRelease(rgb);}
 void send(){
  for(int j=0;j<W*H;j++)for(int k=0;k<3;k++)buf[j*3+k]=plate[j*4+k];
  if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())std::exit(5);
 }
 void save(){CGContextSaveGState(c);} void restore(){CGContextRestoreGState(c);}
 void fill(int ink,real alpha=1){CGContextSetRGBFillColor(c,(ink>>16&255)/255.,(ink>>8&255)/255.,(ink&255)/255.,alpha);}
 void pen(int ink,real width){CGContextSetRGBStrokeColor(c,(ink>>16&255)/255.,(ink>>8&255)/255.,(ink&255)/255.,1);CGContextSetLineWidth(c,width);}
 void box(int k,real x,real y,real w,real h,real a=1){fill(k,a);CGContextFillRect(c,CGRectMake(x,y,w,h));}
 void start(real x,real y){CGContextMoveToPoint(c,x,y);}
 void line(real x,real y){CGContextAddLineToPoint(c,x,y);}
 void curve(real a,real b,real d,real e,real x,real y){CGContextAddCurveToPoint(c,a,b,d,e,x,y);}
 void arc(real x,real y,real r,real a,real b){CGContextAddArc(c,x,y,r,a,b,b<a);}
 void circle(int k,real x,real y,real r){fill(k);CGContextFillEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2));}
 void ring(int k,real x,real y,real r,real w){pen(k,w);CGContextStrokeEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2));}
 void stroke(int k,real w){pen(k,w);CGContextStrokePath(c);}
 void pan(real x,real y){CGContextTranslateCTM(c,x,y);}
 void clip(real x,real y,real w,real h){CGContextClipToRect(c,CGRectMake(x,y,w,h));}
 void text(std::string word,int ink,real x,real y,real w,real h,const char *font="HelveticaNeue-Bold",real spacing=.035f,real left=0.5){
  if(word.empty()||w<=0||h<=0)return;
  auto str=[](const char *p){return CFStringCreateWithCString(nullptr,p,kCFStringEncodingUTF8);};
  auto a=str(word.c_str()),b=str(font);
  auto face=CTFontCreateWithName(b,168.,nullptr);
  real tr=spacing*168;auto z=CFNumberCreate(nullptr,kCFNumberCGFloatType,&tr);
  const void *keys[]={kCTFontAttributeName,kCTKernAttributeName,kCTForegroundColorFromContextAttributeName};
  const void *values[]={face,z,kCFBooleanTrue};
  auto dict=CFDictionaryCreate(nullptr,keys,values,3,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
  auto attributed=CFAttributedStringCreate(nullptr,a,dict);auto txt=CTLineCreateWithAttributedString(attributed);
  auto bd=CTLineGetBoundsWithOptions(txt,kCTLineBoundsUseGlyphPathBounds);
  save();pan(x-w*left,y+h*.5);CGContextScaleCTM(c,w/bd.size.width,-h/bd.size.height);fill(ink);
  CGContextSetTextMatrix(c,CGAffineTransformIdentity);CGContextSetTextPosition(c,-bd.origin.x,-bd.origin.y);CTLineDraw(txt,c);
  restore();CFRelease(txt);CFRelease(attributed);CFRelease(dict);CFRelease(z);CFRelease(face);CFRelease(b);CFRelease(a);
 }
 // Our alphabet has an 80 by 120 unit construction box. The width of the
 // component strokes recedes in pairs, as lane centres do on a bend.
 void glyph(char ch){
  switch(ch){
   case 'M': start(0,120);line(0,0);line(40,61);line(80,0);line(80,120);break;
   case 'E': start(80,0);line(0,0);line(0,120);line(80,120);start(0,58);line(73,58);break;
   case 'X': start(-3,-5);line(83,125);start(-3,125);line(83,-5);break;
   case 'I': start(40,0);line(40,120);break;
   case 'C': start(80,43);curve(80,-16,0,-16,0,43);line(0,77);curve(0,136,80,136,80,77);break;
   case 'O': start(80,44);curve(80,-16,0,-16,0,44);line(0,76);curve(0,136,80,136,80,76);line(80,44);CGContextClosePath(c);break;
   case 'F': start(0,121);line(0,0);line(80,0);start(0,58);line(72,58);break;
   case 'T': start(-2,0);line(82,0);start(40,0);line(40,121);break;
   case 'Y': start(-4,-4);line(40,65);line(84,-4);start(40,65);line(40,121);break;
   case 'S': start(79,37);curve(79,-16,1,-11,1,27);curve(1,65,79,52,79,89);curve(79,131,1,132,1,82);break;
   case 'V': start(-3,0);line(40,120);line(83,0);break;
   case 'N': start(0,120);line(0,0);line(80,120);line(80,0);break;
   case 'H': start(0,0);line(0,120);start(80,0);line(80,120);start(0,59);line(80,59);break;
   case '5': start(77,0);line(6,0);line(3,58);curve(32,30,79,45,79,80);curve(79,131,5,133,0,88);break;
   case '7': start(-7,0);line(80,0);line(15,121);break;
  }
 }
 void bandletter(char letter,int a,int b,int repeats,real full){
  for(int i=repeats*2-2;i>=0;i--){glyph(letter);stroke(i%2?b:a,(i+1)*full/(repeats*2-1));}
 }
 real step(char ch){return ch=='I'?58.:ch=='T'?118.:126.;}
 void word(std::string w,int k,int bg,real x,real y,real width,real height,int multi=3,real radius=30){
  real size=-46;for(char ch:w)size+=step(ch);save();pan(x,y);CGContextScaleCTM(c,width/size,height/120.);
  for(char ch:w){
   if(ch=='I')pan(-34,0);
   bandletter(ch,k,bg,multi,radius);pan(step(ch)+(ch=='I'?34:0),0);
  }
  restore();
 }
 void event(real t){
  box(bone,0,0,2000,1000);
  real q=quit(0,1.03,t);
  for(int i=0;i<8;i++){
   real d=i*35,rad=446-d,y=471-rad;
   start(-200,y);line(341,y);arc(341,471,rad,-P*.5,P*.5);line(-200,471+rad);
   stroke(i<4?track:pink,19.4);
  }
  save();pan(-1180.*q+1145.,0);
  box(bone,0,0,2100,1020);
  for(int i=0;i<5;i++){
   start(-53,71+i*24);line(1384,71+i*24);arc(1384,692,621-i*24,-P*.5,0);line(2005-i*24,1106);
   stroke(i<2?pink:track,13.2);
  }
  restore();
  // Strips of the six letters are brought into register at a slightly different rate.
  save();pan(1980.*(1-quit(.11,.91,t)),0);

  word("MEXICO",deep,bone,239,308,1487,305,4,32);
  text("CITY",deep,345,711,290,55,"HelveticaNeue-Bold",.24);
  box(track,571,679,11,61);
  real k=quit(.91,1.27,t);
  save();clip(1030,645,(790*k),143);text("MARATHON",track,1448,711,661,65,"HelveticaNeue-CondensedBlack",.04);restore();
  box(track,1048,679,11,61);
  if(t>1.35)text("20 OCTOBER 1968",deep,814,710,359,33,"HelveticaNeue-Bold",.065);
  restore();
  if(t<.33){save();clip(0,0,(1-q)*2220,1000);box(flame,0,0,2000,1000);for(int i=0;i<7;i++)box(bone,0,180+i*101,2000,15);restore();}
  for(int i=0;i<4;i++){
    start(-90,855+28*i);line(893.,855+28*i);curve(1273,855+28*i,1250,1114+28*i,1639,1114+28*i);stroke(i<2?blue:field,16);
  }
 }
 void hour(real t){
  const real leap=smooth(.27,3.85,t),ang=2*P*1.081*leap-P*.5;
  box(plum,0,0,2000,1000);
  save();pan(524+10*leap,520+23*leap);CGContextRotateCTM(c,.035*(1-leap));
  circle(deep,0,0,515);
  for(int i=0;i<4;i++)ring(i==2?pink:sun,0,0,415+17*i,10);
  for(int i=0;i<60;i++){
    real a=i*P/30-P*.5;
    save();CGContextRotateCTM(c,a);
    box(i*P/30<ang+P*.5?sun:bone,i%5?379:326,-(i%5?2:5.5),i%5?18:71,i%5?4:11);
    restore();
  }
  for(int i=0;i<10;i++){real ang2=ang-i*.071*std::sin(P*leap);save();CGContextRotateCTM(c,ang2);box(i?track:sun,60,-2.3,286-i*8,4.6);restore();}
  save();CGContextRotateCTM(c,ang);box(pink,-66,-9.5,414,19);box(bone,42,-2,291,4);restore();
  circle(sun,0,0,30);circle(deep,0,0,13);

  restore();
  for(int i=0;i<6;i++)box(i<3?pink:track,1063,115+19*i,962,10);
  text("More than",bone,1068,354,672,104,"HelveticaNeue-Bold",-.035f,0);
  real q=quit(.19,.72,t);
  save();clip(1038,433,894*q,207);
  text("an hour",sun,1066,516,770,154,"HelveticaNeue-CondensedBlack",-.022f,0);
  restore();
  if(t>.64)text("after the winner",bone,1068,685,742,76,"HelveticaNeue-Bold",-.029f,0);
  for(int i=0;i<3;i++)if(t>.83+i*.124)circle(bone,1846+i*32,712,10);
  for(int i=0;i<6;i++)box(i<3?pink:track,1063,821+19*i,962,10);
 }
 void report(real t){
  box(fir,-2,-2,2070,1080);
  real jolt=smooth(2.27,2.39,t)*smooth(2.52,2.42,t);
  real y=-375*(1-quit(0,.56,roundst(t)))+jolt*14;
  save();pan(0,y);
  box(deep,0,294,2000,558);
  box(0xD7CBA9,0,255,2000,548);
  box(bone,0,227,2000,550);
  for(int i=0;i<25;i++){circle(fir,9+86*i,263,9);circle(fir,9+86*i,742,9);}
  for(int i=0;i<68;i++){box(deep,128+i*26,316,17,3);box(deep,128+i*26,674,17,3);}
  text("57",deep,242,478,193,184,"HelveticaNeue-CondensedBlack",-.03);
  box(deep,396,362,6,273);
  text("JOHN STEPHEN",deep,486,411,728,72,"Courier-Bold",.016,0);
  text("AKHWARI",deep,482,522,603,100,"Courier-Bold",.045,0);
  text("TANZANIA",deep,486,619,374,39,"Courier-Bold",.12,0);
  if(t>=2.39){
   save();pan(1585,482);CGContextRotateCTM(c,-.106);
   box(track,-284,-88,568,176);box(bone,-276,-80,552,160);
   box(track,-269,-73,538,146);box(bone,-264,-68,528,136);
   text("FINISHED",track,0,1,481,91,"HelveticaNeue-CondensedBold",.05);restore();
  }
  restore();
  for(int i=0;i<8;i++){int k=i>4?deep:field;box(k,0,57+14*i,2000,8);box(k,0,866+14*i,2000,8);}
 }
 void end(real t){
  box(blue,0,0,2000,1000);box(deep,0,0,2000,988);
  for(int i=0;i<8;i++){
    real d=24*i;start(2221,82+d);line(1290,82+d);curve(1042,82+d,1119,14+d,815,14+d);line(-100,14+d);
    stroke(i<3?pink:flame,14);
  }
  save();pan(0,16*(1-quit(0,.303,t)));
  word("57",flame,deep,97,272,695,475,5,29);
  word("FIFTY",bone,deep,947,328,742,150,3,30);
  box(bone,1754,389,148,29);
  word("SEVENTH",bone,deep,951,562,938,151,3,29);
  restore();
  for(int i=0;i<6;i++){
   real y=862+i*25;
   start(-98,y);line(2154,y);stroke(i<4?field:blue,15);
  }
  real x=std::fmod(310*t+167.,2360.)-100.;
  circle(deep,x,899.5,36);circle(sun,x,899.5,22);
 }
 void order(real t){
  if(t<5.83)report(t);
  else if(t<6.65){
    report(t);save();real s=quit(5.85,6.65,t);pan(2065*(1-s),0);clip(-5,-3,2010,1008);end(0);box(sun,-36,0,37,1000);restore();
  }else end(t-6.65);
 }
};
int main(int argc,char**argv){
 if(argc!=7)return 2;int W=atoi(argv[2]),H=atoi(argv[3]),n=atoi(argv[4]),start=atoi(argv[5]),num=atoi(argv[6]);
 Screen G(W,H);
 for(int f=start;f<start+num;f++){real t=f/24.;std::string name(argv[1]);G.save();
 if(name=="event")G.event(t);else if(name=="hour")G.hour(t);else if(name=="order")G.order(t);else return 3;
 G.restore();G.send();}
 return 0;
}
