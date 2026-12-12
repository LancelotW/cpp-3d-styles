#pragma once
#include <CoreText/CoreText.h>
#include "edition.h"
namespace edition::wood {
struct Engraving{
 Pixels source;
 CGImageRef print=nullptr;
 Engraving(){
  constexpr int W=1944,H=1296;
  source=edition::make(W,H,'D',false);
  auto s=CGColorSpaceCreateDeviceRGB();
  auto p=CGDataProviderCreateWithData(nullptr,source.data(),source.size(),nullptr);
  print=CGImageCreate(W,H,8,24,W*3,s,kCGImageAlphaNone,p,nullptr,true,kCGRenderingIntentDefault);
  CGDataProviderRelease(p);CGColorSpaceRelease(s);
 }
 ~Engraving(){CGImageRelease(print);}
};
inline void lettering(Ctx c,double x,double y,CFStringRef fontName,double size,double letterspace,double width=0){
 CTFontRef face=CTFontCreateWithName(fontName,size,nullptr);
 CFNumberRef tracking=CFNumberCreate(nullptr,kCFNumberDoubleType,&letterspace);
 const void*keys[]={kCTFontAttributeName,kCTKernAttributeName};
 const void*vals[]={face,tracking};
 auto attrs=CFDictionaryCreate(nullptr,keys,vals,2,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
 auto copy=CFAttributedStringCreate(nullptr,CFSTR("Second Impression"),attrs);
 CTLineRef text=CTLineCreateWithAttributedString(copy);
 auto runs=CTLineGetGlyphRuns(text);auto outlines=CGPathCreateMutable();
 for(CFIndex i=0;i<CFArrayGetCount(runs);++i){
  CTRunRef run=(CTRunRef)CFArrayGetValueAtIndex(runs,i);
  auto n=CTRunGetGlyphCount(run);std::vector<CGGlyph> glyphs(n);std::vector<CGPoint> positions(n);
  CTRunGetGlyphs(run,CFRangeMake(0,0),glyphs.data());CTRunGetPositions(run,CFRangeMake(0,0),positions.data());
  for(int j=0;j<n;j++){
   CGAffineTransform local=CGAffineTransformMakeTranslation(positions[j].x,positions[j].y);
   auto path=CTFontCreatePathForGlyph(face,glyphs[j],&local);
   if(path){CGPathAddPath(outlines,nullptr,path);CGPathRelease(path);}
  }
 }
 CGRect bounds=CGPathGetPathBoundingBox(outlines);
 double k=width>0?width/bounds.size.width:1;
 push(c);shift(c,x,y);scale(c,k,-k);shift(c,-CGRectGetMidX(bounds),-CGRectGetMidY(bounds));
 fill(c,0x1b2c36);CGContextAddPath(c,outlines);solid(c);pop(c);
 CGPathRelease(outlines);CFRelease(text);CFRelease(copy);CFRelease(attrs);CFRelease(tracking);CFRelease(face);
}
inline Pixels folio(View v){
 static const Engraving e;
 double u=driftin(-.25,1.82,v.t),rest=sm(.13,3.41,v.t);
 v.z=1.+.744*(1.-u)+.036*(1-rest);v.y=mix(437,600,u);v.x=900;v.roll=-.0039*(1-u);
 v.live=v.wind=v.time=0;
 Layer board(v.w,v.h);Ctx c=board.cg;
 wash(c,0xefdfbf,0xf4e8d2,0,1200);
 push(c);v.project(c);
 double x=900,y=437,w=942,h=942*2./3.;
 push(c);clip(c,x-w*.5+16.27,y-h*.5+16.23,w-32.62,h-32.55);
 shift(c,x,y);scale(c,1,-1);
 CGContextSetInterpolationQuality(c,kCGInterpolationHigh);
 CGContextDrawImage(c,CGRectMake(-w*.5,-h*.5,w,h),e.print);
 pop(c);
 lettering(c,900,884,CFSTR("Baskerville"),119.,1.12,953.);
 sealmark(c,900,1039,57);
 pop(c);
 strands(c,v);
 return surface(board,v);
}
}
