#pragma once
#include "masonry.hpp"
namespace album {
// The page-boy knows his duty. His body recoils, the porcelain dips, and
// the seven Seville oranges fly as independent projectiles. Their trajectories
// use the dish's position and tilt only at release and at impact.
namespace oranges {
struct Dish{P origin;double turn;};
inline Dish at(double s){
   double x=cue(s,{{-.455,37.7},{-.142,37.1,-4},{-.089,36.4},{.034,43.7,29.},{.219,44.2,-19.},
      {.346,39.2,-19.},{.549,39.66,8.41},{.693,41.26,11.},{.782,42.8},{1.,37.1},{1.411,38.8}});
   double y=cue(s,{{-.93,-105.},{-.198,-106.1},{-.083,-98.6},{.011,-122.6,-81.},
      {.043,-124.7},{.186,-104.6,117.6},{.327,-96.1},{.5,-105.71,-31.68},{.566,-107.67},
      {.688,-99.,73.1},{.766,-94.2},{.914,-103.61},{1.26,-106.}});
   double angle=cue(s,{{-.527,.022},{-.23,.046},{-.076,.093},{.012,-.117},
      {.093,-.084,2.31},{.238,.243},{.466,-.081},{.53,-.016},{.578,.044},{.662,-.031},
      {.723,.008},{.801,.077},{.926,-.042},{1.217,.016}});
   return {{x,y},angle};
}
struct Arc{double start,land,amplitude,turn;P rest;};
constexpr Arc arc[]={
  {.000,.521,35.7,-1.6,{-19.63,-6.82}},
  {.014,.543,41.9, 2.5,{ -6.54,-6.82}},
  {.021,.561,42.6,-2.7,{  6.54,-6.82}},
  {.028,.594,47.3, 1.8,{ 19.63,-6.82}},
  {.000,.616,61.4, 3.3,{-13.17,-17.76}},
  {.000,.720,88.2,-4.2,{  0.,-17.76}},
  {.000,.653,73.1, 2.4,{ 13.17,-17.76}}};
inline P seat(double t,int i){auto a=at(t);return a.origin+spin(arc[i].rest,a.turn);}
inline P point(double t,int i){
    auto a=arc[i];
    if(t<=a.start||t>=a.land)return seat(t,i);
    double u=(t-a.start)/(a.land-a.start),rise=4*u*(1-u);
    P b=seat(a.start,i),c=seat(a.land,i);
    P where=mix(b,c,u);
    // The dish rolls off his knuckles and scatters them towards its lip.
    where.y-=a.amplitude*rise;
    where.x+=rise*(a.rest.x*.790+5.1+1.17*sin(i*7.));
    return where;
}
inline void bitterOrange(P p,double s,int i){
   auto a=arc[i];double u=sat((s-a.start)/(a.land-a.start));
   double rise=u*(1-u)*4.;
   Place body(p,1.,at(s).turn+rise*a.turn);
   constexpr C ochres[]={0xfba239,0xf2b64b,0xeda743,0xf6bd58,0xe99235,0xffbb46,0xf1ab3c};
   C base=ochres[i];
   disk({.0,.0},6.31,0xb96527,0x692e23,.75);
   disk({.11,-.6},5.63,base);
   album::arc({-.25,.55},{5.45,0},{0,4.86},.125,2.08,0xcb692d,.57,11);
   blade({-3.1,-4.04},{-5.,-2.9},{-4.2,-.8},1.8,glint);
   disk({-2.8,-3.35},.875,ivory);
   for(int j=0;j<9;j++){
      double ang=i*14.+j*2.4;
      P k=vec(ang)*(3.95+.27*sin(j*7.31));
      disk(k,.21,j%2?0xc26922:glint);
   }
   if(i==0||i==3||i>3||rise>.1){
      double swing=-.24+.7*sin(5*i+4.24*s)*rise;
      Place foliage({.16,-5.14},1,swing,i==0||i==6);
      line({0,0},{.64,-3.16},0x5d4731,.89);
      blade({0.,-1.67},{-2.82,-4.17},{-6.87,-1.7},3.36,0x3d8867,hunter,.42);
      line({-.34,-1.84},{-6.37,-1.96},0xacc980,.37);
   }
}
inline void basket(double s){
   auto tray=at(s);
   {
      Place china(tray.origin,1,tray.turn);
      ellipse({0,-.6},32.,5.32,lapis,ink,.93);
      ellipse({0,-.36},30.61,4.16,white,gold,.92);
      ellipse({0,-.42},27.36,2.94,0x8ebeb6,indigo,.42);
   }
   for(int i:{4,6,5,0,3,1,2})bitterOrange(point(s,i),s,i);
   Place china(tray.origin,1,tray.turn);
   Stroke lip({-32.,-.71});lip.Q({-6.12,.91},{32.,-.71},14)
       .B({29.3,5.61},{12.21,7.79},{0,7.27},11).Q({-27.,8.05},{-32.,-.71});
   paint(lip,turquoise,ink,1.04);
   pen(Stroke({-31.,.02}).Q({0.,2.8},{31.,.02},18),leaf,1.55);
   for(int j=-5;j<=5;j++){
       P q={j*4.63,4.62-.062*j*j};
       diamond(q,1.73,1.62,ivory,indigo,.42);
   }
   pen(Stroke({-24.,3.86}).Q({0.,11.},{24.,3.86},17),gold,.93);
}
}
}
