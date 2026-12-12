#pragma once
#include "raster.hpp"
#include "camera.hpp"
#include <CoreText/CoreText.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
namespace salone::edition {
// The label is printed in two inks. Glyphs share real font advances,
// kerning and baselines on one fixed sheet of 169 × 97 mm. The four
// cut edges, bracket and bronze lip are separate physical objects.
struct PlateInk {
    struct Mip {int w,h; std::vector<unsigned char> values;};
    std::vector<Mip> layers;
    CGContextRef press=nullptr;
    static constexpr int dpiMM=24;
    PlateInk(){
        int w=int(dpiMM*cardW),h=int(dpiMM*cardH);
        layers.push_back({w,h,std::vector<unsigned char>(size_t(w)*h)});
        auto grey=CGColorSpaceCreateDeviceGray();
        press=CGBitmapContextCreate(layers[0].values.data(),w,h,8,w,grey,kCGImageAlphaNone);
        CGColorSpaceRelease(grey);
        CGContextSetShouldAntialias(press,true);CGContextSetShouldSmoothFonts(press,false);
        CGContextSetAllowsFontSubpixelPositioning(press,true);
        CGContextSetAllowsFontSubpixelQuantization(press,false);
        CGContextSetTextDrawingMode(press,kCGTextFill);
    }
    PlateInk(const PlateInk&)=delete;
    ~PlateInk(){if(press)CGContextRelease(press);}
    void bake(){
        CGContextFlush(press);CGContextRelease(press);press=nullptr;
        for(int i=1;i<7;i++){
            const auto& old=layers.back();int w=old.w/2,h=old.h/2;
            Mip q{w,h,std::vector<unsigned char>(w*h)};
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                size_t k=2*(x+old.w*y);auto a=old.values.data()+k;
                q.values[x+y*w]=(a[0]+a[1]+a[old.w]+a[old.w+1]+2)/4;
            }
            layers.push_back(std::move(q));
        }
    }
    static CFStringRef latin(const char* value){return CFStringCreateWithCString(nullptr,value,kCFStringEncodingUTF8);}
    float line(const char* words,const char* postscript,float em,float x,float baseline,float track=0,float grey=1,bool right=false){
        auto text=latin(words),name=latin(postscript);
        auto face=CTFontCreateWithName(name,em*dpiMM,nullptr);
        if(getenv("NAPOLI_TYPE")){
            auto picked=CTFontCopyPostScriptName(face);
            if(!CFEqual(picked,name))std::fprintf(stderr,"Font substitution for %s\n",postscript);
            CFRelease(picked);
        }
        float kern=track*dpiMM;
        auto spacing=CFNumberCreate(nullptr,kCFNumberFloatType,&kern);
        const void* keys[]={kCTFontAttributeName,kCTKernAttributeName,kCTForegroundColorFromContextAttributeName};
        const void* values[]={face,spacing,kCFBooleanTrue};
        auto specification=CFDictionaryCreate(nullptr,keys,values,3,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
        auto copy=CFAttributedStringCreate(nullptr,text,specification);
        auto row=CTLineCreateWithAttributedString(copy);
        float width=CTLineGetTypographicBounds(row,nullptr,nullptr,nullptr)/dpiMM;
        if(right)x-=width;
        CGRect bound=CTLineGetBoundsWithOptions(row,kCTLineBoundsUseGlyphPathBounds);
        if(getenv("NAPOLI_TYPE"))fprintf(stderr," %.2f..%.2f, baseline %.2f top %.2f  %s\n",x,x+width,baseline,baseline-(bound.origin.y+bound.size.height)/dpiMM,words);
        if(x<0||x+width>cardW-.7f)std::abort();
        CGContextSetGrayFillColor(press,grey,1);
        CGContextSetTextPosition(press,x*dpiMM,(cardH-baseline)*dpiMM);
        CTLineDraw(row,press);
        CFRelease(row);CFRelease(copy);CFRelease(specification);CFRelease(spacing);CFRelease(face);CFRelease(text);CFRelease(name);
        return x+width;
    }
    void rule(float x,float y,float width,float height,float grey=1){
        CGContextSetGrayFillColor(press,grey,1);
        CGContextFillRect(press,CGRectMake(dpiMM*x,dpiMM*(cardH-y-height),width*dpiMM,height*dpiMM));
    }
    float hit(int i,float x,float y)const{
        const Mip& q=layers[i];
        float tx=std::clamp(x*dpiMM/(1<<i)-.5f,0.f,q.w-1.001f);
        float ty=std::clamp(y*dpiMM/(1<<i)-.5f,0.f,q.h-1.001f);
        int u=int(tx),v=int(ty);
        auto a=q.values.data()+u+q.w*v;
        return mix(mix(a[0],a[1],tx-u),mix(a[q.w],a[q.w+1],tx-u),ty-v)*(1.f/255);
    }
    float read(float x,float y,float footprint)const{
        float q=std::clamp(log2f(std::max(1.f,footprint*dpiMM*.745f)),0.f,5.999f);
        int i=int(q);return mix(hit(i,x,y),hit(i+1,x,y),q-i);
    }
};
struct Catalogue {
    PlateInk black,red;
    Catalogue(){
        red.line("ERCOLANO","AvenirNext-DemiBold",4.85f,10.8f,11.64f,.545f);
        black.line("79 d.C.","AvenirNext-Medium",4.8f,45.95f,11.64f,.106f,1);
        black.line("HERCULANEUM","AvenirNext-Medium",4.68f,96.74f,11.64f,.421f,1);
        black.line("AD 79","AvenirNext-Medium",4.8f,143.21f,11.64f,.152f,1);
        red.rule(11.1f,15.73f,146.8f,.249f,.93f);
        black.line("Pane carbonizzato","Baskerville-SemiBold",14.95f,10.48f,32.30f,-.123f);
        black.line("Carbonised loaf","Baskerville-Italic",12.53f,10.64f,45.01f,-.076f,1);
        black.line("Il bollo reca il nome di Celer, uno schiavo.","AvenirNext-Medium",6.71f,11.12f,57.67f,-.027f,1);
        auto x=black.line("The stamp names","AvenirNext-Medium",8.21f,10.98f,68.52f,-.074f,1);
        black.line("an enslaved man.","AvenirNext-Medium",8.21f,11.12f,78.18f,-.061f,1);
        red.line("Celer,","AvenirNext-DemiBold",8.89f,x+2.23f,68.52f,-.077f);
        black.rule(11.1f,83.29f,146.8f,.205f,.438f);
        black.line("MANN","Baskerville-SemiBold",6.31f,10.77f,91.11f,-.203f);
        black.line("Inv. 84596","AvenirNext-Medium",5.18f,157.85f,90.94f,.141f,1,true);
        black.bake();red.bake();
    }
    V stock(V p,float pixel)const{
        auto f=cardFace().local(p);
        float x=cardW*.5f+f.x,y=cardH*.5f-f.y;
        float k=black.read(x,y,pixel),a=red.read(x,y,pixel);
        // Wove stock seen at a scale where a 140-micron fibre can
        // occupy a pixel. Slow colour variation and small pulp inclusions
        // affect only reflectance, never the outlines of the type.
        float coarse=grain(x*.164f+.135f*y,y*.249f,872);
        float warp=.954f+.078f*coarse+.017f*(grain(x*.593f,y*.811f,76)-.5f);
        float tooth=0,straw=0,scuff=0;
        if(pixel<.81f){
            float resolve=smooth(.81f,.24f,pixel);
            float q=grain(x*5.923f,y*7.311f,92);
            float f=grain(x*3.7f+y*2.47f,y*12.57f,11);
            float speck=smooth(.914f,.987f,grain(x*6.57f,y*6.85f,516));
            tooth=((q-.5f)*.118f+(f-.5f)*.064f)*resolve;
            straw=resolve*(.062f*speck+.063f*smooth(.922f,.994f,q));
            scuff=resolve*sq(smooth(.783f,.977f,f));
        }
        float thread=(grain(x*1.211f,y*14.67f,146)-.5f)*.023f;
        float edge=std::min({x,y,cardW-x,cardH-y});
        float age=pulse(edge,0,2.55f)*(.262f+.738f*grain(x*.61f,y*.75f,56));
        float tone=pulse(edge,0,.288f)*(.64f+.36f*grain(x*3.f,y*5.21f,63));
        V surface(.734f,.696f,.591f);
        surface*=V(warp+tooth+thread)-V(.087f,.118f,.164f)*age-V(1.1f,1.21f,1.47f)*straw-V(.029f,.037f,.049f)*scuff-V(.186f,.221f,.27f)*tone;
        float inkgrain=1+1.03f*tooth+.82f*thread+.45f*straw;
        return mix(mix(surface,V(.0063f,.0066f,.0073f)*inkgrain,k),V(.195f,.025f,.0112f)*inkgrain,a);
    }
};
inline const Catalogue& stock(){static const Catalogue print;return print;}
}
