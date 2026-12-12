#pragma once
// Acting on the source clock. In a profile, a change of attention needs
// space between the eye, the eyebrow and finally the turn of the chin.
// This header is included inside crowns::mime, below the joint definitions.
struct Score {
    Act& actor;
    Look& l;
    const double t;
    const bool red;
    double hip=0,breath=0,head=0,reach=0,tuck=0,chain=0,wisp=0;
    Score(Act& p):actor(p),l(p.lord),t(p.t),red(p.red){}
    double hold(double a,double b,double c,double d)const{return phrase(t,a,b,c,d);}
    double beat(double a,double b,double c)const{return lobe(t,a,b,c);}
    double hit(double x,double sec=.136,double tail=.273)const{return beat(x-sec,x,x+tail);}
    void move(double& part,double target,double weight=1.)const{part=mix(part,target,sat(weight));}
    void eye(double gaze,double down,double k){move(l.ahead,gaze,k);move(l.down,down,k);}
    void lid(double when,double duration=1.){l.lid=max(l.lid,blink(t,when,duration));}
    void settle() {
        P anchor={red?.166:-1.036,-79.77};
        P old=actor.chest(anchor);
        actor.lean+=hip;
        actor.heave+=breath;
        actor.shoulder=actor.chest({red?-.69:-.16,-54.35});
        actor.head+=actor.chest(anchor)-old+spin({reach,tuck},actor.lean);
        actor.pitch+=head+.43*hip;
        actor.string+=chain;
        actor.skew+=3.1*chain;
        actor.quill+=.38*wisp;
        actor.barb+=3.31*wisp;
        actor.fabric+=.84*wisp;
        l.brow=std::clamp(l.brow,-.55,1.38);
        l.ahead=std::clamp(l.ahead,-1.72,1.14);
        l.down=std::clamp(l.down,-.98,1.52);
        l.wake=std::clamp(l.wake,-.84,1.36);
        l.staff=sat(l.staff);
        l.smile=sat(l.smile);
        l.open=std::clamp(l.open,0.,1.14);
        l.bite=sat(l.bite);
        l.cheer=sat(l.cheer);
        l.call=sat(l.call);
        l.purse=sat(l.purse);
        l.crush=sat(l.crush);
        l.caught=sat(l.caught);
        l.vanity=sat(l.vanity);
        l.flare=sat(l.flare);
        l.gulp=sat(l.gulp);
        l.seam=sat(l.seam);
    }
    void parade(){
        // Madder is waiting for the rival to catch his eye. Indigo was
        // looking down his own line and takes his time turning back.
        if(red){
            double lift=hold(26.595,27.312,27.613,28.331);
            double lock=hold(26.747,26.87,29.309,30.018);
            double snub=hold(27.443,27.726,28.617,29.516);
            double pore=hold(25.32,26.15,26.746,26.897);
            eye(-.41,.716,pore);
            eye(.92,-.082,lock);
            eye(.52,.166,hit(28.40,.062,.17));
            l.wake+=.75*beat(26.729,27.134,27.646)-.31*snub;
            l.brow+=.74*lift-.16*snub;
            l.vanity+=.91*snub;
            l.bite+=.55*snub;
            l.staff+=.29*snub;
            l.smile+=.31*hold(26.842,27.164,27.577,27.936);
            l.flare+=.59*lift;l.gulp+=.81*hit(27.51,.321,.225);
            hip+=-.026*lift+.032*snub;
            head+=-.115*lift+.046*snub;
            breath-=1.88*lift;
            reach+=.94*snub;
            chain+=.058*spring(t-27.31,9.14,3.48);
            wisp+=.084*spring(t-27.31,9.3,3.98);
        }else{
            double search=hold(29.66,30.31,30.759,30.929),fix=hold(30.867,31.013,34.01,35.57);
            double wait=hold(30.306,30.632,31.014,31.718);
            double chin=hold(31.032,31.591,32.944,34.129);
            double set=hold(31.272,31.686,33.75,35.03);
            eye(-.71,.71,search);
            eye(.96,-.20,fix);
            eye(.52,.103,hold(31.292,31.421,32.821,33.773));
            l.brow+=.31*wait+.86*beat(30.91,31.315,31.873)-.33*set;
            l.wake+=-.55*wait+.528*beat(30.96,31.21,31.85)-.22*set;
            l.staff+=.43*set;
            l.bite+=.67*set;
            l.vanity+=.77*set;
            l.purse+=.43*wait;
            l.gulp+=.62*hit(31.638,.21,.32);
            l.flare+=.66*chin;
            hip-=.041*chin;
            head+=.091*wait-.207*chin;
            breath-=2.04*chin;
            reach-=.77*chin;
            chain+=.076*spring(t-31.49,7.46,3.03);
        }
    }
    void order(double centre,int which){
        double u=t-centre;
        bool second=which==1, both=which==2;
        double d=both?1.26:second?.922:1.;
        u*=d;
        if(u< -1.81 || u>2.69)return;
        auto f=[&](double a,double m,double e,double x){return phrase(u,a,m,e,x);};
        auto h=[&](double a,double m,double e){return lobe(u,a,m,e);};
        auto s=[&](double a,double hz,double dying){return spring(u-a,hz,dying);};
        double power=both?1.16:second?.954:1.;
        double question=f(-1.78,-1.24,-.78,-.49);
        double raised=f(-1.31,-.698,-.421,-.118),gulp=h(-.88,-.495,-.248);
        double holdAir=f(-.584,-.422,-.346,-.073);
        double load=f(-.498,-.312,-.22,-.048);
        double thrust=f(-.338,.031,.286,.784);
        double shout=f(-.271,-.007,.175,.493);
        double check=f(.256,.587,.964,1.51);
        double falter=second?f(.668,.938,1.366,1.994):0.;
        double again=second?f(.359,.636,.691,1.003):0.;
        double rush=f(-1.442,-.76,.612,1.585);
        double surprise=f(.54,.98,1.442,2.28);
        if(second){
            eye(.871,.47,question);eye(.98,.378,raised);
            eye(.36,.948,thrust);eye(.894,.711,again);
            eye(-.48,1.27,falter);
        }else{
            eye(.817,.014,rush);eye(.412,-.344,holdAir);
            eye(.913,.13,f(-.26,-.141,.421,.933));
        }
        // One quick shut precedes the breath. The shout is held open
        // across the cut of the wrist. Sapphire has the longer vowel.
        if(!second&&!both){
            move(l.lid,0.,f(-1.21,-1.084,-.463,-.211));
            lid(centre-(red?.786:.848),red?.711:.919);
        }
        if(both)lid(centre-(red?.559:.633),.74);
        double vowel=red?shout:f(-.348,-.044,.235,.593);
        l.brow+=.50*raised+.24*gulp+.24*load-.32*thrust+.18*check+.86*falter;
        l.vanity+=.83*raised+.925*thrust+.47*check;
        l.open=mix(l.open,.24*gulp+(both?1.118:second?.886:red?.964:1.053)*vowel+.42*again+.215*falter,rush);
        l.wake+=.75*raised+.29*load+.68*thrust-.398*check+.69*falter;
        l.caught+=.944*falter;
        l.staff+=.58*thrust+.49*load-.56*falter;
        l.smile+=(!second&&!both?.235:0.)*raised;
        l.bite+=.736*question+.91*load+.694*check-.72*again;
        l.call+=power*(vowel+.72*again);
        l.purse+=.85*gulp+.51*check+.74*again+.659*falter;
        l.gulp+=.731*gulp+.434*thrust+.82*again;
        l.flare+=.64*raised+.85*thrust+.52*again;
        breath+=power*(-2.37*raised-1.03*holdAir+.686*thrust-.81*again);
        hip+=power*(-.013*raised+.026*thrust-.017*check+.037*again)-.044*falter;
        head+=power*(-.118*raised-.036*load-.078*thrust+.093*check-.044*again)
              +.129*falter+.067*s(.044,12.68,4.27);
        reach+=power*(-.77*raised+2.13*thrust+.84*again)-1.31*falter;
        tuck+=-.43*holdAir+.41*thrust+.413*check;
        chain+=.174*s(-.073,10.4,3.975)-.081*gulp+.068*again;
        wisp+=.19*s(-.117,9.41,3.012)+.09*raised;
        if(both){
            // The last demand is close to panic. The two chins have
            // quite different ways of coming down from their high note.
            hip+=(red?.036:.051)*thrust;
            head+=(red?.041:-.031)*thrust+.064*surprise;
            l.flare+=.59*surprise;
            l.wake+=.71*surprise;
            l.brow+=.467*surprise;
            l.staff-=.42*surprise;
            l.open+=.317*surprise;
            l.purse+=.47*surprise;
        }
    }
    void charge(){
        double forward=hold(45.53,47.48,57.83,58.998),test=hold(52.48,53.029,53.46,54.01);
        double notice=hold(57.21,57.7,58.187,58.711);
        l.bite+=.71*forward;l.flare+=.48*forward;
        l.vanity+=.66*forward;l.staff+=.304*forward;
        l.wake+=.174*forward+.62*notice;l.brow+=.71*notice;
        eye(.84,.08,forward);
        // Heels anchor the body. Reach is opposed by the planted hand,
        // then the top of the spine absorbs the rise of the saddle.
        double vigour=red?hold(50.44,51.359,53.381,54.161)
                          :hold(53.27,53.91,56.1,56.938);
        double thrust=red?hold(51.48,52.218,52.504,53.408)
                          :hold(54.16,55.008,55.687,56.45);
        double beat=actor.bounce, brace=beat*beat-.47;
        hip+=.041*forward+(.046+.022*beat)*vigour+.063*thrust;
        head+=-.041*forward+(red?-.081:.033)*thrust-.027*vigour*brace;
        reach+=1.41*vigour+.649*thrust;
        tuck+=(.581*beat-.431)*vigour;
        breath+=vigour*(1.231*brace+.82)+.87*thrust;
        chain+=.056*vigour*beat;
        wisp+=vigour*(.263+.111*beat);
        l.wake+=(red?.43:.25)*vigour+.23*thrust;
        l.brow+=.35*vigour-.376*thrust;
        l.open+=.047*vigour+.161*thrust;
        l.bite+=.278*thrust;
        l.call+=.069*vigour+.274*thrust;
        l.cheer+=red?.49*thrust:.16*thrust;
        l.flare+=.36*vigour;
        if(red){
            l.smile+=.316*thrust;
            eye(.22,.62,test);head+=.077*test;
            eye(1.073,.013,hold(51.567,51.721,52.131,52.415));
        }else{
            eye(.41,.529,hold(53.661,53.958,54.204,54.398));
            eye(1.073,.041,hold(54.245,54.376,55.51,56.21));
            head+=-.122*hold(55.42,55.83,56.17,56.71);
            lid(54.301,.76);
        }
        eye(.538,.39,notice);
        // The two close rides make opposite promises. Red bets his
        // weight on the charge, blue catches sight of the trunk below.
        // The wrist remains on the finial as the elbow closes under him.
        if(red){
            double press=hold(51.341,51.963,52.344,53.084);
            double snap=hold(52.621,52.837,53.174,53.71);
            hip+=.107*press-.036*snap;
            head-=.119*press-.147*snap;
            breath+=1.637*press-.83*snap;
            l.brow+=.53*press+.75*snap;
            l.open+=.277*press+.244*snap;
            l.cheer+=.36*press;
            l.wake+=.341*press+.64*snap;
            l.staff-=.49*snap;
            l.bite-=.58*snap;
            eye(.618,1.214,snap);
            chain+=.191*spring(t-51.76,11.22,3.441);
            wisp+=.411*press+.18*spring(t-52.341,12.1,3.21);
        }else{
            double search=hold(53.797,54.069,54.262,54.493);
            double drive=hold(54.117,54.623,55.282,55.707);
            double catchAir=hold(55.389,55.698,56.132,56.638);
            eye(.491,1.073,search);
            eye(.946,-.231,drive);
            eye(.193,1.133,hold(55.32,55.452,55.78,56.051));
            hip+=.088*drive-.067*catchAir;
            reach+=1.43*drive-1.046*catchAir;
            head+=.129*search-.071*drive+.176*catchAir;
            breath-=1.67*catchAir;
            l.caught+=.754*catchAir;
            l.purse+=.86*catchAir;
            l.open+=.404*catchAir;
            l.staff-=.52*catchAir;
            l.wake+=.844*catchAir;
            l.brow+=.91*catchAir;
            chain+=.204*spring(t-55.426,9.71,2.49);
        }
    }
    void refusal(){
        double stop=red?59.:60.2;
        double u=t-stop;
        double jump=phrase(u,-.128,.081,.217,.578);
        double check=phrase(u,.151,.49,1.437,2.378);
        l.brow+=.49*check;
        l.staff-=.685*check;l.purse+=.79*check;
        l.caught+=.76*check;l.open+=.26*check;
        l.wake+=.66*check;
        eye(-.611,.914,check);
        // Forward momentum reaches the hip before the chin. The jolt
        // pulls the tassels, then the men wrestle themselves upright.
        double lag=phrase(u,.068,.291,.361,.746);
        double haul=phrase(u,.381,.631,.696,.986);
        hip+=(red?.101:.119)*jump-.049*haul;
        head+=.145*lag-.073*haul;
        reach+=1.32*jump+1.12*lag;
        breath+=1.96*lag-1.4*haul;
        wisp+=.613*spring(u,8.904,2.031,.084);
        chain+=.138*spring(u,6.914,2.31,.01);
        if(red){
            double headlong=hold(60.449,60.927,61.31,61.70);
            double stare=hold(60.738,61.048,61.449,61.797);
            double search=hold(61.175,61.392,61.688,61.889);
            double doubt=hold(61.543,61.669,61.852,62.25);
            double deny=hold(61.66,62.059,62.261,62.973);
            double gather=hold(62.08,62.536,65.68,67.13);
            double q=hold(60.63,60.918,62.57,63.11);
            // Surprise. Then look at the hand which, quite impossibly,
            // gave the right order. The eyes come up before the head.
            move(l.lid,0.,q);lid(61.527,.73);
            eye(.812,.566,headlong);eye(.456,.962,hold(61.084,61.184,61.487,61.579));
            eye(.99,-.12,hold(61.552,61.635,62.268,62.742));
            eye(.377,.717,hold(62.105,62.177,62.393,62.767));
            move(l.brow,1.15-.46*search+.133*doubt-.994*deny-.396*gather,q);
            move(l.wake,1.07-.234*search+.142*doubt-1.324*deny-.84*gather,q);
            move(l.staff,.029+.342*search+.902*deny+.94*gather,q);
            l.caught+=stare+.796*search+.728*doubt;
            l.open+=.53*stare+.358*search+.24*doubt;
            l.purse+=.85*stare+.742*search;
            l.bite+=.861*deny+.84*gather;
            l.vanity+=.862*deny;
            l.gulp+=.94*hit(61.872,.187,.313);
            head+=-.047*headlong+.129*search-.205*deny+.014*gather;
            reach+=1.15*search-1.16*deny;
            hip+=.015*search-.036*deny;
            breath+=1.021*search-1.791*deny;
            chain+=.145*spring(t-61.589,9.4,3.1);
            wisp+=.09*spring(t-61.565,11.57,3.341);
        }else{
            double holdBreath=hold(61.73,62.32,62.78,63.013);
            double checkHand=hold(62.423,62.72,62.83,63.31);
            double nobody=hold(62.742,62.836,63.018,63.137);
            double pride=hold(62.944,63.351,63.834,64.59);
            double soft=hold(63.386,63.557,63.819,64.286);
            double q=hold(61.84,62.26,63.95,64.66);
            eye(-.29,1.107,holdBreath);
            eye(-1.028,.107,nobody);
            eye(.882,-.123,hold(63.088,63.196,63.571,63.86));
            eye(.156,.843,hold(63.651,63.784,63.941,64.35));
            move(l.lid,0.,q);lid(63.072,1.06);
            move(l.brow,1.14-.374*checkHand+.174*nobody-1.235*pride+.202*soft,q);
            move(l.wake,.956+.131*nobody-1.332*pride+.136*soft,q);
            move(l.staff,.03+.884*pride,q);
            l.open+=.478*holdBreath+.306*checkHand;
            l.caught+=.81*holdBreath+.94*nobody;
            l.purse+=.997*holdBreath+.331*checkHand+.344*pride;
            l.bite+=.64*pride;
            l.flare+=.65*pride;
            l.vanity+=.76*pride;
            l.gulp+=.93*hit(63.23,.146,.263);
            head+=.118*checkHand-.227*pride+.078*soft;
            reach+=.617*checkHand-1.283*pride;
            hip+=.024*checkHand-.047*pride;
            breath+=1.221*checkHand-2.266*pride;
            chain+=.179*spring(t-63.003,7.95,2.211);
        }
    }
    void unanswered(){
        if(red){
            double horizon=hold(70.259,70.549,71.327,71.702);
            double watch=hold(71.171,71.382,72.216,72.812);
            eye(.281,1.08,horizon);
            eye(-.142,1.29,watch);
            l.gulp+=.85*hit(70.615,.307,.304);l.brow+=.75*watch;
            l.wake+=.51*watch;l.staff-=.42*watch;
            l.purse+=.583*horizon;l.bite+=.79*horizon;
            head+=.099*horizon+.094*watch;reach+=.84*watch;
            chain+=.11*spring(t-70.507,9.98,3.9);
        }else{
            double need=hold(71.173,72.164,72.631,73.055);
            double affront=hold(72.627,72.963,73.163,73.472);
            double refused=hold(73.193,73.522,73.859,74.071);
            double cover=hold(73.872,74.262,74.698,75.69);
            eye(.754,.571,need);eye(.073,1.148,affront);
            eye(-.654,1.21,refused);eye(.771,-.074,cover);
            l.open+=.36*need+.64*affront+.341*refused;
            l.brow+=-.344*need-.416*affront+.85*refused+.047*cover;
            l.wake+=.37*need+.19*affront+.905*refused-.57*cover;
            l.bite+=.36*need+.88*cover;l.flare+=.89*affront+.24*cover;
            l.purse+=.57*need+.93*refused+.45*cover;
            l.vanity+=.78*affront+.84*cover;l.staff-=.88*refused;
            l.caught+=.87*refused;l.call+=.74*affront;l.gulp+=.77*hit(74.09,.276,.369);
            head+=.082*need+.11*affront+.073*refused-.308*cover;
            hip+=.044*affront-.062*refused-.035*cover;
            breath+=-1.2*need+.87*refused-2.02*cover;
            reach+=1.466*affront-1.124*refused-.674*cover;
            chain+=.141*spring(t-73.233,7.53,2.231);
        }
    }
    void insult(){
        // The yellow flower is the last straw. Notice it, turn to the
        // opposite bank and make the decision before we see the shield.
        double flower=hold(140.518,141.047,141.248,141.56);
        double spot=hold(141.032,141.342,141.412,141.642);
        double decide=hold(141.414,141.742,142.45,143.253);
        eye(-.084,1.323,flower);
        eye(.965,-.083,hold(141.335,141.473,142.091,142.66));
        move(l.lid,0.,hold(140.7,141.003,142.305,142.882));
        lid(141.399,.653);
        move(l.brow,.517*flower+1.071*spot-.467*decide,hold(140.519,141.047,142.45,143.245));
        l.wake+=.943*spot+.389*decide;
        l.caught+=spot;
        l.purse+=.81*flower+.51*spot;
        l.bite+=.932*decide;
        l.staff+=.818*decide;
        l.open+=.343*spot+.046*decide;
        l.flare+=decide;
        l.gulp+=hit(141.662,.188,.277);
        head+=.153*flower-.124*decide;
        breath+=.812*spot-2.163*decide;
        hip+=.028*flower-.035*decide;
        chain+=.123*spring(t-141.46,11.91,3.97);
    }
    void spray(){
        double u=t-(red?163.38:152.08);
        double threat=phrase(u,-.755,-.36,-.084,.077);
        double stare=phrase(u,-.481,-.154,-.025,.118);
        double thump=phrase(u,-.012,.208,.439,.963);
        double open=phrase(u,.58,.91,1.87,2.357);
        double choked=phrase(u,.138,.466,.58,1.04);
        double offence=phrase(u,1.649,2.039,2.491,3.973);
        double look=phrase(u,1.51,1.717,2.722,3.651);
        double stiff=phrase(u,1.947,2.684,3.57,5.451);
        eye(.891,-.53,threat);eye(.16,-.539,stare);
        eye(.62,.008,open);eye(-.141,1.273,look);
        l.wake+=.597*threat+.724*stare+.627*open-.31*stiff;
        l.brow+=.73*threat+.47*stare+.76*open-.571*stiff;
        l.staff+=-.831*stare-.34*open+.594*stiff;
        l.purse+=.81*stare+.941*open+.642*offence;
        l.open+=.34*threat+.274*stare+.184*open+.071*offence;
        l.bite+=.771*thump+.691*stiff;
        l.flare+=.43*thump+.87*stiff;
        l.crush+=.87*thump;l.caught+=.986*stare+.773*open;
        l.vanity+=.481*offence+.736*stiff;
        l.gulp+=choked+.783*lobe(u,1.518,1.997,2.522);
        // No change to the anchor of the first drop or the quill when
        // the feather leaves the head. The little shudder follows impact.
        double clear=step(.0,.291,u);
        double hiccup=clear*spring(u,10.881,2.877,.168);
        head+=clear*(.057*choked-.086*open+.094*offence-.062*stiff)+.057*hiccup;
        reach+=clear*(.84*open-.47*stiff);
        breath+=clear*(1.29*choked-1.47*open-.797*stiff);
        chain+=.241*hiccup;
    }
    void finality(){
        if(red){
            // There is a false recovery each time the drop grows. When
            // it falls, the eye continues its descent for three frames.
            double firm=hold(177.19,180.445,181.438,181.986);
            double fork=hold(181.331,181.667,182.673,182.996);
            double see=hold(181.756,182.245,182.651,183.07);
            double slip=beat(182.621,182.807,183.052);
            double pride=hold(182.833,183.267,185.692,186.205);
            double flicker=hold(185.687,185.883,186.156,186.51);
            double up=hold(185.925,186.216,186.368,186.698);
            double yield=hold(186.236,186.496,186.719,186.965);
            double bead=hold(186.742,187.013,187.432,187.812);
            double transfer=hold(187.379,187.598,187.77,188.089);
            double watch=hold(187.623,187.806,188.371,188.624);
            double scheme=hold(187.491,187.942,188.247,188.463);
            double releaseAir=beat(187.96,188.287,188.623);
            double no=hold(180.57,181.05,188.291,188.981);
            eye(.81,.151,firm);eye(.817,1.008,hold(181.349,181.494,182.685,182.94));
            eye(.32,1.511,hold(182.665,182.77,182.892,183.077));
            eye(-.46,1.032,hold(182.824,182.909,183.015,183.207));
            eye(.524,.326,pride);
            eye(.926,-.438,hold(185.78,185.899,186.56,186.798));
            eye(.48,1.17,bead);eye(.788,.942,transfer);
            eye(.953,-.308,watch);
            move(l.lid,0.,no);lid(183.078,.935);lid(186.691,.715);
            move(l.brow,-.336*firm+.428*fork+.605*see+1.18*slip-.364*pride+1.21*flicker+.61*up+.303*yield+.327*bead-.346*scheme+.811*releaseAir,no);
            move(l.wake,-.555*firm+.317*fork+.346*see+.964*slip-.35*pride+1.123*flicker-.45*yield+.331*bead-.421*scheme,no);
            move(l.staff,.86*firm+.398*fork+.804*pride+.123*flicker+.668*scheme,no);
            l.purse+=.47*firm+.692*fork+.84*see+.37*pride+.507*flicker+.41*bead;
            l.vanity+=.95*firm+.28*fork+.981*pride+.576*scheme;
            l.bite+=.77*firm+.58*fork+.83*pride+.263*yield+.38*scheme;
            l.caught+=.42*fork+.522*see+.671*slip+.93*flicker;
            l.flare+=.24*fork+.411*see+.67*pride+.53*up;
            l.gulp+=.816*hit(183.147,.219,.271)+.53*hit(186.187,.19,.316);
            l.seam+=.72*yield+.883*scheme;
            double grin=step(187.602,188.034,t);
            l.smile=.47*yield+.241*bead+.255*transfer+.591*grin+.26*step(188.153,188.38,t);
            l.open=.083*fork+.209*slip+.292*flicker+.144*yield+.127*transfer+.064*grin+.516*releaseAir;
            l.cheer+=.271*yield+.467*scheme+.956*releaseAir;
            l.crush+=.22*yield+.54*releaseAir;
            head+=-.052*firm+.024*see+.068*slip-.074*pride-.074*up+.048*yield-.032*scheme-.072*releaseAir;
            reach+=.367*see+.416*slip-.424*pride-.645*flicker+.499*yield-.284*releaseAir;
            tuck+=.103*fork+.301*slip-.319*pride+.142*yield-.383*releaseAir;
            breath+=-.147*firm-.274*fork+.209*slip-.479*pride-.407*up+.38*yield-.493*scheme;
            chain+=.061*spring(t-182.762,13.93,4.279)-.096*spring(t-185.939,10.27,3.821)+.075*spring(t-188.106,14.37,3.136);
        }else{
            double stone=hold(177.44,180.185,183.681,184.124);
            double flop=hold(183.532,183.803,183.992,184.314);
            double peek=hold(183.913,184.088,184.439,184.806);
            double swallow=hold(184.109,184.26,184.421,184.718);
            double fail=hold(184.509,184.728,184.843,185.013);
            double laugh=hold(184.648,185.022,185.151,185.393);
            double second=hold(185.277,185.499,185.63,185.885);
            double after=hold(185.713,185.962,188.556,188.903);
            double reset=hold(188.542,188.91,189.027,189.184);
            double hitWater=hold(188.988,189.071,189.126,189.297);
            double eyes=hold(183.174,183.463,189.82,190.17);
            eye(.632,.093,stone);
            eye(-.813,1.43,hold(183.497,183.63,183.924,184.043));
            eye(.958,-.318,hold(183.937,184.04,184.637,184.907));
            eye(.617,.023,hold(185.198,185.337,188.619,188.761));
            // First see the incoming arc, then try to follow the blue
            // bead down the last few inches before it meets the cheek.
            eye(.96,-.492,hold(188.638,188.798,188.946,189.081));
            eye(.377,.453,hold(188.863,188.994,189.054,189.174));
            move(l.lid,0.,eyes);lid(183.894,.605);
            move(l.brow,-.282*stone+.763*flop+1.19*peek-.566*swallow+.714*fail+.336*laugh+.387*second+.42*after+1.147*reset-.43*hitWater,eyes);
            move(l.staff,.906*stone+.331*flop+.417*swallow+.06*peek+.109*reset,eyes);
            move(l.wake,-.47*stone+.773*flop+1.031*peek-.543*swallow-.214*fail+.243*after+1.167*reset,eyes);
            l.bite+=.81*stone+.41*flop+.43*swallow;
            l.caught+=.691*flop+.67*peek+.917*reset;
            l.vanity+=.84*stone+.168*flop+.497*swallow;
            l.crush+=.661*swallow+.902*laugh+.767*second+.981*hitWater;
            l.purse+=.366*stone+.83*flop+.491*swallow+.377*reset+.643*hitWater;
            l.gulp+=.937*swallow+.476*fail;
            l.seam+=.653*peek+.827*swallow;
            l.smile=.22*peek+.307*swallow+.708*fail+.97*laugh+.909*second+.627*after+.112*reset+.059*hitWater;
            l.smile+=.437*hold(184.791,185.012,185.711,186.121);
            l.open=.148*flop+.164*peek+.179*fail+.949*laugh+.732*second+.203*after+.34*reset+.104*hitWater;
            l.cheer+=.88*fail+1.025*laugh+1.011*second+.71*after;
            l.flare+=.574*swallow+.717*laugh+.483*second+.532*hitWater;
            // The wet whisker swings below the jaw. Nothing about that
            // movement is mirrored by the other man.
            l.lid=max({l.lid,.96*hold(188.993,189.047,189.127,189.261),
                       hold(184.895,185.016,185.138,185.291),
                       .966*hold(185.418,185.531,185.615,185.731)});
            head+=-.066*stone+.084*flop-.083*peek+.066*swallow-.072*fail-.211*laugh-.139*second+.042*after+.054*reset-.083*hitWater;
            reach+=.179*flop-.466*peek+.395*swallow-.678*laugh+.081*second+.394*reset-.471*hitWater;
            breath+=-.41*stone+.43*flop-.141*peek-.569*swallow+.587*fail-.53*laugh+.441*second;
            tuck+=.181*flop+.112*peek+.41*swallow-.53*fail-.739*laugh-.48*second;
            chain+=.096*spring(t-183.721,12.72,4.47)+.114*spring(t-184.859,11.71,3.31)+.083*spring(t-185.361,13.0,2.07)+.104*spring(t-189.007,15.62,4.28);
        }
        if(t<188.12)return;
        double laugh=red?hold(188.242,188.479,188.627,189.054):hold(189.141,189.368,189.453,189.669);
        double next=red?hold(188.991,189.252,189.371,189.648):hold(189.521,189.692,189.817,190.049);
        double lasting=step(red?188.679:189.162,red?189.071:189.34,t);
        double keep=hold(189.62,190.377,198.116,201.594);
        // An irregular series of expirations. Their jewellery and shoulders
        // have different masses, and neither man borrows the other's rhythm.
        double rumble=0.;
        if(red){
            rumble=.88*hit(189.81,.263,.293)+hit(190.474,.238,.376)+.79*hit(190.959,.195,.321)
                  +.627*hit(192.296,.267,.394)+.471*hit(192.742,.146,.309)+.441*hit(194.519,.224,.569);
        }else{
            rumble=.753*hit(190.248,.171,.279)+.93*hit(191.047,.243,.374)+.712*hit(191.49,.229,.403)
                  +.819*hit(192.883,.196,.36)+.534*hit(193.424,.159,.285)+.34*hit(195.384,.339,.552);
        }
        double peal=laugh+.938*next+.77*rumble;
        move(l.smile,.76+.214*keep,lasting);
        l.smile+=.84*peal;
        l.cheer+=.343*lasting+peal;
        l.crush+=.83*peal;
        l.open+=.138*lasting+.861*peal;
        l.flare+=.631*peal;
        l.brow+=.54*peal+.397*lasting;
        l.gulp+=.38*peal;
        l.lid=max(l.lid,.89*laugh+.49*next+.61*rumble);
        move(l.down,.054,lasting);move(l.ahead,.767,lasting);
        head+=-(red?.14:.214)*laugh-.134*next-.122*rumble+.056*keep;
        breath+=-.937*laugh+.618*next+1.362*rumble;
        hip+=-.011*peal*step(189.655,190.321,t);
        reach+=-.667*peal;
        tuck+=-.678*peal;
        chain+=(red?.221:.18)*spring(t-(red?188.37:189.289),13.87,2.07)+.138*rumble;
    }
    void play(){
        if(t>24.8&&t<36.2)parade();
        if(t>39.&&t<46.93)order(red?42.2:44.,0);
        if(t>45.41&&t<59.25)charge();
        if(t>58.05&&t<67.21)refusal();
        if(red&&t>67.1&&t<72.11)order(69.147,1);
        if(t>70.09&&t<76.07)unanswered();
        if(red&&t>140.01&&t<144.5)insult();
        if(t>142.&&t<146.96)order(144.5,2);
        if((red&&t>162.5&&t<169.17)||(!red&&t>151.24&&t<157.72))spray();
        if(t>176.0)finality();
        settle();
    }
};
