#pragma once
#include "capitals.h"
namespace foil::press {
// Printed in the flat before it is formed into a bag. No typefaces, sprites,
// scans or saved texture files. This is the complete printing plate.
struct Plate {
    static constexpr int W=1800,H=2640;
    using Ink=uint32_t;
    enum:Ink {jade=0x008650,enamel=0x005639,viridian=0x016946,bottle=0x023729,
              depth=0x021c1c,brass=0xcd8434,gold=0xf1c260,pale=0xffe8a4,
              ivory=0xfff3cc,claret=0x76242c,oxide=0x471621,caramel=0x9d5021};
    static constexpr int levels=6;
    array<vector<uint8_t>,levels> paper;
    void develop(){
        // Filter the gilding in linear light before reducing. This preserves
        // pinstriping in the smaller orchestral wide shot.
        for(int m=1;m<levels;m++){
            int w=W>>m,h=H>>m,full=W>>(m-1);
            paper[m].resize(w*h*4);
            const auto& src=paper[m-1];
            for(int j=0;j<h;j++)for(int i=0;i<w;i++)for(int c=0;c<3;c++){
                int at=4*(2*j*full+2*i)+c;
                int a=src[at],b=src[at+4],d=src[at+4*full],e=src[at+4*full+4];
                paper[m][4*(j*w+i)+c]=uint8_t(.5f+sqrtf(.25f*(a*a+b*b+d*d+e*e)));
            }
        }
    }
    CGContextRef g=nullptr;
    void fill(Ink k,float a=1){
        CGContextSetRGBFillColor(g,((k>>16)&255)/255.,((k>>8)&255)/255.,(k&255)/255.,a);}
    void stroke(Ink k,float w,float a=1){
        CGContextSetLineWidth(g,w);CGContextSetRGBStrokeColor(g,((k>>16)&255)/255.,((k>>8)&255)/255.,(k&255)/255.,a);}
    void save(){CGContextSaveGState(g);}
    void pop(){CGContextRestoreGState(g);}
    void shift(float x,float y){CGContextTranslateCTM(g,x,y);}
    void scale(float x,float y){CGContextScaleCTM(g,x,y);}
    void spin(float a){CGContextRotateCTM(g,a);}
    void path(const Outline&p,Ink color,float w=0,float a=1){
        CGContextBeginPath(g);CGContextAddPath(g,p.path);
        if(w){stroke(color,w,a);CGContextStrokePath(g);}
        else {fill(color,a);CGContextEOFillPath(g);}
    }
    void seal(const Outline&p,Ink color,Ink line,float w){
        CGContextBeginPath(g);CGContextAddPath(g,p.path);fill(color);stroke(line,w);
        CGContextDrawPath(g,kCGPathEOFillStroke);
    }
    void trim(const Outline&p){CGContextBeginPath(g);CGContextAddPath(g,p.path);CGContextEOClip(g);}
    void rect(float x,float y,float w,float h,Ink k,float a=1){fill(k,a);CGContextFillRect(g,CGRectMake(x,y,w,h));}
    void oval(float x,float y,float rx,float ry,Ink k,float w=0,float a=1){
        auto box=CGRectMake(x-rx,y-ry,2*rx,2*ry);
        if(w){stroke(k,w,a);CGContextStrokeEllipseInRect(g,box);}
        else{fill(k,a);CGContextFillEllipseInRect(g,box);}
    }
    void line(float x,float y,float X,float Y,Ink k,float weight,float a=1){
        CGContextBeginPath(g);CGContextMoveToPoint(g,x,y);CGContextAddLineToPoint(g,X,Y);
        stroke(k,weight,a);CGContextStrokePath(g);
    }
    void diamond(float x,float y,float rx,float ry,Ink k){
        Outline o;o.M(x,y-ry).L(x+rx,y).L(x,y+ry).L(x-rx,y).Z();path(o,k);
    }
    void star(float x,float y,float r,Ink k,int n=8,float inner=.36f,float turn=0){
        Outline o;
        for(int j=0;j<2*n;j++){
            float a=turn+pi*j/n,rr=r*(j%2?inner:1);
            float X=x+rr*cosf(a),Y=y+rr*sinf(a);
            if(!j)o.M(X,Y);else o.L(X,Y);
        }
        o.Z();path(o,k);
    }
    void scroll(float x,float y,float size,float rotation,int hand,Ink k){
        save();shift(x,y);spin(rotation);scale(hand*size,size);
        Outline a;a.M(0,0).C(48,-35,68,-96,39,-118).C(11,-138,-15,-112,-2,-91)
            .C(6,-80,18,-84,18,-94).C(18,-103,8,-103,8,-109)
            .C(8,-119,27,-122,37,-110).C(55,-89,45,-44,0,0).Z();
        path(a,k);pop();
    }
    void leaf(float x,float y,float rx,float ry,float theta,Ink k,Ink vein){
        save();shift(x,y);spin(theta);
        Outline p;p.M(0,0).C(-rx*.59f,-ry*.31f,-rx*1.08f,-ry*.57f,0,-ry)
            .C(rx*1.04f,-ry*.61f,rx*.81f,-ry*.4f,0,0).Z();
        path(p,k);
        Outline b;b.M(0,0).Q(rx*.38f,-ry*.34f,0,-ry*.92f).Q(rx*.18f,-ry*.64f,-rx*.12f,-ry*.15f).Z();
        path(b,vein);pop();
    }
    void word(bool upper){
        Outline o;o.word(upper);
        save();shift(12,24);seal(o,depth,depth,28);pop();
        for(int i=22;i>=0;i-=2){
            save();shift(i*.52f,i);
            seal(o,i>13?caramel:oxide,i>17?depth:oxide,i>17?23:22);pop();
        }
        save();shift(6,10);path(o,brass,19);pop();
        save();shift(3,5);path(o,caramel,19);pop();
        path(o,pale,17.1f);path(o,depth,10.5f);path(o,ivory);
        save();trim(o);
        float y=upper?451:763,dh=upper?235:256;
        for(int i=0;i<80;i++){
            float a=float(i)/79;
            float top=y+dh*.25f+i*3.45f;
            rect(25,top,1150,3.61f,gold,.45f*sq(a));
        }
        for(int i=0;i<18;i++){
            float b=y+dh*.74f+5.f*i;
            line(16,b,1198,b+12,brass,.86f,.12f+.013f*i);
        }
        // A second registration pass puts a light bevel on the left of each face.
        save();shift(4.4f,6.1f);path(o,brass,2.2f,.74f);pop();
        save();shift(-3.4f,-5.7f);path(o,0xffffeb,2.3f,.93f);pop();
        pop();
    }
    void field(){
        rect(0,0,1200,1760,jade);
        for(int j=0;j<37;j++){
            float x=j*39-100;
            line(x,0,x+42,1760,viridian,20,.40f);
            line(x-12,0,x+30,1760,pale,1.27f,.16f);
        }
        for(int j=0;j<120;j++){
            float a=j*2*pi/120;
            Outline o;o.M(600,779).L(600+1300*cosf(a-.011f),779+1300*sinf(a-.011f))
                .L(600+1300*cosf(a+.011f),779+1300*sinf(a+.011f)).Z();
            path(o,(j%3==0?gold:viridian),0,j%3==0?.135f:.33f);
        }
        for(float side:{-1.f,1.f}){
            save();shift(600,880);scale(1,side);
            rect(-680,718,1360,162,enamel);
            rect(-680,737,1360,10,gold);rect(-680,751,1360,4,brass);
            rect(-680,713,1360,5,pale);rect(-680,705,1360,2,gold);
            for(int i=-24;i<=24;i++){diamond(i*27,727,7,6,brass);}
            pop();
        }
    }
    void plaque(){
        // Deep green enamel grounds. Pierced margins deliberately exceed the folds.
        Outline a;a.M(600,221).C(903,221,1008,301,1052,407)
            .C(1074,461,1106,464,1148,476).Q(1186,758,1148,1059)
            .C(1104,1073,1068,1065,1048,1112).C(988,1255,839,1347,600,1347)
            .C(361,1347,212,1255,152,1112).C(132,1065,96,1073,52,1059)
            .Q(14,758,52,476).C(94,464,126,461,148,407)
            .C(192,301,297,221,600,221).Z();
        save();shift(7,14);seal(a,depth,depth,26);pop();
        seal(a,enamel,depth,22);path(a,gold,15);path(a,bottle,8);path(a,pale,3);
        save();trim(a);
        for(int i=0;i<87;i++){
            float a=i*2*pi/87;
            Outline o;o.M(600,780).L(600+885*cosf(a-.012f),780+885*sinf(a-.012f))
                .L(600+885*cosf(a+.012f),780+885*sinf(a+.012f)).Z();path(o,bottle,0,.57f);
        }
        for(int j=0;j<15;j++){
            float r=1-.011f*j;save();shift(600,780);scale(r,r);shift(-600,-780);
            path(a,j==2?gold:jade,j==2?2.2f:1.5f,j==2?.78f:.29f);pop();
        }
        pop();
    }
    void lettering(){word(true);word(false);}
    void crown();
    void potatoes();
    Plate(){
        auto& rgba=paper[0];rgba.resize(W*H*4);
        auto space=CGColorSpaceCreateDeviceRGB();
        g=CGBitmapContextCreate(rgba.data(),W,H,8,W*4,space,uint32_t(kCGImageAlphaPremultipliedLast)|uint32_t(kCGBitmapByteOrder32Big));
        CGColorSpaceRelease(space);assert(g);
        CGContextSetLineJoin(g,kCGLineJoinRound);CGContextSetLineCap(g,kCGLineCapRound);
        shift(0,H);scale(W/1200.f,-H/1760.f);
        field();plaque();crown();potatoes();lettering();
        CGContextRelease(g);g=nullptr;develop();
    }
    V level(float u,float v,int m)const{
        int w=W>>m,h=H>>m;
        float x=sat(u)*(w-1),y=sat(v)*(h-1);
        int i=min(w-2,int(x)),j=min(h-2,int(y));float a=x-i,b=y-j;
        auto pt=[&](int x,int y){auto p=&paper[m][(x+y*w)*4];return V(p[0],p[1],p[2]);};
        return mix(mix(pt(i,j),pt(i+1,j),a),mix(pt(i,j+1),pt(i+1,j+1),a),b)*(1/255.f);
    }
    V pigment(float u,float v,float px,float cosine)const{
        float lod=clamp(log2f(9.39f/(max(.11f,px)*sqrtf(max(.18f,cosine)))),0.f,float(levels-1));
        int m=min(levels-2,int(lod));
        return mix(level(u,v,m),level(u,v,m+1),lod-m);
    }
};
#include "intaglio.h"
inline const Plate& plate(){static const Plate p;return p;}
}
