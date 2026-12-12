#pragma once
#include "bristle.hpp"
#include "carpet.hpp"
#include "swifts.hpp"
namespace oils {
struct Passage {
    // Neighbouring boards overlap by a narrow strip. Paint at the far
    // edge is cropped off after the bristles have crossed the join.
    static constexpr int span=2144,tiles=8,rim=26;
    Panel walls[tiles],floor[tiles];
    void sheet(Panel& pic,int i,bool rug){
        Box b{i*double(span)-rim,rug?927.:-10.,span+2.*rim,rug?880.:1005.};
        double scale=i==0?2.18:1.225;
#ifdef OIL_STUDY
        scale*=.60;
#endif
        Board board(b,scale);
        Pen p(board.cg,b);
        if(rug)rug::pavement(p);
        else arcade(p);
        board.scumble(rug?.81:1.35,rug?1.08:1.33,i?2:3);
        if(rug){
            RGBA* px=board.data();
            std::vector<int> shift(board.w);
            for(int x=0;x<board.w;x++)shift[x]=int(4*sin((b.x+x/scale)*.26)+2.78*cos((b.x+x/scale)*.19));
            Rand q(7714+i*109);
            for(int y=int((1013-b.y)*scale);y<board.h&&y<int((1553-b.y)*scale);y++){
                int pitch=int(y*3./scale),wr=4*(int(q.bits()&3)-1);
                for(int x=0;x<board.w;x++){
                    int row=pitch+(shift[x]>>2);
                    int k=(row&3)==0?-8:((row&3)==2?5:0);
                    k+=wr+int(q.bits()&15)-8;
                    auto& v=px[y*board.w+x];
                    v.r=u8(v.r+k);v.g=u8(v.g+k);v.b=u8(v.b+(k>>1));
                }
            }
        }
        pic.adopt(board);
    }
    void show(CGContextRef cg,double time,double lens){
        auto rect=CGContextGetClipBoundingBox(cg);
        double x0=rect.origin.x,x1=x0+rect.size.width;
        double move=.076*max(0.,lens-1260.)*step(14.43,15.01,time)*step(19,18,time);
        auto live=[&](int i,double x){
            return (i+1)*span+x+8>x0&&i*span+x-8<x1;
        };
        for(int i=0;i<tiles;i++){
            if(!live(i,move))walls[i].clear();
            if(!live(i,0))floor[i].clear();
        }
        for(bool carpet:{false,true}){
            double offset=carpet?0:move;
            if(carpet&&CGRectGetMaxY(rect)<940)continue;
            if(!carpet&&CGRectGetMinY(rect)>960)continue;
            for(int i=0;i<tiles;i++)if(live(i,offset)){
                auto& pic=carpet?floor[i]:walls[i];
                if(!pic.image)sheet(pic,i,carpet);
                CGContextSaveGState(cg);
                CGContextClipToRect(cg,CGRectMake(i*double(span)+offset-1.5,carpet?940.:-6.,span+3.,carpet?860.:1000.));
                pic.draw(cg,{offset,0});
                CGContextRestoreGState(cg);
            }
        }
        swifts::departing(cg,time,move);
    }
};
} // namespace oils
