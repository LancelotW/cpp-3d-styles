#pragma once
#include "promenade.h"

namespace staff::tribuna {
inline void bench(int row,bool close){
    V p=reserved(row,0);p.x=0;
    M varnish{182,107,57,VARNISH},wood{191,126,73,WOOD},edge{226,173,119,WOOD};
    M paint{36,111,117,PAINT},bolt{153,142,113,BRASS};
    for(int i=0;i<3;i++){
        V seat=p+Y*.419f+Z*((i-1)*.116f);
        box(seat,X*3.662f,Y*.021f,Z*.055f,i==1?wood:varnish);
        if(close)rect(seat+Y*.0209f-Z*.052f,X*3.653f,Y*.0022f,edge);
    }
    V up=unit(Y+Z*.103f),depth=unit(Z-Y*.103f);
    for(int j=0;j<2;j++){
        V centre=p+Y*.535f+Z*.196f+up*(.111f*j);
        box(centre,X*3.662f,up*.051f,depth*.016f,wood*(1-.09f*j));
        if(close)rect(centre-depth*.0164f+up*.047f,X*3.655f,up*.0027f,edge);
    }
    for(int i=-3;i<=3;i++){
        V a=p+X*(1.174f*i);
        box(a+Y*.021f,X*.041f,Y*.021f,Z*.174f,paint);
        box(a+Y*.388f,X*.030f,Y*.022f,Z*.181f,paint);
        rod(a-Z*.124f+Y*.029f,a-Z*.141f+Y*.388f,.0192f,paint,6,false);
        rod(a+Z*.135f+Y*.029f,a+Z*.232f+Y*.688f,.0201f,paint,6,true);
        rod(a-Z*.141f+Y*.131f,a+Z*.162f+Y*.305f,.0111f,paint,5,false);
        if(close)for(int j=0;j<2;j++){
            V point=a+Y*.534f+Z*.196f+up*(.111f*j)-depth*.0169f;
            rod(point,point-depth*.004f,.008f,bolt,6,true);
        }
    }
}
inline void publicGallery(const Cue& c){
    // Hold the same meshes through each tracking move. The rear benches
    // can use their coarser carving where they fall outside depth of field.
    int sharpRows=c.shot==stage::LIDO&&c.t>=5.f?4:
                  c.shot==stage::GAIT||c.shot==stage::RUN?3:
                  c.shot==stage::RULES?2:0;
    if(!invitation(c,{0,1.34f,12.8f},{4.07f,1.63f,2.11f}))return;
    for(int row=0;row<4;row++){
        V centre=reserved(row,0);centre.x=0;
        if(!invitation(c,centre+Y*.793f,{3.93f,.887f,.68f}))continue;
        bench(row,row<sharpRows);
        for(int i=0;i<count(row);i++){
            V p=reserved(row,i);
            if(!invitation(c,p+V(0,.802f,-.139f),{.382f,.846f,.512f}))continue;
            Spectator(c,row,i,{row<sharpRows?1:0}).show();
        }
    }
}
} // namespace staff::tribuna
