#include "../proof.hpp"
#include "shore.hpp"
#include "../lenses.hpp"
#include "../wing/wing.hpp"
using namespace ford;
int main(int argc,char**argv){
    double t=argc>1?atof(argv[1]):.1;
    int w=argc>2?atoi(argv[2]):1220,s=argc>3?atoi(argv[3]):2;
    int f=std::lround(t*24.);
    if(f<0||f>=seconds[21]*24||s<1||s>4||w<8||w>4096)return 2;
    auto v=rostrum::clock(f);
    if(argc>7)v.lens({atof(argv[4]),atof(argv[5])},atof(argv[6]),atof(argv[7]),argc>8?atof(argv[8]):12300);
    int h=(w*1312/2048)&~1;begin(v,w,h,s);
    auto start=std::chrono::steady_clock::now();
    auto stamp=[&](const char*who){auto end=std::chrono::steady_clock::now();fprintf(stderr,"%s %.1f ms ",who,std::chrono::duration<double>(end-start).count()*1000.);start=end;};
    shore::back(v);stamp("back");
    shore::edge(v);stamp("edge");
    shore::front(v);stamp("front");
    if(t<7)wing::paint(v,shore::perch(v.t),shore::perchAngle(v.t));
    bool f=expose();stamp("press");fprintf(stderr,"\n");
    return !f;
}
