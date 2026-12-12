#define main production
#include "unit.cpp"
#undef main
int main(int argc,char**argv){
 int W=atoi(argv[2]),H=atoi(argv[3]),N=atoi(argv[4]);
 World world;
 auto start=chrono::steady_clock::now();
 auto seconds=[&](){auto end=chrono::steady_clock::now();double dt=chrono::duration<double>(end-start).count();start=end;return dt;};
 world.build(argv[1],W,H,N);fprintf(stderr,"built in %.2fs\n",seconds());
 for(int i=5;i<argc;i++){int f=atoi(argv[i]);world.frame(W,H,f);fprintf(stderr,"%s frame %d %.2fs\n",argv[1],f,seconds());}
}
