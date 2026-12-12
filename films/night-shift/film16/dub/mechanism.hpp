#pragma once
#include "audio.hpp"
#include <array>
#include <fstream>
#include <sstream>
#include <stdexcept>

struct KeyCue {int frame,index;std::string kind,glyph,group;};
inline vector<KeyCue> typeCues(){
    // The renderer that imprints the letters and the sound department
    // take their marks from the same sheet.
    std::ifstream f("../report/keys.csv");
    if(!f)throw std::runtime_error("Run from dub/ with ../report/keys.csv present.");
    std::string line;std::getline(f,line);vector<KeyCue> result;
    while(std::getline(f,line)){
        if(line.empty())continue;
        std::stringstream s(line);std::array<std::string,5> cell;
        for(auto&c:cell)if(!std::getline(s,c,','))throw std::runtime_error("Malformed report/keys.csv");
        result.push_back({std::stoi(cell[0]),std::stoi(cell[4]),cell[1],cell[2],cell[3]});
    }
    return result;
}

struct Typewriter {
    Mix& m;Random hand{871974};
    // One case, one platen and one table. Their resonances stay in the
    // same place while the bar length and the hand pressure vary.
    void casing(double at,double energy,double pan,double pressure){
        Random r(hand.bits());
        Mode desk(112.1,.024,.044),base(187.3,.017,.085),deck(328.6,.0126,.105);
        Mode hood(544.1,.011,.047),rim(879.4,.007,.029),ear(1406.8,.020,.012);
        Band birch(319,1.27),box(692,1.14);
        m.source(at,.198,pan,.047*energy,Bus::Studio,.39,[&](double t){
            double n=r.noise();
            double bark=(.043*norm(birch,n)+.034*norm(box,n))*exp(-t/.0098);
            double y=desk()+base()+deck()+bark+pressure*(hood()+rim()+ear());
            return y*window(t,.198,.00085,.035);
        });
    }
    // A small displacement of the carriage. The first click lets one
    // tooth past the pawl. The stop rings a little as the spring loads.
    void pawl(double at,double pan,double force,bool reverse){
        double settle=hand.between(.014,.024)+(reverse?.032:0.);
        Random r(hand.bits());
        double k=hand.between(.982,1.021);
        Mode pivot(671*k,.0077,.099),spur(1812*k,.0042,.102),rack(3155*k,.009,.049);
        Mode latch((reverse?997:1256)*k,.0081,reverse?.104:.068);
        Mode spring(2536,.023,.029),rail(3739,.014,.019);
        Mode bell(1935,.064,.0071),slideStop(412,.0075,.084);
        Band metal(2553,1.08),click(5273,1.39),run(815,.91),glide(1383.,4.62);
        auto normGlide=[&](double n){return norm(glide,n);};
        Low distance(reverse?7100.:5900.);
        m.source(at,.267,pan,.043*force,Bus::Studio,.38,[&](double t){
            double u=t-settle;
            double n=r.noise();
            double y=(pivot()+spur()+rack())*rise(0.,.00032,t);
            double second=u>=0.?(latch()+spring()+rail()+slideStop()+bell())*rise(0.,.00024,u):0.;
            double grit=.088*norm(metal,n)+.041*norm(click,n);
            double a=exp(-t/.0022)*rise(0.,.00018,t);
            double b=u>0.?exp(-u/.0029)*rise(0.,.00021,u):0.;
            double slide=norm(run,n)*window(t,settle,.004,.007)*(reverse?.046:.019);
            // Scrape against the rack as the backspace pawl is pulled
            // back against the carriage spring, followed by the stop.
            if(reverse){
                double gliss=t/settle;
                double edge=.017*normGlide(n)*exp(-sq((gliss-.61)/.245));
                slide=window(t,settle,.005,.007)*(edge+slide*(.8+.61*wave(63*t)));
            }
            return distance(y+second+grit*(a+1.17*b)+slide)*rise(.267,.196,t);
        });
    }
    void key(double at,double v,double pan,const KeyCue& cue){
        bool space=cue.kind=="space",back=cue.kind=="back",count=cue.kind=="count";
        bool mark=!space&&!back;
        unsigned ascii=static_cast<unsigned char>(cue.glyph[0]);
        double bar=(int((ascii*197)%29)-14)/14.;
        double keypan=space?-.052:back?.163:.148*bar;
        double h=hand.between(.93,1.067);
        double motion=hand.between(.017,.025)+(space?.006:0.);
        double length=.186;
        // The touch on the key precedes the letter. A tally is a hard
        // cut to the slug, with no tell-tale sound in the preceding shot.
        if(!count){
            Random velvet(hand.bits());
            Mode keycap(589*h,.0051,.057),rail(1138*h,.0034,.026),wood(254,.008,.044);
            Band down(1440,1.22),hinge(3060,.92);
            m.source(at-motion,.063,keypan,.033*v,Bus::Studio,.29,[&](double t){
                double noise=velvet.noise();
                double drag=(.066*norm(down,noise)+.032*norm(hinge,noise))*exp(-t/.0039);
                return window(t,.063,.00063,.008)*(keycap()+rail()+wood()+drag);
            });
        }
        casing(at+.00085,v*(space?1.43:back?1.02:1.14),pan*.53,h);
        Random r(hand.bits());
        double f=(1.+.095*bar)*hand.between(.983,1.017);
        double strength=mark?(count?1.03:1.11):back?.16:.133;
        Mode platen(239.8*h,.0086,.081),type(456.2*h,.0067,.082);
        Mode keybed((space?354:791)*h,.0052,.084),hollow(989*f,.0058,.059);
        Mode joint(1597*f,.0044,.113),bar1(2843*f,.0044,.077);
        Mode bar2(4269*f,.0022,.059),ring(2121*f,.022,.023);
        Band fibre(763,1.27),ink(2042,.86),snap(4680,1.06);
        Low far(mark?9310.:5210.);
        m.source(at,length,pan,.052*v,Bus::Studio,.36,[&](double t){
            double n=r.noise();
            double rubber=(platen()+type()+keybed()+.087*norm(fibre,n)*exp(-t/.0045))*(back?.66:1.);
            double paper=(.137*norm(ink,n)+.076*norm(snap,n))*exp(-t/.00263);
            double slug=hollow()+joint()+bar1()+bar2()+ring()+paper;
            return far(rubber+strength*slug)*window(t,length,.000237,.031);
        });
        pawl(at+(back?.0031:hand.between(.0098,.0143)),pan+.077,v*(mark?.83:back?1.58:.98),back);
        // The bar bounces off the felt rest after the carriage has
        // started to move. It can overlap the next letter in a burst.
        double up=at+hand.between(.052,.083)+(back?.011:0.);
        Random felt(hand.bits());
        Mode bed(366*h,.011,.071),fork(1103*f,.007,.046),edge(3211*f,.011,.019);
        Band baize(972,.89),pin(2579,1.11);
        m.source(up,.139,keypan,.041*v,Bus::Studio,.31,[&](double t){
            double n=felt.noise();
            double dull=.113*norm(baize,n)+.038*norm(pin,n);
            double bump=bed()+fork()+edge()+dull*(exp(-t/.0049)+.34*exp(-sq((t-.0098)/.0021)));
            return bump*window(t,.139,.00074,.023);
        });
    }
    void feed(double at,double length,double strength,bool eject=false){
        // Spin up against the rubber, run the detent over successive
        // teeth, catch at the end. The travel on the page is continuous.
        Random r(hand.bits());int teeth=eject?10:5;
        casing(at,strength*.65,-.087,.54);
        for(int i=0;i<teeth;i++){
            double step=(i+.39+hand.between(-.14,.125))/teeth;
            double u=.5+asin(1.87*(step-.5))/2.284;
            double hit=at+length*(.031+.824*u);
            double f=hand.between(.93,1.07);
            Mode wheel(398*f,.0092,.147),pin(1281*f,.0039,.079),knock(2398*f,.0025,.056);
            Band edge(1820,1.31);Random bits(hand.bits());
            double load=strength*(.846+.54*std::abs(2.*step-1.))*hand.between(.789,1.19);
            if(i==0||i==teeth-1)load*=1.26;
            m.source(hit,.077,-.126,.038*load,Bus::Studio,.43,[&](double t){
                return window(t,.077,.00048,.017)*
                  (wheel()+pin()+knock()+norm(edge,bits.noise())*.143*exp(-t/.0028));
            });
        }
        Band paper(533,1.21),dry(1302,1.16),seam(3816,1.43),roll(199,2.28);
        Low soft(5890.);
        double a=r.unit(),b=r.unit();
        m.moving(at,length,.017*strength,Bus::Studio,.35,[&](double t){
            double v=t/length,n=r.noise();
            double pressure=window(t,length,.061,.074);
            double drum=.114*norm(roll,n)+.063*norm(paper,n);
            double rustle=.058*norm(dry,n)+.022*norm(seam,n);
            double drag=.59+.19*wave(13*t+a)+.21*wave(29.87*t+b);
            drag*=.74+.26*wave(2.9*v+6.7*v*v);
            double flick=exp(-sq((v-.19)/.043))+.44*exp(-sq((v-.637)/.017));
            if(eject)flick+=1.26*exp(-sq((v-.838)/.071));
            return soft(drum*drag+rustle*(drag*.51+flick))*pressure;
        },[&](double t){return -.16+.24*t/length;});
        double end=at+(eject?.849:.836)*length;
        casing(end,1.24*strength,.062,.96);
        if(!eject)pawl(end,.083,strength*.91,false);
        else{
            // The free edge of the page snaps back on itself as it leaves.
            Random page(hand.bits());Band rip(703,.91),corner(2338,1.12),high(5004,1.71);
            m.moving(end-.025,.206,.016*strength,Bus::Studio,.49,[&](double t){
                double n=page.noise(),p=.081*norm(rip,n)+.052*norm(corner,n)+.022*norm(high,n);
                double q=exp(-sq((t-.031)/.015))+.7*exp(-sq((t-.117)/.035));
                return window(t,.206,.017,.062)*p*(.26+q);
            },[&](double t){return -.01+.32*rise(0.,.206,t);});
        }
    }
    void score(){
        if(!m.use("desk"))return;
        auto cues=typeCues();
        for(auto&c:cues){
            double at=c.frame/24.;
            if(c.kind=="feed"){
                if(c.group=="quiet")feed(at-.25,.245,.37);
                else feed(at-2./24.,7./24.,.698);
                continue;
            }
            if(c.kind=="eject"){feed(at,13./24.,.737,true);continue;}
            double pan=.079-.007*(c.index%26);
            double v=(c.group=="order"?.585:.729)*hand.between(.836,1.153);
            if(c.group=="dancer")v*=c.index==0?.885:.771;
            if(c.kind=="back"){v*=.785;pan=-.079+.015*c.index;}
            if(c.kind=="cancel")v*=.912;
            if(c.kind=="space")v*=.631;
            if(c.kind=="count"){v=(.951+.021*c.index)*hand.between(.951,1.051);pan=0;}
            if(c.glyph==".")v*=.879;
            key(at,v,pan,c);
        }
    }
};
