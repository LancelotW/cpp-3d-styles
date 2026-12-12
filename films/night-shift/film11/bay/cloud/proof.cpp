#include "../camera.h"
#include "cloud.h"
#include <ctime>
int main(int argc,char** argv){
    int w=atoi(argv[1]);int h=roundf(w/1.85f);
    for(int n=2;n<argc;n++){
        float s=atof(argv[n]);int shot=s<15?COAST:s<31?TERRACE:s<57?TREE:s<65?RUN:SURGE;
        float begin[]={7,24,47,57,71},duration[]={8,7,10,8,9};
        int index=int(roundf(24*(s-begin[shot])));s=begin[shot]+index/24.f;
        float t=float(index)/(duration[shot]*24-1);
        Camera c=camera(shot,w,h,s,t);
        Stage g(c,s,shot,t,0);
        Frame f(w,h);
        std::clock_t a=clock();Weather sky(g);std::clock_t b=clock();
        sky.composite(f);
        std::clock_t e=clock();fprintf(stderr,"%.3f  •  %.4f setup, %.4f sky, %.4f total CPU\n",s,float(b-a)/CLOCKS_PER_SEC,float(e-b)/CLOCKS_PER_SEC,float(e-a)/CLOCKS_PER_SEC);
        vector<unsigned char> pix(size_t(w)*h*3);
        for(int j=0;j<w*h;j++){
            V rgb=f.color[j];
            for(int k=0;k<3;k++){
                float v=max(0.f,rgb[k]);
                float v1=v<=.52f?v:.52f+.48f*(1.f-expf(-2.08333f*(v-.52f)));
                pix[3*j+k]=(unsigned char)(.5f+255.f*powf(sat(v1),.477f));
            }
        }
        fwrite(pix.data(),1,pix.size(),stdout);
    }
}
