#define PASS_LIBRARY 1
#include "render.cpp"
#undef PASS_LIBRARY
int main(int argc,char** argv){
 int w=atoi(argv[1]),h=w*5/12;
 for(int j=2;j+1<argc;j+=2){
  int i=director::shotId(argv[j]);float t=atof(argv[j+1]);
  if(i<0)return 2;
  int total=int((director::cuts[i].end-director::cuts[i].at)*24);
  int first=std::clamp(int(t*(total-1)+.5f),0,total-1);
  fprintf(stderr,"%3d  %-12s  %4.2f (frame %d)\n",j/2,argv[j],t,first);
  photography::frame(i,w,h,total,first);fflush(stdout);
 }
}
