#include "../proof.hpp"
#include "grove.hpp"
using namespace ford;
using namespace shore::woods;
int main(int argc,char**argv){
    View v; v.set(Shot::ford,argc>1?atoi(argv[1]):100);
    v.lens({0,0},1440);
    begin(v,1760,1128,3,0xf7dfa4);
    for(int j=0;j<6;j++){
        tree({(j-2.5)*220,-289},130+32*rnd(j),.82+.33*rnd(j,42),17+j,hue(j),.01);
    }
    for(int j=0;j<26;j++){
        tree({(j-12.5)*55,-166},65+24*rnd(j),.82+.33*rnd(j,42),37+j,hue(j),.01);
    }
    for(int j=0;j<84;j++){
        tree({(j-41.5)*16,-108},16+22*rnd(j),.82+.33*rnd(j,42),78+j,hue(j),.01);
    }
    tree({-420,367},388.,1.2,59,banyan,-.06);
    tree({55,369},416.,.877,216,mango,.02);
    tree({377,392},297.,1.173,389,blossom,.06);
    spindle({619,411},471.,.121,11,fig);
    return !expose();
}
