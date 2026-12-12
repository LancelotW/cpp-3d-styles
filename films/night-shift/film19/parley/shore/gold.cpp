#include "../proof.hpp"
#include "cassia.hpp"
using namespace ford;
using namespace shore::golden;
int main(int argc,char**argv){
    View v; v.set(Shot::summer,argc>1?atoi(argv[1]):112);
    v.lens({0,0},357);
    begin(v,1440,922,2,0x245237);
    for(int j=0;j<13;j++){
        shore::woods::crown({-178.+31.*j,-84.-27*cos(j*2.17)},54.+29.*rnd(j,734),.41,8881+j,shore::woods::fig,.73,.41);
    }
    garland({{-196.,-43.},{-83.,-123.},{72.,-19.},{193.,-85.}},9.,102.,11,8703,laburnum,.721);
    garland({{-199.,-29.},{-91.,-39.},{-63.,13.},{-7.,-21.}},5.,98.,4,5714,laburnum,.827);
    spray({-4.,-17.},61.,-.4,8719,laburnum,.98);
    floret({89.,53.},31.,.417,.947,773,.919);
    floret({145.,67.},20.,-.317,.813,822,.491);
    return !expose();
}
