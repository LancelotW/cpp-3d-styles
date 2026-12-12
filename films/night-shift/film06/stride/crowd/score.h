#pragma once
#include "ink.h"

namespace crowd { namespace gallery {

enum class Scene : unsigned char { Full, Leaving, Far, Lift, Finish };
inline Scene shot(const std::string& name) {
    return name=="leaving"?Scene::Leaving:name=="full"?Scene::Full:name=="far"?Scene::Far:
           name=="lift"?Scene::Lift:Scene::Finish;
}
inline bool seatThere(int i,int row) {
    int d=mod(i+21,42)-21;
    if (d>=-2&&d<2) return false;
    if (d>=-4&&d<4 && ((row>=9&&row<=12)||(row>=33&&row<=36))) return false;
    return !(i>=-7&&i<7&&row<=7);
}
inline bool initial(int i,int row,Seed a) {
    // A seat or two left open between parties. Most people are packed tight.
    return ((a>>3)&1023)>23 || (i>14&&i<27&&row<6);
}

// Set the cast of the late scenes once in physical seat coordinates. Individuals
// stay in the same coat, row and party through all four changes of focal length.
inline int party(int i,int row,Seed a) {
    if(i>=7&&i<130 && row<10) {
        if(i==20&&row==3) return 1;
        if( ((row==2&&i>=18&&i<=21)||(row==3&&i>=19&&i<=23)||
             (row==4&&i>=21&&i<=24)||(row==5&&(i==18||i==19))) ) return 2;
        if( (row==0&&(i==8||i==9)) || (row==1&&i==10) ) return 3;
        if( (row==1&&i>=30&&i<=32)||(row==2&&i>=31&&i<=33) ) return 4;
        if( (row==0&&i>=35&&i<=38)||(row==1&&i>=35&&i<=39)||
            (row==3&&(i==38||i==39)) ) return 5;
        if( (row==0&&i>=44&&i<=45)||(row==1&&i>=44&&i<=48)||
            (row==2&&i>=45&&i<=47) ) return 6;
        if( (row==0&&i>=54&&i<=57)||(row==1&&i>=52&&i<=58)||
            (row==2&&i>=53&&i<=55)||(row==4&&(i==58||i==59)) ) return 7;
        if( (row==2&&i>=62&&i<=64)||(row==3&&i>=61&&i<=64)||
            (row==0&&(i==63||i==64)) ) return 8;
        if( (row==0&&i>=70&&i<=74)||(row==1&&i>=71&&i<=73)||
            (row==3&&(i==75||i==76)) ) return 9;
        if( (row==1&&i>=78&&i<=80)||(row==2&&(i==79||i==80)) ) return 10;
        if( (row==1&&i>=86&&i<=90)||(row==2&&i>=87&&i<=89)||
            (row==0&&(i==88||i==89)) ) return 11;
        if( (row==3&&i>=96&&i<=99)||(row==4&&i==99) ) return 12;
        if( (row==1&&i>=104&&i<=108)||(row==2&&i>=103&&i<=110)||
            (row==0&&i==106) ) return 13;
        if( (row==0&&i>=115&&i<=117)||(row==1&&i>=113&&i<=116) ) return 14;
    }
    // At the upper rim the empty concrete has to hold the eye on its own.
    // Deliberately leave entire 42-seat bays free, including the banks above
    // the exit. A pair remains under the light, a family halfway to the aisle.
    if(i>=-100 && i<245) {
        if(row>=22) {
            if((row==35&&i>=20&&i<=22)||(row==36&&i==22)) return 15;
            if((row==31&&i>=96&&i<=100)||(row==32&&i>=98&&i<=99)) return 15;
            if((row==42&&(i==114||i==115))||(row==27&&i==-36)) return 16;
            if((row==24&&i>=177&&i<=180)||(row==25&&i==178)) return 15;
            return 0;
        }
        if(row>=10) {
            if((row==14&&i>=29&&i<=31)||(row==15&&i==31)) return 15;
            if((row==11&&i>=45&&i<=47)||(row==12&&(i==46||i==47))) return 15;
            if((row==19&&i>=94&&i<=97)||(row==20&&(i==95||i==96))) return 15;
            if(row==13&&(i==105||i==106)) return 16;
            if((row==10&&i>=172&&i<=174)||(row==11&&i==173)) return 15;
            return 0;
        }
        if(i<8) {
            if((row==1&&i>=-24&&i<=-22)||(row==2&&i==-22)) return 15;
            if(row==5&&(i==-51||i==-52)) return 16;
            return 0;
        }
        if(i>=82) {
            if((row==6&&i>=88&&i<=92)||(row==7&&(i==89||i==90))) return 15;
            if((row==6&&i>=117&&i<=119)||(row==7&&i==118)) return 15;
            if((row==2&&i>=175&&i<=179)||(row==3&&i>=177&&i<=179)) return 15;
            if(row==1&&(i==184||i==185)) return 16;
            return 0;
        }
        if(i<34) return 0;
    }
    const int band=quotient(row,3), ribbon=quotient(i+(band*2)%5,5);
    const Seed k=key(ribbon*17,band*29);
    const double density=row<5?.097:row<12?.092:row<22?.036:row<32?.012:.006;
    if(rand(k,55)<density && (a&7)<5 && (mod(i+band*2,5)!=4 || (a&8))) return 15;
    // Less regimented twos and threes, occasionally a solitary late spectator.
    if (rand(key(quotient(i+(row&1),3),row),18)<(row<8?.031:.006)&& (a&7)>1) return 16;
    if (rand(a,123)<(row<16?.005:.001)) return 17;
    return 0;
}

enum Gesture : uint8_t { Clap, Salute, Throw, Call, Gaze, Hat, Flag, Camera, Scarves, Book, Cloth, Point };
struct Pair { int l,r,row,pattern; };
static constexpr Pair banners[]={{54,57,0,0},{86,90,1,1}};
struct Motion {
    double rise=0, lean=0, bounce=0, focus=0, energy=0, open=0, swing=0, nod=0, turnHead=0;
    double walk=0, step=0, side=0, phase=0, flash=0, shoulder=0, reach=0;
    double brim=0, tip=0;
    bool rear=false, coming=false;
    Gesture gesture=Clap;
};
struct Exit {
    double seat,row,walk,stride,side,progress,submerge;
};

// Each half-bay is a bundle of independent queues. The release travels along
// a party before reaching the next one. No per-frame random coordinates.
inline Exit leaving(double t,int i,int r,Seed a,int group) {
    double x=i+.5;
    if(group) return {x,double(r),0,0,0,0,0};
    int axis=42*quotient(i+21,42), local=i-axis, tier=(r>=22), direction=local>=0?-1:1;
    int strip=quotient(r-(tier?22:0),3);
    const Seed block=key(quotient(axis,42)*2+(direction>0),tier+13);
    const Seed troupe=key(quotient(axis,42)*2+(direction>0),strip+tier*11+9);
    double dist=std::abs(x-axis);
    double base=std::fmod(rand(block,16)+strip*.145+rand(troupe,7)*.196,1.);
    double start=.03+base*3.88+rand(troupe,42)*.31+(r%3)*.117+rand(a,12)*.055;
    if(rand(troupe,34)<.095) start+=.35;
    const double speed=11.9+3.6*rand(troupe,3);
    double time=t-9.-start-.013*dist;
    if(time<-.23) return {x,double(r),0,0,0,0,0};
    // A person on the outer end of a bench clears the way for their neighbour.
    double walk=ease(-.23,.045,time);
    double travel=std::max(0.,time)*speed;
    double mid=tier?34.5:10.5;
    double steps=std::abs(mid-r);
    double lane=.45+(.91*((r+tier)%2))+.19*(rand(a,47)-.5);
    if(!axis && r<=7) lane+=6.47;   // keep clear of the tunnel to the running track
    bool atDoor=steps<2.;
    double turnAt=std::max(.42,dist-(atDoor?3.18:lane));
    double toDoor=atDoor?0:std::max(0.,steps-1.95);
    const double stairScale=2.67+.33*rand(troupe,24);
    double progress=travel-turnAt;
    double soften=atDoor?0.:.75;
    double around=std::max(0.,progress);
    if(soften && std::abs(progress)<soften) around=(progress+soften)*(progress+soften)/(4.*soften);
    x+=direction*(travel-around);
    double pos=r+(r<mid?1:-1)*around/stairScale;
    if (!axis && r<=7) x+=direction*6.47*ease(7.17,8.78,pos);
    double submerge=ease(-.18,.92,progress-toDoor*stairScale);
    if(atDoor) x+=direction*around;
    const double stride=(travel+rand(a,37)*.9)*2.70;
    return {x,pos,walk,stride,direction*(1.-ease(-.76,.64,progress)),travel,submerge};
}

inline double response(int i,int r,Seed a,int group) {
    if(group==1) return 62.30;
    if(group==2) return 62.41+.077*std::abs(i-20)+.074*std::abs(r-3)+.40*rand(a,43);
    if(group==3) return 62.94+.58*rand(a,43);
    if(group==4) return 63.35+.72*rand(a,43);
    const double distance=std::abs(i-20.);
    double nearGroup=rand(key(quotient(i+1,6),quotient(r,4)),6);
    double when=62.48+distance*.027+std::abs(r-3)*.095+
                  .82*nearGroup+.63*rand(a,43)+1.28*std::pow(rand(a,9),6.);
    if (group>=5&&group<=14) when=std::min(when,65.0+distance*.023+rand(a,36));
    return when;
}

// The rows curve away from the camera. In the two long-lens shots the
// eyeline crosses one pitch every half-metre of the runner's progress.
inline double passingSeat(Scene s,double t) {
    if(s==Scene::Full) return 85.2+7.65*t;
    if(s==Scene::Far) return 3.55*(t-58.)+.034*(t-58.)*(t-58.);
    if(s==Scene::Lift) return 39.3+3.58*(t-68.)+.039*(t-68.)*(t-68.);
    double v=t-76.;
    return 79.2+4.315*v-.355*std::max(0.,v-6.16)*std::max(0.,v-6.16);
}

// Two friends on the point of leaving. One folds a programme and takes a
// few steps along the otherwise empty bench. A heel stays planted as he
// turns back to see what his companion has seen.
inline bool walker(int i,int r) { return i==31&&r==15; }
inline double promenade(double t) {
    return .97*ease(58.11,58.72,t)+.91*ease(58.55,59.15,t)
           +.82*ease(58.98,59.63,t)+.41*ease(59.57,60.17,t);
}

inline Motion perform(Scene s,double t,int i,int r,Seed a,int group,const Exit& leave) {
    Motion m;
    const double phase=turn*rand(a,8), rate=1.75+rand(a,9)*1.16;
    const bool early=s==Scene::Full, rear=s==Scene::Leaving;
    m.rear=rear;
    m.phase=phase;
    double start=early?.52+.69*rand(a,10)+.33*rand(key(quotient(i,6),r/2),8):0;
    if(!early&&!rear) start=response(i,r,a,group);
    if(group==1&&!early&&!rear) m.phase=0;
    double beat=(t-start)*rate+.084*std::sin(phase+t*1.7);
    if(group==1) beat=(t-start)*2.12+.023*std::sin(4.*(t-start));
    m.open=sat(.685-.69*std::cos(beat*turn));
    m.swing=std::sin(phase+(3.31+rand(a,41)*2.28)*t+.24*std::sin(phase+2.*t));
    m.nod=std::cos(phase+(1.56+rand(a,19)*1.15)*t);
    double audienceSide=(rand(a,31)<.52)?-1.:1.;
    double sight=passingSeat(s,t)-(i+.5)+.71*(rand(a,30)-.5);
    double lineOfSight=lerp(-1.,1.,ease(-5.2-r*.09,5.2+r*.09,sight));
    if (rear) {
        m.walk=leave.walk; m.step=std::sin(leave.stride); m.side=leave.side;
        m.coming=((r<=8)||(r>=22&&r<=32))&&m.walk>.7&&std::abs(m.side)<.41;
        double stand=rand(a,31)<.42 ? 1.-ease(9.04,9.96+rand(a,67),t) : 0.;
        m.rise=std::max(stand,m.walk);
        m.lean=std::sin(m.rise*turn*.5);
        m.bounce=std::abs(m.step)*m.walk;
        m.focus=1.-m.walk;
        m.energy=stand*(1.-m.walk)*.38;
        m.gesture=Gaze;
        return m;
    }
    double lag=t-start;
    const double vigor=rand(a,40);
    const double taken=group==1?.0:.08+.45*rand(a,21);
    const bool sits=!early && group!=1 && (rand(a,24)<(group<=14?.089:.27));
    double already=early?(rand(a,17)<.67?1.:0.):(group>=15&&rand(a,17)<.082?1.:0.);
    if(early) {
        m.rise=std::max(already,ease(-.34,.24+rand(a,22)*.5,lag));
        m.energy=(.36+.38*rand(a,27)+.67*ease(-.63,.23,lag))*(1.-.27*ease(1.48,3.8,lag));
        m.focus=1.;
    } else {
        m.rise=sits?0.:std::max(already,ease(-.13+taken,.48+taken+rand(a,22)*.33,lag));
        m.focus=ease(-2.18-rand(a,75)*1.56,-.55,lag);
        double impulse=ease(-.41,-.04,lag);
        if(group==1) impulse=ease(-.45,-.02,lag);
        m.energy=impulse*(.76+.31*vigor)*(.89+.11*std::sin(phase+lag*1.8));
        if (s==Scene::Finish) m.energy*=.95+.24*ease(80.,82.35,t)-.37*ease(82.53,85.6,t);
    }
    m.energy=sat(m.energy);
    m.reach=early?.57+.43*ease(-.74,.14,lag):
                  group==1?ease(-.71,-.07,lag):ease(-.59,.071,lag);
    m.brim=early?1.:ease(-.69,-.033,lag);
    m.tip=early?.32+.68*ease(-.56,.12,lag):ease(-.03,.47,lag);
    // Applause is made in phrases. A spectator nearest the line gets their
    // breath back or rests both forearms, then joins again at a different pace.
    if(!early&&lag>1.33&&group!=1) {
        double wave=std::sin(phase+lag*(1.47+rand(a,100)*.96)+.25*std::sin(2.4*lag));
        double wait=ease(1.33,2.26,lag)*ease(.55,.97,wave);
        m.shoulder=wait;
        if((a%6)<2) { m.energy*=1.-.39*wait; m.reach*=1.-.172*wait; }
    }
    m.lean=std::sin(m.rise*turn*.5)+.13*(1.-m.rise)*m.focus;
    m.bounce=m.energy*m.rise*(.5+.5*std::sin(phase+(early?13.1:9.8)*t))*(early?1.6:.55);
    m.turnHead=(1.-m.focus)*(.68+.28*m.nod)*audienceSide + m.focus*lineOfSight;
    int fate=int(rand(a,13)*100.);
    m.gesture=fate<46?Clap:fate<57?Call:fate<67?Salute:fate<75?Throw:
              fate<80?Hat:fate<87?Gaze:fate<90?Flag:fate<94?Camera:fate<97?Book:Scarves;
    if (early&&fate<16) m.gesture=(a&1)?Throw:Flag;
    if (early&&(a&1023u)<=41u) m.gesture=Camera;
    if(!early) {
        if(group==1 || (i==23&&r==3) || (i==19&&r==2)) m.gesture=Clap;
        if(i==21&&r==3) m.gesture=Hat;
        if(i==22&&r==4) m.gesture=Call;
        if(i==38&&r==0) m.gesture=Flag;
        if(i==44&&r==1) m.gesture=Throw;
        if(i==47&&r==1) m.gesture=Gaze;
        if(i==56&&r==0) m.gesture=Clap;
        if(i==62&&r==2) m.gesture=Hat;
        if(i==71&&r==1) m.gesture=Call;
        if(i==106&&r==0) m.gesture=Throw;
        for(auto v:banners) if(r==v.row&&(i==v.l||i==v.r)) m.gesture=Cloth;
        if(walker(i,r)) {
            m.rise=1.;m.lean=.15*m.nod+.29*ease(59.07,59.58,t)*(1.-ease(59.72,60.3,t));
            m.walk=ease(58.,58.28,t)*(1.-ease(59.69,60.13,t));
            m.step=std::sin(promenade(t)*3.394);
            m.side=m.walk;
            m.bounce+=m.walk*std::abs(m.step);
            m.turnHead=lerp(1.,lineOfSight,ease(59.15,59.85,t));
            m.gesture=Book; m.focus=1.;
        } else if(i==30&&r==14&&t<61.72) {
            m.gesture=Point;
            m.energy=std::max(m.energy,ease(58.79,59.38,t)*(1.-ease(60.75,61.36,t)));
            m.reach=m.energy;
            m.turnHead=lerp(1.,lineOfSight,ease(58.97,59.51,t));
        }
    }
    if(!early && (r<10) && rand(a,49)<.025 && group>=10) {
        double elapsed=t-(81.86+1.45*rand(a,47));
        if(elapsed>-.01&&elapsed<.106) m.flash=.78*(1.-ease(0.,.106,std::max(0.,elapsed)));
    }
    return m;
}

} } // namespace crowd::gallery
