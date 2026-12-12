#pragma once
#include "meadow.hpp"
namespace shore::meadow {
using namespace ford;
using namespace courtArt;
// The last precinct lies outside the wall. Water from the high country
// is held in an octagonal garden tank. Its pavilions are empty today.
inline void basin(const Survey&s){
    if(s.v.right()<7600.)return;
    const View&v=s.v;
    Garden ground{s,{9590.,-1860.},3430.,2150.,-.062,46.,5421};
    const auto g=fired(v,BLUE,940.,.571);
    auto stone=ivory(g,.67);
    auto at=[&](double x,double z,double up=0.){return ground.at(x,z,up);};
    s.ledge({9630.,-1960.},{12910.,-2163.},2374.,63.,-77.,14,167,false);
    ground.plot(-.021,-.023,1.019,1.037,0xd5b96c,g.earth,13.);
    ground.plot(.007,.031,.981,.967,0x8e9a42,g.light,9.);
    ground.plot(.083,.147,.926,.892,0xcb9e61,g.wall,11.);
    P center=at(.51,.502);
    auto p=[&](int k,double l,double h=0.){
         double a=pi*.125+k*pi*.25;
         return at(.506+.381*l*cos(a),.511+.368*l*sin(a),h);
    };
    for(int i=0;i<8;i++){
       P a=p(i,1.04),b=p(i+1,1.04),c=p(i,.874),d=p(i+1,.874);
       swatch(a,b,d,c,g.plaster,g.light,g.base,g.earth);
       line(c,d,g.earth,11.);
       for(int j=0;j<4;j++){
          double f=.909+.039*j;
          line(p(i,f),p(i+1,f),j%2?g.base:g.light,13.);
       }
       swatch(center,c,d,center,0x166660,0x699c79,0x528c7e,0x166660);
    }
    {
       Stroke edge;for(int i=0;i<=8;i++)edge.L(p(i,.863));
       Clip wet(edge);
       for(int j=0;j<256;j++){
           int seed=j*718+219;
           Dice d(seed);
           double x=d.f(.189,.84),z=d.f(.186,.823);
           double len=d.f(.006,.058);
           double t=v.t*d.f(.513,1.94)+seed;
           Opacity glow(.24+.227*sin(t));
           blade(at(x,z),at(x+len*.63,z+.002*cos(t)),at(x+len,z+.001),d.f(1.4,7.),d.p(.63)?0xd4da9f:0x194e41);
       }
       // Sunlit reflections on the stepping stones across the tank.
       for(int j=0;j<6;j++){
          P q=at(.414+j*.081,.73);
          ellipse(q,81.,24.,0x7fb695);
       }
    }
    fountain(center,613.,584.,1089,stone);
    for(double u:{.089,.962}){
       ground.lineOfTrees(u,.111,.882,341.,6,129+int(71*u));
       ground.bed(u-.046,.031,u+.035,.873,3884,1);
    }
    for(int j:{-1,1}){
       double x=.474+j*.276;
       P site=ground.soil(x,.936);
       s.plot(site,38.,1.,1081.,[&]{
          footing({},623.,151.,3,g,false);
          pavilion({0.,-151.},514.,297.,781+j,stone,j<0?4:1,3,j<0);
          awning({0.,-267.},448.,143.,715+j,g,true);
       });
    }
    for(int j=0;j<11;j++){
       int id=7391+j;
       P site=ground.soil(.043+j*.094,.079);
       if(j%3!=0)s.bush(site,151.+97.*rnd(id),id,46.);
       else s.spindle(site,371.+177.*rnd(id,66),id,35.,.117);
    }
    s.wall({9614.,-1823.},{13019.,-2092.},147.,21,781,false,41.,32.);
    s.bastion({9520.,-1784.},368.,266.,381,3,7.);
    s.avenue({9655.,-2150.},{12807.,-2420.},9,599.,417);
}
inline void orchards(const View&v){
   if(v.calf||v.shot==Shot::regalia||v.shot==Shot::tremor)return;
   if(v.right()>2823.&&v.bottom()>v.waterY(3620.)-1453.){
      Survey s{v,BLUE};
      // Small crowns below the middle storey on the city side.
      palm(s,{6880.,1614.},417.,91,false,-.162,.843);
      palm(s,{6977.,1634.},351.,92,false,.081,.917);
      s.bush({6948.,1579.},137.,4127);
      s.tree({9396.,1190.},584.,9174,5,0.,.82);
      s.tree({11028.,921.},693.,7711,8,0.,.791);
      s.spindle({11473.,1088.},547.,18347);
      palm(s,{12409.,1293.},1065.,721,false,.079);
      palm(s,{12519.,1186.},813.,726,false,-.137);
      s.avenue({9510.,883.},{12090.,771.},7,441.,137);
      for(int i=0;i<17;i++)s.bush({9687.+i*179.,664.+.0+114.*sin(i*.77)},147.+76.*rnd(i,231),7627+i);
      basin(s);
   }
   if(v.left()<-754.&&v.bottom()>v.waterY(4910.)-1040.){
      Survey s{v,RED};
      palm(s,{-2417.,4781.},601,572,false,-.174,.833);
      palm(s,{-2493.,4721.},416,577,false,.066,.919);
      s.avenue({-1010.,5101.},{-431.,5550.},4,387.,48);
      s.tree({-874,5141},587.,82315,3,0.,.92);
      s.tree({-1321.,5491.},681.,9633,8,0.,.84);
      s.spindle({-907.,5382.},377.,9717);
      s.spindle({-354.,5673.},431.,2331);
      palm(s,{-8170.,2870.},917.,741,false,-.169,.793);
      s.avenue({-9948.,1861.},{-7491.,1742.},6,673.,198);
      s.avenue({-9313.,1134.},{-7385.,1470.},5,451.,697);
      s.tree({-7638.,816.},979.,32181,8,0.,.837);
      s.tree({-7411.,-16.},623.,3590,5,0.,.813);
      s.tree({-7981.,-271.},1143.,17514,3,0.,.973);
   }
}
// Grasses, weeds, a stony margin of scrub and the hanging fruit in the
// near plane of the picture. Closer than the city and outside the ranks.
inline void nearBank(const View&v,int side){
   Survey s{v,side};
   if(v.bottom()<v.waterY(-2260.)-941.)return;
   if(side==RED&&v.left()>-1331.)return;
   if(side==BLUE&&v.right()<1143.)return;
   auto soil=[&](double z,double in){return P{shoreX(side,z)-in*side,z};};
   for(int j=0;j<10;j++){
      double z=-2401.-249.*j;
      P site=soil(z,311.+134.*cos(j*1.38+side));
      meadowPatch(v,site,144.+147.*rnd(j,718),279.,41.,21+int(26*rnd(j,71)),j*913+side*11+2133,.137+.19*rnd(j,178));
      if(rnd(j,912,side)>.39)meadowPatch(v,soil(z,627.+228.*sin(j*1.46)),293.,203.,39.,33,j*57+side*71+2891,.31);
   }
   for(int j=0;j<70;j++){
      int id=5297+j*117+side*318;
      Dice d(id);
      double z=-2406.-j*44.27;
      double x=d.f(47.,226.);
      P site=soil(z,x);
      P base=s.foot(site);double k=s.zoom(site);
      if(!v.sees(base,633.*k))continue;
      if(d.p(.583)){
         double r=d.f(67.,153.);
         s.bush(site,r,id);
      }
      if(d.p(.466)){
         double h=k*d.f(16.,83.);
         P q=s.foot(soil(z,d.f(11.,116.)));
         banks::rushes(q,h,id,.703,woods::hue(j),7+d.pick(6));
      }
      if(d.p(.24)){
         P a=s.foot(soil(z,d.f(36.,106.)));
         banks::rock(a,k*d.f(31.,74.),.41,id,0xb9814d,0x74412f,0xd5a05d);
      }
   }
}
inline void edgeGarden(const View&v){
    if((v.shot==Shot::madder||v.shot==Shot::indigo)&&v.take==0)return;
    if(v.calf||v.shot==Shot::tremor||v.shot==Shot::regalia)return;
    if(v.left()<-1743.){
       Survey s{v,RED};
       s.tree({-6899.,-813.},781.,31904,2,0.,1.016);
       s.tree({-6648.,-1312.},521.,1026,8,0.,.723);
       palm(s,{-7396.,-1721.},981.,1677,true,-.17);
       s.bush({-6338.,-1581.},289.,39701);
       // A great spreading mango and two slender date palms.
       s.tree({-5515.,-3735.},778.,93150,5,0.,1.237);
       s.tree({-5000.,-3721.},631.,31973,2,0.,.961);
       s.tree({-4671.,-3830.},563.,11749,8,0.,.873);
       s.avenue({-7147.,-3871.},{-4134.,-4084.},8,498.,883);
       palm(s,{-4779.,-4597.},861.,143,false,-.126,.789);
       palm(s,{-4526.,-4627.},803.,138,false,.152,.955);
       s.tree({-3808.,-3991.},573.,9912,3,0.,.93);
       s.tree({-3673.,-4276.},688.,9891,4,0.,1.19);
       s.tree({-3160.,-4526.},653.,71367,8,0.,.938);
       s.tree({-2866.,-4124.},496.,1158,5,0.,.817);
       s.bush({-3199.,-3661.},259.,8930);
       for(int i=0;i<12;i++){
           Dice d(i*131+7724);
           P p={-6030.+d.f(-88,56)+i*282.,-3880.+d.f(-434.,277.)};
           s.bush(p,d.f(131.,374.),7492+i);
       }
    }
    if(v.right()>1510.){
       Survey s{v,BLUE};
       s.tree({8961.,-114.},517.,2512,2,.0,.813);
       s.spindle({8787.,-413.},557.,3198);
       s.avenue({8884.,-896.},{9320.,-1531.},3,428.,271);
       s.tree({8351.,-976.},549.,5721,5,0.,.917);
       palm(s,{9293.,-1482.},842.,313,true,-.121,.816);
       s.tree({8226.,-1810.},689.,1283,8,0.,1.019);
       s.tree({7411.,-2347.},757.,9712,0,0.,.938);
       s.tree({7151.,-2811.},621.,8199,8,0.,.977);
       s.tree({6571.,-3212.},614.,7923,10,0.,.81);
       palm(s,{7941.,-2688.},1082.,177,false,.11,.836);
       palm(s,{7667.,-2607.},927.,172,false,-.232,.913);
       s.avenue({7138.,-3152.},{11668.,-2618.},9,677.,315);
       s.avenue({4126.,-3746.},{6717.,-3981.},7,427.,193);
       s.tree({5766.,-3316.},851.,4887,5,0.,.967);
       s.tree({5495.,-3880.},921.,4182,10,0.,1.013);
       s.tree({4359.,-3890.},566.,5417,6,0.,.941);
       palm(s,{4891.,-4263.},1041.,371,false,.11,.79);
       palm(s,{4691.,-4371.},839.,374,false,-.161,.791);
       s.tree({4167.,-4466.},626.,6871,8,0.,.808);
       s.tree({3468.,-4212.},588.,5873,0,0.,.847);
       s.tree({2896.,-4341.},469.,7196,3,0.,.847);
       for(int i=0;i<14;i++){
           Dice d(9761+i*136);
           P p={3153.+i*227.+d.f(-39,41),-4176.+d.f(-261.,357.)};
           s.bush(p,d.f(114.,381.),4912+i);
       }
    }
    for(int side:{RED,BLUE})nearBank(v,side);
}
}
