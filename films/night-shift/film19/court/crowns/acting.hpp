#pragma once
// The men on the elephants. Pantomime is built in three coordinate systems:
// seat, skull and palm. The wrists may follow the rail or the nose. A late
// impulse at a neighbouring joint is a reaction, not a translated drawing.
namespace crowns::mime {
using namespace ford;
struct Look{
    double brow=0,lid=0,staff=0,wake=0,down=0,ahead=0,smile=0,open=0,flinch=0,sag=0,wet=0,wind=0,breathe=0;
};
struct Fingers{
    double angle=.035,curl=1,point=0,spread=0,tension=0,cock=0,brush=0,flat=0;
    // From carpal notch to the four joints of the index finger.
    // Local +y is the little-finger edge of a horizontal command.
    std::array<P,4> index()const{
        P a={7.39+.48*point,-1.41-.42*spread};
        P b=a+4.17*vec(.11+.391*curl-.155*point-.037*tension-.11*spread-.04*brush);
        P c=b+2.81*vec(.09+1.04*curl-.076*point+.38*spread+.74*cock-.32*brush);
        P d=c+2.20*vec(.085+1.52*curl-.102*point+.73*spread+1.35*cock-.535*brush);
        return {a,b,c,d};
    }
    P contact()const{
        auto f=index();return spin(f[3]+(f[3]-f[2]).unit()*.23,angle);
    }
};
struct Act {
    double t=0;
    bool red=true;
    P head,driverHead,hand,pad,shoe,toe,driverPalm,moustache,shoulder,elbow,knee,ankle,bare;
    double pitch=0,driverPitch=0,quill=0,barb=0,lean=0,neck=0,fabric=0,mount=0,tilt=0;
    double lurch=0,balance=0,heave=0,bounce=0,skew=0,string=0,wet=0,rise=0,grip=0,shoeAngle=0;
    double kick=0,slip=0,footAngle=0,slaveLean=0,clear=0,pat=0,releasePalm=0,shock=0,roll=0;
    Look lord,boy;
    Fingers knuckles;
    P face(P p)const{return head+spin(p,pitch);}
    P mask(P p)const{return driverHead+spin(p,driverPitch);}
    P chest(P p)const{return spin({p.x,p.y+heave*step(-10.,-55.,p.y)},lean);}
    P liver(P p)const{return spin({p.x,p.y+.57*heave*step(-10.,-55.,p.y)},slaveLean);}
};
inline double spring(double u,double f,double power,double lag=0){
    return u>lag?sin(f*(u-lag))*exp(-power*(u-lag)):0.;
}
inline double blink(double t,double at,double length=1.){
    return phrase(t,at-.102*length,at-.012*length,at+.018*length,at+.175*length);
}
inline double blinks(double t,std::initializer_list<double> beats,double length=1.){
    double n=0;for(double when:beats)if(abs(t-when)<.35*length)n=max(n,blink(t,when,length));return n;
}
inline P elbowPoint(P a,P b,double arm,double fore,double direction){
    double d=(b-a).len();P u=(b-a).unit();
    // If the upper arm turns into the picture the foreshortening is
    // carried by the forearm in the same proportion.
    double k=1.-.209*step(28.,10.,d);arm*=k;fore*=k;
    double x=(d*d+sq(arm)-sq(fore))/(2.*max(.0001,d));
    return a+u*x+u.perp()*(direction*sqrt(max(0.,sq(arm)-sq(x))));
}
inline double nail(double t,double a,double b){return step(a,b,t);}
inline void gesture(Act& p){
    double t=p.t;bool r=p.red;
    double first=r?42.2:44.;
    double clench=step(r?27.05:31.14,r?28.03:31.93,t);
    double squeeze=clench*step(178.9,167.3,t);
    double brake=phrase(t,(r?59.:60.2)-.06,(r?59.:60.2)+.33,(r?59.:60.2)+.61,(r?59.:60.2)+2.88);
    auto& f=p.knuckles;
    f.tension=sat(.16+.63*squeeze+.43*brake-.13*p.lord.smile);
    f.angle=.057+.062*f.tension-.053*p.lord.smile;
    f.curl=.62+.34*f.tension-.22*p.lord.smile;
    f.spread=.08-.06*f.tension+.12*p.lord.smile;
    p.hand={32.31+.47*f.tension,-29.514-.403*f.tension};
    for(int i=0;i!=3;++i){
        if(i==1&&!r)continue;
        double a=i==0?first:i==1?69.147:144.5;
        double u=(t-a)*(i==1?.89:i==2?1.54:1.);
        // Sapphire raises the heavier sleeve earlier and holds it a beat
        // longer at the top. The two men still share their impatience.
        double mass=(!r&&i==0)?1.:0.;
        double show=phrase(u,-1.35,-.54-.142*mass,.78,1.805);
        if(!show)continue;
        double stab=step(-.485+.086*mass,.002,u);
        double returnArc=lobe(u,.88,1.28,1.805);
        double recoil=spring(u,10.1,4.48);
        double beat=i==1?.34*lobe(u,.37,.59,.87):0.;
        P ready=p.shoulder+P{24.7+1.364*mass,-36.3+3.07*mass};
        double loaded=mass*lobe(u,-.847,-.617,-.371);
        ready+=P{-.933,-1.333}*loaded;
        P aim=p.shoulder+P{49.1+(r?.8:0.)-.82*recoil,-6.3+(i==1?3.7:-3.6)-1.3*beat+1.95*recoil};
        aim+=P{.926,-1.984}*mass+P{-.697,1.273}*(mass*recoil);
        p.hand=mix(p.hand,mix(ready,aim,stab),show)+P{-5.3,-4.1}*returnArc;
        f.angle=mix(f.angle,mix(-1.77+.107*mass-.083*loaded,
                    -.097+(i==1?.147:0)+.147*mass+(.063+.098*mass)*recoil,
                    step(-.417+.101*mass,.031,u)),show)+.68*returnArc;
        f.curl=mix(f.curl,i==1?.035:.115,show);
        f.flat=show*(i==0?(r?.91:.656):i==2?.559:0.);
        f.point=show*(i==1?.98:i==2?.18:.09);
        f.spread=show*(i==1?.115:i==2?.516:.12+.382*mass*(1.-stab)+.088*mass);
        f.cock=-.077*recoil+.012*beat+.109*mass*loaded-.038*mass*show;
        p.rise=show;
    }
    if(r&&t>186.07&&t<190.55){
        // A little mirror of the elephant's enormous toss. First the finger
        // comes to rest UNDER the drop. Then at 188.30 it outruns the thumb.
        double up=step(186.17,187.144,t),back=step(188.665,190.40,t);
        double take=up*(1.-back);
        double touch=phrase(t,186.829,187.084,187.391,187.791);
        double load=phrase(t,187.378,188.121,188.194,188.336);
        double flick=step(188.208,188.415,t);
        double ring=spring(t-188.37,14.2,5.2);
        f.curl=mix(f.curl,.079,take);
        f.point=take;
        f.spread=.15*take;
        f.cock=.79*load-.165*flick*take;
        f.brush=touch;
        f.angle=mix(f.angle,-1.976-.118*load+.98*flick+.141*ring,take);
        P find=p.face(nose(r))+P{.11-.58*step(187.19,187.384,t),.57};
        P to=find-f.contact();
        P raised=p.face(nose(r))+P{8.45,15.51};
        P move=raised+P{4.3,1.67}*load+P{13.11,-8.91}*flick+P{1.64,-.53}*ring;
        P rest=p.hand;
        p.hand=mix(rest,mix(move,to,touch),take);
        p.hand+=P{6.9,1.41}*sin(tau*.5*up)*(1.-back)+P{4.58,-.48}*sin(pi*back);
        p.rise=take;
    }
    p.pad=p.hand+f.contact();
    p.grip=f.tension*(1.-p.rise);
    p.elbow=elbowPoint(p.shoulder,p.hand,29.36,24.91,1.);
}
inline Act play(const giants::Pose &g){
    Act p;bool r=p.red=g.side>0;
    double t=p.t=g.s;
    double coast=r?.174:2.94;
    double b=t-(r?59.:60.2),w=t-(r?163.38:152.08);
    double command=r?42.2:44.;
    double march=g.vigour,sw=g.phase;
    double breathing=.83*sin(t*(r?1.42:1.224)+coast)+.15*sin(t*3.45-.42);
    double tap=r?1.:0.;
    auto W=[&](double a,double x,double y,double d){return phrase(t,a,x,y,d);};
    auto K=[&](double a,double x,double d){return lobe(t,a,x,d);};
    auto raise=[&](double x){return -.094*K(x-1.26,x-.484,x-.07)+.0835*K(x-.39,x+.062,x+1.5);};
    double sign=raise(command)+tap*raise(69.147)+1.074*raise(144.50);
    double unwind=step(184.,r?191.:186.5,t);
    p.shock=phrase(w,.009,.211,.38,1.84);
    p.wet=step(.008,.274,w);
    double strike=p.shock+.51*spring(w,8.63,1.745,.08);
    p.lurch=phrase(b,-.081,.291,.442,1.091)+.339*spring(b,6.97,1.324,.201);
    p.balance=sign;
    p.bounce=march*sin(sw-.49);
    p.roll=g.angle;
    p.lean=(r?.009:-.013)+.0081*breathing-.0146*p.bounce-.026*g.tilt-.48*g.angle
        +.0805*W(46.,49.32,57.91,58.87)+.363*p.lurch+sign-.189*strike
        +.061*K(r?65.22:64.52,r?66.39:65.59,67.68)
        +.081*W(72.3,77.4,103.8,111.)+.038*K(145.16,148.,153.)
        +.0415*unwind+(r?.037*K(186.18,187.19,188.44):-.039*K(188.985,189.22,189.88));
    p.heave=.67*breathing+.76*march*cos(sw*2.-.43)+3.81*p.lurch+1.1*p.shock+.66*unwind;
    p.fabric=.64*sin(2.151*t+coast)+.21*sin(5.27*t+coast)+.325*g.tilt;
    p.skew=1.92*p.bounce+7.82*spring(b,6.263,1.249,.068)-5.28*spring(w,7.64,1.316,.108);
    p.string=.084*p.bounce-.030*g.breath+.017*sin(4.79*t)+.267*spring(b,5.53,.91,.18)
          -.251*spring(w,6.72,1.102,.087)+.74*sign;
    p.shoulder=p.chest({r?-.69:-.16,-54.35});
    p.head=p.chest({r?.166:-1.036,-79.77})+P{.34*breathing+.45*p.bounce+2.4*p.lurch-1.1*strike,.19*sin(t*3.48)};
    double survey=W(60.39,61.54,64.19,65.78)+W(70.13,71.11,77.08,78.94)+W(78.94,86.51,100.21,104.8);
    double survey2=r?W(172.34,179.21,185.904,186.47):W(153.81,155.07,158.09,159.17)+W(171.48,178.11,183.57,184.475);
    p.pitch=(r?-.081:-.042)+.042*p.wet+.013*breathing+.007*march*cos(sw)
         +.67*p.lean-.49*g.angle+.224*survey+.11*survey2+.136*p.lurch-.138*strike
         +.041*cos(sw*2.1)*march-.052*K(26.65,27.36,28.62)
         +.074*K(30.51,31.6,32.7)-.083*K(61.5,64.38,66.88)+.051*unwind
         +.059*spring(w,9.87,1.841,.042)
         +(r?.098*W(186.58,187.11,187.61,188.44)-.108*K(185.968,186.401,186.926):-.071*K(188.992,189.12,189.813));
    p.mount=.033*g.tilt+.018*sin(4.21*t+coast)+.173*spring(b,7.81,1.54,.207)
         -.044*breathing-.213*spring(w,8.64,1.616,.094)-.77*sign;
    p.tilt=p.wet*(r?.083:-.043)+.17*spring(w,8.22,1.92,.106);
    p.quill=-1.897+p.tilt+.53*p.mount-.052*march;
    p.barb=.44*sin(2.36*t)+.37*sin(4.271*t+.19)+2.73*p.mount-.45*p.bounce;
    auto& l=p.lord;
    l.wind=p.fabric;
    l.breathe=breathing;
    l.wet=p.wet;
    l.staff=.64*step(r?26.26:30.531,r?27.33:31.478,t)*step(168.,158.,t)
            +.273*W(64.0,66.56,70.21,73.18)+.23*W(141.,143.,144.64,145.31);
    l.staff=sat(l.staff-.38*W(77.44,86.,101.4,104.72)-.18*p.wet);
    double answer=r?W(185.84,186.023,186.72,187.1):W(183.79,183.986,186.11,186.71);
    l.flinch=sat(p.shock+abs(sign)*2.8+abs(p.lurch)*.54+(!r?.51*K(188.998,189.203,189.3):0.));
    l.brow=(r?-.14:.01)+.082*breathing+.73*K(59.096+(r?0.:1.2),60.11+(r?0.:1.2),62.183+(r?0.:1.2))
        +.76*W(85.61,86.74,91.87,95.01)+.78*W(97.,98.51,102.,106.)+.292*p.wet+1.04*answer;
    l.down=.13+.68*survey+.47*survey2-.46*answer
        +(r?.64*W(181.479,181.86,182.76,183.104)+.62*W(186.45,186.91,187.68,188.26)
             : .49*W(183.38,183.63,183.735,183.912));
    l.ahead=.25+.21*step(23.,25.,t)+.084*sin(t*.742+coast)+.284*answer-.36*l.down;
    l.wake=.43*W(59.02,59.904,61.1,61.8)+.77*phrase(w,.79,1.123,1.78,2.22)+.37*answer;
    l.smile=r?.61*step(188.177,188.415,t)+.285*step(189.96,192.64,t):
        .38*step(183.99,184.531,t)+.44*step(184.634,185.479,t)+.168*step(189.56,190.57,t);
    if(!r){l.smile-=.54*W(188.494,188.933,189.203,189.7);l.wake+=.93*K(188.816,188.992,189.41);l.brow+=.56*K(188.72,189.224,189.9);}
    l.open=.46*phrase(b,.16,.519,.81,1.41)+.37*phrase(w,.322,.514,1.269,2.59)
        +.62*K(command-.381,command,command+.273)+.42*K(144.24,144.5,144.89)+.19*l.smile;
    l.lid=max({phrase(w,-.039,.039,.68,.983),blink(w,1.26,1.61),.83*blink(w,1.87,.91),blink(b,.25,1.22)});
    if(r)l.lid=max(l.lid,blinks(t,{8.2,13.88,20.4,26.398,34.67,41.628,47.44,53.7,61.06,63.45,67.47,72.08,75.21,81.77,86.531,93.361,103.062,141.752,145.83,150.38,154.77,157.01,164.61,169.83,177.47,180.53,183.151,186.764,188.764,191.461,197.7}));
    else l.lid=max(l.lid,blinks(t,{7.62,15.97,19.68,22.35,30.828,36.48,40.16,43.25,48.734,53.544,57.412,64.992,69.43,73.975,78.51,85.07,89.56,95.81,99.624,142.103,146.988,151.366,158.4,161.96,165.51,172.595,178.4,183.94,189.133,193.614,200.9}));
    l.sag=r?.29*p.wet:.46*step(152.11,154.237,t)+.45*step(183.541,183.937,t)
                       +.068*step(184.124,184.52,t)+.077*spring(t-183.89,13.79,3.13);
    double curl=r?1.467:-.16;
    if(!r)l.brow+=.29*step(183.961,184.579,t)*step(188.94,187.21,t);
    p.moustache={r?2.903+.389*l.sag:3.081+.481*l.sag-1.13*sin(pi*l.sag),curl+(r?4.97:8.927)*l.sag-.372*l.smile+.083*p.fabric};
    // The spare inch of silk in the knee, the slipper on the brass rest
    // and the same slipper a heartbeat later hanging on the very toes.
    p.kick=r?.533*phrase(b,.042,.35,.467,1.27):phrase(w,.104,.418,.612,1.561);
    double toeSlip=p.slip=r?0.:step(.19,.768,w);
    double dash=(r?.66:.8)*phrase(b,-.017,.213,.457,1.47);
    double swing=(!r?.487*spring(w,6.734,.793,.58)+.066*sin(t*2.53)*toeSlip:0.);
    double hem=1.43*p.bounce+.94*p.fabric+.53*g.breath;
    // The heel must come out of the jutti before the turned toe is
    // allowed to swing. Until then the instep and last share a pitch.
    p.footAngle=-.097*dash+.175*toeSlip-.327*p.kick+.076*swing;
    double freeHeel=r?0.:step(.466,.842,w);
    p.shoeAngle=mix(p.footAngle,-.09*dash-.218*p.kick+toeSlip*.97+swing,freeHeel);
    p.knee=P{23.87,19.51}+P{1.135,.472}*hem+P{4.1,-8.421}*toeSlip
            +P{4.87,-8.826}*p.kick+P{1.73,-4.14}*dash;
    p.ankle=P{11.39,62.13}+P{7.56,-7.91}*dash+P{21.863,-6.07}*toeSlip
            +P{11.826,-9.136}*p.kick+P{1.94,-1.77}*swing;
    p.bare=p.ankle+spin({17.29,6.58},p.footAngle);
    p.shoe=p.bare-spin({10.68-13.94*toeSlip,-3.29-1.17*toeSlip},p.shoeAngle);
    p.toe=p.shoe+spin({17.6,-4.21},p.shoeAngle);
    p.slaveLean=.098+.031*breathing+.014*g.tilt-.718*g.driveAngle+.286*p.lurch+.036*survey-.066*strike
        +(r?.076*K(70.76,71.613,72.703):-.096*W(72.39,73.65,74.56,78.4));
    p.driverHead=p.liver({2.53,-76.64+.53*breathing});
    p.driverPitch=.068+.77*p.slaveLean+.045*g.tilt+.024*breathing;
    p.clear=r?K(70.36,70.67,70.89)+.34*K(70.9,71.02,71.33):0.;
    p.driverHead+=P{-1.22,-.991}*p.clear;
    p.driverPitch+=-.16*p.clear;
    p.pat=r?K(71.051,71.389,71.55)+.84*K(71.55,71.81,71.98)+.162*K(71.98,72.09,72.29):0.;
    p.releasePalm=r?W(72.561,73.19,74.22,78.):W(72.891,73.884,75.36,77.71);
    p.driverPalm=spin(g.local(g.driverPalm)-g.local(g.driver),-g.driveAngle)+P{-1.91,-11.43}*p.pat+P{-17.9,-13.11}*p.releasePalm;
    p.driverPitch+=.133*p.releasePalm-.084*p.pat+.161*survey;
    p.boy.wet=.66*p.wet;p.boy.wind=p.fabric;
    p.boy.lid=max({blink(t,r?70.766:73.693,1.36),blink(b,.26,1.21),phrase(w,-.09,.11,.44,.88),
        blinks(t,{11.7,16.43,23.6,28.21,35.21,39.03,47.77,51.31,55.49,62.9,68.09,78.11,83.24,89.62,96.13,104.85,141.2,145.64,155.85,162.91,169.61,177.83,182.31,189.613,194.17,200.396})});
    p.boy.brow=.15+.67*p.clear+.57*p.releasePalm+.33*survey;
    p.boy.open=.36*p.clear+.04*p.boy.smile;p.boy.down=.44+.41*survey+.61*p.pat-.46*p.clear;
    p.boy.smile=.44*step(98.1,101.41,t)*step(142.7,138.46,t)+.65*step(166.,171.61,t);
    p.boy.staff=sat(.34+.34*sign-.26*p.boy.smile);
    gesture(p);return p;
}
}
