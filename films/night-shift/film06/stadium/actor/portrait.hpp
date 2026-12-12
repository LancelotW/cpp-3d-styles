#pragma once
#include "ink.hpp"
namespace actor { namespace stencil {
// His expression is played in the angle of the head, the space under the
// brow and the lower jaw riding the breath. Coordinates around the tragus.
inline void headPrint(C c,double open){
    m(c,-67,14);b(c,-83,-13,-90,-46,-76,-77);
    b(c,-63,-108,-35,-121,2,-120);
    q(c,46,-120,61,-93);l(c,66,-77);q(c,72,-60,70,-47);
    l(c,78,-33);q(c,80,-26,74,-20);
    q(c,77,-8,84,-2);l(c,98,11);q(c,103,19,96,22);
    l(c,87,25);q(c,84,30,91,34);l(c,94,39);l(c,92,41);l(c,83,42);l(c,82,44+open*.6);
    q(c,97,47+open,90,53+open);l(c,82,57+open);
    q(c,86,67+open,80,74+open);q(c,74,82+open,59,81+open*.8);
    l(c,17,72+open*.35);q(c,-9,66,-33,52);l(c,-56,39);q(c,-61,27,-67,14);
}
inline void hair(const Block&w){
    auto c=w.c;
    // Close-cropped. Small discontinuities break up the high edge of the
    // ink. All marks are in skull coordinates, including the small curls.
    m(c,-68,24);b(c,-83,-4,-94,-48,-78,-79);
    b(c,-66,-109,-38,-123,2,-122);b(c,26,-122,50,-114,60,-94);
    l(c,57,-81);l(c,43,-79);l(c,45,-77);l(c,27,-74);
    l(c,22,-70);l(c,20,-59);l(c,17,-60);l(c,20,-47);l(c,14,-30);
    l(c,13,-9);l(c,7,-3);l(c,5,-14);l(c,-20,-11);
    l(c,-32,7);l(c,-51,27);l(c,-57,34);l(c,-67,32);w.strike(w.night);
    if(w.mono())return;
    m(c,-80,-21);q(c,-88,-45,-73,-81);q(c,-50,-119,1,-119);
    q(c,44,-118,56,-93);q(c,35,-107,7,-106);l(c,11,-104);
    q(c,-16,-105,-38,-92);l(c,-29,-95);l(c,-54,-78);l(c,-50,-79);
    q(c,-73,-60,-80,-21);w.strike(w.inkBlue);
    m(c,-65,29);q(c,-80,-6,-81,-30);l(c,-75,-11);l(c,-72,-34);
    q(c,-64,-54,-53,-60);l(c,-63,-43);l(c,-54,-51);l(c,-60,-25);
    l(c,-58,-8);l(c,-44,-19);l(c,-51,-8);l(c,-41,-12);l(c,-56,7);
    l(c,-52,12);w.strike(w.inkBlue);
    m(c,1,-121);q(c,43,-120,59,-94);l(c,56,-84);l(c,53,-89);
    l(c,51,-84);l(c,44,-99);l(c,43,-95);l(c,32,-107);
    l(c,34,-102);q(c,24,-114,1,-121);w.strike(w.shade);
    Dice rng(813);
    for(int n=0;n<63;++n){
        double a=rng(-2.98,-.59);
        double x=-7+79*std::cos(a),y=-47+74*std::sin(a);
        double r=rng(.78,1.94);
        if(x>52&&y<-91)continue;
        w.paint((n%7==0)?w.shade:w.night);dot(c,x+rng(-.7,.3),y+rng(-.64,2.4),r,r*.78);
    }
    for(int i=0;i<26;++i){
        double u=rng(),x=mix(22,59,u),y=-73-u*10+rng(-3,1.7);
        w.paint(i%4==2?w.shade:w.night);
        m(c,x,y);q(c,x+1,y-5,x+2.5,y-3);l(c,x+3.1,y-.3);fill(c);
    }
    w.paint(w.terra);
    curve(c,{3,-121},{24,-121},{44,-112},{54,-101},1.4);
    flick(c,{33,-111},{37,-105},1.9,-1);
    flick(c,{42,-108},{50,-98},2.3,.45);
    flick(c,{52,-100},{57,-91},1.6,-1.5);fill(c);
    w.paint(w.glow);flick(c,{37,-114},{47,-108},1.45,.6);fill(c);
}
inline void listen(const Block&w){
    auto c=w.c;
    m(c,7,13);l(c,1,27);q(c,-7,39,-17,27);q(c,-27,15,-28,-8);
    q(c,-29,-29,-10,-27);q(c,5,-26,8,-14);l(c,4,-8);
    q(c,-1,-4,5,2);w.strike(w.flesh);
    m(c,-8,26);q(c,-22,16,-22,-4);q(c,-24,-18,-15,-19);
    q(c,0,-22,2,-11);l(c,-5,-9);l(c,-9,-13);q(c,-16,-12,-15,-5);
    l(c,-13,3);l(c,-7,-4);q(c,-2,-6,1,3);l(c,-4,3);l(c,-1,9);
    l(c,-7,14);l(c,-10,11);l(c,-12,17);w.strike(w.shade);
    m(c,-21,12);l(c,-27,1);q(c,-34,-26,-12,-27);
    q(c,4,-27,8,-13);q(c,1,-21,-12,-21);q(c,-22,-21,-23,-8);w.strike(w.terra);
    m(c,-4,-15);q(c,-12,-18,-14,-12);l(c,-8,-8);l(c,-15,0);
    q(c,-11,2,-8,-1);l(c,-10,5);q(c,-7,5,-5,8);
    l(c,-6,1);l(c,-2,-3);l(c,-1,-7);w.strike(w.terra);
    m(c,-16,23);q(c,-5,30,3,17);q(c,-1,32,-11,29);w.strike(w.terra);
    w.paint(w.glow);cut(c,{-26,2},{-30,-27},{-8,-25},2.8);
    flick(c,{-5,-22},{6,-14},1.8,-1.8);flick(c,{-12,26},{-5,25},2.2,1);fill(c);
}
inline void watch(const Block&w){
    auto&p=w.p;C c=w.c;
    double lift=1.2*p.focus-.91*p.pain,aperture=(5.35+1.*lift)*(1.-p.blink);
    // The brow takes a little weight before the foot, then releases.
    double b=-29-lift+.9*p.breathe;
    m(c,27,-20);q(c,44,b-11,65,b-4);l(c,79,-31);l(c,74,-21);
    l(c,79,-10);l(c,73,-9);l(c,64,-8);l(c,51,-8);l(c,42,-6);
    l(c,48,-14);l(c,34,-8);w.strike(w.shade);
    m(c,31,b+5);q(c,44,b-9,65,b-7);l(c,74,b-3);l(c,71,b+1);
    q(c,58,b-3,49,b+1);l(c,45,b);w.strike(w.night);
    // A deliberately economical lid. The pupil can be seen turn upwards
    // before his neck straightens. Only the lower third catches light.
    double crease=-12.7-.64*p.focus+.43*p.pain;
    m(c,44,crease+1);q(c,56,crease-4-aperture,68,crease-2-aperture*.83);
    l(c,72,crease-2);l(c,66,crease+2);l(c,54,crease+1);w.strike(w.night);
    if(aperture>.25){
        save(c);m(c,50,crease);q(c,61,crease-aperture,68,crease-aperture*.94);
        l(c,70,crease-1);q(c,62,crease+1.9,50,crease);CGContextClip(c);
        w.paint(tint(w.bone,w.flesh,.18));CGContextFillRect(c,CGRectMake(45,-28,33,24));
        w.paint(w.night);double y=crease-1.1-2.34*p.look;
        dot(c,65+.65*p.look,y,4.4,5.45);
        w.paint(w.paper);dot(c,66.57+.65*p.look,y-1.06,.92,.78);end(c);
    }
    w.paint(w.terra);cut(c,{42,-13},{58,-27-lift},{70,-22-lift},1.58);fill(c);
    w.paint(w.glow);
    cut(c,{46,-7},{56,-12},{68,-9.6},1.67);
    flick(c,{36,-17},{47,-18},.88,-2.3);
    cut(c,{46,b-8},{55,b-12},{70,b-9},1.63);fill(c);
    w.paint(w.inkBlue);cut(c,{46,-4},{57,-8},{69,-6},1.28);
    flick(c,{32,-7},{47,-12},1.26,-1.1);fill(c);
    w.paint(w.rim);cut(c,{56,b-10},{65,b-12},{70,b-10},1.36);fill(c);
}
inline void skull(const Block&w){
    auto&p=w.p;C c=w.c;align(c,p.head,p.chin);
    if(w.win())CGContextScaleCTM(c,.956,1.024);
    double open=3.3+2.38*p.breathe+1.58*p.pain+1.18*p.shock-.4*p.focus;
    headPrint(c,open);w.strike(w.flesh);
    hair(w);
    if(w.mono()){end(c);return;}
    save(c);headPrint(c,open);CGContextClip(c);
    // A broken wedge of reflected violet from cheek to jaw.
    m(c,-65,42);l(c,-42,16);l(c,-3,12);l(c,8,4);l(c,10,19);
    l(c,20,41);l(c,50,61);l(c,66,69+open);
    l(c,87,66+open);l(c,86,81+open);l(c,60,87+open);l(c,-8,73);w.strike(w.shade);
    m(c,-23,17);l(c,-7,28);l(c,9,5);l(c,15,32);l(c,28,54);
    l(c,18,49);l(c,34,63);l(c,6,61);l(c,-21,51);w.strike(w.inkBlue);
    m(c,-5,40);l(c,22,52);l(c,60,74+open);l(c,50,74+open);
    l(c,20,66);l(c,11,61);w.strike(w.wine);
    // Broad planes of red earth are left clear for the printed surface.
    m(c,34,-72);l(c,50,-83);l(c,68,-87);l(c,76,-41);l(c,80,-33);
    l(c,65,-35);l(c,56,-42);l(c,44,-40);l(c,30,-30);l(c,39,-48);
    l(c,32,-59);l(c,42,-55);w.strike(w.terra);
    m(c,22,-4);l(c,43,-12);l(c,37,-5);l(c,57,-7);l(c,73,-4);
    l(c,82,1);l(c,69,12);l(c,51,17);l(c,35,29);l(c,36,20);
    l(c,23,20);l(c,29,10);l(c,24,9);w.strike(w.terra);
    m(c,37,30);l(c,62,15);l(c,73,17);l(c,68,21);l(c,53,22);
    l(c,56,25);l(c,48,28);l(c,61,38);l(c,68,56);l(c,50,50);w.strike(w.terra);
    m(c,55,21);l(c,74,17);l(c,87,25);l(c,87,29);l(c,97,40);
    l(c,77,35);l(c,68,34);w.strike(w.flesh);
    m(c,59,-81);l(c,66,-76);l(c,73,-43);l(c,79,-34);l(c,64,-39);
    l(c,64,-46);l(c,53,-52);l(c,64,-52);l(c,57,-63);w.strike(w.glow);
    m(c,41,3);q(c,55,-7,68,-3);l(c,73,1);l(c,57,6);l(c,60,3);
    l(c,35,11);w.strike(w.glow);
    m(c,68,-17);l(c,76,-23);l(c,92,2);l(c,104,12);l(c,99,23);
    l(c,87,24);l(c,79,20);l(c,70,21);l(c,65,15);l(c,71,15);l(c,77,9);
    l(c,74,-4);w.strike(w.terra);
    m(c,75,-19);l(c,83,-4);l(c,101,10);l(c,99,18);
    l(c,86,16);l(c,81,7);l(c,82,2);w.strike(w.glow);
    // The slight flare of the nostril follows his breath.
    double a=1.46*p.breathe+1.23*p.pain;
    m(c,66-a,15);q(c,70-a,21,76,18);l(c,80,16);
    q(c,85,15,88,20);l(c,97,21);l(c,86,26);l(c,79,23);
    q(c,68-a,24,66-a,15);w.strike(w.shade);
    m(c,71-a,20);q(c,80,13-a,85,21);l(c,78,20);l(c,76,22);w.strike(w.night);
    m(c,82,27);l(c,88,25);l(c,89,32);l(c,84,32);w.strike(w.glow);
    // Lip line and a changing sliver of negative space under it.
    m(c,53,51);q(c,62,38,81,33);l(c,89,34);l(c,96,39);
    l(c,92,42);q(c,78,41,66,46);l(c,59,51);w.strike(w.shade);
    m(c,53,52);q(c,65,40,93,40);l(c,95,49+open);
    q(c,81,46+open,69,49+open*.4);l(c,61,49);l(c,54,54);w.strike(w.night);
    m(c,62,49);l(c,76,47+open*.75);l(c,92,47+open);l(c,93,52+open);
    l(c,82,55+open);l(c,72,54+open*.4);w.strike(w.terra);
    m(c,80,54+open);l(c,89,53+open);l(c,83,61+open);l(c,74,60+open);
    l(c,63,50);w.strike(w.shade);
    m(c,68,58+open);l(c,82,57+open);l(c,88,70+open);l(c,77,76+open);
    l(c,67,73+open);l(c,55,62);l(c,64,65);w.strike(w.terra);
    m(c,75,62+open);l(c,83,60+open);l(c,85,69+open);l(c,80,72+open);w.strike(w.glow);
    // Three small cuts are enough to turn the mouth.
    w.paint(w.glow);
    cut(c,{70,50+open*.4},{81,49+open},{91,49+open},2.74);
    flick(c,{82,34},{91,35},2.27,-2);
    flick(c,{55,32},{51,47},1.9,1.6);fill(c);
    w.paint(w.shade);cut(c,{63-a,16},{62-a,22},{68-a,25},2.1);
    flick(c,{61-a,22},{56,29},1.68,1);
    cut(c,{58,47},{53,49},{51,56},2.4);
    flick(c,{22,24},{32,48},2.49,-1.6);fill(c);
    if(!w.win()&&p.clock>71.11&&p.clock<72.95){
        // As he listens the last light moves along the curve of the brow.
        // It reaches the brow a fraction before the chin starts to rise.
        double light=seq(p.clock,71.11,71.44,72.02,72.95);
        double x=mix(75.,36.,step(71.11,71.95,p.clock));
        m(c,78,-29);l(c,75,-43);l(c,62,-47);
        l(c,x,-42-.064*(76-x));l(c,x+3,-35-.103*(76-x));
        q(c,60,-40,78,-29);w.strike(w.rim,.83*light);
        w.paint(w.paper,.84*light);
        cut(c,{x+1,-43},{63,-46},{74,-39},2.11);fill(c);
    }
    watch(w);end(c);listen(w);
    // Brow, the damp plane of the cheek and the one edge of the nose.
    w.paint(w.rim);
    curve(c,{64,-76},{69,-63},{67,-55},{71,-44},2.25);
    flick(c,{70,-46},{77,-31},2.14,-.89);
    flick(c,{75,-18},{83,-3},2.31,1.8);
    cut(c,{85,0},{92,5},{99,15},2.28);
    cut(c,{48,3},{58,-2.7},{67,-2.1},2.03);
    flick(c,{69,13},{76,11},1.35,-2);
    flick(c,{80,49+open*.6},{89,49+open},1.67);
    flick(c,{81,61+open},{82,68+open},1.58);fill(c);
    if(!w.win()){
        // A little moisture at the hairline catches the key. The long
        // moving bead stays at the temple, clear of the eye and cheek.
        auto bead=[&](double x,double y,double size,double drag){
            if(size<.22)return;
            w.paint(w.terra);dot(c,x-.45,y+.8,size*1.5,size*1.7);
            w.paint(w.glow);m(c,x-1.4*size,y-1.4*size);q(c,x+2*size,y+2*size,x+1.24*size,y-3.6*size);
            l(c,x+.7*size,y-drag);fill(c);
            w.paint(w.rim);cut(c,{x+.85,y-drag*.91},{x-.08,y-1.7},{x-.3,y+.5*size},1.3*size);fill(c);
            w.paint(w.paper);dot(c,x-.2,y-.49,size*.72,size*.85);
        };
        double cycle=.195*p.clock+.82;
        double t=cycle-std::floor(cycle),d=step(.07,.87,t),g=seq(t,.02,.18,.8,.923);
        if(g>0)bead(27.4-8*d+.73*std::sin(p.clock*7),-60+58*d,1.83*g,6+6*d);
        bead(41,-65+.96*p.wind,1.34+.51*p.breathe,5.5);
        bead(34,-57.3+.66*p.breathe,.85+.43*p.wind,3.3);
        bead(58,-43.4+.69*p.pain,.9+.68*p.breathe,7.4);
    }
    if(w.style==3&&p.clock>56.31&&p.clock<57.035){
        // A narrow slit in the passage catches only the forward planes.
        // Leave the hair dark. The stripe separates into skin and sweat.
        save(c);headPrint(c,open);CGContextClip(c);
        m(c,23,-70);l(c,128,-80);l(c,130,90);l(c,63,85);
        l(c,35,41);l(c,24,15);l(c,31,-24);CGContextClip(c);
        double x=mix(96.,-19.,step(56.31,57.035,p.clock));
        double light=seq(p.clock,56.31,56.414,56.80,57.029);
        CGContextSetBlendMode(c,kCGBlendModeScreen);
        w.paint(tint(w.rim,w.paper,.36),.48*light);
        shape(c,{{x-40,-120},{x-17,-120},{x+47,112},{x+30,112}});
        w.paint(w.rim,.83*light);shape(c,{{x-46,-120},{x-42,-120},{x+29,112},{x+23,112}});end(c);
    }
    end(c);
}
} }
