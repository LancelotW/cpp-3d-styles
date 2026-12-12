#pragma once
#include "gesture.hpp"
#include "raiment.hpp"
#include "portrait.hpp"
namespace crowns::atelier {
// Two working men. The younger man has a sun-warmed cheek and his best
// cotton waistcoat. The older has been driving this river since he was
// a boy. Their movements come off the elephant's poll, never the throne.
struct Indigo {
    C shirt,shade,light,main,mid,dim,trim,hat,shadow,rim,band;
    explicit Indigo(bool r){
       if(r){
          shirt=0xf0d49e;shade=0xc2834b;light=0xffebbd;
          main=0xb92621;mid=0xe14d21;dim=0x74182a;trim=0x511e23;
          hat=0xffdba0;shadow=0xd59959;rim=0x714326;band=0xbc3322;
       }else{
          shirt=0xd88c3c;shade=0x983e21;light=0xffbb54;
          main=0x1e5678;mid=0x287e8b;dim=0x102f58;trim=0x182034;
          hat=0xf5e7c8;shadow=0xc4a779;rim=0x584035;band=0x174e7d;
       }
    }
};
inline void helperFace(const Act& p,const Indigo& m){
    bool r=p.red;
    Skin k=skinFor(r,true);
    Look l=p.boy;
    if(!visible({1.,.3},24.))return;
    double laugh=l.smile,voice=p.clear;
    Stroke head({-8.26,1.37});
    head.B({-11.83,-13.63},{-2.54,-15.02},{4.59,-11.86})
       .Q({9.722,-10.66},{9.126,-4.66})
       .Q({9.557,-3.463},{8.899,-2.974})
       .Q({8.849,-1.809},{10.446,-.376})
       .Q({12.03,.936},{10.393,1.43})
       .Q({8.619,1.693},{9.398,2.812})
       .Q({10.147,3.051},{9.227,3.617})
       .Q({10.047,4.337+voice*.336},{8.95,4.684+voice*.46})
       .Q({8.17,5.174+voice*.552},{8.918,6.478+voice*.313})
       .Q({9.097,8.541+voice*.475},{7.27,8.695+voice*.44})
       .Q({1.742,8.538},{-2.194,3.238})
       .Q({-5.372,1.837},{-8.26,1.37});
    paint(head,k.body,k.ink,width(.299));
    {
       Clip mask(head);
       paint(Stroke({9.769,-6.646}).Q({1.083,-5.866},{1.861,-.102})
            .Q({2.471,7.124},{9.028,7.941}).L({6.212,10.444})
            .L({-4.777,6.228}).L({-7.38,-11.872}),k.umber);
       wash({4.511,1.248},3.08,2.742,k.rose,.562,-.081);
       wash({7.37,-3.91},3.826,4.138,k.cream,.265,-.114);
       blade({9.167,-2.308},{9.818,-.215},{10.908,.657},.576,k.cream);
       paint(Stroke({7.747,.851}).Q({8.776,.367},{10.833,1.382}).L({9.162,1.638}).Q({7.953,1.479},{7.747,.851}),k.shadow);
       thread({7.885,.225},{7.249,1.019},{8.287,1.48},k.shadow,.146,.058);
       hair({7.844,.341},{8.056,.018},{8.491,.152},{8.937,.584},k.cream,.17,.066);
       slanted({8.786,1.233},.556,.186,-.154,k.ink);
       thread({7.784,1.249},{6.692,2.243},{6.124,3.559},k.shadow,.122,.044);
       thread({8.161,1.539},{7.289,2.232},{7.0,2.901},k.cream,.156,.033);
       thread({7.173,6.997+.29*voice},{8.318,7.37+.29*voice},{8.391,6.451+.29*voice},k.cream,.264,.068);
       vein({2.926,-.326},{4.571,-.644},{5.024,-.392},{5.61,-.271},k.cream,.132);
       for(int j=0;j<(r?13:4);++j)
          disk({3.996+2.53*rnd(47,j),.411+1.14*rnd(85,j)},.079*rnd(144,j)+.036,k.umber);
       P end={6.392-.556*laugh,3.644-.739*laugh};
       paint(Stroke(end).Q({7.121,2.769},{9.336,2.863})
           .Q({9.854,3.13},{9.227,3.617})
           .Q({10.147,4.37+.46*voice},{9.024,4.659+.46*voice})
           .Q({7.433,4.477+.39*voice},end),tint(k.lip,k.rose,.129),k.ink,.142);
       thread(end-P{.229,laugh*.075},{8.128,3.926-.041*laugh},{9.451,3.473},k.ink,.296,.145);
       if(voice>0){
          paint(Stroke(end).Q({8.121,3.888-.422*voice},{9.67,3.337})
                .Q({8.747,3.896+voice*.974},end),kohl);
       }
       thread({7.945,4.116+.37*voice},{8.776,4.404+.4*voice},{9.008,4.135+.55*voice},k.cream,.131,.071);
       if(r){
           // The new, almost white, down along his young jaw.
           for(int j=0;j<31;j++){
              P a=bez({.496,4.281},{3.446,7.658},{6.447,8.374},{8.548,8.167},rnd(911,j));
              a.y-=.68*rnd(676,j);
              line(a,a+P{-.163,-.32},j%3?k.shadow:k.umber,.059);
           }
       }
    }
    eyeInk(l,k,r,true);
    hairlineAtEar(l,k,r,true);
    if(!r){
       for(int i=0;i<18;i++){
           P a={2.264+.287*sin(i*1.146),-.387+.275*cos(i*.719)};
           P c={4.847+4.089*rnd(i,688),9.04+1.196*rnd(i,705)};
           hair(a,{1.627,5.172},{1.71+rnd(i,58),7.308},c,i%3?0x5b3a2e:0xb59877,.231,.061);
       }
       beardInk(k,r,l,{},true);
       for(int j=0;j<6;j++){
           double u=.103*j;
           hair({9.001,2.413+u},{6.491,2.397+u},{5.922,3.817+u},{3.892,3.201+.82*u},j%2?paleHair:0x866551,.086,.044);
       }
       thread({6.714,5.982},{7.18,6.331},{7.826,6.023},k.shadow,.194,.032);
    }
    earDrops(p,true);
    // The red driver's head tie is low at the back. The blue driver's
    // wrap fastens in front with the worn cuff of a sleeve.
    double j=r?0.:1.326;
    Stroke cloth({-10.592,-3.282});
    cloth.B({-13.618,-5.38},{-13.642,-13.049},{-10.217,-14.55-j})
         .Q({-8.147,-18.775-j},{.429,-17.627-j})
         .Q({5.69,-17.973-j},{8.327,-14.118-j*.64})
         .Q({11.571,-11.939},{10.79,-7.16})
         .Q({4.311,-7.016},{.135,-5.263})
         .Q({-6.833,-2.395},{-10.592,-3.282});
    paint(cloth,m.hat,m.rim,width(.322));
    {
        Clip wrapped(cloth);
        paint(Stroke({-13.681,-8.426}).B({-8.372,-7.007},{8.93,-12.319},{10.214,-15.553})
             .L({12.719,-13.523})
             .B({7.838,-10.067},{-.023,-6.784},{-12.113,-5.719}),m.shadow);
        for(int i=0;i<4;i++){
           double q=i*1.073;
           vein({-11.03+q,-16.59-j},{-9.826+q,-12.338-j},{-6.911+2.121*q,-11.28},{1.149+q,-12.19},m.shadow,1.112);
           hair({-11.124+q,-16.713-j},{-9.33+q,-13.062-j},{-6.994+2.022*q,-11.376},{.535+q,-11.952},m.rim,.18,.046);
        }
        for(int i=0;i<3;i++){
            double q=i*2.825;
            Cadence roll{{-13.265,-10.231+q},{-6.241,-8.716+q},{4.032,-15.631+q},{10.582,-16.51+q}};
            pen(roll.path(),m.rim,.187);
            vein(roll.a-P{.017,.241},roll.b-P{.682,.128},roll.c-P{-.322,.413},roll.d-P{1.302,.519},satin,.634);
        }
        Cadence band{{-12.561,-4.002},{-1.438,-5.132},{3.617,-10.271},{11.51,-9.21}};
        rim(band.path(),m.rim,m.band,m.hat,1.051);
        for(int j=0;j<11;j++){
           double u=(j+.64)/11.;
           P q=band.spot(u),n=band.t(u).perp();
           line(q-n*.354,q+n*.349,m.hat,.126);
        }
        vein({-12.514,-6.434},{-6.148,-7.065},{2.28,-11.528},{10.86,-11.576},m.shadow,.893);
    }
    if(!r){
       Place knot({6.79,-10.052},1.,-.287);
       paint(Stroke({-1.322,.224}).Q({-1.184,-7.197},{1.81,-8.277}).Q({2.736,-4.623},{1.657,.697}),m.hat,m.rim,.186);
       blade({.167,.859},{-.368,-3.111},{1.842,-7.617},.681,m.shadow);
       ellipse({-.011,.061},1.581,1.14,m.band,m.rim,.194);
       thread({-1.194,.278},{-.774,-.484},{1.076,-.713},m.hat,.173,.021);
    }
}
inline void tails(const Act& p,const Indigo& m){
    double lag=.442*p.skew+.823*p.fabric;
    P a={-9.744,-6.743},d={-15.26+lag,8.12+.63*p.fabric};
    P from={-8.61,-12.521};
    paint(Stroke(from).B({-16.398,-10.53},{-13.414+lag,-2.339},d)
         .L(d+P{4.031,2.582}).Q({-10.838+lag,-3.263},a),m.hat,m.rim,width(.304));
    vein(from,{-16.033,-8.786},{-11.418+lag,.389},d+P{1.424,.812},m.shadow,.831);
    line(d-P{.117,1.839},d+P{4.148,.471},m.band,.788);
    line(d-P{.019,2.621},d+P{4.146,-.484},m.band,.255);
}
inline void helpBody(const Act& p,const Indigo& m){
    // Saffron vest with its sweat-darkened lining, sewn unevenly at the
    // shoulders and pleated below the arms for the reach to the neck.
    double breath=p.clear*1.29;
    Stroke tunic({-12.193,-.679});
    tunic.Q({-8.427,-22.393},{-12.33,-41.847})
       .Q({-14.723,-57.387},{-6.351,-62.196})
       .Q({.929,-59.061},{6.774,-62.761})
       .Q({15.826,-53.198},{14.421+breath,-37.17})
       .Q({11.131,-15.961},{14.596,-8.118})
       .Q({18.278,-2.163},{18.333,3.641})
       .Q({-3.934,6.587},{-12.193,-.679});
    paint(tunic,m.main,m.trim,width(.49));
    {
        Clip seams(tunic);
        paint(Stroke({-12.66,-57.271}).Q({-4.194,-54.946},{-5.943,-29.442})
              .Q({-4.841,-26.442},{6.587,-23.048})
              .Q({-3.144,-18.616},{-7.452,-20.856})
              .L({-1.796,-6.61}).L({-16.631,-2.171}),m.dim);
        for(int j=0;j<6;j++){
           double r=j*2.97;
           vein({-10.492,-38.517+r},{1.095,-27.05+r},{5.373,-29.357+r},{14.036,-26.484+r},m.mid,.864);
           hair({-8.331,-35.591+r},{-1.676,-29.08+r},{6.118,-28.412+r},{10.649,-23.309+r},m.dim,.337,.061);
        }
        blade({7.933,-55.476},{13.215,-48.037},{13.106,-36.128},1.789,m.mid);
        Stroke front({5.528,-63.946});
        front.Q({13.709,-47.279},{8.967,-23.977}).Q({19.581,-36.013},{17.518,-60.584});
        paint(front,m.shirt,m.trim,.423);
        ribbon({8.337,-60.422},{13.026,-50.421},{12.774,-36.661},{9.653,-25.539},m.rim,.49);
    }
    Stroke waist({-11.974,-17.334});
    waist.Q({2.246,-14.341},{13.709,-16.474}).L({14.72,-8.153})
         .Q({1.872,-6.032},{-12.641,-9.161});
    paint(waist,m.shirt,m.rim,width(.333,.531));
    for(int j=0;j<3;j++){
       double r=j*1.33;
       thread({-11.788,-13.332+r},{1.578,-12.389+r},{14.234,-15.076+r},j==1?m.band:m.shade,.749,.146);
    }
    ellipse({7.281,-10.482},1.441,1.473,0,m.rim,.718);
    ellipse({7.281,-10.482},1.441,1.473,0,brass,.39);
}
inline void helpLeg(const Act& p,const Indigo& m, Skin k){
    P knee={24.943+.766*p.bounce+1.516*p.lurch,28.48-.737*p.shock};
    P ankle={11.012+.884*p.fabric+1.42*p.skew,72.711-2.892*p.lurch+1.27*p.bounce};
    if(!visible(knee,72.))return;
    {
       Opacity shadow(.237);
       ellipse(mix(knee,ankle,.5)+P{1.827,4.07},7.471,27.637,0x442626,0,.0,.169);
       ellipse(ankle+P{10.07,8.46},14.64,5.678,0x281a1d,0,.0,.278);
    }
    double sag=.084*p.fabric+.047*p.mount+.014*p.skew;
    bareFoot(ankle,sag+.366,k,0.,false);
    P q=(ankle-knee).unit(),d=-q.perp();double length=(ankle-knee).len();
    {
        Place shin(knee,d,q);
        Stroke leg({-5.677,-3.73});
        leg.B({-8.593,3.567},{-10.94,11.674},{-7.513,18.648})
           .Q({-4.078,length-8.494},{-3.655,length+2.842})
           .Q({1.124,length+6.912},{4.816,length-.117})
           .Q({4.2,length-6.229},{5.319,length-11.773})
           .Q({6.051,length*.46},{7.063,3.567}).L({5.916,-1.114});
        paint(leg,k.body,k.ink,width(.341));
        {
            Clip muscle(leg);
            paint(Stroke({-10.141,5.09}).Q({-3.184,8.246},{-3.916,20.274})
                  .Q({-2.887,length-1.663},{.724,length+4.988}).L({-13.641,length+4.66}),k.umber);
            blade({4.291,9.974},{1.681,13.71},{1.981,length-5.317},.961,k.cream);
            vein({-4.741,13.328},{-1.917,28.561},{-.303,27.941},{.511,length-3.712},k.shadow,.263);
            thread({-4.03,length-.151},{2.12,length+1.837},{4.718,length-.713},k.umber,.486,.11);
        }
        for(int j=0;j<2;j++){
           Stroke band({-3.862,length-2.639-j*1.231});band.Q({.411,length-1.513-j*1.231},{4.783,length-3.054-j*1.136});
           rim(band,trace,j?brass:gold,j?old:leaf,j?.447:.747);
        }
    }
    Stroke pants({-12.836,-9.056});
    auto above=knee+P{10.172,-2.061};
    pants.Q({14.351,-10.893},knee+P{6.061,-12.981})
         .Q(knee+P{12.84,-8.929},above)
         .Q(knee+P{8.772,2.712},knee+P{8.927,7.512})
         .B(knee+P{2.719,12.717},knee+P{-5.911,9.513},knee+P{-9.79,8.726})
         .Q(knee+P{-18.543,-8.819},{-11.898,10.659})
         .Q({-17.659,7.743},{-12.836,-9.056});
    paint(pants,m.shirt,m.rim,width(.482));
    {
        Clip folds(pants);
        paint(Stroke({-14.126,-5.932}).Q({6.532,3.352},knee+P{-9.987,5.294})
           .L(knee+P{-5.819,15.371}).L({-17.937,16.187}),m.shade);
        // The weighted fold which runs around the hip was dyed in the
        // same bath as the front cloth. Quieter stitches face the seat.
        vein({-14.224,6.375},{-7.925,4.817},{-2.429,-.379},{5.142,-4.211},m.shirt,1.231);
        hair({-14.417,7.341},{-8.624,5.173},{-2.118,1.017},{4.157,-2.815},m.rim,.151,.041);
        vein({-16.263,1.354},{-11.732,.184},{-6.814,-1.421},{-2.011,-5.889},m.shirt,.781);
        for(int j=0;j<6;j++){
           double u=j/5.;
           P a={-8.812+16.83*u,-7.744},d=knee+P{-9.771+15.968*u,10.922-5.466*u};
           vein(a,{9.113+16.324*u,14.725-8.415*u},d-P{5.883,13.186},d,m.shade,1.66);
           hair(a+P{.66,.447},{11.129+16.279*u,14.173-8.938*u},
               d-P{5.463,11.978},d+P{1.029,.35},m.rim,.227,.039);
        }
        vein(knee-P{-2.715,13.435},knee+P{8.441,-7.381},above,knee+P{6.237,5.025},m.light,1.267);
        for(int i=0;i<2;i++){
           double dy=i*1.631;
           ribbon(knee+P{-11.841,5.044+dy},knee+P{-3.142,7.038+dy},
                  knee+P{3.286,5.261+dy},knee+P{10.619,3.881+dy},m.band,i?.347:1.123);
        }
    }
    P a=p.liver({6.798,-11.273});
    P b={3.414+p.fabric,11.473};
    paint(Stroke(a+P{-3.797,-1.613}).Q({-2.112,-1.961},b+P{-4.157,0})
          .L(b+P{2.419,3.714}).Q({2.189,.642},a+P{1.297,2.937}),m.main,m.trim,width(.386));
    thread(a,{-1.383,3.397},b,m.mid,.871,.21);
    line(b+P{-4.114,-2.166},b+P{2.419,1.182},m.light,.731);
}
}
namespace crowns::atelier {
struct DriverArm{
    P shoulder,elbow,wrist,hand;
    double tilt;
    Fingers digits;
    DriverArm(const Act& p,const giants::Pose& g){
       double pull=p.releasePalm;
       shoulder=p.liver({1.52,-52.66});
       hand=p.driverPalm;
       // Tangent of the seam in giants::silk::cap at 86.5, -10.7.
       tilt=atan2(-5.38,5.85)+g.headAngle-g.driveAngle+.277*p.pat+.677*pull;
       wrist=hand-spin({5.478,3.418},tilt)*.936;
       elbow=mime::elbowPoint(shoulder,wrist,30.13,26.18,1.);
       digits.angle=tilt;digits.curl=.099+.139*p.pat+.201*pull;
       digits.tension=.181*p.pat+.232*pull;
       digits.spread=.093+.18*pull+.05*p.pat;
       digits.flat=.831-.21*p.pat;
    }
};
inline void helpArm(const Act& p,const giants::Pose& g,const Indigo& m,const Skin& k){
    DriverArm arm(p,g);P a=arm.shoulder,b=arm.elbow,d=arm.wrist;
    if(!visible(mix(a,d,.5),54.611))return;
    P u=(b-a).unit(),v=(d-b).unit();
    P n=u.perp(),j=v.perp();
    double len=(b-a).len();
    P start=a+u*(len*.4);
    // Relaxed elbow with the weight lying along the heel of the palm. The
    // second knock is shorter, his fingers still loosely in contact.
    Stroke bare(start+n*4.37);
    P radius=(n+j).unit();
    double bend=max(.36,dot(n,radius));
    P back=b+radius*4.327;
    P capitulum=b+n*4.121-u*.781,ulna=b+j*4.236+v*.843;
    P hollow=b-radius*(4.031/bend);
    double sweep=1.456+2.741*(1.-bend);
    bare.B(start+n*5.011+u*6.78,capitulum-u*3.141,capitulum)
        .B(capitulum+u*sweep,ulna-v*sweep,ulna)
        .B(ulna+v*5.617,d+j*2.887-v*4.967,d+j*2.436)
        .Q(d+v*1.436+j*.032,d-j*2.247)
        .B(d-j*3.129-v*6.828,hollow+v*5.213,hollow+v*1.699)
        .Q(hollow,hollow-u*1.028)
        .B(hollow-u*3.301,start-n*5.556+u*5.776,start-n*4.827);
    paint(bare,k.body,k.ink,width(.311));
    {
       Clip flex(bare);
       paint(Stroke(start+n*1.425).B(start+n*2.438+u*6.194,b+radius*1.139-u*1.651,b+radius*1.19)
            .B(b+j*1.229+v*4.78,d+j*1.397-v*7.13,d+j*1.536)
            .L(d+j*5.287).L(b+v*1.373+j*6.761).L(b+radius*6.43).L(start+n*6.226),k.umber);
       vein(start-n*3.767,mix(start,hollow,.498)-n*1.592,hollow-u*1.282+n*1.513,hollow+radius*1.664,k.cream,.758);
       vein(hollow+v*1.465+j*.328,b+v*10.313-j*3.48,d-v*4.224-j*1.704,d-j*1.592,k.cream,.682);
       vein(hollow-u*.902,hollow+radius*1.134,b+v*.203-j*.963,b+v*3.716-j*1.927,k.umber,.281);
       thread(hollow+radius*1.391,hollow+radius*2.71-v*.431,hollow+radius*3.344-u*.938,k.umber,.129,.021);
       wash(b+radius*2.134,2.283,2.584,k.rose,.177,.035);
       thread(back-u*2.231,back-radius*1.623,back+v*2.226,k.shadow,.217,.051);
       blade(mix(b,d,.24),mix(b,d,.469)-j*1.034,d-v*1.176,.573,tint(k.body,k.umber,.537));
       for(int z=0;z<13;z++){
          P a1=mix(b,d,rnd(677,z)*.74+.067)-j*(rnd(z,71)*3.06-2.013);
          thread(a1,a1+v*.407-j*.098,a1+v*.845,tint(k.shadow,k.body,.391),.079,.014);
       }
       if(!p.red)wash(mix(b,d,.35),2.378,3.821,k.rose,.37,.217);
    }
    {
       Place shirt(a,u,n);
       double x=len*.634;
       Stroke cotton({x,-5.471});
       cotton.B({15.191,-6.127},{10.862,-5.626},{4.433,-6.031})
             .B({-2.376,-7.91},{-8.997,-4.347},{-7.11,2.774})
             .Q({-5.824,8.574},{2.929,7.452})
             .Q({12.874,7.344},{x,6.473});
       paint(cotton,m.shirt,m.rim,width(.355));
       {
          Clip silk(cotton);
          paint(Stroke({-7.432,-1.171}).Q({-4.064,5.123},{2.273,4.971})
                .Q({8.589,6.194},{x+1.274,3.918}).L({x+.417,9.521}).L({-8.258,8.964}),m.shade);
          for(int i=0;i<4;i++){
              double s=i*3.731;
              vein({2.818+s,-6.021},{6.09+s,-4.22},{3.27+s,-.484},{4.917+s,4.382},m.shade,.741);
              thread({1.21+s,-6.142},{5.422+s,-4.138},{3.817+s,.611},m.rim,.188,.026);
          }
          blade({-5.947,-.918},{-4.936,-5.989},{1.676,-5.854},.984,m.light);
       }
       Stroke hem({x-3.217,-5.996});
       hem.Q({x-1.09,-.33},{x-3.012,6.817}).L({x+.631,6.217})
          .Q({x+2.693,.257},{x+.066,-5.717});
       paint(hem,m.main,m.trim,width(.275,.488));
       thread({x-2.042,-5.133},{x-.083,-.664},{x-1.712,6.209},m.light,.421,.198);
       thread({x-.692,-4.971},{x+.458,-1.837},{x-.49,5.903},m.mid,.663,.19);
    }
    // Very short contact shadow on the fabric. At more than 2 cm of
    // separation this shadow belongs entirely to the animal painter.
    {
       Place tap(p.driverPalm,1.,arm.tilt);
       Opacity shadow(.551*step(.192,0.,p.pat+p.releasePalm));
       ellipse({1.66,.711},8.132,1.147,0x371e18);
    }
    // Juncture between the resting forearm, the brass bangle and the pat.
    line(d-v*1.914,d+vec(arm.tilt)*1.855,k.ink,4.247);
    line(d-v*2.317,d+vec(arm.tilt)*1.689,k.body,3.877);
    {
       Place palm(d,.936,arm.tilt);hand(arm.digits,k,p.t,false,p.red);
    }
    {
       Place wrist(d,v,j);
       for(double x:{-4.112,-3.294}){
          Stroke band({x,-2.828});
          band.Q({x+.799,-.177},{x,2.93});
          rim(band,trace,old,leaf,.631);
       }
    }
}
inline void guide(const Act& p,const giants::Pose& g) {
    if(!bounds(-57.,-117.,106.,109.))return;
    Indigo m(p.red);
    Skin skin=skinFor(p.red,true);
    {
       Opacity q(.29);ellipse({.569,4.31},17.03,6.27,0x2e1817);
    }
    {
       Place head(p.driverHead,1.,p.driverPitch);
       tails(p,m);
    }
    neckline(p,true);
    {
       auto u=vec(p.slaveLean);
       Place posture({},u,u.perp()*(1.-p.heave*.57/55.));
       helpBody(p,m);
       // An inexpensive two-strand black thread tied at the neck.
       ribbon({-4.167,-60.912},{3.397,-44.27},{9.142,-44.446},{8.847,-60.557},carbon,.343);
       ribbon({-4.429,-60.821},{3.711,-45.856},{9.081,-46.307},{8.712,-60.554},m.rim,.279);
       P q={5.253+.514*p.string,-48.881};
       line(q-P{.12,.242},q+P{.08,1.432},trace,.397);
       seed(q+P{.082,1.248},.673,trace,old);
    }
    helpLeg(p,m,skin);
    {
       Place head(p.driverHead,1.,p.driverPitch);helperFace(p,m);
    }
    helpArm(p,g,m,skin);
}
}
