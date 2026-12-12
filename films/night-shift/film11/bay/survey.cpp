// The stops alternate open sky with dense material shots. Keep this
// separate from the master's raw RGB interface so that runtime can be broken
// down by source without starting a different process for each shot.
#define BAY_NO_ENTRY
#include "main.cpp"
#include <sys/resource.h>
int main(int argc,char**argv) {
    struct Position { int shot,frame; };
    Position path[]={{COAST,24},{COAST,120},{TERRACE,2},{TERRACE,113},
                     {TREE,0},{TREE,176},{RUN,22},{RUN,128},
                     {SURGE,34},{SURGE,169},{SURGE,203}};
    int w=argc>1?atoi(argv[1]):1998,h=(1080*w+999)/1998;
    if(w<48)return 2;
    setenv("BAY_CPU","1",1);
    auto start=std::clock();
    for(auto [i,k]:path){
        fprintf(stderr,"%s %d\n",cuts[i].name,k);
        auto mark=std::clock();
        expose(i,k,w,h);
        struct rusage u;
        getrusage(RUSAGE_SELF,&u);
        fprintf(stderr,"CPU %.4f s cumulative peak %.1f MiB\n\n",double(std::clock()-mark)/CLOCKS_PER_SEC,u.ru_maxrss/(1024.*1024));
    }
    fprintf(stderr,"Mean %.4f CPU s per frame across %zu tests.\n", double(std::clock()-start)/(CLOCKS_PER_SEC*std::size(path)),std::size(path));
}
