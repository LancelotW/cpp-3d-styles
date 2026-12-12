#pragma once
#include "balcony.hpp"
namespace album {
inline void obliqueFrieze(P a,P b,double depth,Enamel m,int style){
    // This is seen in front, so its thickness remains vertical.
    auto v=norm(b-a);double len=length(b-a);
    Place local(a,v,{0,1});
    if(!bounds(-4,-1,len+4,depth+4))return;
    rect(0,0,len,depth,m.shade,ink,1.12);
    rect(0,.029*depth,len,.179*depth,old,ink,.69);
    rect(0,.054*depth,len,.08*depth,glint);
    rect(0,.179*depth,len,.679*depth,m.tile,night,.76);
    if(style==0)arabesque({0,.51*depth},{len,.51*depth},depth*.62,m.tile,gold,m.trim,ivory,8);
    else band({0,depth*.52},{len,depth*.52},depth*.6,m.tile,leaf,m.trim,2);
    rect(0,.821*depth,len,.168*depth,gilt,ink,.87);
    line({0,.889*depth},{len,.889*depth},glint,.81);
}
inline void lowWall(P a,P b,double h,Enamel m,int kind,bool open,int seed){
    auto v=norm(b-a);double len=length(b-a);
    Place q(a,v,{0,1});
    if(!bounds(-3,-h*1.43,len+3,h*.29))return;
    if(!open){
        C base=tint(m.wall,0xf5e5c0,.71);
        rect(0,-h,len,h,base,ink,.97);
        int n=std::max(1,int(.5+len/(h*.93)));
        double u=len/n;
        for(int i=0;i<n;i++){
           if(!bounds(i*u,-h,(i+1)*u,1.0))continue;
           C soft=tint(base,m.shade,.271);
           rect(i*u,-h*.856,u,h*.749,shade(base,.969+.058*rnd(i,seed)),soft,.62);
           Place p({i*u,-h},{u,0},{0,h});
           Stroke motif({.5,.225});
           motif.Q({.419,.353},{.32,.359},5).Q({.305,.491},{.206,.51},4).Q({.293,.559},{.326,.662},5)
             .Q({.431,.687},{.5,.791},4).Q({.589,.684},{.692,.657},5).Q({.707,.558},{.795,.512},4)
             .Q({.717,.483},{.69,.364},5).Q({.578,.361},{.5,.225},5);
           paint(motif,0,soft,.009);
           roseWindow({.5,.51},.144,tint(base,m.trim,.27),soft,tint(base,gold,.4),8);
           line({.041,.22},{.041,.82},soft,.008);line({.959,.23},{.959,.82},soft,.008);
           for(int j:{-1,1}){
              lotus({.5+j*.387,.45},.068,.0,shade(base,.96),soft,soft,false);
              disk({.5+j*.388,.59},.017,soft);
           }
        }
    }else{
       lattice(0,-h,len,h,h*.486,m.voids,m.shade,m.tile,ivory,2,seed);
    }
    band({0,-h*.072},{len,-h*.072},h*.103,m.trim,ivory,m.tile,kind%2?3:1);
    band({0,-h*.913},{len,-h*.913},h*.14,m.tile,gold,m.trim,kind%2?0:4);
    rect(-2.,-h*1.036,len+4,h*.053,gold,ink,1.05);
    line({0,-h*1.016},{len,-h*1.016},glint,1.06);
    int n=max(2,int(round(len/(h*1.79))));
    for(int j=0;j<=n;j++){
       double x=j*len/n;
       if(!bounds(x-19,-h*1.45,x+19,0))continue;
       rect(x-h*.042,-h*1.08,h*.084,h*.186,m.trim,ink,.67);
       rect(x-h*.067,-h*1.10,h*.134,h*.046,gold,ink,.57);
       if(j%2==1||j==0||j==n)boss({x,-h*1.09},h*.232,m,kind==0);
    }
}
inline void stairWall(int k){
    auto f=flights[k];P a=f.foot,d={f.x*f.n,f.y*f.n},b=a+d;
    if(!bounds(a.x-30,b.y-21,b.x+51,a.y+1640))return;
    Enamel m=k?almondwall:mint;
    double bottom=a.y+(k?1508.:769.);
    P da={f.x*.5,0};
    Stroke face({a.x,a.y});face.L({b.x,b.y}).L({b.x,bottom}).L({a.x,bottom});
    paint(face,m.shade,ink,1.24);
    {
       Clip hide(face);
       double u=k?d.x/4.:d.x/5.;
       double pitch=d.y/d.x;
       int n=k?4:5;
       for(int j=0;j<n;j++){
           double x=a.x+j*u,y=a.y+j*u*pitch;
           if(!bounds(x,b.y-5,x+u+2,bottom))continue;
           Enamel m1=(k?palettes[(j+2)%6]:palettes[(j*2)%6]);
           rect(x,b.y-2,u,bottom-b.y+2,m1.wall,ink,.83);
           double top=y+86;
           flagstone(x,b.y-2,u,top-b.y-2,shade(m1.wall,.965),tint(m1.shade,m1.wall,.48),19,44+j);
           band({x+u*.035,b.y-2},{x+u*.035,bottom},u*.067,m1.tile,leaf,m1.trim,4);
           band({x+u*.961,b.y-2},{x+u*.961,bottom},u*.067,m1.tile,leaf,m1.trim,4);
           if(k==1){
             rect(x+u*.08,top-27,u*.84,bottom-top+25,m1.tile,ink,.79);
             lattice(x+u*.116,top-25,u*.766,141,55.,m1.trim,m1.tile,indigo,ivory,1,j);
             band({x+.072*u,top+117},{x+.924*u,top+117},21,m1.tile,leaf,m1.trim,0);
             top+=138;
           }
           int j0=0;
           while(top<bottom){
              if(bounds(x,top-32,x+u,top+351)){
                 double h=std::min(324.,bottom-top+31);
                 rect(x+.074*u,top-17,u*.853,h+16,m1.tile,ink,1.18);
                 rect(x+.088*u,top-14,u*.824,h+8,0,leaf,.78);
                 if(h>102)niche(x+u*.50,top+h-16,u*.337,h-19,m1,j*21+j0,((j+j0+k)%3),((j+j0)%3==1?2:1),true);
                 for(int i:{-1,1})roseWindow({x+.5*u+i*.301*u,top+.049*u},.048*u,gold,m1.trim,leaf,8);
                 if(h>155){
                   if((j+j0)%3!=0)observer({x+u*.46,top+h-5},min(152.,h*.59),j%2==0,4+j,j%4,j%2?Office::Music:Office::Wine,612+j,witnessAt({x+u*.5,top+h-5},.064));
                   balcony(x+u*.118,top+h-3,u*.774,59.,m1,148+j*231+j0*62,j%2);
                 }
              }
              top+=365;j0++;
           }
       }
    }
    obliqueFrieze(a+P{0,18},b+P{0,18},k?61:52,k?russet:lapislord,k);
    obliqueFrieze(a+P{0,k?77.:68.},b+P{0,k?77.:68.},17.5,k?mint:russet,1-k);
    paint({a,b,b+P{0,21},a+P{0,21}},m.tile,ink,1.);
    for(int i=0;i<f.n;i++){
       P p=a+P{f.x*i,f.y*i},q={p.x+f.x,p.y+f.y};
       if(!visible(p,58))continue;
       paint({p,p+da,p+da+P{0,f.y},q,q+P{0,17.5},p+P{0,17.5}},i%2?m.tile:m.trim,ink,.69);
       diamond(p+P{f.x*.503,f.y*.5+7.4},f.x*.238,4.82,leaf,m.tile,.64);
    }
}
inline void stairTopside(int k){
    auto f=flights[k];P a=f.foot,d={f.x*f.n,f.y*f.n},b=a+d;
    if(!bounds(a.x-70,b.y-391,b.x+165,a.y+14))return;
    Enamel m=k?lapislord:mint;
    P back=k?P{31,-73}:P{53,-76};
    lowWall(a+back,b+back,k?204.:149.,k?lilawall:almondwall,k,false,12+k);
    for(int i=f.n;i>=0;i--){
       P center=a+P{i*f.x,i*f.y};
       P start=center-P{i>0?f.x*.5:0,0},end=center+P{i<f.n?f.x*.5:0,0};
       if(!bounds(start.x-12,center.y-109,end.x+back.x+14,center.y+14))continue;
       if(i<f.n){
          P riser={0,f.y};
          paint({end,end+back,end+back+riser,end+riser},i%2?shade(m.trim,.82):m.tile,ink,.8);
          for(int j=0;j<4;j++){
             auto p=end+back*((j+.5)/4)+riser*.5;
             Place m(p,back/4.,{0,-f.y});
             diamond({0,0},.37,.29,i%2?lapis:turquoise,gold,.041);
          }
          line(end+riser,end+back+riser,gold,.86);
       }
       C marble=k?0xefd5aa:0xe8d9bc;
       paint({start,end,end+back,start+back},shade(marble,.965+.096*rnd(i,k)),ink,.72);
       if(k==1)line(start+back*.82,end+back*.82,0xac7250,.97);
       else line(start+back*.77,end+back*.77,0x729e93,1.37);
       line(start+back*.875,end+back*.875,leaf,1.63);
       line(start,end,ink,2.18);line(start,end,gilt,1.16);
       if(i%3!=0)line(mix(start,end,.54)+back*.06,mix(start,end,.84)+back*.13,0xba9377,.59);
    }
}
inline void landing(){
   if(!bounds(land1.x-180,land1.y-357,head2.x+185,land1.y+1357))return;
   double x=land1.x,y=land1.y,w=head2.x-x;
   Place l(P{x,y});
   tallHall(-2,1336,w+3,1294,mint,31,0,false);
   portal(w*.5,424,w*.918,368,lapislord,135,false,0);
   band({0,51.},{w,51.},47,lapis,gold,ivory,2);
   band({0,98.},{w,98.},34.,jade,leaf,turquoise,0);
   for(int j:{0,1}){
      buttress({(j==0?.044:.956)*w,644},36,556,almondwall,2);
   }
   Enamel screen=russet;
   screen.voids=0x967278;screen.shade=0xc89383;screen.tile=0x70466a;
   lowWall({49.,-76.},{w+30.,-73.},88.0,screen,0,true,487);
   paint({{0,0},{w,0},{w+31,-73},{52,-76}},0xf1dcac,ink,.89);
   for(int i=0;i<15;i++){
      P a={i*w/15.,0},b={52.+i*(w-21.)/15.,-75.};
      line(a,b,0xc3a882,.54);line(a+P{.88,0},b+P{.88,0},ivory,.48);
   }
   for(int j=1;j<3;j++)line({j*17.,-25.*j},{w+10.*j,-25.*j},0xc49766,.7);
   // The basket goes straight up before the boy remembers his training.
   observer({w*.864,-54},170.,true,8,4,Office::Fruit,686,6.043);
   observer({w*.298,-67},153.,false,7,3,Office::Wave,181,6.01);
   obliqueFrieze({0,0},{w,0},61,russet,0);
}
inline void roof(){
   double x=crest.x,y=crest.y,w=endRoof-roofS;
   if(!bounds(x-242,y-386,x+w+264,y+1600))return;
   Place r(P{x,y});
   rect(0,0,w,1526,0xb0a688,ink,1.);
   {
       Place side({w,0},{1,-.582},{0,1});
       rect(0,0,116,1504,0xa58169,ink,1.1);
       for(int j=0;j<5;j++){
          double t=107+j*245;
          niche(57,t+184,38,160,primrose,j*13,1,1,false);
          band({0,t+21.},{116,t+21.},23.,lapis,gold,turquoise,2);
       }
       band({0,41},{116,41},77.,lapis,leaf,ivory,0);
   }
   tallHall(.0,1360.,w,729.,almondwall,673,0);
   for(int i=0;i<2;i++){
       int c=6+i;
       pavilion(0,727.-i*335.,w,335.,c,i==0?almondwall:lapislord,12+i*3,i?1:4,true,true,0);
   }
   turret(w*.734,755,126.,582.,russet,339,0);
   rect(0,0,w,92,lapis,ink,.91);
   band({0,63},{w,63},34.,mint.tile,leaf,mint.trim,2);
   band({0,84},{w,84},10.,gold,umber,ivory,1);
   lowWall({61,-86},{w+104,-55},72,almondwall,1,false,817);
   paint({{0,0},{w,0},{w+115,-67},{33,-77}},0xefdbb1,ink,.97);
   for(int i=0;i<35;i++){
       double u=i/35.;
       P p={w*u,0},q={33+(w+82)*u,-77.+10.*u};
       line(p,q,0xb7997b,.64);
       line(p+P{.66,0},q+P{.66,0},ivory,.67);
       if(i%2==0)diamond(mix(p,q,.51)+P{21,0},14.42,6.81,0xcba471,ivory,.52);
   }
   for(int i=1;i<4;i++)line({8.25*i,-19.25*i},{w+28.75*i,-16.75*i},0xc49c76,.73);
   // The plants come in little companies, with room left for the players.
   constexpr double places[]={105.,207.,368.,654.,856.,1220.,1396.,1552.};
   for(int i=0;i<8;i++){
       double p=places[i];
       sherbetPot({p,-62.+4.*sin(i*2.44)},28.+11.*rnd(i,18),87+i,(3*i+1)%5,i%3==0);
   }
   observer({475,-65},144,true,6,1,Office::Fan,828,9.48);
   observer({1023,-63},135,true,2,4,Office::Music,891,10.10);
   observer({1110,-59},144,true,4,0,Office::Wine,312,10.16);
   obliqueFrieze({0,0},{w,0},48,lapislord,0);
   rect(0,45,w,6,gold,ink,.66);
}
inline void elevations(){
   stairWall(0);stairWall(1);roof();landing();
   stairTopside(0);stairTopside(1);
}
}
