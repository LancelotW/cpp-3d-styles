#pragma once
#include "previous.hpp"

struct FineFoley: EpilogueFoley {
    FineFoley(Mix& mix,uint64_t seed):EpilogueFoley(mix){r=Random(seed);}
    void gears(double at,double length,double level,double pan){
        // Quiet individual teeth in a brass gear train. Only a trace of the
        // low case friction connects them; this is never an air/noise sweep.
        mechanism(at,length,level*.11,pan);
        for(double t=.012;t<length-.015;){
            const double u=t/length;
            hit(at+t,level*r.between(.57,.91)*window(t+.035,length+.07,.065,.10),pan,
                {{347,.38,.0057},{859,-.23,.0039},{2273,.10,.0021}},.00045,.11);
            t+=r.between(.059,.082)*(1.+.23*u);
        }
    }
};
