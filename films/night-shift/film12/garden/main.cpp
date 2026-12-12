#include "leaf.hpp"
int main(int argc,char **argv){
    using namespace album;
    if(argc!=7||strcmp(argv[1],"stairs")){fprintf(stderr,"usage: render stairs WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<1||h<1||n!=384||first<0||count<1||first+count>n)return 2;
    int ss=4;
    if(const char*v=std::getenv("GARDEN_SS"))ss=std::clamp(atoi(v),1,4);
    page.create(w,h,ss);
    for(int i=first;i<first+count;i++){
       auto start=std::chrono::steady_clock::now();
       cam.set(i);scene();
       auto stop=std::chrono::steady_clock::now();
       if(!paper.emit())return 1;
       auto end=std::chrono::steady_clock::now();
       if(std::getenv("GARDEN_BENCH"))fprintf(stderr,"Garden %3d drawing %.3f paper %.3f\n",i,std::chrono::duration<double>(stop-start).count(),std::chrono::duration<double>(end-stop).count());
    }
    return fflush(stdout)==0?0:1;
}
