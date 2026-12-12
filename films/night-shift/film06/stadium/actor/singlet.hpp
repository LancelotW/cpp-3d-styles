#pragma once
#include "portrait.hpp"
namespace actor { namespace stencil {
// Neck and shoulders have independent rotations. The insertion at the
// mastoid moves with the head, the one at the clavicle with the ribs.
inline void neck(const Block&w){
    auto c=w.c;auto&p=w.p;auto head=[&](double x,double y){return relative(p.head+rot({x*.001,y*.001},p.chin),p.hip,p.lean);};
    align(c,p.hip,p.lean);
    Pt n=head(-69,-13),r=head(13,51),a=head(-14,24);double v=11*p.breathe;
    m(c,n);q(c,n+Pt{10,71},{-38,-534-v*.33});l(c,-74,-495);l(c,33,-441);
    l(c,114,-448);q(c,{71,-509-v*.5},r);l(c,head(18,-14));w.strike(w.shade);
    if(!w.mono()){
        m(c,n+Pt{2,14});q(c,n+Pt{10,71},{-38,-534-v*.33});l(c,-70,-493);
        l(c,-28,-481);l(c,34,-493);l(c,53,-517);
        l(c,a+Pt{-19,16});w.strike(w.flesh);
        m(c,head(-58,36));q(c,{4,-574},{-27,-535});l(c,-52,-506);
        l(c,-8,-525);l(c,14,-524);l(c,38,-535);l(c,head(-38,51));w.strike(w.terra);
        m(c,head(-27,27));l(c,head(-6,39));l(c,head(12,67));
        q(c,{77,-539},{102,-471});l(c,32,-493);l(c,4,-519);
        l(c,48,-530);l(c,head(-19,55));w.strike(w.inkBlue);
        m(c,head(-4,38));q(c,{70,-547},{87,-507});l(c,104,-466);
        l(c,95,-465);l(c,83,-472);q(c,{56,-556},head(-4,38));w.strike(w.flesh);
        m(c,head(-22,27));q(c,{46,-551},{83,-493});l(c,72,-492);
        l(c,53,-530);l(c,56,-512);l(c,49,-511);q(c,{48,-563},head(-22,27));w.strike(w.terra);
        m(c,head(-24,37));q(c,{41,-557},{51,-523});l(c,44,-535);
        l(c,38,-552);l(c,40,-577);w.strike(w.flesh);
        w.paint(w.glow);cut(c,head(-17,38),{50,-561},{77,-507},3.9);
        cut(c,head(-56,34),{5,-563},{-35,-528},3.56);
        flick(c,{43,-531},{54,-508},2.46,1.74);fill(c);
        w.paint(w.wine);cut(c,head(-1,69),{81,-538},{92,-491},3.9);fill(c);
        w.paint(w.rim);cut(c,head(-61,34),{14,-574},{-19,-543},1.87);fill(c);
    }
    end(c);
}
inline void number(const Block&w){
    auto c=w.c;
    // The open cut of the three and the upturned terminal of the six.
    m(c,2,2);l(c,49,2);l(c,49,14);l(c,30,32);
    b(c,42,31,52,41,51,54);b(c,50,70,41,81,24,81);
    b(c,10,81,2,74,0,62);l(c,13,58);
    q(c,17,70,26,68);q(c,39,68,37,54);q(c,36,43,25,43);
    l(c,14,43);l(c,14,32);l(c,32,15);l(c,2,15);w.strike(w.night);
    m(c,105,10);q(c,97,-2,82,1);b(c,66,3,57,19,57,46);
    b(c,56,69,67,82,83,81);b(c,100,81,110,69,109,54);
    b(c,109,38,100,30,87,29);q(c,77,29,71,36);
    q(c,71,16,84,14);q(c,91,13,96,20);l(c,105,10);
    m(c,72,55);q(c,72,42,83,42);q(c,95,42,95,54);
    q(c,95,69,84,68);q(c,73,68,72,55);w.paint(w.night);CGContextEOFillPath(c);
}
inline void bib(const Block&w){
    C c=w.c;auto&p=w.p;
    double yaw=p.turn,x=121+4*p.breathe,y=-407.-5*p.breathe+3*p.pain;
    double factor=.85+.11*yaw,sway=6*std::sin(p.phase-.67)+3.8*p.wind;
    save(c);move(c,{x-137*factor,y});
    CGContextConcatCTM(c,CGAffineTransformMake(factor,-.041-.013*yaw,-.074,1.,0,0));
    m(c,1,11);l(c,38,7);l(c,71,10);l(c,143,6);l(c,146,62);
    l(c,143,104);l(c,147,117+sway*.4);l(c,88,119);l(c,40,121+sway);
    l(c,1,118+sway);l(c,-5,78);w.strike(w.deep);
    m(c,1,1);l(c,38,3);l(c,71,1);l(c,128,3);l(c,140,1);
    l(c,143,59);l(c,138,93);l(c,143,110+sway*.4);l(c,93,115);
    l(c,39,113+sway);l(c,1,110+sway);l(c,-5,78);l(c,-2,52);w.strike(w.yellow);
    m(c,4,4);l(c,25,4);l(c,13,13);l(c,6,47);l(c,2,23);w.strike(w.honey);
    m(c,91,115);l(c,136,100);l(c,131,95);l(c,139,90);l(c,143,110+sway*.4);w.strike(w.honey);
    m(c,0,65);l(c,5,83);l(c,35,102+sway*.7);l(c,17,100);l(c,29,110+sway);
    l(c,1,110+sway);l(c,-5,78);w.strike(w.honey);
    m(c,124,4);l(c,140,1);l(c,141,59);l(c,133,15);l(c,100,12);w.strike(tint(w.yellow,w.paper,.42));
    w.paint(w.paper);flick(c,{8,2},{57,6},2.6,3);flick(c,{61,11},{88,2},2.3,-2.2);
    flick(c,{99,113},{137,104},2.1,1.9);flick(c,{1,81},{7,66},1.87);fill(c);
    w.paint(w.honey);flick(c,{55,6},{102,4},2.4,1.75);
    cut(c,{131,80},{138,89},{122,99},3);flick(c,{85,113},{59,105+sway},4.65,1.6);fill(c);
    save(c);move(c,{15,15});CGContextConcatCTM(c,CGAffineTransformMake(1,.017*yaw,.014,1.04,0,0));number(w);end(c);
    w.paint(w.deep);flick(c,{8,10},{19,5},2.23);flick(c,{128,6},{135,13},2.4);
    flick(c,{7,101+sway},{17,104+sway},2.2);fill(c);
    w.paint(w.paper);flick(c,{9,9},{17,5},1.36);flick(c,{126,7},{135,12},1.45);fill(c);end(c);
}
inline void body(const Block&w){
    auto&p=w.p;C c=w.c;
    neck(w);
    align(c,p.hip,p.lean);
    double v=5*p.breathe,wy=8*p.wind,r=32*p.turn,flutter=5*std::sin(p.phase-.53);
    double sh=-532-v-4*p.pain;
    m(c,-36,sh);q(c,-82,-519-v,-99,-479);q(c,-112,-448,-105,-411);
    q(c,-107,-380,-110,-344);q(c,-108,-308,-96,-254);q(c,-90,-206,-110,-175);
    l(c,-106,-155);l(c,-123,-116+flutter);l(c,-117,-88+flutter);q(c,-57,-77,51,-93);
    l(c,97,-98);l(c,106,-154);l(c,104,-208);
    q(c,108,-257,124,-314);b(c,139+v,-352,143+v,-398,122+v,-440);
    l(c,91,-486);l(c,74,-505-v);q(c,28,-497-v,-36,sh);w.strike(w.green);
    if(!w.mono()){
        // Broad back plate. Rib cage and shirt change shape around the
        // shoulder, the binding is not a circle bolted onto an arm.
        m(c,-47,sh+6);q(c,-114,-500,-104,-415);l(c,-110,-344);
        q(c,-103,-279,-95,-239);l(c,-93,-211);l(c,-107,-176);
        l(c,-101,-158);l(c,-123,-116+flutter);l(c,-117,-88+flutter);
        l(c,-89,-83+flutter);l(c,-23,-94);l(c,-60,-119);
        l(c,-9,-107);l(c,-83,-146);l(c,-48,-147);
        l(c,-80,-165);l(c,-37,-182);l(c,-55,-189);
        l(c,-68,-206);l(c,-43,-267);l(c,-27,-252);l(c,-38,-310);
        l(c,17-r,-369);l(c,12-r,-454);w.strike(w.deep);
        m(c,-82,-428);q(c,-101,-465,-57,-508);q(c,-14,-532,21-r,-477);
        q(c,43-r,-423,16-r,-359);q(c,-24-r,-312,-50,-341);
        q(c,-85,-380,-82,-428);w.strike(w.deep);
        m(c,8-r,-483);q(c,55-r,-427,21-r,-357);
        q(c,0-r,-320,-38,-322);l(c,-58,-342);
        q(c,-4-r,-310,18-r,-376);q(c,42-r,-440,8-r,-483);w.strike(w.yellow);
        m(c,12-r,-369);q(c,31-r,-413,19-r,-463);l(c,8-r,-495);
        q(c,33-r,-456,33-r,-410);q(c,31-r,-382,12-r,-369);w.strike(w.honey);
        m(c,-87,-464);l(c,-88,-405);l(c,-98,-418);
        q(c,-112,-500,-38,sh);l(c,-11,sh+11);
        q(c,-61,-515,-87,-464);w.strike(w.pool);
        m(c,30-r,-496);l(c,73,-498-v);l(c,114,-449);l(c,124+v,-421);
        q(c,109,-432,101,-441);l(c,94,-433);l(c,87,-465);
        l(c,91,-445);l(c,80,-429);l(c,81,-402);
        l(c,59,-424);l(c,68,-422);l(c,53,-469);w.strike(w.pool);
        m(c,84,-485);l(c,113,-451);l(c,125+v,-416);l(c,104,-455);w.strike(w.light);
        // Deliberately broken folds below the number.
        m(c,94,-308);l(c,120,-297);l(c,105,-245);l(c,96,-252);
        l(c,62,-195);l(c,76,-201);l(c,45,-160);
        l(c,73,-178);l(c,95,-178);l(c,61,-145);
        l(c,87,-151);l(c,91,-125);l(c,97,-98);l(c,61,-99);
        l(c,33,-109);l(c,17,-105);l(c,-29,-119);l(c,50,-122);
        l(c,20,-132);l(c,35,-140);l(c,12+wy,-158);
        l(c,27,-153);l(c,49,-178);l(c,31,-170);l(c,57,-236);w.strike(w.pool);
        m(c,14,-250);l(c,-47,-204);l(c,-15,-233);l(c,-28,-230);
        l(c,8,-264);l(c,45,-272);w.strike(w.deep);
        m(c,97,-236);l(c,106,-244);l(c,100,-199);
        l(c,88,-181);l(c,89,-208);w.strike(w.light);
        m(c,93,-168);l(c,103,-186);l(c,104,-158);l(c,94,-144);l(c,98,-156);
        l(c,72,-143);w.strike(w.light);
        w.paint(w.deep);flick(c,{-79,-202},{3,-144},9,12);
        flick(c,{-40,-187},{24,-169},5.5,3.3);
        flick(c,{-41,-152},{29,-119},6,4.8);fill(c);
        w.paint(w.light);flick(c,{-35,-118},{77,-112},3.2,8.9);
        flick(c,{54,-159},{88,-193},3,-1.8);fill(c);
        // Saffron binding. A second pass breaks at the seam.
        m(c,-44,sh+4);l(c,-34,sh-4);q(c,13,-505-v,74,-512-v);
        q(c,88,-506,100,-475);q(c,84,-492,71,-498-v);
        q(c,9,-495-v,-44,sh+4);w.strike(w.yellow);
        w.paint(w.paper);cut(c,{-35,sh-3},{5,-508-v},{61,-511-v},2.8);fill(c);
        m(c,-118,-102+flutter);q(c,-27,-83,98,-112);l(c,98,-100);
        q(c,-13,-75,-117,-88+flutter);w.strike(w.deep);
        if(!w.win())bib(w);
        else{
            m(c,-6,-416);q(c,83,-429,110,-455);l(c,128,-412);
            q(c,79,-384,-22,-369);w.strike(w.red);
            m(c,-12,-401);l(c,119,-440);l(c,125,-423);l(c,-14,-387);w.strike(w.yellow);
        }
    }
    end(c);skull(w);
}
} }
