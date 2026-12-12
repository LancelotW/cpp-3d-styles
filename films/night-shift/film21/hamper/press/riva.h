#pragma once
namespace stella {
void Press::skyBand(){
 box(sky,0,0,1500,665);
 // The squeegee is riding low at the top of the screen.
 ink(wave,"M0 0 L1500 0 1500 280 Q933 147 574 166 C340 186 223 140 0 232Z");
 ink(sea,"M0 0 L1500 0 1500 94 Q772 49 406 101 L0 164Z",.51f);
 for(int j=0;j<27;j++)for(int i=0;i<147;i++){
  float x=10.1f*i+5.05f*(j&1),y=41+j*8;
  float mix=ss(240,43,y+.036f*(x-760));
  if(mix>.07f)dot(blue,x,y,1.91f*mix,.57f);
 }
 ink(white,"M75 234 Q124 225 167 226 Q183 205 209 214 "
  "C226 193 273 184 293 216 L318 217 Q333 209 365 221 L485 226 "
  "C387 227 380 239 301 233 L207 232 L159 239Z");
 ink(pale,"M907 314 Q1073 282 1141 295 Q1176 271 1202 288 "
  "Q1222 279 1241 295 L1342 305 1214 311 1131 307Z");
}
void Press::sun(){
 dot(chrome,500,410,320);
 dot(lemon,493,404,314);
 for(int j=0;j<85;j++){
   float y=425+j*3.95f;
   float dx=sqrtf(max(1.f,314.f*314.f-sq(y-404)));
   if(y<707)line(chrome,493-dx+2,y,493+dx-2,y,.5f+j*.033f,.78f);
 }
 // Two forked swifts in the open corner.
 auto swift=[&](float x,float y,float a,float r,Ink c){
   save();shift(x,y);turn(a);scale(r,r);
   ink(c,"M-68 -22 Q-24 -24 0 -6 C22 -24 42 -30 67 -26 Q28 -15 0 10 Q-16 -10 -68 -22Z");restore();
 };
 swift(149,147,5,.76f,white);swift(258,118,-8,.47f,white);
 swift(355,278,-17,.63f,black);swift(283,311,8,.39f,black);
}
void Press::seaBand(){
 ink(sea,"M22 470 L134 418 262 490 310 477 382 530 750 527 815 497 929 481 1097 404 1174 447 "
    "1320 391 1510 315 1500 688 0 693Z");
 ink(wave,"M697 519 L756 488 837 451 919 438 1015 395 1060 386 1207 443 1264 445 1319 424 1447 439 1492 653 663 643Z");
 ink(blue,"M889 514 L976 485 1040 470 1095 463 1320 463 1500 490 1500 560 797 557Z");
 ink(white,"M980 492 L980 472 999 471 998 463 1015 463 1015 455 1036 455 1036 431 1041 426 1047 432 1047 458 "
  "1067 456 1067 470 1087 472 1087 445 1092 437 1099 445 1099 468 1139 459 1139 490Z");
 ink(red,"M997 464 L1007 456 1019 464 Z M1084 445 L1091 432 1101 445Z "
         "M1029 432 L1042 415 1053 432Z M1050 458 L1060 450 1068 458Z");
 for(int j=0;j<7;j++)box(blue,1001+j*12,475,4,8);
 for(int j=0;j<5;j++){
   float t=1151+j*16;
   oval(blue,t,439+j%3*8,6,23-j%2*7);
 }
 box(blue,0,529,1500,234);
 box(white,0,529,1500,6);
 box(sea,0,540,1500,200);
 ink(wave,"M-30 564 Q125 585 277 573 L800 549 736 566 1131 558 1501 562 1501 741 0 755Z");
 ink(black,"M0 636 L403 620 281 639 699 604 1030 619 1500 571 1485 635 544 685 0 703Z",.58f);
 ink(sea,"M0 680 Q416 625 728 654 Q1144 643 1500 600 L1500 737 0 737Z");
 Rng r(454);
 for(int j=0;j<45;j++){
   float x=r(124,1410),y=r(543,711),d=r(8,118);
   line(j%3?white:blue,x-d*.5f,y,x+d*.5f,y-r(-2,3),r(1.5f,5.f),r(.35f,.90f));
 }
 // Glints under the sun, made by lifting little horizontal strips of resist.
 for(int j=0;j<12;j++){
   float x=r(483,579),y=541+j*12.4f;
   float d=r(25,186);
   line(j%2?white:lemon,x-d*.5f,y,x+d*.5f,y-r(-1,1.7f),r(3.7f,8.2f));
 }
 spark(white,490,591,41);spark(white,607,658,18);spark(white,277,618,13);
 // A tiny lateen boat below the diver, leaning into the same breeze.
 save();shift(780,512);turn(6);
 ink(white,"M-4 -104 L-4 41 -89 41 Q-34 -16 -4 -104Z M3 -76 Q12 -25 56 30 L4 35Z");
 ink(red,"M-10 -88 L-8 -53 -28 -53Z M-9 -37 L-9 -7 -54 -8 -41 -31Z");
 ink(black,"M-105 49 L65 39 41 59 -76 65Z");
 line(black,0,-109,0,54,4);ink(red,"M0 -110 L36 -101 0 -95Z");
 restore();
}
void Press::spring(){
 // High platform in milk enamel with an offset indigo side.
 ink(black,"M1204 313 L1242 310 1242 503 1171 524 1171 539 1321 539 1337 296 1197 291Z");
 ink(white,"M1219 305 L1225 307 1257 325 1257 406 1158 421 1158 435 1257 434 "
    "1257 477 1219 505 1219 518 1302 513 1302 296Z");
 ink(blue,"M1158 435 L1198 445 1257 441 1257 430Z M1226 304 L1257 325 1257 311Z");
 ink(black,"M1088 291 L1311 268 1351 277 1129 305 1088 301Z");
 ink(white,"M1088 283 L1311 260 1341 270 1122 293 1088 293Z");
 pen(white,6,"M1189 272 L1189 250 Q1189 241 1199 240 L1303 231 Q1316 230 1316 241 L1316 261");
 line(white,1230,239,1230,269,5);line(white,1271,236,1271,262,5);
 pen(black,5,"M1305 523 L1331 296 Q1333 283 1343 286 Q1352 287 1350 301 L1329 491");
 for(int j=0;j<11;j++)line(black,1329-j*1.83f,306+j*17,1349-j*1.83f,300+j*17,3.9f);
 line(black,1351,275,1351,114,4);
 ink(red,"M1351 116 C1392 104 1409 140 1466 124 Q1439 152 1409 154 "
    "L1431 173 Q1394 168 1351 160Z");
 pen(white,4,"M1355 128 Q1372 125 1403 136");
}
void Press::pavilion(){
 // Striped beach umbrellas. The lower edge of each gore is a little different.
 auto shade=[&](float x,float y,float r,float angle,Ink colour){
  save();shift(x,y);turn(angle);scale(r,r);
  line(black,0,-5,0,242,7);
  ink(oxide,"M-187 114 Q-122 12 -4 0 Q124 8 193 110 "
    "Q152 142 127 122 Q100 146 72 128 Q45 154 13 131 Q-26 156 -59 135 Q-91 150 -122 131 Q-153 144 -187 114Z");
  ink(white,"M-192 112 Q-139 28 -4 -2 Q127 15 195 107 Q147 114 124 121 "
    "Q93 110 68 126 Q47 108 9 128 Q-26 114 -58 131 Q-94 115 -121 127 Q-152 110 -192 112Z");
  ink(colour,"M-190 112 Q-134 29 -4 -2 Q-116 65 -122 127 Q-154 109 -190 112Z "
  "M-56 131 Q-62 53 -4 -2 Q-11 64 9 128 Q-26 114 -56 131Z "
  "M68 126 Q60 50 -4 -2 Q109 47 124 121 Q93 110 68 126Z");
  dot(black,-4,-3,6);restore();
 };
 shade(1391,492,1.37f,12,red);shade(1084,578,.81f,-11,chrome);
 shade(39,570,.98f,-12,red);
}
void Press::coast(){
 skyBand();sun();seaBand();spring();pavilion();swimmer();
}
}
