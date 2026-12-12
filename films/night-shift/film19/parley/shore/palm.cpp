#include "../proof.hpp"
#include "palm.hpp"
using namespace ford;
using namespace shore::woods;
int main(int argc,char**argv){
    View v; v.set(Shot::ford,argc>1?atoi(argv[1]):100);
    v.lens({0,0},1440);
    begin(v,1440,922,2,0xe0ce91);
    for(int j=0;j<9;j++){
        if(j%3==2)fanTree({(j-4.)*159,-243},133+23*rnd(j),17+j,palmyra);
        else dateTree({(j-4.)*159,-243},141+34*rnd(j),17+j,date,(.12+.06*cos(j*1.173))*(j%2?1.:-1.));
    }
    for(int j=0;j<23;j++){
        dateTree({(j-11.)*63,-106},47+13*rnd(j),117+j,palmGreen,.12);
    }
    dateTree({-481,414},412.,361,date,.077);
    fanTree({-21,431},467.,117,palmyra,-.163);
    dateTree({453,419},441.,172,palmGreen,.054);
    return !expose();
}
