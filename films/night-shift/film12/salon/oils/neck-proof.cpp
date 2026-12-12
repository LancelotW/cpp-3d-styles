// A green ground makes any unpainted sliver easy to spot. Each pair
// shows the original actor at left and the oil underpainting at right.
#include "../../dog/dog.hpp"
#include "oils.hpp"
#include "neck.hpp"
#include "../base.hpp"
#include "../cues.hpp"
#include <cstdio>
#include <string>
int main(int argc,char**argv){
    for(int i=1;i<argc;i++){
        std::string s=argv[i];
        auto colon=s.find(':');if(colon==s.npos)return 2;
        Cues c;c.setup(s.substr(0,colon),std::atoi(s.c_str()+colon+1),1216,684);
        int w=520,h=460;
        const double scale=1.48;
        oils::V mid{c.p.collar.x+(c.p.shoulder.x-c.p.collar.x)*.44,c.p.collar.y+(c.p.shoulder.y-c.p.collar.y)*.54-36};
        oils::Box b{mid.x-w*.5/scale,mid.y-h*.5/scale,w/scale,h/scale};
        std::vector<unsigned char> both(w*h*6);
        std::vector<int> coverage(w*h);
        int changed=0;
        for(int k=0;k<2;k++){
            oils::Board board(b,scale);
            if(k)oils::neck(board.cg,c.p);
            dog::paint(board.cg,c.p,dog::Style::Oil);
            CGContextFlush(board.cg);
            auto* src=board.data();
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                auto p=src[x+y*board.w];
                unsigned char* pixel=&both[3*(x+w*k+y*2*w)];
                *pixel++=oils::u8(p.r+(255-p.a)*85/255);
                *pixel++=oils::u8(p.g+(255-p.a)*196/255);
                *pixel=oils::u8(p.b+(255-p.a)*133/255);
                if(!k)coverage[y*w+x]=p.a;
                else if(coverage[y*w+x]<75&&p.a>150)changed++;
            }
        }
        std::fprintf(stderr,"%s  added opaque area %.1f\n",s.c_str(),changed/(scale*scale));
        std::fwrite(both.data(),1,both.size(),stdout);
    }
}
