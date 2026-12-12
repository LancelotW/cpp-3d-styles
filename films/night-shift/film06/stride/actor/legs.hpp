#pragma once
#include "flats.hpp"
#include "dressing.hpp"
namespace actor { namespace stencil {
struct Muscle {
    Colour skin,shade,black,clay,orange,rim,reflection;
    Muscle(const Block&w,int side)
      :skin(side?w.shade:w.flesh),shade(side?w.inkBlue:w.shade),black(side?w.night:w.inkBlue),
       clay(side?w.flesh:w.terra),orange(side?w.terra:w.glow),rim(side?w.glow:w.rim),
       reflection(side?w.flesh:w.wine){}
};
inline void calf(const Block&w,int side,double compress){
    auto&p=w.p;C c=w.c;Pt k=p.knee[side],a=p.ankle[side];Muscle z(w,side);
    double press=p.contact[side]?seq(p.strike[side],0,.075,.16,.42):0;
    double swell=7*press+8*compress;
    // The belly of the calf lifts as he pushes off. The tibial crest is
    // the other, straighter edge, carrying one long cut of reflected sun.
    bone(c,k,a,451);
    m(c,-44,-14);q(c,-39,37,-47,51);b(c,-64-swell,98,-55-swell,170,-41,223);
    q(c,-20,316,-24,377);l(c,-30,421);q(c,-36,445,-27,462);l(c,-36,478);
    q(c,6,502,31,468);q(c,28,447,25,436);q(c,21,422,28,365);
    l(c,34,292);b(c,38,249,37,215,43,177);q(c,48,125,45,77);
    l(c,49,51);q(c,59,11,46,-24);q(c,25,-36,-44,-14);w.strike(z.skin);
    if(!w.mono()){
        m(c,-44,-14);q(c,-39,37,-47,51);b(c,-64-swell,98,-55-swell,170,-41,223);
        q(c,-20,316,-24,377);l(c,-30,421);q(c,-36,445,-27,462);l(c,-29,470);
        l(c,-4,460);l(c,-3,443);l(c,4,428);l(c,-1,381);l(c,9,325);
        l(c,-1,350);l(c,2,312);l(c,-5,327);l(c,-3,275);l(c,4,242);
        l(c,3,187);l(c,-6,206);l(c,5,133);l(c,-3,63);l(c,-12,28);w.strike(z.shade);
        m(c,-47,56);q(c,-63-swell,121,-48,156);l(c,-47,126);l(c,-43,133);
        l(c,-41,107);l(c,-38,118);l(c,-30,90);l(c,-21,144);l(c,-18,111);
        l(c,-12,144);l(c,-4,101);l(c,-18,38);l(c,-37,38);w.strike(z.black);
        m(c,-44,179);l(c,-45,135);l(c,-31,113);l(c,-35,153);
        l(c,-28,141);l(c,-23,163);l(c,-10,139);l(c,-14,206);
        l(c,-10,198);l(c,-14,259);l(c,-25,220);l(c,-20,243);
        q(c,-39,216,-44,179);w.strike(z.skin);
        m(c,-27,170);l(c,-14,143);l(c,-16,202);l(c,-26,188);l(c,-24,201);w.strike(z.clay);
        m(c,26,32);l(c,39,56);l(c,44,92);l(c,42,149);
        q(c,35,200,31,264);l(c,20,315);l(c,21,270);l(c,6,310);
        l(c,14,233);l(c,6,252);l(c,21,178);l(c,6,199);l(c,11,162);
        l(c,20,145);l(c,19,92);l(c,9,99);l(c,18,67);w.strike(z.clay);
        m(c,39,95);q(c,46,119,38,177);l(c,33,202);
        l(c,30,189);l(c,26,197);l(c,32,137);l(c,28,145);w.strike(z.orange);
        m(c,28,283);l(c,33,254);l(c,28,340);
        l(c,24,397);l(c,16,415);l(c,16,403);l(c,7,423);l(c,10,365);
        l(c,15,342);l(c,13,361);w.strike(z.clay);
        m(c,-25,365);l(c,-15,327);l(c,-14,367);l(c,-11,389);
        l(c,-7,377);l(c,-7,413);l(c,-17,429);l(c,-19,424);
        l(c,-26,438);l(c,-21,400);w.strike(z.black);
        m(c,16,402);l(c,25,415);l(c,24,430);l(c,12,435);
        l(c,-6,447);l(c,-10,432);l(c,-3,429);l(c,4,413);l(c,7,429);w.strike(z.clay);
        w.paint(z.reflection);
        curve(c,{-52.-swell*.6,105},{-61.-swell*.6,149},{-42,191},{-37,233},4.63);
        curve(c,{-34,255},{-24,286},{-16,341},{-22,379},3.84);
        flick(c,{-24,429},{-13,414},2.5);fill(c);
        w.paint(z.orange);
        cut(c,{28,189},{34,233},{16,301},4.1);cut(c,{11,238},{11,256},{4,281},2.13);
        flick(c,{27,302},{20,364},3.4,-3);flick(c,{11,366},{13,388},2.83,1.89);
        cut(c,{3,420},{12,410},{23,420},3.56);fill(c);
        w.paint(z.rim);curve(c,{43,93},{48,143},{35,192},{32,257},2.78);
        cut(c,{32,267},{33,310},{23,358},2.34);
        flick(c,{22,379},{23,399},1.82,-2);flick(c,{7,415},{19,416},1.6,-2.5);fill(c);
    }
    end(c);
}
inline void quads(const Block&w,int side,double compress){
    auto&p=w.p;C c=w.c;Pt h=p.thigh[side],k=p.knee[side];Muscle z(w,side);
    double swell=18*compress,fold=13*p.turn*(side?-1:1);
    bone(c,h,k,449);
    m(c,-78,-34);b(c,-105,5,-100,85,-85,151);
    q(c,-80,217,-61,282);q(c,-40,351,-45,407);
    b(c,-49,428,-50,460,-28,474);q(c,19,504,46,470);
    q(c,56,459,52,429);l(c,53,405);q(c,53,392,61,378);
    b(c,63,354,65+16*compress,323,70+swell,281);
    b(c,91+25*compress,198,86+15*compress,119,70,44);
    q(c,67,-6,41,-36);q(c,-6,-70,-78,-34);w.strike(z.skin);
    if(!w.mono()){
        m(c,-82,111);l(c,-85,151);q(c,-80,217,-61,282);q(c,-40,351,-45,407);
        l(c,-45,441);q(c,-44,466,-25,472);l(c,-3,468);l(c,-15,442);
        l(c,0,395);l(c,-9,403);l(c,7,370);l(c,0,342);l(c,12,319);
        l(c,-3,325);l(c,0,294);l(c,-28,238);l(c,-22,178);
        l(c,24,144);l(c,47,77);w.strike(z.shade);
        m(c,-85,137);q(c,-79,222,-61,274);l(c,-55,262);l(c,-50,297);
        l(c,-39,303);l(c,-50,232);l(c,-45,250);l(c,-43,216);
        l(c,-61,178);l(c,-56,164);l(c,-39,153);l(c,-38,125);w.strike(z.black);
        m(c,-46,193);l(c,-45,172);l(c,-22,135);l(c,-4,164);
        l(c,-14,195);l(c,-15,225);l(c,-4,281);l(c,-20,261);
        l(c,-25,283);l(c,-33,242);l(c,-36,269);w.strike(z.skin);
        // The luminous ridge turns taut on the supporting leg.
        m(c,-13,108);l(c,70,112);q(c,87+swell,168,75+swell,248);
        l(c,66+swell,290);l(c,60,325);l(c,56,360);
        l(c,43,382);l(c,46,344);l(c,28,367);l(c,29,348);
        l(c,7,355);l(c,23,309);l(c,12,327);l(c,27+fold,259);
        l(c,13+fold,289);l(c,7,256);l(c,13,217);l(c,4,221);l(c,-3,180);w.strike(z.clay);
        m(c,66,148);q(c,91+swell*.78,197,69+swell,266);
        l(c,57,304);l(c,55,283);l(c,35+fold*.37,300);
        l(c,51,223);l(c,46,242);l(c,51,187);l(c,41,196);l(c,30,162);w.strike(z.orange);
        m(c,51,365);l(c,59,355);l(c,56,381);l(c,46,397);
        l(c,49,436);l(c,39,463);l(c,13,456);l(c,23,425);
        l(c,11,414);l(c,4,380);l(c,20,394);w.strike(z.clay);
        m(c,-34,283);l(c,-18,289);l(c,-15,301);l(c,-19,322);
        l(c,-14,346);l(c,-20,380);l(c,-28,342);l(c,-29,351);
        l(c,-39,320);w.strike(z.skin);
        m(c,-80,147);l(c,-85,90);l(c,62,92);l(c,84,147);
        l(c,79,160);l(c,53,171);l(c,18,165);l(c,29,170);l(c,-21,160);
        l(c,-31,162);l(c,-48,147);w.strike(z.shade);
        m(c,-77,139);l(c,-80,98);l(c,42,105);l(c,63,153);
        l(c,28,157);l(c,-16,143);l(c,-36,146);w.strike(z.black);
        w.paint(z.reflection);
        curve(c,{-78,171},{-80,217},{-52,271},{-52,299},4.2);
        cut(c,{-36,319},{-43,351},{-39,393},3.35);fill(c);
        w.paint(z.orange);cut(c,{22,191},{30,218},{16,270},3.81);
        flick(c,{40,299},{22,345},4.86,-4.7);
        cut(c,{54,327},{56,356},{46,377},3.26);fill(c);
        w.paint(z.rim);
        curve(c,{76+swell*.22,158},{87+swell*.8,191},{78+swell*.78,245},{67+swell,287},3.4);
        cut(c,{67+swell,277},{59,305},{58,340},2.37);fill(c);
    }
    end(c);
}
inline void kneecap(const Block&w,int side){
    C c=w.c;auto&p=w.p;Muscle z(w,side);Pt a=p.thigh[side],k=p.knee[side],b=p.ankle[side];
    Pt y=((k-a).unit()+(b-k).unit()).unit();
    align(c,k,-tangent(y));
    m(c,-44,-11);q(c,-11,-47,35,-44);q(c,60,-34,53,11);
    q(c,51,52,27,55);q(c,9,57,-14,44);l(c,-27,38);w.strike(z.skin);
    if(!w.mono()){
        m(c,-40,-16);l(c,-15,-31);l(c,-5,-22);l(c,-10,-12);
        l(c,15,0);l(c,1,4);l(c,-11,23);l(c,-5,31);
        l(c,12,34);l(c,-1,77);l(c,-14,52);l(c,-23,44);w.strike(z.shade);
        m(c,9,-33);l(c,35,-44);l(c,51,-24);l(c,52,9);l(c,46,30);
        l(c,36,43);l(c,11,31);l(c,34,28);l(c,7,10);l(c,24,4);
        l(c,10,-10);l(c,18,-19);w.strike(z.clay);
        m(c,39,-37);l(c,52,-24);l(c,52,3);l(c,45,16);l(c,30,6);
        l(c,37,0);l(c,21,-17);l(c,30,-18);w.strike(z.orange);
        w.paint(z.rim);cut(c,{40,-36},{58,-19},{49,10},2.96);fill(c);
    }
    end(c);
}
inline void leg(const Block& w,int side){
    const Pose&p=w.p;double compress=1.-(p.thigh[side]-p.ankle[side]).length()/.9;
    calf(w,side,compress);quads(w,side,compress);
    if(!side&&!w.win())wrap(w);else kneecap(w,side);
    shoe(w,side);
}
inline void seat(const Block&w){
    auto&p=w.p;C c=w.c;
    Colour dark=w.win()?0x68152f:w.deep,base=w.win()?0xa61734:w.green;
    align(c,p.hip,p.lean*.43);
    m(c,-115,-123);q(c,1,-111,98,-114);l(c,103,-54);q(c,110,-16,89,33);
    q(c,58,95,-10,101);q(c,-84,117,-122,62);q(c,-159,24,-132,-57);
    q(c,-120,-98,-115,-123);w.strike(dark);
    if(!w.mono()){
        m(c,-113,-101);l(c,-33,-95);l(c,95,-102);l(c,100,-74);l(c,89,-39);
        l(c,36,-10);l(c,-36,18);l(c,-110,4);l(c,-131,-48);w.strike(base);
        m(c,-123,-80);l(c,-69,-74);l(c,-104,-63);l(c,-51,-55);l(c,-103,-43);
        l(c,-119,-19);l(c,-111,-18);l(c,-135,-1);l(c,-137,-29);w.strike(dark);
        w.paint(w.win()?w.red:w.pool);
        flick(c,{-81,-74},{96,-91},4.9,7.4);flick(c,{-46,-58},{80,-76},3.8,-3);fill(c);
    }end(c);
}
inline void trunks(const Block&w,int side){
    auto&p=w.p;C c=w.c;Pt h=p.thigh[side],k=p.knee[side];
    Colour base=w.win()?0xaa1637:w.green,dark=w.win()?0x68152f:w.deep,
        mid=w.win()?0xde2538:w.pool,light=w.win()?w.glow:w.light,edge=side?w.honey:w.yellow;
    double shift=5.8*std::sin(p.phase+1.21)*(side?-1.:1.),flutter=3.6*p.wind+shift;
    double cutaway=70+6*std::sin(p.phase-.7)*(side?-1.:1.);
    double seam=-55+6.2*std::cos(p.phase-.57)*(side?1.:-1.);
    bone(c,h,k,449);
    m(c,-90,-57);q(c,-132,-15,-114,54);l(c,-106,79);
    l(c,-111,112+flutter);q(c,-70,120+flutter,seam,cutaway);
    b(c,-20,136+flutter,44,166+shift,103,137+flutter);
    q(c,93,98,92,46);q(c,101,0,74,-44);
    q(c,18,-85,-90,-57);w.strike(side?dark:base);
    if(!w.mono()){
        if(!side){
            m(c,-90,-57);q(c,-131,-15,-114,53);l(c,-109,70);l(c,-81,78);
            l(c,-81,66);l(c,seam-3,cutaway);l(c,2,92);
            l(c,-20,76);l(c,8,64);l(c,-8,58);
            l(c,39,54);l(c,2,42);l(c,26,29);l(c,-32,38);
            l(c,-19,23);l(c,-48,25);l(c,2,9);l(c,-22,1);
            l(c,32,-17);l(c,-76,-3);l(c,-38,-19);l(c,-71,-23);
            l(c,-55,-45);w.strike(dark);
            m(c,63,-42);l(c,87,-7);l(c,94,46);l(c,94,88);
            l(c,84,70);l(c,88,96);l(c,68,87);l(c,77,91);
            l(c,40,107);l(c,55,106);l(c,41,127);l(c,19,121);l(c,27,101);
            l(c,12,99);l(c,60,81);l(c,19,78);l(c,77,55);
            l(c,53,54);l(c,68,36);l(c,18,38);l(c,63,21);
            l(c,14,22);l(c,49,2);l(c,8,5);l(c,72,-19);w.strike(mid);
            m(c,84,-7);l(c,92,25);l(c,87,34);l(c,68,37);l(c,84,21);
            l(c,58,21);l(c,81,9);w.strike(light);
            m(c,88,49);l(c,93,86);l(c,82,73);l(c,64,76);l(c,82,62);l(c,55,60);w.strike(light);
            w.paint(mid);cut(c,{-105,73},{-105,55},{-90,44},4.73);
            flick(c,{-85,25},{-47,16},5.41,-4);flick(c,{-11,88},{32,86},3.9,-6);
            flick(c,{-30,68},{14,59},4.2,-4);fill(c);
            w.paint(dark);flick(c,{10,93},{58,124+shift},8.9,12);
            flick(c,{-35,83},{9,120+shift},5.16,6);fill(c);
        }
        // Twin hems divide at the outside of the thigh.
        m(c,-111,112+flutter);l(c,-109,101+flutter);
        q(c,-73,112+flutter,seam-5,cutaway-7);l(c,seam+2,cutaway+3);
        q(c,-67,123+flutter,-111,112+flutter);w.strike(side?dark:w.honey);
        m(c,seam,cutaway);l(c,seam+5,cutaway-11);
        b(c,-16,127+flutter,45,150+shift,101,125+flutter);l(c,104,137+flutter);
        b(c,44,166+shift,-20,136+flutter,seam,cutaway);w.strike(edge);
        if(!side){
            m(c,seam-5,cutaway+1);q(c,-53,38,-76,-37);l(c,-64,-41);
            q(c,-43,25,seam+5,cutaway);l(c,seam+6,cutaway+8);w.strike(w.yellow);
            m(c,-75,-38);l(c,-70,-40);q(c,-57,1,seam,cutaway-12);
            l(c,seam-5,cutaway+2);w.strike(w.honey);
            w.paint(w.paper);curve(c,{seam+1,cutaway+1},{-19,126+flutter},{49,162+shift},{102,132+flutter},2.45);
            cut(c,{-64,-34},{-50,22},{seam+4,cutaway-5},2.1);fill(c);
        }
    }
    end(c);
}
} }
