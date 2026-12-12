#pragma once
#include "paintbox.hpp"
namespace oils {
// All paint is made in memory from the paths in these headers. The broad
// colouring is laid in first. Later passes pick up colour from the same
// wet surface, following its contours with a raking, split-bristled brush.
struct RGBA {uint8_t r,g,b,a;};
inline uint8_t u8(int v){return uint8_t(min(255,max(0,v)));}
inline int light(RGBA p){return (p.r+2*p.g+p.b)>>2;}
struct Board {
    CGContextRef cg;
    Box b;double density;int w,h;
    Board(Box bounds,double scale):b(bounds),density(scale),w(max(2,int(ceil(b.w*scale)))),h(max(2,int(ceil(b.h*scale)))){
        cg=CGBitmapContextCreate(nullptr,w,h,8,w*4,space(),kCGImageAlphaPremultipliedLast|uint32_t(kCGBitmapByteOrder32Big));
        CGContextTranslateCTM(cg,0,h);
        CGContextScaleCTM(cg,density,-density);
        CGContextTranslateCTM(cg,-b.x,-b.y);
    }
    Board(const Board&)=delete;
    Board& operator=(const Board&)=delete;
    ~Board(){CGContextRelease(cg);}
    RGBA* data(){return reinterpret_cast<RGBA*>(CGBitmapContextGetData(cg));}
    void scumble(double brush=1,double strength=1,int layers=3) {
        CGContextFlush(cg);
        RGBA* target=data();
        if(!layers)return;
        std::vector<RGBA> under(size_t(w)*h);
        // Cell centres are registered to the picture and continue across
        // the joins between sections of the long gallery.
        const double spacing[]={10.7,4.15,1.88};
        for(int grade=0;grade<layers;grade++) {
            std::memcpy(under.data(),target,size_t(w)*h*4);
            const double grid=spacing[grade]*brush;
            int safety=max(1,int(density*grid*.41));
            int x0=int(floor(b.x/grid))-1,y0=int(floor(b.y/grid))-1;
            int x1=int(ceil(b.right()/grid))+1,y1=int(ceil(b.bottom()/grid))+1;
            for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
                Rand roll(uint32_t(i)*0x8da6b343u+uint32_t(j)*0xd8163841u+0x7b1dcdafu*uint32_t(grade+1));
                int x=lrint(((i+roll())*grid-b.x)*density);
                int y=lrint(((j+roll())*grid-b.y)*density);
                if(x<safety||y<safety||x+safety>=w||y+safety>=h)continue;
                const RGBA* at=&under[y*w+x];
                RGBA paint=*at;
                if(paint.a<246)continue;
                auto tone=[&](int dx,int dy){return light(at[(dy*w+dx)*safety]);};
                double dx=(tone(1,0)-tone(-1,0))*2+tone(1,-1)-tone(-1,-1)+tone(1,1)-tone(-1,1);
                double dy=(tone(0,1)-tone(0,-1))*2+tone(-1,1)-tone(-1,-1)+tone(1,1)-tone(1,-1);
                double contrast=std::abs(dx)+std::abs(dy);
                double direction=.67*sin(.014*i+.016*j)+.54*sin(.025*(j-i))+.21*cos(.19*i);
                if(contrast>19)direction=atan2(dx,-dy);
                double turn=roll(-.22,.22)+roll(-.73,.73)*(contrast<22);
                V v=polar(direction+turn);
                bool flat=abs(v.x)>abs(v.y);
                double major=flat?abs(v.x):abs(v.y),slope=flat?v.y/v.x:v.x/v.y;
                double width=max(.65,density*grid*roll(.168,.594));
                double length=density*grid*roll(.67,2.21)*(contrast>130?.72:1.);
                int m=int(length*major+.5);
                double bend=roll(-.51,.51)*width;
                double load=roll(.17,.51)*strength*(grade==0?.69:grade==1?1.:.87);
                double seek=roll(-1.,1.),warm=roll(-1.,1.);
                int base=light(paint);
                int delta=int(seek*(base*.066+6.2));
                int red=paint.r+delta+int(warm*5),green=paint.g+delta,blue=paint.b+delta-int(warm*5);
                double split=roll(-.8,.77);
                double k1=roll(.37,.61);
                int off=int(roll()*9.);
                for(int l=-m;l<=m;l++){
                    double t=l/double(max(1,m));
                    double pressure=(1-t*t)*(1+.29*t);
                    double widthHere=width*(.28+.72*pressure)/major;
                    double shift=slope*l+pressure*bend;
                    int a=int(floor(shift-widthHere)),z=int(ceil(shift+widthHere));
                    for(int r=a;r<=z;r++){
                        int px=x+(flat?l:r),py=y+(flat?r:l);
                        if(unsigned(px)>=unsigned(w)||unsigned(py)>=unsigned(h))continue;
                        RGBA& dst=target[py*w+px];
                        if(dst.a<246)continue;
                        double normal=(r-shift)/widthHere;
                        double p=1.-normal*normal;
                        if(p<=0)continue;
                        int high=int((normal*width)+21+off);
                        int comb=((high*high*29+high*73+off)&15);
                        double grooves=comb<3?.46:comb<6?.70:1.;
                        if(abs(normal-split)<.12)grooves*=.44;
                        int difference=abs(base-light(dst));
                        double value=(difference>87?.25:difference>45?.52:1.);
                        int weight=int(255*min(.95,load*(k1+p*.70)*pressure*grooves*value));
                        int ridge=(normal<-.53&&normal>-.88)?(grade>0?15:8):normal>.73?-6:0;
                        dst.r=u8(dst.r+((red+ridge-int(dst.r))*weight>>8));
                        dst.g=u8(dst.g+((green+ridge-int(dst.g))*weight>>8));
                        dst.b=u8(dst.b+((blue+ridge-int(dst.b))*weight>>8));
                    }
                }
            }
        }
        // Small deviations of the loaded filbert through the ground. A
        // shared displacement for all colours keeps even the lace intact.
        std::memcpy(under.data(),target,size_t(w)*h*4);
        // Register these displacements to the painting, even when a
        // cropped panel tracks an animal and changes sampling density.
        const double pitch=3.71*brush;
        int col=int(floor(b.x/pitch)),row=int(floor(b.y/pitch));
        int cols=int(ceil(w/(pitch*density)))+3;
        int rows=int(ceil(h/(pitch*density)))+3;
        std::vector<std::array<int,2>> field(rows*cols);
        int distance=int(245*density*brush);
        for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
            Rand warp(86101u+uint32_t(col+i)*0x1f1f1f1fu+uint32_t(row+j)*0xc2b2ae3du);
            field[j*cols+i]={int(warp(-distance,distance)),int(warp(-distance,distance))};
        }
        auto phase=[&](double v,int i,int start){
            return int(floor(((v+i/density)/pitch-start)*256.));
        };
        std::vector<int> xcoord(w);
        for(int i=0;i<w;i++)xcoord[i]=max(0,phase(b.x,i,col));
        for(int j=0;j<h;j++){
            int ycoord=max(0,phase(b.y,j,row));
            int ty=ycoord>>8,fy=ycoord&255;
            int fineY=int(29*sin((j/density+b.y)*.819));
            for(int i=0;i<w;i++){
                int tx=xcoord[i]>>8,fx=xcoord[i]&255;
                const auto* a=&field[ty*cols+tx];
                auto adjust=[&](int k){
                    int l=a[0][k]*(256-fy)+a[cols][k]*fy,r=a[1][k]*(256-fy)+a[cols+1][k]*fy;
                    return (l*(256-fx)+r*fx)>>16;
                };
                int xx=std::clamp(i*256+adjust(0)+fineY,0,256*(w-1)-1);
                int yy=std::clamp(j*256+adjust(1),0,256*(h-1)-1);
                int x=xx>>8,y=yy>>8;
                int ax=xx&255,ay=yy&255;
                const auto* t=&under[y*w+x];
                RGBA& dst=target[j*w+i];
                auto bilinear=[&](uint8_t RGBA::*channel){
                    int l=t[0].*channel*(256-ax)+t[1].*channel*ax;
                    int r=t[w].*channel*(256-ax)+t[w+1].*channel*ax;
                    return uint8_t((l*(256-ay)+r*ay+32768)>>16);
                };
                uint8_t alpha=bilinear(&RGBA::a);
                dst={min(alpha,bilinear(&RGBA::r)),min(alpha,bilinear(&RGBA::g)),
                     min(alpha,bilinear(&RGBA::b)),alpha};
            }
        }
    }
};
struct Panel{
    Box b{};CGImageRef image=nullptr;
    Panel()=default;
    Panel(const Panel&)=delete;
    Panel& operator=(const Panel&)=delete;
    Panel(Panel&& p):b(p.b),image(std::exchange(p.image,nullptr)){}
    Panel& operator=(Panel&& p){
        clear();b=p.b;image=std::exchange(p.image,nullptr);return *this;
    }
    void clear(){if(image)CGImageRelease(image);image=nullptr;}
    ~Panel(){clear();}
    void adopt(Board& board){
        clear();b=board.b;
        b.w=board.w/board.density;b.h=board.h/board.density;
        image=CGBitmapContextCreateImage(board.cg);
    }
    void draw(CGContextRef cg,V d={})const{
        if(!image)return;
        CGContextSaveGState(cg);
        CGContextTranslateCTM(cg,b.x+d.x,b.bottom()+d.y);
        CGContextScaleCTM(cg,1,-1);
        CGContextDrawImage(cg,CGRectMake(0,0,b.w,b.h),image);
        CGContextRestoreGState(cg);
    }
};
} // namespace oils
