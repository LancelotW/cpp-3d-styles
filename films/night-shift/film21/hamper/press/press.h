#pragma once
// Artwork for the programme, printed in a few spot colours on cream stock.
// Draw in points on an open screen. The scene samples only the resulting
// reflectance of a point on the folded stock, never a camera-facing card.
namespace stella {
using Ink=uint32_t;
enum:Ink{
 bone=0xfff1cb,white=0xfff7df,black=0x102f4a,blue=0x144b6c,
 sea=0x017e91,wave=0x38b7b1,sky=0x6ccac3,pale=0xa4dfca,
 chrome=0xffbb32,lemon=0xffd54a,orange=0xf18234,
 red=0xe13e28,oxide=0xa93427,rose=0xf86c45,
 peach=0xffba7c,tan=0xed8048,skin=0xffd094,linen=0xfbf1d7
};
struct Press {
 // A few hand-pulled outlines. Arguments are absolute points in the layout.
 static constexpr int W=2640,H=2304,levels=5;
 array<vector<unsigned char>,levels> layer;
 CGContextRef g=nullptr;
 void fill(Ink c,float a=1){CGContextSetRGBFillColor(g,((c>>16)&255)/255.,((c>>8)&255)/255.,(c&255)/255.,a);}
 void stroke(Ink c,float w,float a=1){
   CGContextSetLineWidth(g,w);CGContextSetRGBStrokeColor(g,((c>>16)&255)/255.,((c>>8)&255)/255.,(c&255)/255.,a);
 }
 void save(){CGContextSaveGState(g);}
 void restore(){CGContextRestoreGState(g);}
 void shift(float x,float y){CGContextTranslateCTM(g,x,y);}
 void scale(float x,float y){CGContextScaleCTM(g,x,y);}
 void turn(float angle){CGContextRotateCTM(g,deg*angle);}
 void run(const char*s){
   CGContextBeginPath(g);
   auto space=[&]{while(*s==' '||*s==','||*s=='\n'||*s=='\t')s++;};
   auto f=[&](){space();char*end=nullptr;float a=strtof(s,&end);assert(end!=s);s=end;return a;};
   char command=' ';
   while(true){
    space();if(!*s)break;
    if(*s>='A'&&*s<='Z')command=*s++;
    if(command=='Z'){CGContextClosePath(g);continue;}
    float x=f(),y=f();
    if(command=='M'){CGContextMoveToPoint(g,x,y);command='L';}
    else if(command=='L')CGContextAddLineToPoint(g,x,y);
    else if(command=='C'){
      float u=f(),v=f(),a=f(),b=f();CGContextAddCurveToPoint(g,x,y,u,v,a,b);
    }else if(command=='Q'){
      float u=f(),v=f();CGContextAddQuadCurveToPoint(g,x,y,u,v);
    }else assert(false);
   }
 }
 void ink(Ink c,const char*s,float a=1){run(s);fill(c,a);CGContextEOFillPath(g);}
 void pen(Ink c,float width,const char*s,float a=1){run(s);stroke(c,width,a);CGContextStrokePath(g);}
 void clip(const char*s){run(s);CGContextEOClip(g);}
 void box(Ink c,float x,float y,float w,float h,float a=1){
   fill(c,a);CGContextFillRect(g,CGRectMake(x,y,w,h));}
 void oval(Ink c,float x,float y,float w,float h,float a=1){
   fill(c,a);CGContextFillEllipseInRect(g,CGRectMake(x-w,y-h,w*2,h*2));}
 void dot(Ink c,float x,float y,float r,float a=1){oval(c,x,y,r,r,a);}
 void line(Ink c,float x,float y,float xx,float yy,float w,float a=1){
   CGContextBeginPath(g);CGContextMoveToPoint(g,x,y);CGContextAddLineToPoint(g,xx,yy);
   stroke(c,w,a);CGContextStrokePath(g);}
 void spark(Ink c,float x,float y,float r,float k=.7f){
   save();shift(x,y);scale(r*.01f*k,r*.01f);
   ink(c,"M-100 0 Q-4 -4 0 -100 Q4 -4 100 0 Q4 4 0 100 Q-4 4 -100 0Z");restore();
 }
 void type(Ink c,const char*ascii,float x,float y,float w,float cap,float spacing=3.f,CFStringRef name=CFSTR("Futura-Bold")){
   CTFontRef font=CTFontCreateWithName(name,100,nullptr);
   vector<UniChar> text;for(const char*p=ascii;*p;++p)text.push_back(static_cast<unsigned char>(*p));
   vector<CGGlyph> glyph(text.size());CTFontGetGlyphsForCharacters(font,text.data(),glyph.data(),text.size());
   vector<CGSize> adv(text.size());CTFontGetAdvancesForGlyphs(font,kCTFontOrientationHorizontal,glyph.data(),adv.data(),text.size());
   float sum=-spacing;for(auto z:adv)sum+=z.width+spacing;
   save();shift(x,y+cap);scale(w/sum,-cap/CTFontGetCapHeight(font));fill(c);
   float cursor=0;
   for(int i=0;i<int(text.size());i++){
    if(text[i]!=' '){
     CGPathRef path=CTFontCreatePathForGlyph(font,glyph[i],nullptr);
     if(path){save();shift(cursor,0);CGContextAddPath(g,path);CGContextFillPath(g);restore();CGPathRelease(path);}
    }
    cursor+=adv[i].width+spacing;
   }
   restore();CFRelease(font);
 }
 void lineOfType(const char*name,Ink c,float x,float y,float width,float height,float spacing,float slant,float arch);
 void layout();
 void coast();
 void spring();
 void pavilion();
 void sun();
 void seaBand();
 void skyBand();
 void swimmer();
 void develop(){
   for(int i=1;i<levels;i++){
    int w=W>>i,h=H>>i;
    auto&out=layer[i];out.resize(w*h*4);const auto&in=layer[i-1];
    for(int j=0;j<h;j++)for(int k=0;k<w;k++)for(int c=0;c<3;c++){
      int n=4*(j*4*w+2*k)+c;
      float a=in[n],b=in[n+4],d=in[n+8*w],e=in[n+8*w+4];
      out[(j*w+k)*4+c]=uint8_t(.5f+sqrtf(.25f*(a*a+b*b+d*d+e*e)));
    }
   }
 }
 V sample(float u,float v,int level)const{
   int w=W>>level,h=H>>level;const auto& L=layer[level];
   float q=clamp(u*w-.5f,0.f,w-1.001f),r=clamp(v*h-.5f,0.f,h-1.001f);
   int x=q,y=r;
   auto fetch=[&](int i,int j){auto p=&L[4*(w*j+i)];return rgb(p[0],p[1],p[2]);};
   return mix(mix(fetch(x,y),fetch(x+1,y),q-x),mix(fetch(x,y+1),fetch(x+1,y+1),q-x),r-y);
 }
 void expose(){
  auto& pixels=layer[0];pixels.resize(W*H*4);
  auto space=CGColorSpaceCreateDeviceRGB();
  g=CGBitmapContextCreate(pixels.data(),W,H,8,W*4,space,uint32_t(kCGImageAlphaPremultipliedLast)|uint32_t(kCGBitmapByteOrder32Big));
  CGColorSpaceRelease(space);assert(g);
  CGContextSetLineJoin(g,kCGLineJoinRound);CGContextSetLineCap(g,kCGLineCapRound);
  shift(0,H);scale(W/1500.f,-H/1310.f);
  layout();
  CGContextRelease(g);g=nullptr;
  develop();
 }
};
}
#include "letters.h"
#include "vera.h"
#include "riva.h"
