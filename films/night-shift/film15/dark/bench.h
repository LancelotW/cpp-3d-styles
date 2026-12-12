#pragma once
#include <ctime>
struct Bench {
    bool on=bool(getenv("DARK_TRACE"));
    double start=0,last=0;
    Bench(){if(on)start=last=double(clock())/CLOCKS_PER_SEC;}
    void mark(const char* tag){if(!on)return;double now=double(clock())/CLOCKS_PER_SEC;
      fprintf(stderr,"%s %d ",tag,int((now-last)*1000+.5));last=now;}
    void end(){if(on)fprintf(stderr,"total %.3f\n",last-start);}
};
