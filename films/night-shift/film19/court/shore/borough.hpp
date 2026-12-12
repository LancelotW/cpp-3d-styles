#pragma once
#include "orchard.hpp"
namespace shore::courtArt {
using namespace ford;
// On this side the city has grown into the hill. The oldest street is a
// ribbon of little balconies behind the summer palace.
inline void upperWest(const View&v){
    if(v.left()>-1490.||v.top()>v.waterY(4510.)+289.)return;
    Survey s{v,RED};
    s.avenue({-12270,8230},{-6410,8800},14,619.,135,420.);
    s.street({-12920,8550},{-6680,7690},16,493.,221,818.,347.,114.,.173);
    s.wall({-10410,7940},{-7350,7900},327,13,147,true,672,261);
    s.bastion({-7740.,7900.},382.,413.,7391,3,310.);
    s.street({-11930,7560},{-7090,7110},13,442.,74,671.,284.,179.,.086);
    s.tree({-8179,7198},613.,42758,5,408.,.864);
    s.plot({-9711,6992},491.,1.,2110.,[&]{
        auto g=s.kilnAt({-9511.,6992.},.431,.061);
        hall({0.,-53.},1031.,519.,5,59,g,1);
        pavilion({-241.,-584.},314.,233.,826,g,1,2,false);
        highHouse({346.,-297.},434.,792.,823,g.milk(.47),0,true);
        for(int k:{-1,1})pavilion({-213.+k*336.,-533.},206.,163.,319+k,g,3,2,false);
    });
    s.wall({-9410,6543},{-6930,6545},398,12,55,true,369,198);
    s.street({-12168,6290},{-7071,5921},16,367.,196,198.,84.,109.,.044);
    s.avenue({-9636,5581},{-7010,5715},8,419.,761);
}
// A pair of arcades descends from the fruit garden, the second opening
// onto the ground from which the western army has emerged.
inline void westTown(const View&v){
    if(v.left()>-191.||v.top()>v.waterY(1700.)+193.)return;
    Survey s{v,RED};
    s.lane({-6360.,2070.},{-6360.,3330.},{-6511.,4190.},{-6881.,5850.},892.,597.,713);
    s.lane({-5417.,744.},{-5951.,844.},{-6398.,1028.},{-6360.,2077.},870.,892.,74,0.,0.,true);
    s.lane({-4972.,3045.},{-5117.,4156.},{-5110.,5012.},{-5188.,5620.},391.,307.,785);
    s.lane({-1615.,2650.},{-2118.,3333.},{-3621.,3413.},{-4637.,3251.},306.,423.,97);
    // A small court on the steep side of the hill, watched by the old
    // orange and white tower with its brass cap.
    s.ledge({-10220,4315},{-7030,4570},1571.,228.,-16.,17,127);
    s.street({-10660,5107},{-7054,5130},10,474.,92,264.,229.,169.);
    s.plot({-7584.,4684.},201.,1.,1621.,[&]{
        auto g=s.kilnAt({-7514,4650},.128);
        highHouse({},403.,778.,763,g,3,true);
        for(int i=0;i<2;i++)woods::spindle({-273.-i*141.,-7.},361.+167.*i,.147,614+i,woods::fig);
    });
    s.wall({-9320.,4390.},{-7110.,4570.},211.,12,127,true,155.,191.);
    s.bastion({-7122.,4514.},351.,381.,798,3,130.);
    s.street({-12470,3870},{-7042,3397},14,469.,103,117.,47.,163.);
    s.avenue({-10219,3370},{-7161,3185},7,463.,830);
    s.street({-10030,2740},{-7270,2520},9,331.,381,0.,0.,51.);
    s.wall({-10380.,2331.},{-7091.,2236.},434.,14,792,true);
    s.bastion({-8559.,2127.},448.,566.,681,3);
    // A long garden of fragrant trees. Water from a small terrace basin
    // runs between the two pavilions, then down towards the lilies.
    s.ledge({-5850,3530},{-2951,3540},1916.,96.,-23.,8,126,false);
    Garden north{s,{-5714.,3646.},2320.,1751.,-.016,107.,78};
    north.formal(2);
    s.plot({-5321.,3512.},51.,1.,849.,[&]{
       auto g=s.kilnAt({-5368,4122},.429);
       plinth({},571.,127.,g);
       pavilion({0.,-103.},453.,231.,368,ivory(g,.6),1,3,false);
       stairs({-83.,113.},{0.,-111.},277.,9,g);
    });
    s.spindle({-3397.,4510.},447.,8197);
    s.spindle({-3461.,4911.},511.,8199);
    s.street({-3126.,5220.},{-1502.,4898.},5,451.,243,29.,.0,74.);
    s.tree({-1597.,4789.},649.,42874,8,0.,.843);
    // The orangery projects from the riverside. A strip of dark fruit
    // trees and its little red wall are visible in the long view.
    s.avenue({-3261,4106},{-1021,4328},7,427.,341);
    s.avenue({-2270,3870},{-893,3973},4,571.,926);
    s.plot({-1682.,3927.},0.,1.,1292.,[&]{
       auto g=s.kilnAt({-1682,3927},.429);
       corner({},679.,281.,207.,.45,7190,g);
       portico({0.,-59.},647.,211.,5,g,371,true);
       parapet({0.,-252.},623.,76.,4,g);
       openHall({-7.,-284.},462.,311.,3,ivory(g,.78),1207);
       bangla({-7.,-598.},471.,216.,g);
       for(int s:{-1,1})pennon({s*259.,-336.},183.,179.,582+s,g);
       stairs({184.,115.},{154.,-46.},209.,7,g);
    });
    s.plot({-2771.,3460.},0.,1.,1039.,[&]{
        auto g=s.kilnAt({-2771.,3460.},.264);
        hall({},871.,436.,5,4312,g,1);
        pavilion({273.,-491.},271.,176.,61,g.milk(.71),0,2,false);
    });
    s.avenue({-2620,3097},{-1679,3383},4,363.,917);
    s.street({-5570,3011},{-3189,2827},7,381.,331,0.,0.,73.);
    s.wall({-5606.,2215.},{-4028.,2357.},421.,7,811,true);
    s.wall({-4028.,2357.},{-2131.,2528.},266.,9,631,false);
    s.wall({-2131.,2528.},{-1291.,3721.},289.,8,322,true);
    s.bastion({-4089.,2347.},427.,569.,367,3);
    s.bastion({-2159.,2527.},397.,471.,624,2);
    s.bastion({-1286.,3704.},317.,487.,227,1);
    s.tree({-5060.,2186.},437.,17281,3,0.,.751);
    s.tree({-3702.,2263.},336.,4846,5,0.,.749);
    s.tree({-2385.,2456.},471.,1291,4,0.,.641);
    s.bush({-2630.,2310.},168.,9180);
    s.bush({-5464.,2112.},173.,8382);
    // A few runners of ivy and sandstone at the foot of the walls.
    for(int i=0;i<38;i++){
       Dice D(i*9143+374);
       double x=-5326.+i*84.;
       s.bush({x,2067.+(x+5326.)*.109+D.f(-56.,51.)},D.f(39.,119.),18721+i);
    }
}
inline void overlooking(const Survey&s,P site){
   s.plot(site,134.,1.,1763.,[&]{
      auto g=s.kilnAt(site,.216);
      Bastion{{-187,0},537.,649.,781,g}.paintStone(2);
      highHouse({117.,-46.},411.,774.,1912,ivory(g,.67),1,true);
      hall({481.,-13.},567.,447.,2,9714,g,0);
      for(int i=-2;i<=2;i++){
          double x=134.*i-137.;
          banks::shrub({x,77.+28.*cos(i*1.421)},139.+68.*sin(i*1.73),4179+i,woods::hue(i));
      }
   });
}
inline void eastTown(const View&v){
    if(v.right()<3160.||v.top()>v.waterY(970.)+420.)return;
    Survey s{v,BLUE};
    // Hillside housing beyond the viaduct. The row of blue and green
    // kiosks runs out at an overhanging garden crowned with two towers.
    s.street({7770.,5580.},{10111.,5920.},8,366.,29,573.,485.,67.,.061);
    s.avenue({8116.,5246.},{10470.,5617.},7,421.,762,384.);
    s.avenue({11432.,5415.},{14992.,5903.},9,651.,964,247.);
    s.street({11070.,4670.},{14992.,4589.},9,492.,46,291.,62.,167.,.034);
    s.ledge({9911.,3685.},{13371.,4074.},1801.,117.,-7.,11,37);
    s.street({9271.,4240.},{12683.,4370.},11,421.,752,111.,178.,139.);
    overlooking(s,{11304.,3971.});
    s.street({8639.,3730.},{10720.,3421.},8,291.,76,67.,117.,39.);
    s.street({11280.,3197.},{13541.,3481.},6,372.,629,51.,76.,109.);
    s.avenue({8647.,3437.},{10768.,3253.},6,281.,221);
    s.wall({8617.,3051.},{10921.,2923.},342.,11,213,false);
    s.wall({10921.,2923.},{14210.,3341.},411.,16,258,true);
    s.bastion({10914.,2844.},613.,624.,874,3);
    s.bastion({9450.,2921.},395.,516.,437,1);
    // Under the paired blue gates the town runs out almost to the water.
    s.ledge({5140.,2747.},{7121.,2403.},1392.,143.,-49.,11,611);
    s.street({5320.,3591.},{6488.,3432.},5,321.,357,147.,128.,76.);
    s.street({4803.,3045.},{6882.,2860.},7,309.,119,171.,143.,67.);
    s.tree({5360.,2913.},532.,9137,3,123.,.683);
    s.spindle({5967.,2991.},423.,9128,129.);
    // Within the walls on the right, several floors overlook the parade.
    s.street({9047.,2487.},{11278.,2379.},6,437.,158,47.,0.,76.);
    s.avenue({11430.,2316.},{14249.,2013.},7,549.,472);
    s.plot({10208.,1990.},.0,1.,1154.,[&]{
        auto g=s.kilnAt({10208,1990},.296);
        hall({},1180,411,5,681,g,1);
        for(int j:{-1,1})pavilion({j*437.,-443.},261.,206.,57+j,g,0,2,false);
        pavilion({0,-428},515.,279.,913,ivory(g,.691),4,3,false);
        awning({34,-187},397.,167.,983,g);
    });
}
// The nearer buildings cut the lower courses of the viaduct.
inline void easternFront(const View&v){
    if(v.right()<3150.||v.top()>v.waterY(946.)+410.)return;
    Survey s{v,BLUE};
    s.street({4263.,2368.},{6019.,2357.},4,468.,625,0.,-21.,108.);
    s.street({5818.,2014.},{6810.,1913.},4,287.,693,0.,0.,69.);
    s.plot({4573.,2137.},.0,1.,1141.,[&]{
        auto g=s.kilnAt({4581.,2129.},.21);
        highHouse({},393.,589.,7201,ivory(g,.47),4,true);
        woods::spindle({-241.,23.},213.,.146,127,woods::fig);
    });
    // Verge of the occupied city. The walls are stepped down to the river.
    s.wall({4131.,2374.},{4961.,1718.},331.,7,74,true);
    s.wall({4961.,1718.},{6191.,1441.},419.,7,366,true);
    s.wall({6191.,1441.},{7820.,1744.},372.,8,71,false,0.,192.);
    s.bastion({4081.,2302.},375.,428.,87,3);
    s.bastion({4957.,1710.},413.,493.,83,2);
    s.bastion({6268.,1418.},478.,583.,661,1);
    s.wall({8913.,1665.},{10761.,1282.},566.,9,643,true,213.,0.);
    s.wall({10761.,1282.},{13142.,1431.},419.,12,826,false);
    s.bastion({10649.,1307.},518.,729.,82,2);
    for(int j=0;j<42;j++){
       Dice D(9194+j*251);
       P p=bez({4171,2238},{4760,1603},{6057,1278},{7360,1584},j/41.);
       s.bush(p+P{D.f(-63.,54.),D.f(-36.,47.)},D.f(48.,167.),14632+j);
    }
    s.tree({4278.,1870.},353.,1717,8,0.,.671);
    s.tree({5487.,1431.},445.,4973,1,0.,.793);
    s.tree({7254.,1312.},411.,7155,10,0.,.783);
    s.tree({7110.,1277.},313.,8713,5,0.,.647);
    s.tree({9617.,1490.},464.,6397,3,0.,.916);
    s.tree({10009.,1387.},496.,7425,2,0.,.777);
    s.bush({10218.,1354.},167.,1448);
    s.bush({9444.,1443.},171.,1447);
}
}
