// Package a single RGB24 exposure, rendered directly from the camera's C++ source.
#include <ImageIO/ImageIO.h>
#include <CoreGraphics/CoreGraphics.h>
#include <cstdlib>
#include <cstdio>
#include <vector>
#include <cstring>
int main(int argc, char** argv) {
    if (argc!=4) return 1;
    const size_t w=atoi(argv[1]), h=atoi(argv[2]);
    std::vector<unsigned char> buf(3*w*h);
    if(fread(buf.data(),1,buf.size(),stdin)!=buf.size() || fgetc(stdin)!=EOF) return 2;
    auto src=CGDataProviderCreateWithData(nullptr,buf.data(),buf.size(),nullptr);
    auto space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto pic=CGImageCreate(w,h,8,24,3*w,space,(CGBitmapInfo)kCGImageAlphaNone,src,nullptr,false,kCGRenderingIntentDefault);
    auto url=CFURLCreateFromFileSystemRepresentation(nullptr,(const UInt8*)argv[3],strlen(argv[3]),false);
    auto out=CGImageDestinationCreateWithURL(url,CFSTR("public.jpeg"),1,nullptr);
    auto options=CFDictionaryCreateMutable(nullptr,1,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
    float level=.975;
    auto quality=CFNumberCreate(nullptr,kCFNumberFloatType,&level);
    CFDictionarySetValue(options,kCGImageDestinationLossyCompressionQuality,quality);
    CGImageDestinationAddImage(out,pic,options);
    bool ok=CGImageDestinationFinalize(out);
    CFRelease(quality);CFRelease(options);CFRelease(out);CFRelease(url);
    CGImageRelease(pic);CGColorSpaceRelease(space);CGDataProviderRelease(src);
    return !ok;
}
