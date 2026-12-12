#pragma once
#include "stage.h"

namespace coast {
// A single, generously tracked line in the high, empty blue. The glyphs are
// real letter outlines. There are no raster plates or external title assets.
struct Credit{
    int w,h,y0;
    Mask ink,shadow;
    void prepare(int width,int height){
        w=width;h=height;y0=int(height*.1417f);
        int band=max(20,int(h*.141f));
        ink=Mask(w,band);shadow=Mask(w,band);
        int scale=3,ww=w*scale,hh=band*scale;
        vector<unsigned char> image(size_t(ww)*hh);
        auto space=CGColorSpaceCreateDeviceGray();
        auto ctx=CGBitmapContextCreate(image.data(),ww,hh,8,ww,space,kCGImageAlphaNone);
        auto name=CFSTR("Baskerville");
        auto text=CFSTR("A ROOM OF ONE\u2019S OWN");
        int n=int(CFStringGetLength(text));
        vector<UniChar> ch(n);
        vector<CGGlyph> glyph(n);
        vector<CGSize> advance(n);
        vector<CGPoint> origins(n);
        CFStringGetCharacters(text,CFRangeMake(0,n),ch.data());
        double point=ww*.0275;
        auto font=CTFontCreateWithName(name,point,nullptr);
        CTFontGetGlyphsForCharacters(font,ch.data(),glyph.data(),n);
        CTFontGetAdvancesForGlyphs(font,kCTFontOrientationHorizontal,glyph.data(),advance.data(),n);
        double cursor=0;
        for(int i=0;i<n;i++){
            origins[i].x=cursor;
            origins[i].y=hh*.5-CTFontGetCapHeight(font)*.5;
            double bonus=ch[i]==32?.079:0;
            double spacing=.186+bonus;
            if(i+1<n&&(ch[i+1]==0x2019||ch[i]==0x2019))spacing=.035;
            if(i+1==n)spacing=0;
            cursor+=advance[i].width+point*spacing;
        }
        for(auto&at:origins)at.x+=(ww-cursor)*.5;
        CGContextSetGrayFillColor(ctx,1,1);
        CGContextSetShouldAntialias(ctx,true);
        CTFontDrawGlyphs(font,glyph.data(),origins.data(),n,ctx);
        CFRelease(font);CGContextRelease(ctx);CGColorSpaceRelease(space);
        for(int y=0;y<band;y++)for(int x=0;x<w;x++){
            int sum=0;
            for(int j=0;j<scale;j++)for(int i=0;i<scale;i++)sum+=image[size_t(y*scale+j)*ww+x*scale+i];
            ink(x,y)=sum/(255.f*scale*scale);
        }
        int r=max(2,int(w*.0027f));Mask tmp=ink;
        float a=1.f/(2*r+1);
        for(int y=0;y<band;y++)for(int x=r;x<w-r;x++){
            float sum=0;
            for(int i=-r;i<=r;i++)sum+=ink(x+i,y);tmp(x,y)=sum*a;
        }
        for(int y=r;y<band-r;y++)for(int x=0;x<w;x++){
            float sum=0;
            for(int i=-r;i<=r;i++)sum+=tmp(x,y+i);
            shadow(x,y)=min(.568f,sum*a*1.35f);
        }
    }
    void print(Pic&p,float s){
        float opacity=ss(8.88f,9.31f,s)*ss(12.825f,12.389f,s);if(opacity<=0)return;
        if(ink.w!=p.w||p.h!=h)prepare(p.w,p.h);
        V white=V(6.62f,5.734f,3.99f);
        for(int y=0;y<ink.h;y++)for(int x=0;x<w;x++){
            int k=y+y0-ink.h/2;if(k<0||k>=h)continue;
            float dark=shadow.at(x,y-max(1,int(w*.00094f)))*opacity;
            V &c=p(x,k);c*=1-dark*.74f;
            float a=ink(x,y)*opacity;
            c=mix(c,white,a/(1+4.26f*(1-a)));
        }
    }
};
inline void filmTitle(Pic&picture,float seconds){
    static Credit type;
    type.print(picture,seconds);
}
}
