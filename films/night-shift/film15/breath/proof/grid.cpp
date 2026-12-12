// Contact print from still photographs made directly by the two C++ cameras.
#include <CoreGraphics/CoreGraphics.h>
#include <ImageIO/ImageIO.h>
#include <cstdio>
#include <cstring>
#include <vector>
int main(){
    constexpr int w=456,h=300,W=3*w,H=4*h;
    std::vector<unsigned char> pixels(W*H*4);
    CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGContextRef cell=CGBitmapContextCreate(pixels.data(),W,H,8,W*4,space,kCGBitmapByteOrder32Big|(unsigned)kCGImageAlphaNoneSkipLast);
    if(!cell)return 1;
    CGContextSetInterpolationQuality(cell,kCGInterpolationHigh);
    int index=0;
    for(int f:{-1,0,21,40,66,87,103,118,135,164,188,239}){
        char file[96];
        if(f<0)std::snprintf(file,sizeof file,"proof/previous-215.jpg");
        else std::snprintf(file,sizeof file,"proof/vigil-%d.jpg",f);
        auto url=CFURLCreateFromFileSystemRepresentation(nullptr,(const UInt8*)file,std::strlen(file),false);
        auto src=CGImageSourceCreateWithURL(url,nullptr);if(!src)return 2;
        auto image=CGImageSourceCreateImageAtIndex(src,0,nullptr);if(!image)return 3;
        CGRect rect=CGRectMake((index%3)*w,H-(1+index/3)*h,w,h);
        CGContextDrawImage(cell,rect,image);
        CGImageRelease(image);CFRelease(src);CFRelease(url);index++;
    }
    CGContextFlush(cell);CGContextRelease(cell);CGColorSpaceRelease(space);
    std::vector<unsigned char> raw(3*W*H);
    for(int i=0;i<W*H;i++)std::memcpy(raw.data()+i*3,pixels.data()+i*4,3);
    return std::fwrite(raw.data(),1,raw.size(),stdout)==raw.size()?0:4;
}
