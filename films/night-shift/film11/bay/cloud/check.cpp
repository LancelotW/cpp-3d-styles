#define main production_main
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#include "../main.cpp"
#pragma clang diagnostic pop
#undef main
#include <ctime>
int main(int argc,char** argv){
    int w=atoi(argv[1]);int h=roundf(w/1.85f);
    for(int n=2;n<argc;n++){
        float s=atof(argv[n]);int shot=s<15?COAST:s<31?TERRACE:s<57?TREE:s<65?RUN:SURGE;
        int index=int(roundf(24*(s-cuts[shot].first)));
        std::clock_t t=clock();
        expose(shot,index,w,h);
        fprintf(stderr,"%.3f total %.4f CPU\n",s,float(clock()-t)/CLOCKS_PER_SEC);
    }
}
