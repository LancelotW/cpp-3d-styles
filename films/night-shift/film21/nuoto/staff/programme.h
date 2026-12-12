#pragma once
#include "regulars.h"

namespace staff::tribuna {
// A reduced printing plate for the same folded handbill seen in the hamper.
// The small type and the diver are cut directly into the mesh of the page.
// Coordinates follow the proportions of the printer's 150 x 131 layout.
struct Programme {
    V p,x,y,z;
    float curl;
    bool close;
    static constexpr M stock{251,241,215,PAPER},red{225,62,40,PAPER},
        dark{16,47,74,PAPER},water{1,126,145,PAPER},aqua{78,190,182,PAPER},
        sun{255,213,74,PAPER},tan{247,154,78,PAPER},ivory{255,246,223,PAPER};
    V at(float u,float v,float height=0)const{
        float a=(u-75.f)/75.f,b=(65.5f-v)/65.5f;
        float sag=.0085f*a*a-.0017f*b*b+curl*.0061f*a*b;
        return p+x*(.1755f*a)+y*(.15327f*b)+z*(sag+height*.00033f);
    }
    void block(float u,float v,float w,float h,M paint,float level=2)const{
        int span=1+int(w/23.f);
        V lastL=at(u,v,level),lastR=at(u,v+h,level);
        for(int j=1;j<=span;j++){
            float a=u+w*j/span;
            V l=at(a,v,level),r=at(a,v+h,level);
            quad(lastL,l,r,lastR,paint);lastL=l;lastR=r;
        }
    }
    void stroke(float a,float b,float c,float d,float width,M paint,float layer)const{
        float dx=d-b,dy=a-c,t=width*.5f/sqrtf(dx*dx+dy*dy);
        quad(at(a+dx*t,b+dy*t,layer),at(c+dx*t,d+dy*t,layer),
             at(c-dx*t,d-dy*t,layer),at(a-dx*t,b-dy*t,layer),paint);
    }
    void fan(float u,float v,float radius,float start,float end,M paint,float depth,int steps=12)const{
        V centre=at(u,v,depth),old;
        for(int j=0;j<=steps;j++){
            float a=lerp(start,end,j/float(steps));
            V q=at(u+radius*cosf(a),v+radius*sinf(a),depth);
            if(j)tri(centre,old,q,paint);
            old=q;
        }
    }
    void text(const char* word,float x,float y,float w,float h,M colour)const{
        int count=0;while(word[count])count++;
        for(int j=0;j<count;j++){
            char c=word[j];if(c==' ')continue;
            float step=w/count;float l=x+step*(j+.051f),r=l+.871f*step;
            float t=.234f*step,dy=.198f*h,cy=y+(h-dy)*.5f;
            auto left=[&](float a,float b){block(l,y+h*a,t,h*(b-a),colour);};
            auto right=[&](float a,float b){block(r-t,y+h*a,t,h*(b-a),colour);};
            auto bar=[&](float b,float m=1.f){block(l,b,(r-l)*m,dy,colour);};
            if(c=='I'){block(.5f*(l+r-t),y,t*1.31f,h,colour);continue;}
            if(c=='Y'){
                stroke(l,y+h*.04f,(l+r)*.5f,y+h*.52f,t,colour,2);
                stroke(r,y+h*.04f,(l+r)*.5f,y+h*.52f,t,colour,2);
                block((l+r-t)*.5f,cy,t,h*.59f,colour);
                continue;
            }
            if(c=='T'){bar(y);block(.5f*(l+r-t),y,t,h,colour);continue;}
            if(c=='B'||c=='L'||c=='H'||c=='E'||c=='N'||c=='F')left(0,1);
            if(c=='N'||c=='H')right(0,1);
            if(c=='N')stroke(l+t*.48f,y+h*.073f,r-.48f*t,y+h*.924f,t,colour,2);
            if(c=='L'||c=='E'||c=='S'||c=='G')bar(y+h-dy);
            if(c=='E'||c=='S'||c=='G'||c=='F')bar(y);
            if(c=='E'||c=='S'||c=='H'||c=='F')bar(cy,.891f);
            if(c=='B'){
                bar(y,.78f);bar(cy,.86f);bar(y+h-dy,.784f);
                right(.082f,.431f);right(.55f,.913f);
            }
            if(c=='S'){left(.107f,.527f);right(.485f,.911f);}
            if(c=='G'){left(0,1);right(.404f,1);block(l+.471f*step,cy,t*1.66f,dy,colour);}
        }
    }
    void draw()const{
        // Four metres from the lens this cover occupies about eighty pixels.
        // Keep the silhouette, the two ink colours and the break in the water.
        Carve k{1};
        k.plane(10,4,[&](float u,float v){return at(u*150,v*131);},stock,.071f);
        if(close){
            for(int j:{-1,1}){
                k.seam([&](float u){return at(150*u,j<0?.41f:130.6f,-1.f);},11,.00095f,stock*.82f);
            }
        }
        block(5,4,140,45,aqua,3);
        block(5,42,140,27,water,4);
        fan(52,34,28,-pi-.201f,.201f,sun,6,14);
        block(24,39,56,3,sun,6);
        tri(at(5,35,8),at(37,43,8),at(5,43,8),dark);
        tri(at(90,42,8),at(145,32,8),at(145,44,8),dark);
        block(126,25,8,18,ivory,9);
        block(116,24,19,3,dark,10);
        block(130,12,1.3f,13,dark,10);block(131,12,8,4,red,10);
        for(int j=0;j<4;j++){
            block(32+j*3,45+j*4,31-j*4,1.6f,ivory,8);
            block(79-j*4,48+j*4,17-j*3,1.1f,aqua,8);
        }
        tri(at(74,44,9),at(83,30,9),at(83,44,9),ivory);
        fan(125,68,20,-pi,0,ivory,11);
        for(int i=0;i<5;i+=2)fan(125,68,20,-pi+.628f*i,-pi+.628f*(i+1),red,12,3);
        stroke(120,10,80,23,7,tan,10);stroke(124,14,84,25,4,red,11);
        stroke(88,22,63,30,10,dark,13);
        stroke(78,20,81,29,3.3f,ivory,14);stroke(72,22,75,30,3.3f,red,14);
        stroke(65,29,29,47,5.1f,tan,16);
        fan(56,26,5.9f,-pi,pi,tan,13,8);
        fan(55,25,6.3f,-pi-.26f,.17f,red,15,6);
        text("THE FLYING",22,74,106,12.2f,red);
        text("BELLINIS",7.9f,90,135,23.7f,dark);
        if(close){
            for(int i=0;i<3;i++){
                block(6+i*3,74+4*i,15-i*3,2,red);
                block(130,74+4*i,14-i*3,2,red);
            }
            block(7,119,136,1.1f,dark);block(8,123,53,2,dark);block(87,123,54,2,dark);
        }
    }
};
} // namespace staff::tribuna
