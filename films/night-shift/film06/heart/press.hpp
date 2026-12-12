#pragma once
#include "audio.hpp"

// Mechanical contacts have a loose return, far lighter than the downstroke.
inline void contact(Mix&m,double at,double level,double pan,uint64_t seed){
    Random r(seed);Low metal(2850.),body(690.);Mode pin(r.between(610.,1010.),.0051,.068);
    m.source(m.picture.at(at),.098,pan,level,Bus::Studio,.18,[&](double t){
        double n=r.noise()*std::exp(-t/.0061);
        return (metal(n)*.38+body(n)*.65+pin())*window(t,.098,.0009,.025);
    });
}

inline void paperSweep(Mix&m,double at,double len,double level,uint64_t seed,double pan=0.){
    Random r(seed);Low paper(3250.),thick(630.);Band roller(730.,.84),cut(1830.,.75);
    double split=r.between(.25,.74),next=0.,tick=0.;
    m.source(m.picture.at(at),len,pan,level*.54,Bus::Studio,.18,[&](double t){
        double u=t/len,n=r.noise();
        if(t>=next){tick=r.unit();next+=r.between(.005,.026);}
        tick*=.996;
        double e=window(t,len,.24*len,.41*len)*(.42+.46*std::exp(-sq((u-split)/.16))+.26*tick);
        return (.24*paper(n)+.54*thick(n)+.37*roller(n)+.13*cut(n))*e;
    });
}

inline void pressBeat(Mix&m,double at,double level,double pan,double colour,uint64_t seed){
    Random r(seed);Low brush(2450.),felt(600.);
    Mode plate(174.*colour,.018,.152),body(285.*colour,.014,.072),bracket(486.*colour,.007,.032);
    double rebound=r.between(.034,.061);
    m.source(m.picture.at(at),.226,pan,level,Bus::Studio,.29,[&](double t){
        double n=r.noise(),e=std::exp(-t/.012)+.13*std::exp(-sq((t-.029)/.008));
        return (plate()+body()+bracket()+.71*felt(n*e)+.19*brush(n*e))*window(t,.226,.0019,.075);
    });
    contact(m,at+rebound,.22*level,pan*.7,seed+1);
}

// Low, changing pressure of the city and the open bowl. Two uncorrelated
// sides and different filters for each passing source keep it off the
// centre of the picture. Each swell is finite; no repeating engine pitch.
inline void wash(Mix&m,double at,double len,double level,double pan,double colour,uint64_t seed){
    Random r(seed); Low sky(630.*colour),ground(194.*colour),shade(530.*colour),deep(50.);
    Band opening(268.*colour,.92);
    double start=r.between(.12,.30)*len,end=r.between(.27,.56)*len;
    double phase=r.unit(),rate=r.between(.13,.32),sway=.0;
    m.source(m.picture.at(at),len,pan,level,Bus::Studio,.26,[&](double t){
        double n=r.noise();
        if(r.unit()<.00009)sway=r.noise();
        double body=.95*ground(n)+.31*sky(n)+.34*opening(n);
        double air=shade(body-.54*deep(body));
        double arc=.83+.097*wave(phase+t*rate)+.07*wave(.37*t-phase)+.05*sway;
        return air*window(t,len,start,end)*arc;
    });
}

inline void press(Mix&m){
    if(!m.use("press"))return;
    // At five seconds the letters slide into register. Let the bed roll
    // under the paper and stop on the first frame of the small date.
    paperSweep(m,5.06,.53,.038,709999,.28);
    paperSweep(m,5.34,.50,.036,710008,-.29);
    pressBeat(m,5.825,.113,-.08,.94,710001);
    paperSweep(m,5.92,.38,.027,710002,.20);
    pressBeat(m,6.375,.088,.12,1.21,710003);
    const double flash[]={1.37,1.45,1.59,1.78};
    for(int j=0;j<4;j++)contact(m,flash[j],.039,(j%2)?.59:-.61,711000+j*151);
    paperSweep(m,1.397,.16,.024,711991);
    contact(m,15.60,.033,-.54,712001);contact(m,16.10,.026,.62,712002);
    // The sweep occupies the silence. Only the final catch is heard.
    contact(m,20.85,.065,.01,714002);contact(m,20.891,.017,-.07,714003);
    // Tyre noise from the escort. Below the elevated road, the
    // city behind the car remains for a moment after it leaves the frame.
    wash(m,22.02,5.84,.099,-.63,.63,715001);
    wash(m,22.53,4.86,.044,-.39,1.29,715002);
    wash(m,24.38,7.87,.033,.56,1.11,715003);
    wash(m,27.05,9.11,.026,-.73,1.37,715004);
    wash(m,31.88,7.91,.021,.65,.93,715005);
    wash(m,35.28,9.44,.019,-.65,.76,715006);
    wash(m,41.77,7.06,.022,.74,1.34,715007);
    wash(m,46.61,4.73,.026,-.51,.79,715008);
    wash(m,50.53,7.58,.031,-.36,.71,715009);
    wash(m,51.83,5.57,.019,.52,1.28,715010);
    wash(m,56.87,9.67,.033,.72,1.18,715011);
    wash(m,57.37,7.67,.025,-.85,.86,715012);
    wash(m,61.12,9.43,.025,-.63,1.41,715013);
    wash(m,66.93,9.55,.025,.68,.91,715014);
    wash(m,72.70,8.82,.026,-.76,.76,715015);
    wash(m,76.52,9.27,.039,.69,1.07,715016);
    wash(m,80.91,5.05,.030,-.61,1.32,715017);
    wash(m,9.02,5.87,.041,-.53,.93,715018);
    wash(m,11.04,5.39,.032,.59,1.29,715019);
    // A few folded programmes and disappearing exits up in the stands.
    paperSweep(m,10.93,.38,.009,716003,.58);
    paperSweep(m,12.21,.29,.006,716004,-.69);
    contact(m,13.91,.011,.68,716005);
    paperSweep(m,85.005,.515,.038,717020,-.04);
    pressBeat(m,87.40,.186,.03,.78,717001);
    paperSweep(m,87.48,.183,.017,717011);
    paperSweep(m,90.87,.622,.031,718000,.19);
    contact(m,91.52,.020,-.04,718002);
}
