// A patrol sergeant's carbon copy. Everything is cut as three spot inks.
// Paper and metal register independently, and the carriage follows the
// escapement, not the motion of the camera. Absolute exposures from keys.csv.
#include "../../common/type.h"
#include <cstdint>
#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <array>
#include <memory>
#include <cstring>
using namespace std;
using Byte=unsigned char; using U=uint32_t;
struct V {
 float r,g,b;
 V operator+(V a)const{return {r+a.r,g+a.g,b+a.b};}
 V operator-(V a)const{return {r-a.r,g-a.g,b-a.b};}
 V operator*(float a)const{return {r*a,g*a,b*a};}
};
constexpr V ink={16,17,21},blue={7,94,176},red={243,52,29},cream={255,250,233},navy={8,36,69};

float h(U a){a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;return ((a>>16)^a)*(1.f/4294967296.f);}
float sat(float a){return max(0.f,min(1.f,a));}
float D(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*(3-2*x);}
template<class A>A mix(A a,A b,float x){return a+(b-a)*x;}
float n(float x,float y,int seed){int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;U a=9187u*i+454859u*j+seed;
 return mix(mix(h(a),h(a+9187),u),mix(h(a+454859),h(a+454859+9187),u),v)-.5f;}
Byte ch(float x){return Byte(max(0,min(255,int(x+.5f))));}
struct Key{int f;string mode;char ch;string code;int index;};
struct Copy{
 // Three actual inks. CT paths are cut one piece of metal type at a time.
 int W=3480,H=2100;
 vector<Byte> buf;
 CGContextRef p;
 map<pair<string,int>,CTFontRef> faces;
 Copy():buf(W*H*4){
  auto space=CGColorSpaceCreateDeviceRGB();p=CGBitmapContextCreate(buf.data(),W,H,8,W*4,space,U(kCGImageAlphaPremultipliedLast)|U(kCGBitmapByteOrder32Big));CGColorSpaceRelease(space);
  CGContextTranslateCTM(p,W/2,H/2);CGContextScaleCTM(p,1,-1);
  CGContextSetLineJoin(p,kCGLineJoinRound);CGContextSetLineCap(p,kCGLineCapButt);
 }
 ~Copy(){for(auto &e:faces)CFRelease(e.second);CGContextRelease(p);}
 CTFontRef font(const char*f,int size){
  auto&face=faces[{f,size}];if(!face){auto name=CFStringCreateWithCString(0,f,kCFStringEncodingUTF8);face=CTFontCreateWithName(name,size,nullptr);CFRelease(name);}return face;
 }
 void color(V c,float a=1){CGContextSetRGBFillColor(p,c.r/255.,c.g/255.,c.b/255.,a);CGContextSetRGBStrokeColor(p,c.r/255.,c.g/255.,c.b/255.,a);}
 void rect(float x,float y,float w,float h,V c){color(c);CGContextFillRect(p,CGRectMake(x,y,w,h));}
 void circle(float x,float y,float r,V c){color(c);CGContextFillEllipseInRect(p,CGRectMake(x-r,y-r,2*r,2*r));}
 void line(float x,float y,float X,float Y,float width,V c){
  color(c);CGContextSetLineWidth(p,width);CGContextMoveToPoint(p,x,y);CGContextAddLineToPoint(p,X,Y);CGContextStrokePath(p);
 }
 // A single lead slug. Ink squashes, each letter lands a little differently.
 void letter(char u,float x,float y,float size,V c,int seed=0){
  if(u==' ')return;
  UniChar ch=u;CGGlyph id;CTFontRef f=font("Courier-Bold",160);
  if(!CTFontGetGlyphsForCharacters(f,&ch,&id,1))return;
  CGPathRef path=CTFontCreatePathForGlyph(f,id,nullptr);if(!path)return;
  float s=size/160.f;
  CGContextSaveGState(p);CGContextTranslateCTM(p,x+(h(392+seed*17)-.5f)*size*.022f,y+(h(1711+seed*37)-.5f)*size*.033f);
  CGContextRotateCTM(p,(h(seed*54+18)-.5f)*.038f);
  CGContextScaleCTM(p,s,-s*(1.068f+.024f*h(seed*107+1)));
  color(c);CGContextSetLineWidth(p,.7+1.6*h(seed*73+1));CGContextAddPath(p,path);CGContextDrawPath(p,kCGPathFillStroke);
  CGContextRestoreGState(p);CGPathRelease(path);
 }
 void type(string t,float x,float y,float size,V c,int count=1024,int seed=0){
  for(int j=0;j<int(t.size())&&j<count;j++)letter(t[j],x+.60f*size*j,y,size,c,57*j+seed);
 }
 void label(string s,float x,float y,float sz,V c,float spacing=1,const char*f="HelveticaNeue-CondensedBold",float factor=1){
  auto ft=font(f,120);CGContextSaveGState(p);CGContextTranslateCTM(p,x,y);CGContextScaleCTM(p,sz/120.f*factor,-sz/120.f);color(c);
  float left=0;
  for(char u:s){
   UniChar code=u;CGGlyph glyph;CTFontGetGlyphsForCharacters(ft,&code,&glyph,1);CGSize a;CTFontGetAdvancesForGlyphs(ft,kCTFontOrientationHorizontal,&glyph,&a,1);
   CGAffineTransform T=CGAffineTransformMakeTranslation(left,0);
   auto g=CTFontCreatePathForGlyph(ft,glyph,&T);if(g){CGContextAddPath(p,g);CGContextFillPath(p);CGPathRelease(g);}
   left+=a.width+spacing;
  }
  CGContextRestoreGState(p);
 }
 void clear(){rect(-.5f*W,-.5f*H,float(W),float(H),cream);}
 V at(int x,int y)const{auto q=&buf[(x+y*W)*4];return {float(q[0]),float(q[1]),float(q[2])};}
 V sample(float x,float y)const{
  x+=W*.5f-.5f;y+=H*.5f-.5f;
  if(x<0||x>=W-1||y<0||y>=H-1)return cream;
  int i=int(x),j=int(y);x-=i;y-=j;
  return mix(mix(at(i,j),at(i+1,j),x),mix(at(i,j+1),at(i+1,j+1),x),y);
 }
 void rule(float a,float b,float y,float thick=3){rect(a,y,b-a,thick,blue);}
 void notice(string field,string num,float y){
  rule(-975,998,y,4.5f);
  rect(-973,y,76,58,blue);
  label(num,-957,y+44,43,cream,1.2);
  label(field,-877,y+44,46,blue,7);
 }
 void spine(){
  rect(-976,-1048,4,2096,blue);rect(993,-1048,4,2096,blue);
  rect(-1025,-1048,6,2096,red);rect(-1012,-1048,2,2096,red);
  for(int j=-5;j<=5;j++){
   circle(-1073,j*212+38,19,navy);circle(-1072,j*212+39,16,ink);
   rect(-1152,j*212+36,26,4,red);
  }
  for(int j=-145;j<=145;j++){rect(-1117,14*j,3,9,blue);rect(1115,j*14,3,9,blue);}
 }
 void badge(float x,float y){
  // Two tower uprights and open bridgeline, a registration mark of the city.
  for(int j=0;j<3;j++){
   circle(x,y,63-j*5,j==1?cream:blue);
  }
  circle(x,y,49,cream);
  for(float q:{-21.f,9.f}){
   rect(x+q,y-31,13,63,blue);rect(x+q+5,y-29,1.5f,56,cream);
  }
  for(int r=0;r<4;r++)line(x-37,y+23+r*3,x+37,y+23+r*3,1.9,blue);
  circle(x+2,y-16,5,red);
 }
 void paper(string shot,int count,int cross,int f){
  clear();spine();
  if(shot=="address"){
   badge(-864,-514);
   label("PORT AUTHORITY POLICE",-762,-522,63,blue,1);
   label("INCIDENT REPORT   /   WORLD TRADE CENTER",-758,-460,42,blue,3.4);
   rect(366,-596,4,173,blue);
   label("NEW YORK",426,-546,46,blue,5);
   type("7 AUG 1974",419,-456,82,ink);
   notice("OFFENSE","03",-394);
   type("CRIMINAL TRESPASS",-804,-235,113,ink);
   // A cheap red office handstamp, broken at the lower corner.
   CGContextSaveGState(p);CGContextTranslateCTM(p,606,-251);CGContextRotateCTM(p,-.089);
   for(int k=0;k<2;k++){float v=k*8;rect(-158+v,-78+v,344-2*v,4,red);rect(-158+v,8-v,344-2*v,4,red);rect(-158+v,-77+v,4,89-2*v,red);rect(182-v,-78+v,4,89-2*v,red);}
   label("COPY  2",-115,-13,60,red,5,"HelveticaNeue-Bold",1.00);CGContextRestoreGState(p);
   notice("LOCATION OF SUBJECT","04",-174);
   type("BETWEEN THE TOWERS.",-809,0,122,ink,count,47);
   notice("REPORTING OFFICER","05",62);
   // This field is typed only once the witness has been introduced.
  }else if(shot=="order"||shot=="quiet"){
   bool later=shot=="quiet";
   if(!later){notice("LOCATION OF SUBJECT","04",-713);
   type("BETWEEN THE TOWERS.",-810,-545,104,ink);
   notice("REPORTING OFFICER","05",-487);
   type("SGT. C. DANIELS",-809,-335,95,ink);
   rect(264,-484,3,220,blue);
   label("DETAIL",305,-438,44,blue,5);
   type("W.T.C.",347,-335,94,ink);
   }else{
    rule(-975,998,-830);rect(-973,-830,1966,160,blue);
    notice("ACTION TAKEN","06",-469);
    type("I ordered him to come in.",-823,-270,103,ink);
   }
   notice(later?"FURTHER ACTION":"ACTION TAKEN",later?"07":"06",-199);
   type(later?"I asked the men to be quiet.":"I ordered him to come in.",-837,0,later?99:107,ink,later?100:count,981);
   notice(later?"STATEMENT CONTINUED":"CONTINUATION",later?"08":"07",83);
   for(int j=1;j<=4;j++)rule(-960,990,83+190*j,2.8);
  }else if(shot=="correction"){
   notice("NAME OF SUBJECT","08",-502);
   type("PHILIPPE PETIT",-809,-302,116,ink);
   notice("OCCUPATION","09",-209);
   type("TIGHTROPE WALKER",-828,0,117,ink,16,432);
   type("XXXXXX",-828+702,1,117,red,cross,873);
   type("DANCER.",-828+17*70.2f,0,117,ink,count,397);
   notice("REMARKS","10",88);
   for(int j=1;j<=4;j++)rule(-960,990,85+190*j,2.8);
  }else{
   int number=shot=="one"?1:(shot=="three"?3:4);
   notice("NUMBER OF CROSSINGS","11",-292);
   rule(-974,998,112,5);
   for(int k=0;k<8;k++)rect(-975+246*k,-231,2,343,blue);
   for(int k=1;k<=number;k++){
    if(k==number&&count==0)break;
    letter('0'+k,-864+(k-1)*246-69,21,278,ink,852+k);
   }
  }
 }
};
struct Desk{
 vector<Key> keys;
 Copy copy;
 int last=-1;
 string shot;
 int origin;
 bool tally,correct;
 Desk(string s):shot(s){
  map<string,int> f={{"address",0},{"order",432},{"one",888},{"three",984},{"four",1044},{"quiet",1260},{"correction",1620}};
  origin=f.at(s);tally=s=="one"||s=="three"||s=="four";correct=s=="correction";
  ifstream input("keys.csv");string row;getline(input,row);
  while(getline(input,row)){
   if(row.empty())continue;
   stringstream str(row);array<string,5>fields;
   for(auto &r:fields)getline(str,r,',');
   keys.push_back({stoi(fields[0]),fields[1],fields[2][0],fields[3],stoi(fields[4])});
  }
  if(keys.size()!=75){fprintf(stderr,"expected 75 strikes\n");exit(5);}
 }
 struct Act{float x=0,impact=0,kick=0,redact=0,feed=0,pan=0,y=0;int count=0,strikes=0;};
 Act setting(int k){
  Act a;
  int f=k+origin;float initial=0,width=64;
  if(shot=="address"){initial=-810;width=73.2f;a.feed=142*(1-D(3,10,k));}
  if(shot=="order"){initial=-837;width=64.2;}
  if(shot=="quiet"){initial=790;width=59.4f;a.feed=137*(1-D(0,6,k));}
  if(tally){initial=-849+246*int(shot=="one"?0:(shot=="three"?2:3));width=0;}
  if(correct){initial=-828+16*70.2f;width=70.2;a.feed=-650*D(1789,1802,f);}
  a.x=initial+.48f*width;int incr=0;float q=0;
  for(auto&e:keys){
   if(e.f<origin)continue;
   int d=f-e.f;if(d<0){
    if(d==-1&&e.mode!="feed"&&e.mode!="space"&&e.mode!="back"&&e.mode!="eject"){a.impact=max(a.impact,.14f);if(e.mode=="cancel")a.redact=1;}
    break;
   }
   if(e.mode=="eject"||e.mode=="feed")continue;
   if(e.mode=="key"||e.mode=="space"||e.mode=="count")a.count++;
   if(e.mode=="cancel")a.strikes++;
   if(d==0||d==1){
    a.kick= d?-.8f:2.3f;
    if(e.mode!="back"&&e.mode!="space"){a.impact=d?.035f:1.f;if(e.mode=="cancel")a.redact=1;}
   }
   int sig=e.mode=="back"?-1:1;
   if(d>=2)incr+=sig;else q+=sig*(d==1?.86f:0);
  }
  if(correct)a.count=max(0,a.count-1);
  a.x+=width*(incr+q);
  int state=a.count+66*a.strikes;
  if(state!=last){copy.paper(shot,a.count,a.strikes,f);last=state;}
  return a;
 }
 static float tone(float x,float y){
  // separated steel halftones
  float u=.0746f*x+.0426f*y,w=-.0426f*x+.0746f*y;
  u-=roundf(u);w-=roundf(w);return u*u+w*w;
 }
 static V edge(float x,float y,float t){
  float band=(.5f-sat(t))*2;
  if(t<.055||t>.96)return ink;
  if(t<.155)return cream;
  if(t>.76||t<.27f)return blue;
  if(t<.34f)return ink;
  if(t>.45f)return (abs(band+.22f)<.105f)?navy:ink;
  return tone(x,y)<.13f?blue:cream;
 }
 static V machine(float x,float y,float px,float py,float f,Act a,V paper){
  const float d=x-a.x,ax=abs(d),ay=y-a.feed;
  float yy=ay-.000025f*d*d;
  float pitch=22+ax*.135f;
  float dp=tone(x,y);
  V col=paper;
  // The lip of the ribbon rises in the print position for an instant.
  float lift=a.impact*(1-D(82,360,ax));
  float rib=yy-130+227*lift;
  if(yy<82&&rib<-26)return col;
  if(yy>83){
   float shade=D(83,133,yy);
   col=mix(paper,dp<.14f?blue:cream,.7f*shade);
  }
  if(yy>162){
   if(yy<200)col=edge(px,py,(yy-162)/38);else col=navy;
  }
  if(rib>=-4&&rib<150){
   float fiber=(n(px*.047f,py+f*.067f,713)+.42f*n(px,py,37))*13;
   col=((rib>82||a.redact>.5)?V{176,41,33}:V{19,21,29})+V{fiber,fiber,fiber};
   if(rib>95&&rib<102)col=red;
   if(fmodf(rib+3,5.5)<1.1)col=col*.9f;
   if(rib<.2f)col=ink;
  }
  // The enamel index scale, fixed to the bed.
  float ruler=yy-218.f;
  if(ruler>=0){
   col=ink;
   if(ruler<162){
    if(ruler>18&&ruler<147)col=(ruler<121?blue:navy);
    if(abs(ruler-16)<2||abs(ruler-148)<2)col=cream;
    float at=(x+836)/32.f;
    int major=abs(int(roundf(at)));
    float tick=major%10==0?65:(major%5==0?46:(major%2==0?28:18));
    if(abs(at-roundf(at))<.037f&&ruler<tick+28&&ruler>27)col=cream;
    if(major%10==0&&abs(at-roundf(at))<.11f&&ruler>96&&ruler<104)col=red;
   }
   if(ruler>=162)col=(dp<.07f?navy:ink);
  }
  // Folded sheet-metal fingers of the typing guide. Highlight deliberately
  // stops short of black, like a tiny clean scrape in a layer of enamel.
  float L=ay+119*lift;
  if(ax>48&&L>51&&L<348){
   float t=ax-56-(L-58)*.17;
   float plen=48+30*D(80,220,L);
   if(t>=0&&t<plen){
    float e1=min({t,plen-t,L-51});
    col=e1<5?ink:(e1<10?cream:(t<19?blue:(t<28?ink:navy)));
    if(L>116&&L<124)col=cream;
   }
  }
  if(ax<=272&&ay>263+.29f*ax){col=ink;
   float u=ay-263-.29f*ax;
   if(u>6&&u<38)col=blue;if(u>7&&u<11)col=cream;
  }
  if(ax<228&&ay>308+.1f*ax){
   float u=ay-315-.135f*ax;
   if(u>0&&u<55)col=dp<.151f?navy:blue;
   if(ax<83||ax>175)col=ink;
  }
  if(ay>192&&ax<26&&ax<.63f*(ay-192)&&ay<289)col=red;
  if(a.impact>.09){
   float slant= (220.f-ay)*.028f;
   float m=abs(d-slant),front=-92+318*(1-a.impact);
   if(ay>front&&m<47&&ay<310){
    col=ink;
    if(m>29&&m<40)col=blue;
    if(m>32&&m<35)col=cream;
    if(ay-front<116&&ay-front>7&&m<35){col=(ay-front<87?navy:ink);if(m>30||ay-front<13)col=cream;}
   }
  }
  if(yy>289&&ax>243)col=ink;
  if(ay>172&&ax>536&&ax<1006){
   float R=abs(ax-775),Y=ay-(367+R*.15f);
   if(Y>-130&&Y<115&&R<196){
    float q=min(196-R,(Y+130)*1.12f);
    if(q>4)col=ink;
    if(q>19&&q<72)col=(q<37?blue:navy);
    if(q>25&&q<30)col=cream;
    float u=ax-775,v=ay-334;float rr=u*u+v*v;
    if(rr<4470){col=(rr>3497?ink:blue);if(rr<2231)col=cream;if(abs(v-u*.36f)<10&&rr<2250)col=ink;}
   }
  }
  (void)pitch;
  return col;
 }
 void frame(int k,int total,int w,int height,Byte* buf){
  Act a=setting(k);float t=(k+.5f)/total;
  float angle=.012f,zoom=1.0f,xoff=0,yoff=700;
  if(shot=="address"){
   zoom=.858f+.099f*D(0,1.1f,t);angle=.015f-.019f*t;
   xoff=-66.f+57*D(0,1,t);yoff=672+36*t;
  }else if(shot=="order"){zoom=.973f+.035f*t;xoff=-37+44*t;angle=-.015f;}
  else if(shot=="quiet"){zoom=.943f+.047*t;angle=-.008;yoff=692;xoff=-5;}
  else if(tally){zoom=shot=="one"?1.31f:1.55f;angle=.026f-.015f*t;
   xoff=shot=="one"?-459:(shot=="three"?-478:-438);yoff=693;
  }else{
   zoom=1.042f+.076f*D(.014f,.39f,t)-.144f*D(.39f,.87f,t);xoff=-87+90*D(.23f,.85f,t);
   yoff=686+23*t;angle=.013f-.022f*t;
  }
  a.y=yoff;
  float carriage=a.x;
  if(!tally){
   // The line slides a little beneath the stationary gate, tracked by a close lens.
   float in=shot=="address"?0.043f:(shot=="quiet"?0:.030f);
   xoff+=(carriage+100)*in;
  }
  float reg=h(U(k/2)*649+655)*.32f;
  float sw=1998.f/w,sh=1080.f/height;
  for(int j=0;j<height;j++){
   float Y=(j+.5f)*sh,O=(Y-yoff)/zoom;Byte *b=buf+3*j*w;
   for(int i=0;i<w;i++){
    float X=(i+.5f)*sw;
    float u=(X-999)/zoom;
    float step=O+u*angle;
    float v=step+a.kick-reg;
    float x=u*(1+step*.000058f)+xoff-step*angle;
    float y=v-a.feed-.00007f*(v-a.feed)*(v-a.feed);
    float f=n(.17f*x,.22f*y,427),g=n(x*.694f,y*.85f,111);
    float B=.47f*f+.9f*g;
    V paper=copy.sample(x+B*1.48f,y+B*1.3f);
    float raw=h(U(int(6874+x*1.66f))*4381U+U(int(y*1.55f+30000))*76225489U)-.5f;
    float blot=n(x*.031f,y*.043f,544);
    // A pinhole in the ink and a soft bite around its ragged edges.
    if(paper.r<230||paper.b<190)paper=mix(paper,cream,sat((.31f*g+.19f*f+.27f*raw+.16f*blot-.15f)*2.9f));
    else paper=paper-V{6,7,10}*sat(blot*2+.18f);
    if(x<-1116){
     float a=D(-1114,-1244,x);paper=mix(paper,blue*.68f,a*.93f);
    }
    V out=machine(x,v,X,Y,k,a,paper);
    float scuff=(g+raw*.64f+blot*.71f)*13;
    float shade=D(-472,-957,y);
    float blade=D(-70,70,X*.433f+Y-1058+65*t);
    float shade2=blade*D(1613,1355,X*.403f+Y);
    if(v<116&&a.impact<.5f){out=mix(out,navy,shade2*(.031f+.032f*D(0,1900,X)));}
    out=out*(1-.071f*shade)+V{scuff,scuff,scuff};
    b[0]=ch(out.r);b[1]=ch(out.g);b[2]=ch(out.b);b+=3;
   }
  }
 }
};

// The tally is printed by the same machine on a narrow tear-off.
struct Super {
  bool title;int pass;string name;
  Letterpress mast{"THE TRESPASSER","HelveticaNeue-CondensedBlack",181,.005f};
  Letterpress legend{"Philippe Petit     /     World Trade Center     /     7 August 1974","HelveticaNeue-Bold",64,.031f};
  Letterpress count{"CROSSINGS","HelveticaNeue-CondensedBold",85,.105f};
  array<unique_ptr<Letterpress>,8> numbers;
  Super(string s):title(s=="air"),pass(title?0:(s=="hush"?8:atoi(s.c_str()+4))),name(s){
   for(int j=0;j<8;j++){string n=to_string(j+1);numbers[j].reset(new Letterpress(n.c_str(),"Courier-Bold",224,0));}
  }
  void frame(int k,int w,int H,Byte*b){
   if(!title&&pass==8&&k>=18)return;
   float sw=1998.f/w,sh=1080.f/H;
   int onset=pass==2?3:0;
   if(!title&&pass==2&&k<3)return;
   if(title&&k<18)return;
   for(int j=max(0,int((title?47:29)/sh));j<min(H,int((title?316:287)/sh));j++)
   for(int i=max(0,int((title?405:51)/sw));i<min(w,int((title?1604:442)/sw));i++){
    float x=(i+.5f)*sw,y=(j+.5f)*sh;
    float nn=n(x*.207f,y*.15f,882),s=n(x*.958f,y*.671f,72);
    Byte* p=b+(i+j*w)*3;V in{float(p[0]),float(p[1]),float(p[2])};
    V out=in;
    if(title){
     float X=x-999+.53f*s,Y=y-139+nn;
     float m=mast.mask(X,Y,883,1.02);
     float j=mast.mask(X-2.72f,Y-2.43f,883,1.02);
     float g=legend.mask(X,y-249+nn,778);
     float e=D(.81,1.67,k/24.f+nn*.11f+.028f*s);
     float c=D(2.41,3.37,k/24.f+nn*.208f+.035f*s);
     float q=sat(1.01f+.16f*nn+.155f*s);
     out=mix(in,red,e*j*.917f);
     out=mix(out,ink,m*e*q);
     out=mix(out,blue,g*q*c);
    }else{
     float X=x-250,Y=y-165;
     float u=X-.019f*Y,v=Y+.019f*X+(k==onset?2.f:0.f);
     float dist=max(abs(u)-151,abs(v)-92+nn*3+(1.f-cosf(1.074f*x)));
     if(dist>5)continue;
     if(dist>0)out=navy;
     else{
      out=cream;
      if(u<-138||abs(v+31)<2)out=red;
      if(abs(v+35)<1)out=red;
      out=mix(out,blue,count.mask(u-3,v+59,213));
      int shown=k<onset?max(1,pass-1):pass;
      float wide=shown==1?66.f:76;
      float num=numbers[shown-1]->mask(u-4+nn,v-29+s,wide,1.08f);
      out=mix(out,ink,sat(num*(1.01f+.31f*s+.085f*nn)));
      if(k==0&&shown>3)out=mix(out,red,num*.83f);
      float dust=(s+nn*.42f)*12;out=out+V{dust,dust,dust};
     }
    }
    p[0]=ch(out.r);p[1]=ch(out.g);p[2]=ch(out.b);
   }
  }
};
int main(int argc,char**argv){
 if(argc!=7)return 1;
 string s(argv[1]);int W=atoi(argv[2]),H=atoi(argv[3]),total=atoi(argv[4]),start=atoi(argv[5]),num=atoi(argv[6]);
 if(W<32||H<16||start<0||total<1||num<1||start+num>total)return 2;
 vector<Byte> a(W*H*3);
 bool layer=s=="air"||s=="hush"||s.rfind("pass",0)==0;
 unique_ptr<Desk> desk;unique_ptr<Super> sup;
 if(layer)sup.reset(new Super(s));else desk.reset(new Desk(s));
 for(int i=start;i<start+num;i++){
  if(layer){
   if(fread(a.data(),1,a.size(),stdin)!=a.size())return 3;
   sup->frame(i,W,H,a.data());
  }else desk->frame(i,total,W,H,a.data());
  if(fwrite(a.data(),1,a.size(),stdout)!=a.size())return 4;
 }
 return 0;
}
