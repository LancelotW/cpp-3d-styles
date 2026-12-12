#pragma once
#include "mechanical.hpp"
#include "../effort/polisher_motion.h"

// AUTOMATIC, 24 fps. Listen to just the moving parts with SCORE_STEM=traction.
// This pass runs on the full print clock, after restoring the earlier edits.
struct Traction : FineFoley {
    explicit Traction(Mix& mix):FineFoley(mix,0x736f6c653032ULL){}
    bool on(const char* group) const {return m.use(group)||m.stem=="traction";}

    // The shaft, fibre wheel and casing share the picture's odometer.
    // Interpolate the integrated angle rather than resetting an oscillator
    // at each cut. Load changes in the felt pads can be heard in the motor.
    void motor(double a,double b,double level,double pan) {
        const double len=b-a;
        Random grain(r.bits());
        Band ball(134.,2.2),casework(258.,4.6),whiskers(816.,1.85);
        Low fibre(1900.);
        constexpr int step=240;
        int tick=0;
        auto pos=automatic64::pose(a),next=pos;
        m.source(a,len,pan,level,false,.25,[&](double t){
            if(tick==0){pos=next;next=automatic64::pose(a+t+dt*step);}
            const double u=double(tick)/step;
            if(++tick==step)tick=0;
            const double turn=(pos.spin+(next.spin-pos.spin)*u)/tau;
            const double rpm=clamp(pos.brush+(next.brush-pos.brush)*u,0.,1.4);
            const double slot=turn*22.+.028*wave(turn)+.016*wave(turn*3.0+.19);
            const double seam=std::pow(.5+.5*wave(turn*2.+.3),7.);
            double pulse=wave(slot+.077*wave(turn*2.))+.44*wave(slot*2.+.14)+.21*wave(slot*5.+.23);
            double x=grain.noise(), rough=.114*unit(ball,x)+.082*unit(casework,x);
            double tread=(.061+.12*seam)*unit(whiskers,x);
            const double speed=.82*std::sqrt(rpm)+.18*rpm;
            const double drag=.91+.064*wave(turn+.16)+.04*wave(turn*3.02);
            return fibre(.32*pulse*drag+rough+tread)*speed*window(t,len,a==0?.009:.049,.082);
        });
    }

    // One brass rack on both the tilt spindle and the short front feeler.
    // Under load the first teeth catch separately, the middle ones run
    // together, then the rack meets a fibre washer and a quieter pawl.
    enum Gear {head, wand, loaded};
    void rack(double a,double b,int teeth,double level,double pan,double stop=1.,Gear gear=head){
        const double len=b-a;
        Random spindle(r.bits());
        const double size=(gear==wand?1.42:gear==loaded?.85:1.)*spindle.between(.962,1.05);
        Band hub(342.*size,4.18),rim(721.*size,3.5),dog(1391.*size,7.4);
        Low felt(2340.);
        double phase=.047;
        m.source(a,len,pan,level,false,.26,[&](double t){
            const double u=t/len;
            double pace=4.*u*(1.-u);
            phase+=dt*(102.+teeth/len*4.36)*size*(.59+.41*pace);
            double noise=spindle.noise();
            double drive=.071*wave(phase+.047*wave(phase*.21))+.033*wave(phase*3.+.16);
            double y=.072*unit(hub,noise)+.042*unit(rim,noise)+.023*unit(dog,noise);
            return felt(drive+y)*window(t,len,len*.253,len*.305);
        });
        for(int k=0;k<teeth;k++){
            double q=(k+r.between(.32,.68))/teeth;
            double t=a+len*(q+.075*wave(q));
            double amp=level*r.between(.61,1.06)*(.85-.19*q+.14*wave(1.3*q));
            hit(t,amp,pan,{{232*size,.24,.013},{561*size,-.23,.009},{1189*size,.26,.0065},
                {2213*size,.13,.0035}},.00047,.28);
            if((k+1)%3==0)rub(t+.002,.013,amp*.117,pan,r.between(887.,1428.),.37);
        }
        const double feltStop=level*stop*(gear==loaded?.96:gear==wand?.75:.59);
        hit(b,feltStop,pan,{{173*size,.30,.019},{384*size,-.28,.014},{953*size,.30,.010},
                {2109*size,-.19,.0044}},.00063,.31);
        hit(b+r.between(.015,.038),feltStop*.49,pan,{{313*size,-.26,.013},{749*size,.35,.006},
                {1767*size,.12,.004}},.00051,.21);
    }
    // The final fall is driven by gravity. A slipping pawl skips a tooth,
    // tumbles down the last part of the rack and lands on the felt stop.
    void drop(){
        using namespace last_try;
        rub(lose,.239,.0017,-.033,478.,.62);
        hit(lose+.016,.0067,-.029,{{389,.27,.023},{714,-.32,.012},{1750,.18,.008}},.0008,.24);
        hit(lose+.140,.0041,-.022,{{213,.42,.019},{678,-.25,.009},{1364,.17,.004}},.0007,.26);
        hit(lose+.227,.0069,-.013,{{274,.27,.018},{575,.33,.018},{1286,-.17,.005}},.0006,.26);
        rub(slip,.238,.002,-.012,372.,.71);
        for(double z:{.003,.071,.122,.156,.178,.192}){
            const double v=.0046*(1.+2.8*z);
            hit(slip+z,v,-.018,{{217,.24,.021},{537,-.37,.011},{1387,.26,.006}},.00067,.34);
        }
        weight(bottom,.0155,-.035);
        hit(bottom+.058,.0059,-.013,{{244,.31,.022},{587,-.27,.014},{1319,.09,.008}},.0007,.24);
    }
    // Weight of the die-cast case transmitted through rubber, with a
    // separate small response from the handle. No sustained musical note.
    void weight(double t,double level,double pan){
        hit(t,level,pan,{{82,.58,.058},{159,-.36,.037},{328,.26,.023},{673,.10,.013}},.0021,.49);
        rub(t-.004,.042,level*.102,pan,326.,.4);
        hit(t+.048,level*.30,pan,{{206,.37,.029},{498,-.36,.019},{1183,.149,.006}},.0012,.24);
    }
    void coast(double a,double b,double level,double pan){
        const double length=b-a;
        Random bearing(r.bits());
        Band tread(108.,2.84),well(293.,3.6),housing(603.,3.4);
        Low rough(1480.);
        // Meter the tread at the outside wheel, including turns on the
        // spot. A few millimetres of shift are enough to start a caster.
        auto mark=[](double t){return t<72.?automatic64::pose(t):automatic64::libraryPose(t-8.);};
        double turn=.172,drive=0,old=0;
        int tick=0;
        constexpr int step=360;
        auto cur=mark(a);
        m.source(a,length,pan,level,false,.23,[&](double t){
            if(!tick){
                auto next=mark(a+t+step*dt);
                double travel=std::hypot(next.x-cur.x,next.z-cur.z)+.253*std::abs(next.yaw-cur.yaw);
                old=drive;
                drive=a>83.?1.15:travel/(tau*.077*step*dt);
                cur=next;
            }
            double rate=old+(drive-old)*double(tick)/step;
            if(++tick==step)tick=0;
            turn+=dt*rate;
            const double wobble=.86+.123*wave(turn)+.105*wave(5.*turn+.234);
            const double seams=std::pow(.5+.5*wave(32.*turn+.013*wave(turn)),5.);
            double x=bearing.noise();
            double surface=(.198+.11*seams)*unit(tread,x)+.11*unit(well,x)+.059*unit(housing,x);
            double gear=.094*wave(turn*64.+.027*wave(17.*turn))+.059*wave(turn*128.);
            return rough((surface+gear)*wobble)*window(t,length,min(.42,length*.29),min(.35,length*.28));
        });
    }
    void brushArm(double at,double end,double level,double pan){
        rack(at,end,6,level,pan,.69,wand);
        rub(at+.021,end-at-.033,level*.152,pan,921.,.59);
    }
    void machine(){
        motor(0.,6.38,.015,-.054);weight(6.025,.013,.04);
        rack(13.44,14.255,11,.0092,-.047,.76);
        coast(15.56,16.35,.0075,.029);
        motor(16.67,23.075,.0115,.04);
        brushArm(19.948,20.51,.0063,.23);
        rack(20.644,21.139,7,.00465,.28,.51);
        rack(25.19,25.65,6,.0054,.247,.65);
        motor(25.67,33.65,.0175,.012);
        for(double t:{22.4,28.20,30.15,32.25})weight(frame(t)+.019,.0168,.02);
        coast(34.10,34.95,.0069,-.20);
        rack(35.51,36.132,8,.0057,-.20,.56);
        coast(36.20,36.98,.0074,-.20);
        motor(37.975,47.04,.0093,.06);
        // Four increasingly brave reaches, three little retreats.
        struct Try{double a,b,c,d;int teeth;double gain;};
        const Try reaches[]={{41.09,41.64,41.88,42.33,6,.008},
          {42.4,42.97,43.13,43.57,8,.009},{43.86,44.38,44.59,44.95,10,.0104},
          {45.13,45.75,46.19,46.72,12,.0117}};
        for(auto w:reaches){
            rack(w.a,w.b,w.teeth,w.gain,.13,.53,wand);
            rub(w.b-.097,.121,w.gain*.25,.031,776.,.26);
            rack(w.c,w.d,w.teeth-2,w.gain*.45,.15,.54,wand);
        }
        weight(45.83,.0117,.19);
        motor(48.30,52.25,.0108,0.);
        weight(52.107,.012,.01);

        // The jam, the flake against the glass, the tiny unloaded tooth.
        motor(57.54,58.16,.0163,-.017);
        weight(57.556,.018,-.025);
        rack(57.706,57.847,3,.0107,-.025,.61,loaded);
        hit(57.929,.011,-.023,{{677,.22,.028},{1709,-.31,.021},{2582,.10,.013}},.00046,.16);
        hit(58.441,.011,-.017,{{162,.42,.016},{377,-.31,.015},{1062,.21,.0051}},.00083,.26);
        rack(58.609,58.831,5,.0088,-.062,.83);
        rack(59.028,59.339,8,.010,.045,.74);
        rack(59.554,59.843,5,.0081,-.011,.71);
        coast(59.67,60.302,.0081,-.056);
        rack(59.72,60.145,9,.0091,-.016,.81,wand);
        weight(60.048,.012,-.02);
        motor(60.04,61.759,.0265,-.006);
        coast(60.373,61.679,.0124,-.01);
        for(double t:{60.75,61.+2./24.,61.375}){
            weight(t,.025,.006);
            hit(t+.017,.011,.056,{{368,.32,.017},{746,-.33,.011},{2014,.164,.006}},.00083,.35);
        }
        weight(61.66,.031,.02);
        rack(61.74,62.01,5,.0083,.022,.62,wand);
        motor(61.954,63.015,.0144,.01);coast(61.96,63.134,.0091,.021);
        weight(62.915,.0093,-.025);
        rack(62.93,63.155,4,.0047,-.02,.67);

        // The same lift we will hear successfully extended in the car.
        using namespace last_try;
        rack(up,63.845,4,.0074,-.15,.62);
        rack(64.075,64.25,3,.0046,-.17,.46);
        rack(64.285,64.572,5,.0038,-.19,.24);
        brushArm(feel,65.019,.0066,-.18);
        rack(give,65.474,4,.0054,-.17,.72,wand);
        rack(catchAgain,65.964,5,.0086,-.021,.98,loaded);
        drop();
        hit(dark,.0052,.008,{{388,.37,.014},{876,-.22,.010},{2314,-.25,.0055}},.00048,.28);
        coast(turn,68.85,.0091,-.064);rack(follow,68.08,6,.0043,-.055,.47);
        weight(68.793,.0084,-.01);coast(69.30,74.575,.0079,0.);
        coast(74.23,75.20,.0075,.005);weight(75.196,.006,.005);
        coast(80.60,81.25,.0063,.03);

        // Discovery, then work. The hard first stops become deft and quiet.
        rack(glintFrame(8),glintFrame(26),9,.0059,-.114,.49);
        rack(glintFrame(31),glintFrame(42),8,.0048,-.134,.72);
        rack(glintFrame(48),glintFrame(54),6,.0053,-.092,.59);
        brushArm(glintFrame(63),glintFrame(76),.0052,-.124);
        rack(glintFrame(86),glintFrame(93),5,.0038,-.146,.48,wand);
        rack(purposeFrame(5),purposeFrame(12),6,.0058,-.035,.55);
        rack(purposeFrame(15),purposeFrame(21),6,.0044,-.021,.6);
        rack(purposeFrame(25),purposeFrame(35),9,.0116,-.02,.86);
        weight(purposeFrame(35),.009,-.035);
        for(int i:{7,27,50})brushArm(startFrame(i)-.138,startFrame(i),.0075,-.081);
        for(int i:{13,52,91,109})brushArm(overtimeFrame(i)-.147,overtimeFrame(i),.006,-.01);
        brushArm(98.417,98.834,.0064,-.102);
        rack(99.75,100.25,7,.0047,-.095,.49,wand);
        rack(101.099,101.25,4,.0054,-.097,.43,wand);
        coast(103.42,107.61,.0038,-.079);
    }

    // The two automatic devices have different signatures. A hard relay
    // then two rails leaving the centre identifies the doors on a wide shot.
    void rail(double a,double b,bool lift,bool opening,double level){
        const double len=b-a;
        for(int i:{-1,1}){
            const double pan=i*(lift?.18:.37);
            const double delay=i<0?0.:.009;
            Random balls(r.bits());
            Band race(i<0?141.:154.,3.56),frame(i<0?357.:379.,5.2);
            Low round(1426.);
            double phase=.278*i;
            m.source(a+delay,len,pan,level,false,.35,[&](double t){
                double travel=window(t,len,.24*len,.28*len);
                phase+=dt*(lift?81.:113.)*(.43+.57*travel);
                double grit=balls.noise();
                double rattle=.79+.18*wave(phase*.104)+.075*wave(phase*.21+.28);
                double y=rattle*(.18*unit(race,grit)+.069*unit(frame,grit))+.14*wave(phase)+.054*wave(2.*phase+.21);
                return round(y)*travel;
            });
            hit(b+delay,level*(opening?.81:1.26),pan*.62,
                {{107,.41,.054},{247,-.34,.040},{559,.14,.024},{1226,.091,.013}},.002,.38);
        }
        hit(a,level*.94,.01,{{199,.42,.022},{577,-.29,.013},{1419,.15,.0082}},.00095,.39);
    }
    void slides(){
        rail(8.025,9.70,false,false,.0066);
        for(double t:{frame(20.1),frame(45.75)}){
            hit(t,.024,.27,{{328,.37,.022},{843,-.42,.019},{2037,.31,.012},{3259,-.087,.009}},.00048,.41);
            hit(t+.033,.015,.25,{{177,.56,.028},{463,-.24,.014},{1366,.209,.011}},.00094,.35);
        }
        rail(20.40,21.60,false,true,.0099);
        rail(29.30,30.60,false,false,.0065);
        rail(46.10,47.65,false,true,.012);
        rail(52.60,53.90,false,false,.0094);
        rail(70.80,72.43,true,true,.0066);
        rail(75.70,77.45,true,false,.0084);
        rail(purposeFrame(46),purposeFrame(69),true,true,.0074);
    }

    // Vein, membrane, then a lighter return. Short pressure pulses as large
    // leaves go right past the lens sit above the two existing wind fronts.
    void crackle(double at,double duration,double level,double pan,double end){
        double time=.002;
        while(time<duration){
            const double u=time/duration;
            const double loc=pan+(end-pan)*u;
            const double v=level*window(time+.016,duration+.038,.055,.079)*r.between(.54,1.0);
            rub(at+time,r.between(.013,.038),v*.38,loc,r.between(1217.,3079.),.73);
            hit(at+time+.006,v*.51,loc,{{678,.23,.008},{1563,-.24,.005},{3248,.19,.0024}},.00047,.22);
            time+=r.between(.014,.049);
        }
    }
    void foliage(){
        crackle(8.463,.41,.0032,-.18,.10);
        crackle(10.773,.127,.0048,.09,.15);
        crackle(11.32,.118,.0036,.13,.14);
        crackle(20.533,.207,.0045,.21,.18);
        for(double t:{22.39,28.19,30.15,32.25})crackle(t-.067,.143,.011,.05,-.04);
        crackle(41.704,.105,.0027,-.085,-.053);
        crackle(43.07,.115,.0037,-.082,-.041);
        crackle(44.418,.132,.0047,-.055,-.092);
        crackle(45.72,.24,.0069,-.051,-.169);
        const double rush[][3]={{48.38,.08,-.12},{48.875,-.18,-.74},{49.139,.71,-.57},
             {50.616,.23,.83},{50.866,-.078,-.59},{51.113,.14,-.41},{51.73,-.02,.7}};
        for(auto &q:rush){
            double from=q[1],to=q[2];
            crackle(q[0],.263,.0098,from,to);
            puff(q[0]+.018,.184,.0123,(from+to)*.5);
            flutter(q[0]+.043,.181,.0098,to,.062);
        }
        crackle(55.112,.124,.0047,.07,.015);
        crackle(57.598,.279,.0051,-.191,.18);
        crackle(57.92,.142,.0042,.017,-.038);
        for(double t:{60.69,61.057,61.37}){
            crackle(t-.041,.37,.0074,-.06,-.65);
            crackle(t+.073,.36,.0072,.074,.63);
        }
        crackle(64.286,.173,.0018,.25,.16);
        crackle(last_try::land-.015,.087,.0037,.154,.08);
        leafTap(64.789,.0048,.074);
        crackle(66.794,.082,.0024,.04,.08);
        crackle(73.48,.134,.0049,.027,-.11);
        crackle(77.008,.147,.0034,-.12,.103);
        crackle(79.246,.146,.0042,.16,.13);
        crackle(glintFrame(76),.312,.0015,.006,.08);
        hit(glintFrame(84),.0030,.07,{{615,.24,.027},{1317,-.23,.011},{2407,.16,.005}},.00048,.21);
        for(int i:{7,27,50})crackle(startFrame(i)+.018,.214,.0043,-.06,.035);
        crackle(98.838,.304,.0032,-.05,.013);
        crackle(99.57,.183,.0028,-.032,.024);
        crackle(101.243,.065,.0045,-.025,.013);
    }
    void perform(){
        if(on("machine"))machine();
        if(on("doors"))slides();
        if(on("leaves"))foliage();
    }
};

// A short, dark four-path return from the tiled lobby. Let the hard cuts
// in the band breathe. Its original notes, lift chime and title stay intact.
inline void finishMechanisms(Mix& m){
    if(m.stem=="music"||m.stem=="clock")return;
    std::swap(m.effects,m.room);
    std::fill(m.effects.begin(),m.effects.end(),Stereo{});
    Traction f(m);f.perform();
    Path a(1409,.52,3710.),b(1879,.56,3590.),c(2269,.54,3200.),d(2789,.58,3300.);
    HighPass left,right;
    const double scale=gain(PRINT_GAIN_DB);
    for(int i=0;i<m.n;i++){
        double t=i*dt;
        double x=a.read(),y=b.read(),z=c.read(),w=d.read();
        auto &s=m.effects[i];auto previous=m.room[i];
        a.write(s.l+.5*a.feedback*(x+y+z+w));b.write(-s.r+.5*b.feedback*(x-y+z-w));
        c.write(s.r+.5*c.feedback*(x+y-z-w));d.write(-s.l+.5*d.feedback*(x-y-z+w));
        double decay=.059-.024*(rise(77.24,77.54,t)-rise(89.32,89.86,t));
        double roomL=decay*(x-y-z+w),roomR=decay*(-x-y+z+w);
        // Ease out the former close brush beds when their load is now heard
        // through the motor. These are unscored stretches of the print.
        double old=1.-.33*(rise(40.87,41.10,t)-rise(45.57,45.73,t))
                      -.32*(rise(60.022,60.39,t)-rise(62.65,63.07,t));
        s.l=float(previous.l*old+scale*left(s.l+roomL));
        s.r=float(previous.r*old+scale*right(s.r+roomR));
    }
}
