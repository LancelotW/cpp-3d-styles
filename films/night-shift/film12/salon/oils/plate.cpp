// Inspect the painted panel at fixed magnification, before the surround.
#include "../../dog/dog.hpp"
#include "oils.hpp"
#include "../base.hpp"
#include "../cues.hpp"
#include "../portrait.hpp"
#include <sys/resource.h>

int main(int argc,char**argv){
    if(argc<7)return 2;
    int w=atoi(argv[1]),h=atoi(argv[2]);
    float left=atof(argv[3]),top=atof(argv[4]),width=atof(argv[5]);
    Canvas panel;
    Picture display;
    for(int i=6;i<argc;i++){
        std::string pose(argv[i]);
        size_t sep=pose.find(':');
        if(sep==std::string::npos)return 2;
        auto tick=std::chrono::steady_clock::now();
        Cues cu;cu.setup(pose.substr(0,sep),atoi(pose.c_str()+sep+1),w,h);
        if(width>0){
            cu.cam.set(w,h,{left+width*.5f,top+.5f*width*h/w},width);
            cu.inPicture=true;
        }
        const Camera& cam=cu.cam;
        panel.draw(cu);
        display.fresh(w,h);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V d=cam.ray(x,y);V p=projectZ(cam.origin,d,0);
            V c=panel.paint(cu,p,d,cam.scale);
            display.rgb[y*w+x]=c;
        }
        display.write(.018f);
        struct rusage usage;getrusage(RUSAGE_SELF,&usage);
        double dt=std::chrono::duration<double>(std::chrono::steady_clock::now()-tick).count();
        fprintf(stderr,"%s %.3fs, peak %.1f MiB\n",pose.c_str(),dt,usage.ru_maxrss/1048576.);
    }
}
