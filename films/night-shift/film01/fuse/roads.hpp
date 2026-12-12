#pragma once
#include "location.hpp"

// A four-cylinder diesel. Each compression stroke has its own fuel dose,
// combustion knock and short tail of gear chatter. Slow the crank on the
// compression stroke, and let it hunt slightly as the load comes off.
struct Motor {
    Random r;
    Low hunt{1.13},piston{770.},cab{232.},silencer{2800.};
    BandNoise block{386.,.99},chain{1040.,1.37},tappet{2215.,1.08};
    Band sump{104.,1.43},bulkhead{221.,1.41};
    Mode throat{76.,.019,0.},casing{149.,.014,0.},pipe{253.,.015,0.},head{406.,.007,0.};
    double crank=.35,age=1.,hit=1.,tone=1.,intake=.05,valves=0.,exhaust=0.;
    int count=0;
    Motor(int seed):r(seed){}
    double stroke(double rps,double fuel,double dark){
        double n=r.noise(),hunting=clamp(hunt(n)*112.,-2.,2.);
        double target=rps*(1.+.023*hunting+.016*wave(crank+.08));
        crank+=2.*target*dt;age+=dt;
        if(crank>=1.){
            crank-=1.;age=0.;
            const double order[]={1.,.74,.9,.84};
            hit=order[(count++)%4]*r.between(.86,1.14);
            tone=r.between(.94,1.07);valves=r.between(.73,1.16);
            // Each impulse sets the same block ringing. Never truncate a
            // previous stroke to start a new one, even under acceleration.
            throat.x+=.52*hit;
            casing.x+=.37*hit*tone;
            pipe.x-=.17*hit/tone;
            head.x+=.104*hit*valves;
        }
        intake+=dt*target;
        double fire=age*tone;
        double push=throat()+casing()+pipe()+head();
        exhaust+=dt*target*4.;
        double vibration=.090*wave(crank+.041)+.07*wave(2.*crank+.16)+.063*wave(intake-.26)
                   +fuel*(.087*wave(exhaust+.069*wave(intake))+.052*wave(1.5*exhaust+.12));
        double combustion=(push+vibration)*(.84+.24*fuel);
        double idle=piston(combustion+.47*sump(combustion)+.44*bulkhead(combustion));
        double clatter=(.16*block(n)+.088*chain(n)+.052*tappet(n));
        double valve=.19*valves*exp(-sq((fire-.008)/.0039));
        double sharp=silencer(clatter*(.125+valve+hit*smooth(age/.0013)*exp(-age*158.)))*(.67+.41*fuel);
        double gear=.023*wave(11*intake+.11*wave(crank))*(.16+.84*fuel);
        double engine=idle+sharp+gear;
        return engine+dark*(cab(engine)-engine);
    }
};

// Snow under a driven wheel is a dense rumble with individual pieces of
// grit thrown up against the valance. Its pitch and grain rate follow speed.
struct Tyres {
    Random r;
    BandNoise stone{174.,.76},rut{488.,.93},ice{1220.,.87},frost{2709.,1.28};
    Low ridge{4.5},silt{32.};
    double age=1.,chip=0.,phase=0.;
    Tyres(int seed):r(seed){}
    double tread(double velocity){
        phase+=dt*velocity/(.381*tau);
        double n=r.noise();
        if(r.unit()<dt*(4.+2.3*velocity)){
            chip=r.between(.36,1.36);age=0.;
        }
        age+=dt;
        double seam=clamp(1.+ridge(r.noise())*17.+silt(r.noise())*3.1+.093*wave(phase*8),.38,1.72);
        double skid=(.32*stone(n)+.17*rut(n)+.076*ice(n)+.044*frost(n));
        double grain=(.74*skid+.074*n)*chip*exp(-age*131.);
        return (skid*seam+grain)*rise(.1,1.6,velocity)*sqrt(max(0.,velocity)/8.);
    }
};
struct Road:Location {
    enum Seat {yellow,firstFollower,secondFollower,dash,waiting,reply,ambulance};

    void starter(){
        Random r(0x9901);BandNoise belt(787.,.78),scrape(1764.,.96);
        double shaft=.18,whine=.07;
        Low drag(13.),caseTop(1320.);
        Mode drum{86.,.034,0.},knuckle{191.,.021,0.},door{316.,.016,0.};
        double key=m.picture.edit(m.picture.engineCatch());
        scene(key-.607,key+.117,Space::road,[&](double t){
            double k=rise(0.,.11,t),n=r.noise();
            double rate=(5.16+.87*rise(0.,.52,t))*k*(1.-.095*wave(shaft)+.39*drag(n));
            shaft+=dt*rate;
            if(shaft>=1.){
                shaft-=1.;
                drum.x+=r.between(.69,1.04);knuckle.x+=r.between(.38,.54);door.x-=.225;
            }
            whine+=dt*(73.+34.*rate+101.*rise(.574,.692,t));
            double tooth=.53+.42*sq(.5+.5*wave(shaft-.18));
            double mesh=wave(whine+.038*wave(shaft))+.49*wave(2*whine+.12);
            double grit=.24*belt(n)+.14*scrape(n);
            double y=caseTop((.145*mesh+grit)*tooth+drum()+knuckle()+door());
            return std::pair{.0205*y*window(t,.724,.052,.099),-.047};
        });
    }

    void wiper(int from,int to,bool back){
        Random r(4938+from);BandNoise rubber(411.,1.84),flake(1940.,.79),brush(739.,.91);
        Low hand(8.31);
        const double len=(to-from)/24.;
        double arm=.42;
        scene(21.+from/24.,21.+to/24.,Space::road,[&](double t){
            double u=t/len,v=4.*u*(1.-u);
            double raw=r.noise(),rate=clamp(1.+6.4*hand(raw),.55,1.3);
            arm+=dt*(back?209.:251.)*rate*(.69+.31*v);
            double lip=.047*wave(arm+.11*wave(arm*.47))*pow(sq(wave(.76*u+.13)),3.);
            double w=.31*rubber(raw)+.27*brush(raw)+.22*flake(raw)+lip;
            return std::pair{.0041*w*rate*v*window(t,len,.044,.052),(back?1.-u:u)*.23-.17};
        });
    }

    void run(Seat car,double start,double end){
        Motor motor(0x116201+129*car);Tyres road(0x66eeff+1237*car);
        bool inside=car==dash;
        Space stage=inside?Space::cab:car==yellow||car==firstFollower||car==secondFollower?Space::road:Space::field;
        const double len=end-start;
        scene(start,end,stage,[&](double t){
            double f=start+t,pan=0,rps=12.43,dark=.17,level=.014,load=.4,velocity=0,gravel=.003;
            double e=window(t,len,.13,.68);
            if(car==yellow){
                double h=f-26.,u=clamp(h,0.,6.);
                velocity=h<0?1.31*max(0.,f-24.868):1.163+2.514*u-.147*u*u;
                velocity*=1.-rise(31.23,36.76,f);
                double first=rise(24.49,27.88,f),second=rise(28.06,30.14,f),haul=rise(30.58,31.83,f);
                double gear1=rise(27.71,28.08,f),gear2=rise(30.13,30.57,f);
                rps=12.35+5.24*exp(-sq((t-.259)/.24))+17.2*first-12.25*gear1
                   +13.4*second-11.5*gear2+3.8*haul-10.63*rise(31.8,36.23,f);
                rps*=.64+.36*rise(.0,.19,t);
                load=.3+.67*first-.63*rise(31.1,35.3,f)-.42*exp(-sq((f-27.84)/.14))-.39*exp(-sq((f-30.33)/.19));
                e=window(t,len,.028,.98);
                dark=.45-.38*rise(25.87,26.12,f)+.32*rise(33.,36.31,f);
                pan=-.038+.107*rise(24.7,27.1,f)-.69*rise(34.05,35.94,f);
                level=.0184+.013*exp(-sq((t-.203)/.41))+.0062*rise(24.77,26.07,f)
                      -.010*rise(27.1,31.61,f)+.005*rise(31.74,32.27,f)-.012*rise(32.88,36.61,f);
                gravel=.00634*(1.-.48*rise(29.,31.8,f));
                double clutch=1.-.37*exp(-sq((f-27.815)/.141))-.39*exp(-sq((f-30.34)/.17));
                level*=clutch;
            }else if(car==firstFollower||car==secondFollower){
                bool red=car==firstFollower;
                velocity=(red?8.7:7.8)*rise(.06,2.59,t)*(1.-rise(34.42,37.96,f));
                double follow=rise(.034,1.59,t);
                pan=.68-.98*follow;
                rps=(red?13.9:14.3)+12.3*rise(.11,1.41,t)-8.4*rise(1.54,1.97,t)+8.6*rise(2.,4.51,t);
                level=(red?.0095:.0072)*(1.-.58*rise(.73,2.68,t));
                if(red){
                    pan+=1.02*rise(33.17,35.31,f);
                    level+=.0097*exp(-sq((f-33.37)/1.43));
                    rps-=11.7*rise(33.61,36.99,f);
                }
                gravel=.00234;dark=.34;
            }else if(car==ambulance){
                double x=f-76.,q=Rescue::vanRemaining(x);
                velocity=std::hypot(Rescue::vanZ(x+.01)-Rescue::vanZ(x-.01),
                                    Rescue::vanX(x+.01)-Rescue::vanX(x-.01))*50.;
                rps=13.12+1.47*velocity;load=.19+.081*velocity;
                level=.0148*(.36+.64*q);pan=-.87+.27*rise(.35,3.41,t);
                gravel=.0073*(.52+.48*q);dark=.14+.47*(1.-q);
            }else{
                rps=12.39+.28*exp(-sq((f-52.76)/.24))-.32*exp(-sq((f-55.13)/.071));
                pan=inside?-.028:car==reply?.013:-.38*rise(54.,56.9,f);
                dark=inside?.94:.43;
                level=inside?.0065:car==reply?.0028:.0084*(1.-.73*rise(54.34,56.47,f));
                load=.13;
                if(inside)e*=1.-.67*rise(51.68,52.46,f);
            }
            double y=motor.stroke(rps,load,dark)*level;
            if(velocity>0)y+=road.tread(velocity)*gravel;
            return std::pair{y*e,pan};
        });
    }

    void score(){
        if(!m.use("engine"))return;
        starter();wiper(55,69,false);wiper(74,89,true);
        run(yellow,m.picture.edit(m.picture.engineCatch()),37.87);
        run(firstFollower,26.39,37.96);
        run(secondFollower,27.87,32.13);
        run(dash,48.91,53.76);
        run(waiting,54.06,58.18);
        run(ambulance,75.98,81.71);
        run(reply,81.97,86.97);
    }
};
