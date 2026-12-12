// Cobalt spandrels. A flying bird, a lily, and a sunburst share the same
// little quarter of a tile, laid in twice over the pointed arch.
inline void pheasantSpandrel(Enamel c,int seed){
   C feathers=seed%2?0x42b69b:0xd48377;
   C cool=tint(c.tile,night,.41);
   Stroke chain({.106,.041});
   chain.B({.186,-.017},{.258,.019},{.29,.106})
      .B({.318,.215},{.136,.144},{.213,.073})
      .Q({.273,.042},{.243,.109});
   pen(chain,leaf,.015);
   floret({.273,.172},.056,ivory,old,6);
   Stroke t({.516,.214});
   t.B({.812,.196},{.839,.642},{.926,.65},14)
       .Q({1.001,.631},{.922,.552},9)
       .B({.927,.647},{.866,.532},{.846,.462})
       .B({.793,.231},{.671,.241},{.603,.194});
   paint(t,feathers,leaf,.0094);
   Stroke scroll({.57,.325});
   scroll.B({.73,.34},{.757,.543},{.855,.605},13)
        .B({1.012,.677},{.896,.809},{.84,.721})
        .Q({.821,.679},{.877,.702});
   pen(scroll,leaf,.011);
   Stroke plume({.62,.246});
   plume.B({.821,.36},{.731,.066},{.856,.046})
        .Q({1.,.008},{.947,.202})
        .Q({.873,.362},{.919,.421});
   pen(plume,leaf,.011);
   lotus({.90,.161},.102,.0,ivory,c.trim,old,false);
   for(int j=0;j<3;j++){
      P tip={.692+j*.087,.042+.007*j};
      blade({.513,.259},tip+P{-.124,.071},tip,.092,j==1?ivory:c.trim,leaf,.009);
   }
   Stroke neck({.331,.156});
   neck.B({.425,.066},{.446,.205},{.576,.191})
       .Q({.657,.184},{.709,.253})
       .B({.596,.245},{.528,.41},{.424,.298})
       .Q({.402,.182},{.331,.203}).Q({.265,.161},{.331,.156});
   paint(neck,feathers,leaf,.012);
   blade({.441,.242},{.558,.328},{.72,.213},.098,c.tile,leaf,.009);
   for(int i=0;i<3;i++){
      blade({.47+.03*i,.241+.011*i},{.54,.319},{.64+.023*i,.26},.018,ivory);
   }
   paint({{.327,.159},{.248,.196},{.326,.196}},gold,goldink,.0099);
   disk({.365,.162},.021,cool,ivory,.009);
   blade({.345,.127},{.369,.023},{.463,.06},.031,gold);
   floret({.894,.822},.058,ivory,old,5);
   for(int i=0;i<2;i++)blade({.893,.844},{.95,.86},{.938,.925+.03*i},.056,c.trim,gold,.006);
}
inline void starSpandrel(Enamel c,int seed){
    C vein=seed%2?0x8dd6c3:0xf3d293;
    Stroke bud({.17,.052});
    bud.B({.419,.007},{.235,.264},{.528,.281}).B({.883,.304},{.762,.757},{.901,.817},18);
    pen(bud,leaf,.014);
    Stroke lower({.89,.013});lower.B({.821,.193},{.71,.218},{.827,.348},14)
      .B({.983,.511},{.804,.681},{.917,.762},17).Q({1.02,.838},{.916,.898});
    pen(lower,vein,.011);
    for(int i=0;i<3;i++){
       P p={.401+.155*i,.113+.112*i};
       lotus(p,.081,.46+i*.96,i%2?rose:c.trim,ivory,gold,false);
    }
    star({.681,.173},.182,8,.62,c.tile,gold,.015,.14);
    roseWindow({.681,.173},.124,vein,leaf,c.tile,8,-.22);
    roseWindow({.874,.574},.119,c.trim,gold,pink,7);
    floret({.218,.087},.058,ivory,old,7);
    diamond({.449,.222},.046,.052,c.trim,leaf,.012);
    blade({.82,.162},{.88,.0},{.992,.107},.08,c.trim,leaf,.009);
    blade({.798,.42},{.71,.533},{.86,.635},.051,c.trim,leaf,.009);
    blade({.876,.756},{.913,.696},{.991,.741},.06,vein,gold,.009);
}
// A few rooms have tapestries. A few look through to the blue night.
inline C chamber(double x,double b,double r,double h,Enamel m,int seed){
   int option=(int(rnd(seed,2191)*9.)+11)%9;
   C walls[]={0x203962,0x52304a,0x284f63,0x762f43,0x213953,0x68354d,0x265960,0x453359,0x633e45};
   C base=tint(m.glass,walls[option],.77);
   rect(x-r,b-h*.554,2*r,h*.554,base);
   if(option==2||option==5){
      for(int i=-3;i<=3;i++){
         for(int j=1;j<=3;j++){
             P p={x+r*(i*.247+.12*(j%2)),b-h*.578+j*.078*h};
             star(p,.069*r,6,.47,shade(base,1.22),shade(base,.82),.62,pi/2.);
             disk(p,r*.018,shade(base,1.57));
         }
      }
   }
   if(option==8||option==1){
       rect(x-r,b-h*.564,2*r,h*.28,shade(base,.76));
       for(int i=0;i<4;i++){
           double y=b-h*.501+h*.041*i;
           ribbon({x-.79*r,y},{x-.3*r,y+.041*h},{x+.2*r,y-.08*h},{x+.77*r,y-.04*h},shade(base,1.29),.75);
       }
       disk({x-.289*r,b-.454*h},.048*r,leaf);
   }
   if(option%4==2){
       for(int side:{-1,1}){
           P q={x+r*.483*side,b-h*.439};
           line(q+P{0,-.14*h},q,gilt,.89);
           floret(q,.049*r,gold,m.trim,5);
       }
   }
   return base;
}
inline void raisedSilk(double x,double y,double r,double h,int seed,C ground){
    if(!bounds(x-r,y,x+r,y+h))return;
    Place place({x,y},{r,0},{0,h});
    double air=sin(timeL*2.94+seed)*.024;
    for(int side:{-1,1}){
         Place corner({0,0},1.,0,side<0);
         auto position=[&](double t,double u){
             P a={-.073+u*.104,.084+.008*u};
             P b={.914,.59+u*.021};
             P c={.236+u*.399+air,.445-.197*u};
             return mix(mix(a,c,t),mix(c,b,t),t);
         };
         for(int j=0;j<7;j++){
             Stroke s;
             for(int i=0;i<=16;i++)s.L(position(i/16.,j/7.));
             for(int i=16;i>=0;i--)s.L(position(i/16.,(j+1)/7.));
             paint(s,shade(ground,j%2?1.17:.94),j==0?leaf:shade(ground,.31),j==0?.009:.0042);
         }
         Stroke hem;for(int i=0;i<23;i++)hem.L(position(i/22.,.073));
         pen(hem,leaf,.0054);
         for(int j=1;j<8;j++){
             P p=position(j/9.,.0);
             diamond(p+P{0,.005},.018,.011,leaf,old,.0027);
         }
    }
}
