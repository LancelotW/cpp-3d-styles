#pragma once
// Two unrelated masters in the bays beside the little girl's portrait.
// Part of each work catches the beam when the guard goes out. They are
// still paint. Let the one moving animal be a small surprise.
namespace bays {
using Pos=oils::V;
using Col=oils::C;
using oils::Path;
using oils::Pen;
using oils::Arc;
using oils::Rand;
using oils::rect;
using oils::oval;

struct Atelier {
 mutable Bitmap west,east;
 static void tidal(Pen& p){
   Rand roll(7344651);
   p.sweep({1290,1},{1460,1072},{{0,0x182936},{.31,0x404d54},{.63,0x947e6c},{.8,0xe3ac69},{1,0xd5a965}});
   p.halo({1514,852},733,570,.072,{{0,Col(0xffecad,.82)},{.43,Col(0xffd693,.38)},{1,Col(0xe6aa62,0)}});
   // Cold storm rolling in from the west, and rims of warm vapour.
   for(int i=0;i<47;i++){
     double x=roll(720,2330),y=roll(-45,756)+.127*(x-1300);
     double span=roll(118,493),deep=roll(29,157);
     double night=oils::step(862.,126.,y);
     Col ash=oils::mix(Col(0xbd895f),Col(0x162637),oils::sat(night+.13*roll(-1,1)));
     Col light=oils::mix(Col(0xffda8d),Col(0x999c9e),night);
     double slope=.03+roll(-.16,.13);
     for(int j=0;j<28;j++){
       double u=roll(-1,1);
       Pos t={x+u*span,y+slope*span*u+deep*(roll(-.58,.36)-.59*(1-u*u))};
       double width=roll(.098,.71)*span,height=deep*roll(.21,.82);
       p.dab(t+Pos(1,12),width*1.013,height,slope,light.alpha(roll(.03,.27)));
       p.dab(t,width,height,slope,(ash*roll(.91,1.06)).alpha(roll(.08,.27)));
     }
   }
   for(int i=0;i<2210;i++){
     Pos a(roll(795,2097),roll(-52,996));
     double shade=oils::step(800.,72.,a.y);
     Col mist=roll()<.5?Col(0x171927):oils::mix(Col(0xffe5a5),Col(0xb5b6ad),shade);
     p.dab(a,roll(3,179),roll(.81,9.3),roll(-.14,.073),mist.alpha(roll(.017,.089)));
   }
   p.glow({1815,833},247,213,Col(0xffdd9d,.83));
   p.dot({1815,834},33,{0xffe9af,.91});
   p.wash(rect(712,1024,1366,522),{1503,1024},{1503,1506},
     {{0,0x877762},{.13,0x5e635f},{.61,0x344548},{1,0x19282b}});
   // Very far away the coast reads as a split blue-grey shore.
   for(int n=0;n<2;n++){
     Path ridge;ridge.M({820,1035});
     for(int i=0;i<=280;i++){
       double x=850.+4.4*i;
       double y=1015.-(29.+73.*sin(.0061*x+2.1+n)+roll(-11.,7.))*(n?.72:.93);
       y-=21.*sin(.024*x+.21*n);
       y+=13.*sin(.041*x-.45*n);
       ridge.L({x,min(1023.,y)});
     }
     ridge.L({2121,1038}).close();
     p.fill(ridge,Col(n?0x565352:0x66605b,n?.73:.48));
   }
   for(int n=0;n<17;n++){
     double x=roll(900,1981),y=roll(1019,1056),scale=roll(.47,1.39);
     p.line({x,y},{x-2*scale,y-55*scale},Col(0x322b27,.68),1.2*scale);
     p.fill(Path{{x,y-50*scale},{x+18*scale,y-11*scale},{x,y-7*scale}},Col(roll()<.6?0xeac884:0xc68249,.66));
     p.fill(Path{{x-3*scale,y-49*scale},{x-16*scale,y-14*scale},{x-3*scale,y-11*scale}},Col(0x786555,.86));
     p.dab({x,y-1},23*scale,3.2*scale,-.07,Col(0x392722,.84));
   }
   // The wake and broken column of low light are brushstrokes of
   // every length, with independently loaded gold, silver and indigo.
   for(int i=0;i<5480;i++){
     double y=roll(1022,1521),u=(y-1023.)/481.;
     double x=roll(862,2086),l=roll(8,86)*(1.+u),q=roll(-.05,.028)-.047*sin(x*.015+y*.029);
     double soft=exp(-oils::sq((x-1815.)/(45.+u*259.)));
     Col color=oils::mix(Col(0x233541),Col(0x0a1a20),u);
     if(roll()<.42)color=oils::mix(Col(0xddc490),Col(0x849692),u);
     if(roll()<soft)color=roll()<.5?Col(0xf7d78f):Col(0xe19b56);
     Pos a(x,y),b(x+l,y+l*q);
     p.dash(a,b,roll(.62,7.1)*(1.+u),color.alpha(roll(.041,.64)));
   }
   auto craft=[&](double x,double y,double scale,int seed,bool near){
     p.push();p.move({x,y});p.scale(scale,scale);p.turn(-.042);
     Rand f(seed);
     Col tar=near?0x21191c:0x51443c;
     Col rudder=near?0x4e2c1d:0x705445;
     Col honey=near?0xdfb063:0xb8a37c;
     Col rope=near?Col(0x1e1416,.94):Col(0x4d3930,.82);
     p.fill("M -256 -72 C -188 -60 -154 -42 -101 -45 L -28 -39 L 138 -51 L 259 -77 Q 239 -6 183 13 Q -28 32 -203 12 L -235 -9 Z",tar);
     p.fill("M -245 -94 L -187 -92 L -182 -69 L -121 -64 L -104 -55 L 104 -58 L 149 -73 L 237 -81 L 226 -62 Q 0 -15 -247 -65 Z",rudder);
     p.fill("M -252 -100 L -176 -104 L -184 -50 L -233 -58 Z",0x392921);
     p.lick({{-245,-81},{-114,-36},{50,-21},{252,-75}},7,8,7,3,honey*.68);
     p.lick({{-234,-47},{-93,-14},{72,-10},{234,-49}},3,3,4,2,honey*.67);
     p.lick({{-219,-14},{-91,5},{45,11},{209,-27}},4,7,5,3,honey*.48);
     for(int i=0;i<26;i++){
       double a=-224.+i*17.71,b=-24.-.00049*(a-5)*(a-5);
       p.fillBox({a,b,8.84,7.52},Col(0x1d1616,.97));
       if(f()<.65)p.line({a-2,b-1},{a+5,b},honey,f(.8,2.2));
     }
     for(int i=0;i<6;i++)p.fillBox({-247.+10*i,-96.+2*i,6.,10.},(honey*f(.67,1.13)).alpha(.84));
     p.line({121,-62},{344,-173},tar,6.);
     p.line({172,-61},{344,-174},rope,2.);
     p.line({177,-39},{348,-175},rope,1.75);
     auto mast=[&](double a,double top,double breadth,double roll){
       double lean=-38.+roll;
       Pos peak(a+lean,top);
       p.line({a,-47},peak,tar,7.4);
       p.line({a+4,-54},peak+Pos(3,13),honey*.53,2.8);
       p.line(peak,{a+129,-43},rope,2.72);
       p.line(peak,{a-103,-47},rope,2.36);
       p.dab(peak+Pos(0,140),19.3,5.4,-.05,tar);
       int count=3;
       double ht0=-top-178.;
       double above=top+83;
       for(int k=0;k<count;k++){
         double h=ht0*(k==0?.226:k==1?.322:.432);
         double half=breadth*(.57+.241*k);
         double xx=a+lean*(above/top);
         double tilt=-.09+.037*k+roll*.002;
         p.push();p.move({xx,above});p.turn(tilt);
         p.line({-half*1.24,0},{half*1.22,0},tar,5.2);
         p.line({-half*1.11,3},{half*1.19,3},(honey*.52).alpha(.78),2.8);
         double s=17.+k*6;
         Path silk;silk.M({-half,2}).Q({0,6},{half*1.01,-3}).B({half+s,13},{half+s,h*.69},{half*.86,h}).Q({-half*.04,h-31.},{-half*1.04,h-6.}).B({-half+s,h*.64},{-half+s,18},{-half,2}).close();
         p.wash(silk,{-half,0},{half+s*.84,h*.24},{{0,0x665143},{.25,0x9d8260},{.52,0xd4af75},{.856,0xf5d195},{1,0xad8f71}});
         p.push();p.cut(silk);
         for(int j=-5;j<=6;j++){
           double v=j*half/5.8;
           p.stroke(Arc{{v,1},{v+26,21},{v+17,h*.81},{v-3,h}},Col(0x463425,.25),1.6);
         }
         p.slash({{-half,6},{-half+32,h*.44},{-half+21,h*.63},{-half*1.04,h}},8.,Col(0x241d1a,.45));
         p.slash({{-half*.42,h*.86},{-2,h*.84},{half*.86,h*.91},{half*1.07,h*.6}},7.,Col(0xffe4a9,.73));
         p.pop();p.stroke(silk,Col(0x40302a,.58),2.15);
         p.pop();above+=h+6;
       }
       for(int j=-3;j<=3;j++){
         Pos lower(a+48.+j*9.6,-44),top=peak+Pos(0,111);
         p.line(lower,top,rope.alpha(.69),1.45);
       }
       for(int j=0;j<22;j++){
          double q=j*.039+.116;
          Pos k=oils::mix(peak+Pos(0,111),Pos(a+48,-44),q);
          p.line(k-Pos(28*q,1),k+Pos(28*q,1),rope.alpha(.7),1.58);
       }
       p.lick({peak,peak+Pos(-57,-21),peak+Pos(-72,18),peak+Pos(-126,1)},11,17,6,0,Col(0x9c3526,.9));
       p.lick({peak+Pos(0,7),peak+Pos(-57,-15),peak+Pos(-72,27),peak+Pos(-112,7)},4,6,1,0,Col(0xe5bb7c,.9));
     };
     mast(-144,-451,69.,8);
     mast(2,-664,101.,-9);
     mast(146,-529,82.,-8);
     p.line({105,-518},{345,-173},rope,2.33);
     p.line({107,-463},{318,-158},rope,1.93);
     p.fill("M167 -413 Q252 -286 325 -175 Q294 -154 239 -137 Q246 -263 167 -413 Z",Col(0xe4bd84,.86));
     p.fill("M184 -289 Q222 -219 230 -164 L180 -115 Q202 -189 184 -289 Z",Col(0xc8a16a,.95));
     p.line({-236,-221},{-263,-89},tar,4.);
     p.fill("M -236 -220 C -263 -246 -292 -213 -321 -241 L -330 -202 Q -271 -175 -241 -188 Z",Col(0x9a301f,.93));
     p.stroke("M -240 -209 Q -268 -229 -295 -211 L -318 -227",Col(0xf2dfac,.8),6.);
     for(int k=0;k<300;k++){
       Pos a(f(-378.,302.),f(3,169));double s=exp(-a.y/83.);
       Col j=oils::mix(Col(0x142124),Col(0x734937),f());
       if(f()<.31)j=Col(0xf5d59c);
       p.dash(a,a+Pos(f(2,76),f(-4,4)),f(1,8),j.alpha(f(.23,.78)*s));
     }
     p.pop();
   };
   craft(1131,1021,.41,36,false);
   craft(1602,1115,1.11,18,true);
   // A little burst of foam. Ivory, pale green and broken glazes.
   for(int i=0;i<800;i++){
      double x=roll(892,2025),y=1251.+201*pow(roll(),.7)+61*sin(x*.013921);
      Col c=roll()<.63?Col(0x15272e):Col(0x92a3a1);
      if(y<1337.+59*sin(x*.013921))c=Col(0xe4c691);
      p.dash({x,y},{x+roll(3,171),y+roll(-21,15)},roll(.63,18),c.alpha(roll(.03,.41)));
   }
   for(int i=0;i<13;i++){
     Pos a(roll(1337.,1921.),roll(228.,798.));
     double h=roll(3,8),r=h*2;
     p.lick({a-Pos(r,h),a-Pos(h,h),a,a},0,2,1,1,Col(0x1b2022,.91));
     p.lick({a,a+Pos(h,-h),a+Pos(r,-h*.73),a+Pos(r*1.4,-h*.26)},1,1,2,0,Col(0x1b2022,.91));
   }
 }


 static void mare(Pen& p){
   Rand g(3118);
   p.sweep({336,20},{461,1260},{{0,0x151c20},{.41,0x414442},{.68,0x5c503b},{.93,0x393229},{1,0x221c19}});
   p.glow({265,556},669,781,Col(0xa3814f,.36));
   for(int i=0;i<748;i++){
      Pos a(g(-221.,1124.),g(-100.,1500.));
      Col b=g()<.67?Col(0x121819):Col(0x9f8152);
      p.dab(a,g(16,121),g(3,32),g(-1.7,-.4),b.alpha(g(.024,.162)));
   }
   // The shadow of a courtyard beyond the reins.
   for(int i=0;i<8;i++){
      double h=g(880,1288),x=g(0,627);
      for(int j=0;j<56;j++){
       double t=g(-1,1),n=g(-1,1);
       p.dab({x+101*t,h+142*n},g(6,71),g(4,59),t*.75,Col(0x1b211b,g(.057,.266)));
      }
   }
   p.fill("M 0 1211 Q 144 1192 264 1225 C 435 1284 650 1217 944 1195 L 1561 1523 L -4 1523 Z",Col(0x1c2019,.81));
   p.fill("M -22 1363 Q 201 1278 754 1355 L 1277 1531 L -16 1531 Z",Col(0x151a17,.9));
   // Back, breast and drifts of hair in the bridle shadow.
   Path neck("M514 333 C722 229 918 330 1040 480 C1161 624 1257 834 1439 921 L1470 1513 L506 1517 C428 1391 472 1277 563 1132 C625 1022 654 961 617 812 C585 685 556 457 514 333 Z");
   p.wash(neck,{543,561},{1046,1241},{{0,0x8c6748},{.23,0xceb084},{.39,0x856346},{.67,0x503624},{.81,0x67452b},{1,0x211a1c}});
   p.push();p.cut(neck);
   p.glow({595,991},213,482,Col(0x251b16,.94),.361);
   p.glow({791,741},91,431,Col(0xe2bb84,.57),-.364);
   p.glow({626,1261},95,266,Col(0x946e44,.88),.36);
   p.glow({603,810},288,521,Col(0x211816,.95),-.456);
   p.glow({792,847},129,447,Col(0xa77540,.37),-.53);
   p.lick({{490,1354},{658,1138},{680,861},{662,704}},3,40,19,1,Col(0x170f11,.55));
   p.lick({{524,1480},{513,1338},{531,1296},{613,1188}},4,28,11,2,Col(0xbf8e55,.48));
   for(int i=0;i<544;i++){
     Pos a(g(405,1192),g(349,1532));
     p.dash(a,a+Pos(g(-39,54),g(21,131)),g(.7,5.66),Col(g()<.68?0x39302a:0xe4be86,g(.046,.21)));
   }
   p.pop();
   for(int j=0;j<276;j++){
     double k=g(0,1);
     Pos a(481+614*k,291+259*oils::sq(k)+g(-12,41));
     Arc lock{a,a+Pos(g(52,192),-172.2+93*k+g(0,69)),a+Pos(g(136,282),g(-21,228)),a+Pos(g(127,327),g(128,363))};
     Col c=oils::mix(Col(0x211414),Col(0x856446),.56*g());
     if(j>242)c=Col(0xccaa73);
     p.lick(lock,.5,g(2,27),g(2,11),.38,c.alpha(g(.27,.93)));
   }
   // Far ear against the warm side of the cloud.
   p.wash("M461 379 C431 323 417 205 438 143 Q457 114 514 220 C542 271 539 320 532 358 Z",{408,254},{544,238},{{0,0x835b39},{.21,0xf1d8a7},{.53,0x9a6841},{1,0x2d1c15}});
   p.fill("M441 162 Q429 223 467 292 Q502 303 487 242 L452 171 Z",Col(0x462a1d,.91));
   p.load({{442,147},{444,185},{501,197},{514,324}},6.,Col(0xf7dbb1,.69),7,638);
   // The forehead descends from the poll to the two folded lips. The
   // warm cheek is turned away from us; one side picks up a skylight.
   Path face("M495 287 C430 280 404 344 375 384 Q333 417 337 478 Q303 570 289 607 C266 651 236 695 200 744 Q171 792 139 819 Q107 857 97 897 C82 940 88 969 123 986 Q139 998 161 990 C171 1027 214 1040 247 1027 Q259 1024 270 1012 Q306 1002 316 976 C335 935 341 909 371 875 Q442 806 510 783 C565 807 656 781 688 737 C763 635 721 462 648 368 C606 307 538 282 495 287 Z");
   p.wash(face,{185,621},{706,917},{{0,0xa78556},{.157,0xe1caa4},{.44,0xb08858},{.679,0x764425},{1,0x3a2519}});
   p.push();p.cut(face);
   p.glow({278,677},227,471,Col(0xdfcba1,.86),.46);
   p.glow({186,941},159,169,Col(0x422b22,.92));
   p.glow({155,908},83,145,Col(0x5f5246,.97),.35);
   p.glow({145,957},76,71,Col(0x938471,.8));
   p.glow({445,503},193,111,Col(0x4e301a,.86),-.98);
   p.glow({624,672},144,242,Col(0x8b593a,.89),.31);
   p.glow({606,705},112,122,Col(0x784329,.81));
   p.glow({609,566},97,138,Col(0xdfb47a,.66),.42);
   p.glow({522,681},99,171,Col(0x2d211c,.9),.16);
   p.glow({479,607},132,256,Col(0x180e0f,.63),.72);
   p.glow({412,632},43,172,Col(0xcda574,.93),.56);
   p.glow({283,738},69,234,Col(0x6e442c,.86),.71);
   p.glow({358,572},56,126,Col(0xc19c6b,.83),.57);
   p.lick({{221,819},{287,667},{338,608},{369,509}},7,32,56,1,Col(0x896546,.39));
   p.lick({{218,805},{253,694},{349,571},{334,535}},1.3,12,17,1,Col(0xefe0be,.64));
   // The irregular pale stripe, broken round the eye and across the
   // damp velvet of the nose.
   Path blaze("M344 406 C400 384 402 324 449 327 Q460 349 444 404 Q426 440 400 462 Q357 502 354 549 Q298 652 278 719 Q230 737 221 782 Q164 818 149 868 Q139 885 127 871 Q133 822 119 764 L208 467 Z");
   p.fill(blaze,Col(0xeee0c2,.77));
   p.lick({{128,894},{157,783},{264,729},{308,544}},2,11,16,1,Col(0xf5e4bd,.83));
   p.lick({{301,632},{343,554},{339,408},{437,351}},2,16,40,0,Col(0xf5e1b4,.82));
   p.lick({{365,485},{349,466},{368,432},{408,417}},.8,13,17,2,Col(0xffffdf,.49));
   p.lick({{157,805},{222,711},{287,651},{280,618}},1,9,4,1,Col(0xffeabc,.72));
   p.slash({{312,820},{413,735},{387,750},{500,765}},19,Col(0x33221d,.81));
   p.slash({{436,690},{525,607},{464,540},{583,427}},21,Col(0xe4af75,.59));
   p.slash({{360,810},{524,709},{461,657},{499,603}},14,Col(0xe2ae75,.57));
   p.slash({{407,718},{451,670},{446,608},{509,528}},10,Col(0x301d1a,.69));
   p.lick({{468,799},{567,804},{668,781},{710,655}},1,39,28,0,Col(0x251717,.6));
   p.glow({370,493},78,61,Col(0x1c1513,.82),-.73);
   p.glow({239,871},57,143,Col(0xcd9663,.68),.37);
   p.dab({151,932},31,11,.31,Col(0xab9273,.54));
   for(int i=0;i<2512;i++){
     Pos a(g(53,766),g(301,1048));double angle=-1.15+.48*sin(a.x*.008+a.y*.004);
     Col bright=g()<.27?Col(0xffebc1):Col(0x331f1b);
     p.dash(a,a+oils::polar(angle)*g(6,53),g(.67,6.82),bright.alpha(g(.033,.197)));
   }
   p.pop();
   // Far brow, orbital socket, liquid pupil, lower lid, lacrimal duct.
   p.glow({397,485},97,70,Col(0x4b2b18,.84),-.66);
   p.lick({{335,504},{350,434},{387,408},{469,432}},1,20,13,1,Col(0xf4c084,.63));
   p.lick({{342,491},{370,448},{394,428},{448,437}},2,16,7,1,Col(0x472718,.9));
   p.lick({{346,520},{370,468},{402,463},{449,458}},6,24,15,2,Col(0x261413,.97));
   p.fill("M357 507 C375 478 398 464 426 470 Q405 520 369 515 Z",Col(0x171818));
   p.dab({388,493},24,13,-.51,Col(0x99592e,.89));
   p.dab({386,489},17,16,-.23,Col(0x110e10));
   p.lick({{352,500},{376,469},{411,459},{440,467}},2,7,3,.7,Col(0x0b0d0e,.94));
   p.lick({{364,516},{388,527},{420,489},{426,470}},2,6,5,.27,Col(0xeecc94,.84));
   p.dot({380,483},5.6,Col(0xfff4da));
   p.dot({395,485},2.1,Col(0xffdf9c));
   p.lick({{349,506},{373,527},{409,539},{448,466}},2,9,5,1,Col(0x51311f,.85));
   p.lick({{329,550},{362,521},{381,557},{426,508}},.81,6,4,.3,Col(0xd99559,.68));
   // Palate and lips.
   p.glow({150,884},72,84,Col(0x211514,.89),.44);
   p.fill("M105 908 C121 864 153 830 186 859 Q207 877 175 879 C165 888 171 920 118 921 Z",Col(0x170e0f,.96));
   p.dab({152,890},15,39,.57,Col(0x0b0d0e));
   p.lick({{101,903},{119,859},{164,821},{194,868}},2,16,10,1,Col(0xd6b687,.86));
   p.lick({{164,903},{170,872},{196,894},{199,850}},1,8,5,.42,Col(0xc5a274,.87));
   p.lick({{106,923},{148,933},{181,907},{187,883}},2,7,5,.3,Col(0x654134,.88));
   p.lick({{97,945},{121,967},{159,987},{205,961}},2,13,7,.3,Col(0xab8668,.81));
   p.lick({{151,988},{229,1009},{251,923},{284,930}},4,6,8,1,Col(0x160e11));
   p.lick({{167,999},{216,1036},{254,962},{275,950}},3,9,7,2,Col(0xd59b71,.62));
   for(int j=0;j<98;j++){
     Pos x(g(111,229),g(934,994));p.dab(x,g(.93,3.49),g(.65,1.46),-.67,Col(0x251815,g(.19,.71)));
     if(j<26)p.dash(x,x+Pos(g(-28,-9),g(6,27)),.8,Col(0xf7dbac,.47));
   }
   // Near ear, forelock and long hanging locks.
   p.wash("M511 337 C534 268 554 233 603 169 Q634 132 650 136 Q664 147 657 193 C650 258 619 315 599 356 Z",{554,230},{648,334},{{0,0xddbd8b},{.37,0x896345},{.78,0x47261a},{1,0x2a1916}});
   p.fill("M542 316 Q570 214 641 153 Q600 242 617 265 Q573 278 562 337 Z",Col(0x2b1c17,.91));
   p.lick({{639,147},{572,184},{568,264},{539,302}},1,8,7,1,Col(0xf7d9a4,.88));
   for(int k=0;k<93;k++){
     Pos a(g(415,538),g(252,312));double Fall=g(61,185);
     Arc q{a,a+Pos(-72,-43),a+Pos(-114,74),a+Pos(g(-177,-68),Fall)};
     Col h=oils::mix(Col(0x211313),Col(0xa7784f),g(.08,.56));
     if(k>79)h=0xcc9460;
     p.lick(q,.22,g(3,18),g(1,9),.07,h.alpha(g(.27,.93)));
   }
   auto leather=[&](Arc arc,double width){
     p.stroke(arc,0x1d1512,width+6);
     p.stroke(arc,0x65301e,width);
     p.stroke(arc,Col(0xba7742,.91),width*.16);
     p.stroke(arc+Pos(-2.3,-2.2),Col(0x311915,.91),width*.23);
     for(double t=.1;t<.96;t+=.106){
       Pos q=arc.at(t);p.dot(q,3.26,Col(0xc78a47,.97));
       p.dot(q-Pos(.8,1),1.17,Col(0xffdea5));
     }
   };
   auto stud=[&](Pos a,double r){
     p.dot(a,r+4,0x261611);p.dot(a,r,0x80532f);p.dot(a-Pos(3.6,1),r*.75,0xe3b168);
     p.dot(a,r*.56,0x3b2419);p.dot(a-Pos(7,8),r*.14,0xffe8ad);
   };
   // A ribbed red-brown bridle and little gold bosses.
   leather({{504,273},{536,382},{525,417},{546,480}},27.);
   leather({{349,353},{402,365},{470,424},{562,422}},21.);
   leather({{536,419},{495,624},{315,708},{285,884}},23.);
   leather({{191,745},{233,743},{320,799},{348,863}},35.);
   leather({{291,889},{461,819},{508,865},{611,804}},16.);
   leather({{285,896},{402,1157},{918,1248},{1157,716}},13.);
   leather({{263,905},{422,1208},{882,1231},{1192,745}},9.);
   stud({535,422},25);stud({309,814},19);stud({281,897},29);
   for(int j=0;j<24;j++){
    double a=j*oils::tau/24.;
    Pos q={535+cos(a)*35,422+sin(a)*35};p.dot(q,3.47,0xd4a665);
   }
   p.glow({575,737},416,641,Col(0x28170f,.14),.62);
 }
 static void paint(Bitmap& dst,bool left){
    double x0=left?775:0,span=1225;
    oils::Board layer({x0,0,span,1500},.527);
    Pen pen(layer.cg,layer.b);
    if(left)tidal(pen);else mare(pen);
    layer.scumble(1.571,1.143,2);
    dst.x=x0;dst.y=0;dst.s=layer.density;dst.w=layer.w;dst.h=layer.h;
    dst.data.resize(dst.w*dst.h);
    static_assert(sizeof(oils::RGBA)==sizeof(RGBA));
    memcpy(dst.data.data(),layer.data(),size_t(dst.w)*dst.h*4);
 }
 V sample(bool left, V p)const{
    auto& c=left?west:east;
    if(c.data.empty())paint(c,left);
    return square(c.at(p.x,p.y));
 }
};
} // namespace bays
