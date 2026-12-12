// FETCH • isolated actor tests. The five art cameras use dog.hpp directly.
// ./render MP0 1920 1080 1 0 1     draws the exact cut
// ./render MP3 960 540 25 0 25    spans it in the incoming medium
// ./render CUT3 960 540 25 0 25   changes medium at the centre frame
#include "dog.hpp"
#include <cstdio>
#include <cstdlib>
#include <string>
namespace {
void swatch(CGContextRef c,unsigned v){
    CGContextSetRGBFillColor(c,((v>>16)&255)/255.,((v>>8)&255)/255.,(v&255)/255.,1.);
}
void frame(CGContextRef ctx,int mp,double dt,bool switchMedium){
    auto cue=dog::match(mp,dt);auto p=dog::pose(cue);
    dog::Style inks[]={dog::Style::Wool,dog::Style::Miniature,dog::Style::Graphic,dog::Style::Block,dog::Style::Oil};
    auto style=inks[switchMedium&&dt<0.?(mp+4)%5:mp];
    swatch(ctx,mp==4?0xccb18b:0xf3e4bd);CGContextFillRect(ctx,CGRectMake(0,0,1920,1080));
    swatch(ctx,mp==4?0xc99565:0xe0b685);CGContextFillRect(ctx,CGRectMake(0,cue.y,1920,420));
    for(int i=-9;i<=9;i++){
        double shift=mp==4?0:std::fmod(dt*2754.,cue.g*.5);
        swatch(ctx,0x9a653e);
        CGContextFillRect(ctx,CGRectMake(cue.x+cue.g*.5*i-shift,cue.y,2,15));
    }
    dog::paint(ctx,p,style);
    auto a=dog::matchBall(mp,dt);double r=p.radius;
    swatch(ctx,dog::red);CGContextFillEllipseInRect(ctx,CGRectMake(a.x-r,a.y-r,2*r,2*r));
    if(mp==4)dog::lip(ctx,p,style);
}
}
int main(int argc,char** argv){
    if(argc!=7)return 2;
    std::string shot=argv[1];bool cut=shot.size()==4&&shot.compare(0,3,"CUT")==0;
    bool still=shot.size()==3&&shot.compare(0,2,"MP")==0;
    int index=still||cut?shot.back()-'0':-1;
    int w=std::atoi(argv[2]),h=std::atoi(argv[3]),total=std::atoi(argv[4]),start=std::atoi(argv[5]),count=std::atoi(argv[6]);
    if(index<0||index>4||w<=0||h<=0||total<1||count<1||start<0||count>total-start)return 2;
    std::vector<unsigned char> pixels(size_t(w)*h*4),raw(size_t(w)*h*3);
    CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
    auto ctx=CGBitmapContextCreate(pixels.data(),w,h,8,w*4,space,CGBitmapInfo(kCGImageAlphaPremultipliedLast)|CGBitmapInfo(kCGBitmapByteOrder32Big));
    CGColorSpaceRelease(space);if(!ctx)return 1;
    CGContextTranslateCTM(ctx,0,h);CGContextScaleCTM(ctx,w/1920.,-h/1080.);
    for(int j=0;j<count;++j){
        frame(ctx,index,(start+j-total/2)/24.,cut);
        CGContextFlush(ctx);
        for(int i=0;i<w*h;i++)for(int k=0;k<3;k++)raw[i*3+k]=pixels[i*4+k];
        if(fwrite(raw.data(),1,raw.size(),stdout)!=raw.size())return 1;
    }
    CGContextRelease(ctx);
}
