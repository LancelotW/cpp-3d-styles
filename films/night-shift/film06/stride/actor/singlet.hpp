#pragma once
#include "portrait.hpp"
namespace actor { namespace stencil {
// Neck and shoulders have independent rotations. The insertion at the
// mastoid moves with the head, the one at the clavicle with the ribs.
inline void neck(const Block&w){
    auto c=w.c;auto&p=w.p;
    // From the mastoid (head space) to sternum and acromion (rib space).
    auto H=[&](double x,double y){return relative(p.head+rot({x*.001,y*.001},p.chin),p.hip,p.lean);};
    align(c,p.hip,p.lean);
    double v=9*p.breathe;
    Pt coat={-40.,-529.-v*.52}, trap={-75.,-506.-v*.2};
    Pt n=H(-76,14),throat=H(21,59),g=H(19,80),chin=H(43,72);
    Pt tie={83.,-499.-v*.45};
    auto edge=[&](){
        m(c,n);b(c,H(-73,47),{-12,-553-v*.6},coat);
        q(c,{-60,-520-v*.5},trap);
        l(c,-85,-469);l(c,26,-441);l(c,112,-452);
        b(c,{96,-483},{86,-502-v*.45},g+Pt{3,9});
        q(c,g+Pt{4,6.8},g+Pt{3,3.1});
        q(c,g+Pt{2,-1},chin+Pt{-1,4});l(c,throat+Pt{15,-26});l(c,H(-13,-12));
    };
    edge();w.strike(w.shade);
    if(!w.mono()){
        save(c);edge();CGContextClip(c);
        m(c,n);b(c,H(-73,47),{-12,-553-v*.6},coat);
        l(c,trap);l(c,-79,-456);l(c,28,-460);
        q(c,{41,-517-v*.54},H(-23,30));w.strike(w.flesh);
        m(c,H(-69,29));q(c,{-5,-547-v*.43},{-50,-513-v*.5});
        l(c,3,-512);l(c,17,-521);l(c,14,-508);
        q(c,{36,-549},H(-37,54));l(c,H(-50,67));w.strike(w.terra);
        // The shadow under his jaw falls across the paired neck muscles.
        m(c,H(-57,20));q(c,H(-4,22),H(53,54));
        l(c,g+Pt{15,14});l(c,g+Pt{-5,23});
        b(c,{68,-563},H(-10,61),H(-31,51));w.strike(w.inkBlue);
        m(c,H(-19,36));b(c,H(-15,78),{53,-533-v*.63},tie);
        l(c,65,-486);l(c,45,-508);q(c,{34,-536},H(-19,36));w.strike(w.flesh);
        m(c,H(-16,52));q(c,{50,-540-v*.43},tie);
        l(c,73,-495);l(c,53,-522);q(c,{47,-546},H(-16,52));w.strike(w.terra);
        m(c,g+Pt{1,-1});l(c,g+Pt{5,6});q(c,{91,-494},{117,-454});
        l(c,95,-471);l(c,87,-491);l(c,83,-520);w.strike(w.flesh);
        w.paint(w.wine);
        cut(c,H(-3,58),{84,-539-v*.43},tie+Pt{17,22},4.7);
        cut(c,H(-39,46),{39,-546-v*.53},{23,-506},4.6);fill(c);
        w.paint(w.glow);
        cut(c,H(-61,48),{7,-563-v*.43},{-37,-531-v*.22},5.3);
        cut(c,H(-12,68),{54,-538-v*.43},{78,-505-v*.31},3.1);
        cut(c,{23,-531-v*.33},{41,-516},{48,-509},2.3);fill(c);
        w.paint(w.rim);cut(c,H(-66,44),{6,-567-v*.43},{-24,-544-v*.22},1.6);fill(c);
        end(c);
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
inline void jerseyOutline(const Block&w){
    C c=w.c;auto&p=w.p;
    double v=5*p.breathe,flutter=5*std::sin(p.phase-.53);
    double sh=-532-v-4*p.pain;
    m(c,-36,sh);q(c,-82,-519-v,-99,-479);q(c,-112,-448,-105,-411);
    q(c,-107,-380,-110,-344);q(c,-108,-308,-96,-254);q(c,-90,-206,-110,-175);
    l(c,-106,-155);l(c,-123,-116+flutter);l(c,-117,-88+flutter);q(c,-57,-77,51,-93);
    l(c,97,-98);l(c,106,-154);l(c,104,-208);
    q(c,108,-257,124,-314);b(c,139+v,-352,143+v,-398,122+v,-440);
    l(c,91,-486);l(c,74,-505-v);q(c,28,-497-v,-36,sh);
}
struct Opening {
    const Block &w;
    C c;
    Pt s,top,back,base,heel,front,chevron;
    double v,turn,sh;
    explicit Opening(const Block&ink):w(ink),c(ink.c){
        auto &p=w.p;
        s=relative(p.shoulder[0],p.hip,p.lean);
        v=5*p.breathe;turn=p.turn;sh=-532-v-4*p.pain;
        back={-62.-11.*turn,-445.-v};
        base={-27.-17.*turn,-371.-v+.9*turn};
        heel={17.-22.*turn,-405.-v};
        front=s+Pt{40,12};top={-27.-10.*turn,sh+8.};
        chevron=base+Pt{26.,-1.};
    }
    void path()const{
        m(c,top);b(c,{-58.-8*turn,sh+24},back-Pt{7,25},back);
        b(c,back+Pt{7,46},base-Pt{20,4},base);
        q(c,chevron,heel);
        b(c,heel+Pt{8,-22},front+Pt{12,29},front);
        q(c,s+Pt{31,-34},top);
    }
    void reversePath()const{
        m(c,top);q(c,s+Pt{31,-34},front);
        b(c,front+Pt{12,29},heel+Pt{8,-22},heel);
        q(c,chevron,base);b(c,base-Pt{20,4},back+Pt{7,46},back);
        b(c,back-Pt{7,25},{-58.-8*turn,sh+24},top);
    }
    void draw()const{
        save(c);jerseyOutline(w);CGContextClip(c);
        path();w.strike(w.flesh);
        save(c);path();CGContextClip(c);
        m(c,back+Pt{1,24});b(c,back+Pt{13,39},base+Pt{-18,-5},base);
        l(c,base+Pt{40,4});l(c,heel-Pt{-17,16});
        q(c,s+Pt{30,25},s+Pt{11,19});q(c,s+Pt{-7,55},back+Pt{1,24});w.strike(w.shade);
        m(c,back+Pt{6,13});q(c,back+Pt{16,57},base);
        l(c,base+Pt{19,8});q(c,base+Pt{11,3},s+Pt{-9,61});
        l(c,base-Pt{5,22});w.strike(w.inkBlue);
        m(c,back+Pt{-4,3});q(c,s+Pt{-46,20},s+Pt{3,18});
        l(c,front+Pt{25,15});l(c,front+Pt{18,-93});
        l(c,top);l(c,{-90.,-535.});w.strike(w.terra);
        w.paint(w.wine);
        cut(c,back+Pt{6,-7},back+Pt{4,22},base-Pt{11,8},4.4);
        cut(c,s+Pt{3,41},base+Pt{9,-25},base+Pt{5,-5},4.8);fill(c);
        end(c);
        // Cloth rolls under the latissimus. The back of the shirt follows the
        // shoulder rather than exposing an empty oval as the arm goes forward.
        m(c,top);b(c,{-59.-8*turn,sh+24},back-Pt{7,25},back);
        b(c,back+Pt{7,46},base-Pt{20,4},base);q(c,chevron,heel);
        b(c,heel+Pt{8,-22},front+Pt{12,29},front);
        q(c,front+Pt{21,30},heel+Pt{6,2});
        q(c,chevron+Pt{2,8},base+Pt{-2,9});
        b(c,base+Pt{-29,3},back+Pt{-5,43},back-Pt{8,0});
        b(c,back-Pt{15,40},{-66.-8*turn,sh+13},top-Pt{7,5});
        w.strike(w.honey);
        m(c,back+Pt{4,15});q(c,base-Pt{23,3},base);q(c,chevron,heel);
        q(c,chevron+Pt{2,8},base+Pt{-2,9});q(c,base-Pt{27,-6},back+Pt{4,15});w.strike(w.yellow);
        w.paint(w.paper);cut(c,base-Pt{14,4},base+Pt{14,7},heel-Pt{4,-7},2.2);fill(c);
        // A pressure fold in the cloth points to the lower seam on the swing.
        m(c,back-Pt{8,1});q(c,back+Pt{-8,48},base-Pt{12,-10});l(c,base-Pt{22,-6});
        l(c,base-Pt{17,-22});l(c,back+Pt{-16,33});l(c,back+Pt{-8,39});w.strike(w.pool);
        end(c);
    }
};
inline void body(const Block&w){
    auto&p=w.p;C c=w.c;
    neck(w);
    align(c,p.hip,p.lean);
    double v=5*p.breathe,wy=8*p.wind,r=32*p.turn,flutter=5*std::sin(p.phase-.53);
    double sh=-532-v-4*p.pain;
    jerseyOutline(w);w.strike(w.green);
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
        Opening(w).draw();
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
