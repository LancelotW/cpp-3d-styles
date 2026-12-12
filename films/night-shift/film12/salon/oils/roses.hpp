#pragma once
#include "laurel.hpp"
#include "hand.hpp"

namespace oils::roses {
// A dog rose. Each of the five cupped petals turns away from the sun
// along one edge, with a shallow notch in the farthest part of the lip.
inline void dogRose(const Pen& p,V centre,double radius,double tilt,double yscale,
        double light,double carmine,int key){
    p.push();p.move(centre);p.turn(tilt);p.scale(radius/28.,yscale*radius/28.);
    Rand r(key);
    auto c=[&](int high,int rose){return mix(C(high),C(rose),carmine)*light;};
    p.glow({3,8},34,31,C(0x210f09,.69));
    for(int j=0;j<5;j++){
        double angle=(j+.32)*tau/5.+r(-.15,.13);
        p.push();p.turn(angle);
        p.scale(r(.94,1.14),r(.93,1.08));
        double energy=.87-.126*sin(angle+tilt);
        V corner{-15.+r(-2,2),-21.+r(-2,2)},tip{-4.+r(-2,2),-27.+r(-1,2)};
        V curl{3+r(-2,1),-23.+r(-1,1)},other{11+r(-1,2),-26.+r(-2,2)};
        Path petal;
        petal.M({.2,2.}).B({-4,-6},{-21,-8},corner)
            .Q({-13,-31},tip).Q({-1,-26},curl)
            .Q({7,-27},other).B({26,-21},{13,-6},{.1,2}).close();
        p.push();p.move({1.44,.47});p.fill(petal,C(0x702d19,.67));p.pop();
        p.glaze(petal,{1,-23},22,25,{{0,c(0xfff9d6,0xf8b39f)*energy},
                {.29,c(0xffefc9,0xf0a786)*energy},{.64,c(0xf3cf9f,0xb85944)*energy},
                {.86,c(0xd59159,0x913323)*energy},{1,c(0x976034,0x601a17)*energy}},-.26);
        p.push();p.cut(petal);
        p.glow({-9,-13},8,16,C(0xbf6b4f,.31),-.71);
        p.glow({9,-10},5,11,C(0xb55e39,.38),.71);
        p.glow({1,-18},11,9,c(0xffedbe,0xf6c5ae).alpha(.42),.08);
        for(int i=0;i<15;i++){
            double x=r(-18,18),y=r(-30,-21);
            p.slash({{0,0},{x*.063,-6},{x*.87,-16},{x,y}},r(.26,1.39),
                (i%3?c(0xf6d8b5,0xca6950):c(0xffefc4,0xf6b69b)).alpha(r(.21,.67)));
        }
        p.pop();
        p.slash({corner,{-13,-31},tip+V(-4.,0),tip},2.56,c(0xffffea,0xffe3c6)*energy);
        p.slash({curl,{6,-27},other+V(1,0),other+V(3.,3.)},1.91,c(0xfffbda,0xffcdba));
        p.slash({{10,-7},{14,-14},{19,-16},{15,-21}},1.14,c(0xfff8c2,0xfcbea3).alpha(.64));
        p.pop();
    }
    p.dab({1,-1},7.5,6.4,.11,c(0x963d18,0x74230f));
    p.glow({-1,-3},7,6,c(0xfba432,0xe17d2b));
    for(int j=0;j<38;j++){
        double a=r(0,tau);V d=polar(a),v=d*r(3,10);
        p.dash(d*.7,v+V(.5,-1.1),.72,C(0xa34d20,.72));
        p.dab(v,r(.52,1.54),r(.42,1.09),a,c(0xffcb58,0xe7a542)*r(.67,1.15));
        if(j%2==1)p.dot(v-V(.47,.41),.55,C(0xffeca0,.92));
    }
    p.pop();
}
inline void bud(const Pen& p,V at,double tilt,double size,double lit){
    p.push();p.move(at);p.turn(tilt);p.scale(size,size);
    Path f("M 0 7 C -12 5 -17 -18 -10 -23 Q -3 -32 5 -26 C 17 -28 15 -4 7 5 Z");
    p.wash(f,{-13,-7},{12,-7},{{0,C(0xa94826)*lit},{.31,C(0xffbc92)*lit},
        {.56,C(0xd86d52)*lit},{.88,C(0x7c2918)*lit},{1,C(0x442410)*lit}});
    p.slash({{-12,-12},{-1,-18},{5,-14},{10,-24}},5.3,C(0xe79769)*lit);
    p.slash({{-9,-22},{-1,-24},{0,-29},{6,-27}},2.39,C(0xffc393)*lit);
    for(int s:{-1,1})laurel::blade(p,{0,9},{10.*s,-11.},7.4,lit*.95,165+s,s==1);
    p.pop();
}
inline void laurelLeaves(const Pen& p){
    p.glow({296,691},80,47,C(0x301909,.64));
    laurel::twig(p,{{360,683},{306,671},{291,620},{235,621}},3.,54,.86,96,5);
    laurel::twig(p,{{364,688},{336,678},{292,709},{258,701}},2.9,36,.82,123,7);
    laurel::blade(p,{311,663},{306,615},14,.97,19);
    laurel::blade(p,{287,652},{243,661},13.3,1.,85,true);
    laurel::blade(p,{297,675},{271,720},15,1.03,143,true);
    laurel::blade(p,{293,675},{316,707},10.4,.79,133);
}
inline void stems(const Pen& p){
    Arc spray{{273,642},{319,659},{383,692},{438,730}};
    Arc sprig{{269,691},{305,665},{399,703},{420,743}};
    Arc stalk{{310,624},{333,684},{398,702},{427,724}};
    for(Arc a:{spray,sprig,stalk}){
        p.stroke(a+V(0,1.6),C(0x3a1b10,.61),4.47);
        p.stroke(a,C(0x47502b),2.84);
        p.stroke(a+V(0,-.59),C(0xa7964e),1.12);
        p.dab(a.d,1.73,.96,.43,C(0xf2cf8a,.84));
    }
    p.slash({{386,700},{390,709},{396,713},{396,712}},3.91,0x46411f);
    laurel::blade(p,{410,713},{436,701},8.7,.69,182);
}
inline void bouquet(const Pen& p){
    laurelLeaves(p);
    dogRose(p,{265,660},21.,-.72,.84,.91,.20,349);
    dogRose(p,{303,640},18.6,.47,.85,.94,.77,432);
    bud(p,{328,648},.28,.72,.91);
    dogRose(p,{286,680},26.3,.26,.86,1.,.13,548);
    laurel::blossom(p,{259,682},9.8,.95,52);
    laurel::blossom(p,{295,705},6.8,1.02,132);
    laurel::blossom(p,{305,698},6.7,.88,133);
    laurel::blossom(p,{318,651},5.4,.94,134);
    bud(p,{249,638},-.83,.57,.82);
    p.dash({315,644},{318,627},1.03,C(0xfffabb,.84));
}
inline void clasp(const Pen& p) {
    p.glow({343,721},131,45,C(0x180e09,.72),.21);
    p.glow({394,734},64,31,C(0x180e09,.71),.36);
    p.glow({254,699},115,47,C(0x160f08,.66),.07);
    Path arm("M 173 630 C 210 637 247 651 278 660 Q 302 664 324 668 C 350 671 373 682 382 694 Q 387 707 365 719 Q 340 727 308 719 L 220 713 C 186 704 150 683 173 630 Z");
    p.wash(arm,{299,661},{277,719},{{0,0x995234},{.22,0xdd946a},{.41,0xfdd9a3},
          {.64,0xe4b17d},{.80,0xb97551},{1,0x61321d}});
    p.push();p.cut(arm);
    p.glow({318,709},39,19,C(0xffc685,.58),.14);
    p.glow({319,689},62,30,C(0xc77652,.58),.19);
    p.glow({277,677},43,40,C(0x72391e,.71));
    p.pop();
    Hand hand(0,26.);
    using F=Hand::Finger;
    F little{{303,708},{328,715},{349,724},{359,734},{360,739},7.45,.78,.77};
    F ring{{308,699},{343,706},{363,716},{373,731},{373,737},8.43,.84,.74};
    F middle{{315,689},{349,694},{375,704},{388,721},{388,729},9.54,.94,.66};
    F fore{{318,677},{351,678},{375,684},{394,698},{399,708},9.85,1.,.62};
    hand.finger(p,little,10);
    hand.finger(p,ring,11);
    Arc band{{335,696},{331,698},{328,707},{330,711}};
    goldCord(p,band,4.4,.91,7);
    jewel(p,{331,701},3.8,4.6,.34,.91);
    hand.finger(p,middle,12);
    stems(p);
    hand.finger(p,fore,13);
    p.glow({326,683},28,20,C(0x9e452f,.36),.53);
    p.glow({341,675},30,19,C(0xfab989,.39),.22);
    p.slash({{300,682},{319,682},{336,689},{344,690}},2.52,C(0xf4b07e,.69));
    p.slash({{324,697},{339,696},{357,701},{369,711}},2.67,C(0xfdd8a6,.64));
    F thumb{{290,668},{314,662},{333,664},{350,674},{357,682},10.74,.95,.69};
    hand.finger(p,thumb,14);
    p.slash({{343,675},{346,678},{352,683},{355,682}},1.27,C(0xffd098,.89));
    p.glow({308,678},26,25,C(0x893c20,.31));
}
} // namespace oils::roses
