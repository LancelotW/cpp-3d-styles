#pragma once
#include "audio.hpp"

struct GesturePlace {double seconds,pan;};
struct Materials {
    Mix &m;Random touch{0x73616e64636c6177ULL};

    // Sand compresses first. Larger grains turn one by one under pressure,
    // and a little fine material falls back after the foot or rim lifts.
    void grit(double at,double len,double v,double pan,double weight=1.){
        Random r(touch.bits()),motion(touch.bits());
        const double scale=touch.between(.86,1.12)/std::pow(weight,.24);
        Band salt(1470.*scale,.84),quartz(3760.*scale,.76),deep(396.*scale,.74);
        Low body(606.*scale),round(3510.),gesture(34.);double chip=0,powder=0;
        m.source(at,len,pan,.044*v,Bus::Studio,.09,[&](double t){
            const double load=.41+.59*sq(std::sin(pi*(.21+.77*t/len)));
            const double p=load*clamp(.68+gesture(motion.noise())*6.,.14,1.19);
            chip*=.66;powder*=.44;
            if(r.unit()<dt*(149.+1330.*p))chip+=r.noise()*r.between(.36,1.25);
            if(r.unit()<dt*(580.+2800.*p))powder+=r.noise();
            double y=.72*body(chip)+.42*deep(chip)+salt(.36*chip+.051*powder)
                   +quartz(.097*chip+.07*powder);
            return round(y)*window(t,len,.0014,min(.033,len*.34))*p;
        });
    }

    // A short chitin point loads the sand and releases. Many plants have
    // no hard tick at all. Reserve a crisp edge for occasional shell chips.
    void point(double at,double v,double pan,double weight,Random& path){
        Random grit(path.bits()),push(path.bits());
        const double k=path.between(.72,1.29)/std::pow(weight,.23);
        const double bare=path.unit(),hard=bare>.78?path.between(.44,.81):.065+.12*bare;
        const double len=path.between(.035,.074)*std::pow(weight,.13);
        const double key=path.between(.43,1.24),drag=path.between(.008,.024);
        const double slip=path.between(.24,1.1),bite=path.between(.0021,.0083);
        const double cutoff=path.between(2270.,4470.)*(.83+.27*hard);
        Mode tip(1280.*k,.0034,.27*hard),chip(2510.*k,.0017,-.18*hard,.13);
        Band joint(445.*k,1.28),grains(1460.*k,1.19),salt(3420.*k,.80);
        Low dull(679.*k),round(cutoff),stroke(43.);double size=0,p=0;
        m.source(at,len,pan,.024*v*key,Bus::Studio,.135,[&](double t){
            double press=std::exp(-t/bite),trail=slip*std::exp(-sq((t-drag)/(.32*len)));
            size*=.65;
            if(grit.unit()<dt*(170.+2440.*trail))size+=grit.noise();
            p=clamp(.69+5.5*stroke(push.noise()),.24,1.11);
            double impulse=grit.noise()*press*.89+size*trail*p;
            double sound=.85*joint(impulse)+.63*dull(impulse)+.39*grains(impulse)
                         +.11*salt(impulse)+tip()+chip();
            return round(sound)*window(t,len,.00048+.00057*(1.-hard),len*.31);
        });
    }
    // The thin polyethylene wall folds, its much stiffer band comes in
    // slightly late, then the raised ribs give a short asymmetric chatter.
    void plastic(double at,double v,double pan,double brightness=1.){
        Random r(touch.bits());const double k=brightness*touch.between(.952,1.042);
        const double delay=touch.between(.008,.017),life=.024*std::pow(k,-.84);
        Mode band(578.*k,.011,.33,.07),rim(921.*k,.0077,-.24,.33),
             ribs(1867.*k,.004,.18,.22),edge(2810.*k,.0029,-.082);
        Band nick(2090.*k,1.44),knuckle(641.*k,1.73),body(327.*k,1.11);
        Low lid(4980.);double fold=0,phase=0;
        m.source(at,.216,pan,.073*v,Bus::Studio,.12,[&](double t){
            const double q=std::exp(-t/.0083),n=r.noise();
            phase+=dt*261.*k*(.94+.18*q);
            const double lower=.39*wave(phase+.024)*std::exp(-t/life);
            const double squeeze=std::exp(-sq((t-delay)*410.));
            fold*=.53;if(t<.042&&r.unit()<dt*820.)fold+=r.noise();
            double strike=n*std::exp(-t/.0025)+.40*n*squeeze+.31*fold*std::exp(-t/.014);
            double y=lower+band()+rim()+ribs()+edge()+1.24*body(strike)
                     +1.06*knuckle(strike)+.54*nick(strike);
            return lid(y)*window(t,.216,.00039,.054);
        });
        Mode flex(359.*k,.010,.27,.07),tooth(816.*k,.0055,-.22,.23);
        m.source(at+delay,.080,pan-.008,.038*v,Bus::Studio,.14,[&](double t){
            return (flex()+tooth())*window(t,.080,.0007,.017);
        });
    }

    // Pressure moves across the moulded knurl. The distance swept sets
    // how many individual ridges catch. Speed changes as the lever rolls.
    void rim(double at,double len,double v,double pan,double dest,int teeth){
        Random r(touch.bits());
        double shift=0;
        for(int j=0;j<teeth;j++){
            double u=(j+r.between(.14,.84))/teeth;
            double t=at+len*(.62*u+.38*u*u),x=pan+u*(dest-pan);
            double f=r.between(.83,1.15),size=v*(.21+.79*std::sin(pi*u))*r.between(.52,1.19);
            shift=.74*shift+.26*r.noise();
            Mode wall(380.*f,.0082,.37,.06),flange(814.*f,.0039,-.31,.08);
            Band grit(2133.*f,1.3);Random edge(r.bits());Low top(4350.);
            m.source(t,.063,x,.033*size,Bus::Studio,.09,[&](double age){
                return top(wall()+flange()+.74*grit(edge.noise())*std::exp(-age/.0022))
                     *window(age,.063,.00039,.015)*(.93+.22*shift);
            });
        }
        grit(at+.002,len,.64*v,.5*(pan+dest),.88);
    }

    // A claw trying to turn the rim builds pressure, slips, catches
    // again. Short contacts converge as the load comes on. The final
    // release is a separate sounded action, timed to the sprung shoulder.
    void strain(double at,double len,double pan,double v){
        Random r(touch.bits());double t=0.;
        while(t<len){
            const double load=t/len,flex=r.between(.89,1.13)*(.92+.14*load);
            const double size=v*(.27+.73*load)*r.between(.51,1.06);
            Mode hoop(347.*flex,.012,.41),ribs(776.*flex,.008,-.31,.06),
                 tooth(1684.*flex,.0055,.19,.1);
            Band bite(1580.*flex,2.7);Low wall(3170.);Random hand(r.bits());
            m.source(at+t,.071,pan-.036*load,.031*size,Bus::Studio,.24,[&](double u){
                return wall(hoop()+ribs()+tooth()+.56*bite(hand.noise())*std::exp(-u/.007))
                        *window(u,.071,.00072,.016);
            });
            t+=r.between(.027,.077)*(1.-.65*load);
        }
    }

    // The beak buckles the flat top of the cap after the rim has seated.
    // The air trapped under the cup drops in pitch as the dent springs back.
    void strike(double at,double pan){
        plastic(at,.73,pan,1.105);
        Mode edge(2483.,.0061,.18,.17),crown(1078.,.012,-.21,.23),
             hoop(441.,.021,.16,.04);
        Random air(touch.bits());Band dent(553.,1.7),voice(274.,1.1);
        Low low(3310.);double phase=0;
        m.source(at+.001,.305,pan,.073,Bus::Studio,.54,[&](double t){
            phase+=(219.+106.*std::exp(-t/.0087))*dt;
            double rush=air.noise()*std::exp(-t/.0136);
            double y=.27*wave(phase)*std::exp(-t/.041)+edge()+crown()+hoop();
            return low(y+.91*dent(rush)+1.19*voice(rush))*window(t,.305,.00039,.065);
        });
    }

    // A shell presses into sand with a hollow underside. A small patch of
    // exposed calcite answers at the lip. Empty, smaller shells ring longer.
    void shell(double at,double size,double v,double pan,double wet=0.){
        Random r(touch.bits());const double dry=1.-wet;
        const double k=touch.between(.96,1.04)/std::pow(size,.30);
        const double life=.028*std::pow(size,.08)*(.7+.3*dry),tap=touch.between(.0031,.0086);
        Mode base(176.*k,life,.16,.045),wall(442.*k,life*.71,-.13,.19),
             face(849.*k,life*.58,.14,.21),flute(1379.*k,life*.51,-.107,-.13);
        Band knock(317.*k,1.08),nacre(2380.*k,2.57),jaw(795.*k,1.96);
        Band mouth(192.*k,.85),column(536.*k,3.8);
        Low hard(2610.+2090.*dry),low(541.*k);
        double sand=0;
        m.source(at,.32,pan,.083*v,Bus::Studio,.28,[&](double t){
            double n=r.noise(),swirl=std::exp(-t/(.019+.018*wet));
            double q=n*(std::exp(-t/.0063)+.72*std::exp(-sq((t-tap)/.0032)));
            sand*=.76;
            if(r.unit()<(580.+2110.*swirl)*dt)sand+=r.noise();
            double churn=(.53*n+.69*sand)*swirl;
            double air=1.6*mouth(churn)+1.1*low(churn)+1.26*column(q+churn);
            double y=base()+wall()+(face()+flute())*(.34+.66*dry)
                    +1.61*knock(q)+.86*jaw(q)+air+.55*nacre(q)*(.35+.65*dry);
            return hard(y)*window(t,.32,.00081,.071);
        });
        // Two ridges touch at different instants. Water damps the exposed lip.
        Mode scallop(1772.*k,.0123,.45),lip(2827.*k,.0095,-.31,.19),
             inner(2311.*k,.0144,.26,-.04),fine(4385.*k,.005,.19,.13);
        m.source(at+tap,.099,pan,.032*v*(.21+.79*dry),Bus::Studio,.22,[&](double t){
            return (scallop()+lip()+inner()+fine())*window(t,.099,.00029,.024);
        });
    }

    // Uneven loads over the growth ridges. The last one gives way just
    // before the air in the newly occupied shell goes dull.
    void drag(double at,double len,double v,double x,double dest,double size){
        Random r(touch.bits()),pressure(touch.bits());
        const double k=1./std::pow(size,.26);
        const double press=touch.between(.21,.53),turn=touch.between(.61,.89);
        const double release=touch.between(.26,.79),period=touch.between(.11,.25);
        Band bell(581.*k,3.1),wall(1213.*k,1.7),flute(2650.*k,1.35);
        Low bed(477.*k),hand(23.),rounded(2047.);double chip=0;
        m.source(at,len,(x+dest)*.5,.039*v,Bus::Studio,.19,[&](double t){
            double u=t/len,p=.087+.916*std::exp(-sq((u-press)/period))
                    +release*std::exp(-sq((u-turn)/.158));
            p*=clamp(.73+hand(pressure.noise())*5.9,.11,1.);
            chip*=.72;if(r.unit()<dt*(288.+2070.*p))chip+=r.noise();
            return rounded(1.25*bed(chip)+1.37*bell(chip)+.56*wall(chip)+.16*flute(chip))
                  *p*window(t,len,.016,min(.094,.32*len));
        });
        grit(at+press*len*.66,len*.37,.45*v,x,size);grit(at+turn*len*.76,len*.28,.39*v,dest,size);
    }

    void capWall(double at){
        plastic(at,.80,-.15,.91);plastic(at+.018,.21,.01,.83);
        Mode air(171.,.062,.39,.07),wall(479.,.024,-.13,.2);
        m.source(at+.003,.41,.02,.049,Bus::Studio,.43,[&](double t){return(air()+wall())*window(t,.41,.002,.094);});
    }
    void toe(double at,double v,double pan,double weight){
        grit(at,.12,v*.92,pan,weight);
        Random r(touch.bits());Band pressure(261.,1.13),knuckle(609.,.82);
        Mode contact(108./std::pow(weight/3.,.18),.018,.54,.05),pad(321.,.0065,-.19,.16);
        Low soft(1870.);
        m.source(at,.153,pan,.044*v,Bus::Studio,.08,[&](double t){
            double n=r.noise()*std::exp(-t/.010);
            return soft(contact()+pad()+1.2*pressure(n)+.71*knuckle(n))*window(t,.153,.0008,.033);
        });
    }
    void exchange(GesturePlace release,double middle,GesturePlace caught,GesturePlace landed,GesturePlace rock,GesturePlace settle,double oldSize,double newSize){
        drag(release.seconds-.05,caught.seconds-release.seconds+.025,.37,release.pan,caught.pan,oldSize);
        grit(release.seconds,.093,.34,release.pan,oldSize);
        grit(middle,.081,.39,(release.pan+caught.pan)*.5,oldSize*.7);
        shell(caught.seconds,newSize,.33,caught.pan);
        // The empty house has a distinct pivot, descent, landing and rock.
        double roll=landed.seconds-caught.seconds;
        drag(caught.seconds+.103*roll,.29*roll,.18,release.pan,landed.pan,oldSize);
        drag(landed.seconds-.194*roll,.19*roll,.25,release.pan,landed.pan,oldSize);
        shell(landed.seconds,oldSize,.58,landed.pan);grit(landed.seconds+.006,.12,.35,landed.pan,oldSize);
        shell(rock.seconds,oldSize,.21,rock.pan);
        drag(rock.seconds+.019,settle.seconds-rock.seconds-.024,.15,rock.pan,settle.pan,oldSize);
        shell(settle.seconds,oldSize,.087,settle.pan);grit(settle.seconds+.004,.068,.11,settle.pan,oldSize);
    }
};
