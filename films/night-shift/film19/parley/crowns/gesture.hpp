#pragma once
#include "silks.hpp"
namespace crowns::atelier {
using Chain=std::array<P,4>;
// Numerical skin around the gently curved bones of a digit. The outline
// narrows independently from the centre-line and turns around the last
// phalanx. In a moving hand the crease does not move with the nail.
inline void digit(const Chain& a,const Skin& k,double size,int which,double force,bool ring=false,double tucked=0.){
   P ab=(a[1]-a[0]).unit(),bc=(a[2]-a[1]).unit(),cd=(a[3]-a[2]).unit();
   double closure=step(.93,-.19,cd.x);
   P tangent[4]={ab,(ab+bc).unit(),(bc+cd).unit(),cd};
   P r[4]={tangent[0].perp()*size,tangent[1].perp()*(size*.926),
           tangent[2].perp()*(size*(.834+.082*tucked)),cd.perp()*(size*(.772+.141*tucked))};
   auto edge=[&](Stroke& shape,int side){
       int i=side<0?0:3;
       P a0=a[i]+r[i]*side;
       shape.L(a0);
       for(int j=0;j<3;j++){
           int n=i-side;
           double length=(a[i]-a[n]).len();
           double h=length*(j==1?.315:.361);
           P b=a[n]+r[n]*side;
           P d=r[i].unit()*(j==2?.048:.076)*size*side;
           shape.B(a0-tangent[i]*h*side-d,b+tangent[n]*h*side-d*.5,b,4);
           i=n;a0=b;
       }
   };
   Stroke outline;edge(outline,-1);
   outline.A(a[3],r[3],cd*(size*(.762-.107*tucked)),pi,0,8);
   edge(outline,1);
   outline.A(a[0],r[0],-ab*size,0,pi,6);
   C skin=tint(k.body,k.umber,(which>0?.034:0.)*which);
   paint(outline,skin,k.ink,width(.133,.556));
   if(screen(size)<1.973)return;
   {
      Clip finger(outline);
      paint(Stroke(a[0]+r[0]*.6).Q(a[1]+r[1]*.57,a[2]+r[2]*.57)
           .Q(a[3]+r[3]*.65,a[3]+cd*(size*.72))
           .L(a[3]+r[3]*2.).L(a[2]+r[2]*2.).L(a[1]+r[1]*2.).L(a[0]+r[0]*2.),
           tint(k.umber,skin,.295));
      if(faceScale())wash(a[3],size*1.18,size*.98,k.lip,.127+.14*force);
      for(int j=1;j<=2;j++){
          Opacity crease(j==1?1.:1.-tucked);
          P q=a[j],d=tangent[j],n=r[j];
          thread(q+n*.71-d*.193,q+n*.118-d*.227,q-n*.139,k.umber,.086,.032);
          if(screen(size)>6.63)thread(q+n*.637+d*.119,q+n*.296,q-n*.071+d*.059,k.umber,.073,.013);
          blade(q-n*.627-d*.184,q-n*.598,q-n*.449+d*.527,.122,k.cream);
      }
      if(tucked>.001){
          Opacity pinch(tucked);
          P q=a[1],v=r[1];
          blade(q-v*.743,q-v*.392+ab*.39,q+v*.163+ab*.348,.175,k.cream);
          hair(q-v*.165-ab*.062,q+v*.087+ab*.101,q+v*.348+ab*.096,q+v*.587-ab*.014,k.umber,.093,.034);
      }
      thread(a[0]-r[0]*.569,mix(a[0],a[1],.466)-r[0]*.74,a[1]-r[1]*.686,k.cream,.126,.028);
      P n=cd.perp();
      Opacity nailTip((1.-.86*closure)*(1.-step(.065,.597,tucked)));
      Place tip(a[3],cd*size,n*size);
      Stroke u({-.993,-.423});
      u.Q({-.723,-.629},{.207,-.544}).Q({.554,-.297},{.299,.043})
       .Q({-.245,.309},{-.945,.069}).Q({-1.224,-.11},{-.993,-.423});
      paint(u,tint(k.cream,k.rose,.267),k.umber,.071);
      vein({-.712,-.391},{-.421,-.487},{.111,-.53},{.23,-.321},satin,.109,.028);
      thread({.145,-.464},{.416,-.151},{.241,.045},nail,.106,.029);
   }
   if(ring){
       P mid=mix(a[0],a[1],.549);
       Place band(mid,ab,ab.perp());
       paint(Stroke({-.41,-size-.021}).Q({-.624,0},{-.333,size+.021}).L({.354,size+.037})
             .Q({.244,.024},{.389,-size-.028}),gold,trace,.091);
       line({-.212,-size*.79},{-.297,size*.602},glint,.119);
       gem({-.062,(-.455+.343*tucked)*size},.499,greenGem,greenFlare,.0,.882);
   }
}
inline Chain finger(const Fingers& f,int j,double time){
    if(!j)return f.index();
    double o=j/3.;
    double lie=f.point,fist=f.curl;
    // As the order falls apart, the outer fingers follow late. First
    // the middle finger, then the emerald, and finally the little finger.
    if(f.suspense>0.){
        double v=time-.084*o-.051*o*o;
        double claim=phrase(v,60.658,60.945,61.157,61.414);
        double test=phrase(v,61.226,61.449,61.515,61.759);
        double loose=phrase(v,61.488,61.641,61.784,62.103);
        lie=mix(lie,.33+.507*claim-.229*test-.253*loose,f.suspense);
        fist=mix(fist,.144+.18*test+.429*loose+.311*lobe(v,61.812,62.011,62.319),f.suspense);
    }
    double type=j==1?.981:j==2?.912:.761;
    double tension=f.tension;
    double fold=(.976+.174*lie)*max(fist,.81*lie)+.092*o+.038*sin(time*4.11-3.6*o)*f.spread;
    double tuck=step(.15,.88,lie),fan=sat(f.flat);
    double foreshorten=1.-.143*fist-.437*tuck;
    double spread=f.spread*(.154+.411*o);
    double s=.069+.124*o+.531*fold+.381*lie+spread-.076*tension+.092*tuck;
    double x=.133+1.39*fold+.712*lie+.103*o+.4*spread+.309*tuck;
    double y=.084+2.029*fold+1.041*lie+.192*o+.772*spread+.35*tuck;
    s=mix(s,-.021+.13*o+.09*f.spread,fan);
    x=mix(x,.012+.271*o+.09*f.spread,fan);
    y=mix(y,.174+.48*o+.21*f.spread,fan);
    if(f.salute>0.){
        // A conducting cut with the outer fingers trailing by diminishing
        // amounts. Unlike the pointing sign, the hand is fully extended.
        double turn=f.thrust,bind=1.-turn;
        double pollex=.093*o+.043*o*o;
        double v=f.tremble;
        s=mix(s,pollex+.081*bind+.015+v*o,f.salute);
        x=mix(x,.037+pollex+.109*o+.133*bind+.26*o*v,f.salute);
        y=mix(y,.097+.267*o+.112*o*o+.263*bind+.28*o*v,f.salute);
        foreshorten=mix(foreshorten,.995-.091*o*o,f.salute);
    }
    s+=f.tremble*o*.231;
    x+=f.tremble*o*.337;
    P a={7.74-1.547*o*o+.193*lie,-1.391+o*4.23-.203*spread};
    double place=step(.073*o,.995-.147*o,f.fist);
    a.y-=place*(.23*o+.097*o*o);
    // The folded hand is seen across the backs of the knuckles.
    s=mix(s,.027+.079*o,place);
    s-=.159*f.fist*(1.-f.fist)*o;
    x=mix(x,1.713+.146*o,place);
    y=mix(y,3.278+.262*o,place);
    foreshorten=mix(foreshorten,.512+.076*o,place);
    P b=a+vec(s)*(type*4.149*foreshorten);
    P c=b+vec(x)*(type*2.786*foreshorten);
    P d=c+vec(y)*(type*2.226*foreshorten);
    return f.fold({a,b,c,d},j);
}
inline void hand(const Fingers& f,const Skin& k,double t,bool noble,bool redLord){
    if(!visible({7.57,1.52},13.4))return;
    double clench=f.curl,tension=f.tension;
    double lift=f.point;
    P root=noble?P{1.552,-2.148}:P{-.831,-2.161};
    Stroke hand(root);
    hand.Q({noble?2.714:1.557,-2.512},{4.496,-2.813-.141*tension})
        .B({6.583,-3.121},{7.839,-2.637},{8.211,-1.477})
        .Q({9.276,1.171},{7.435,3.084})
        .Q({6.038,4.043},{4.676,3.901})
        .B({noble?3.028:2.113,3.916},{noble?2.766:1.159,2.518},noble?P{1.557,2.262}:P{-.888,2.159});
    if(!noble)hand.Q({-1.249,0.033},root);
    paint(hand,k.body);pen(hand,k.ink,width(.198,.713));
    P release={1.822,-2.029};
    P thumbB={3.291+.82*lift,-3.054-.462*clench+.717*f.flat};
    P thumbC={5.747+1.023*lift,-3.166-.563*clench-.328*f.spread+.856*f.flat};
    P thumbD={7.672+.432*lift,-2.347-.298*clench+.592*f.flat};
    if(noble){
        thumbB+=P{-.359,-.24}*f.splay;
        thumbC+=P{-.733,-.68}*f.splay;
        thumbD+=P{-.614,-.77}*f.splay;
    }
    if(f.fist>0){
        thumbB=mix(thumbB,{3.879,-3.349},f.fist);
        thumbC=mix(thumbC,{6.578,-3.313},f.fist);
        thumbD=mix(thumbD,{8.667,-2.349},f.fist);
    }
    if(!noble){
        thumbB={3.716,-3.287};thumbC={6.271,-3.599};thumbD={7.923,-3.02};
    }
    digit({release,thumbB,thumbC,thumbD},k,1.028,0,tension);
    for(int i=3;i>=0;--i){
        Chain a=finger(f,i,t);
        bool ring=noble&&((i==2&&redLord)||(i==1&&!redLord));
        double tucked=f.compress(i);
        digit(a,k,i==3?.673:i==2?.809:i==1?.915:.918,i,tension,ring,tucked);
    }
    // Cover the root knuckles to weave the fingers back into the palm.
    Stroke back({noble?1.463:-.69,-1.977});
    back.Q({2.786,-2.265},{5.487,-2.711})
        .Q({6.631,-2.199},{7.627,-1.722})
        .Q({7.019,.897},{6.191,2.494})
        .Q({5.799,3.308},{4.387,3.285})
        .Q({noble?2.621:1.123,2.026},{noble?1.441:-.69,1.841});
    paint(back,k.body);
    if(!hairline())return;
    {
        Clip inside(hand);
        blade({noble?1.713:.19,2.241},{3.643,3.754},{6.383,3.298},.578,tint(k.umber,k.body,.269));
    }
    for(int j=0;j<4;j++){
       P a=finger(f,j,t)[0];
       double m=sin(1.42*j);
       P o={.924+.481*m,-1.484+.773*j};
       vein(o,mix(o,a,.472)+P{.267,.11},a-P{1.421,.443},a-P{.304,.234},
            tint(k.cream,k.body,.579-.132*tension),.151,.036);
       thread(a-P{.871,-.373},a-P{.011,-.317},a+P{.397,-.137},k.umber,.093,.024);
       wash(a+P{.121,-.087},.638,.639,k.lip,.107+.13*tension);
       thread(a+P{-.433,-.383},a-P{-.149,.488},a+P{.437,-.198},k.cream,.129,.027);
    }
    thread({1.869,-2.008},{4.336,-2.479},{6.298,-2.194},k.cream,.194,.031);
    thread({1.454,1.956},{2.284,2.25},{2.714,2.79},k.umber,.087,.022);
    if(noble)disk({4.741,-.911},.107,tint(k.shadow,k.umber,.322));
}
inline void armlet(double x,double radius,const Act& p,double height=4.15,bool gems=true){
    double d=height*.5;
    C trim=p.red?0x871d26:0x186975;
    Stroke band({x-d,-radius});
    band.Q({x-d+1.258,0},{x-d,radius}).L({x+d-.16,radius+.018})
        .Q({x+d+1.377,0},{x+d,-radius});
    paint(band,trim,trace,width(.164,.572));
    for(int side:{-1,1}){
        double t=x+d*side*.844;
        Stroke seam({t,-radius});seam.Q({t+1.121,0},{t,radius});
        rim(seam,trace,leaf,glint,.51);
    }
    int n=int(radius*.849);
    for(int i=-n;i<=n;i++){
       double v=i/double(n+1);
       P q={x+.577-.401*sq(v),v*radius};
       if(gems&&i%2==0)gem(q,.533,p.red?greenGem:ruby,p.red?greenFlare:redGlint);
       else seed(q,.497,trace,gems?pearlHi:leaf);
    }
}
inline void upperSleeve(const Act& p,const Cloth& m,P from,P joint,bool far=false){
    P ab=(joint-from).unit();double length=(joint-from).len();
    if(!visible(mix(from,joint,.5),length*.5+11.))return;
    Place pose(from,ab,ab.perp());
    double q=p.red?1.:1.144;
    Place fullness({0,0},{1.,0},{0,q});
    double x=length;
    Stroke upper({x+.249,-4.319});
    upper.B({x-8.11,-5.466},{13.35,-6.074},{6.053,-6.491})
         .B({-1.694,-8.569},{-6.906,-6.221},{-7.581,-1.796})
         .B({-9.136,3.366},{-5.367,7.471},{2.606,7.486})
         .Q({x*.56,6.552},{x-.713,4.773}).Q({x+4.318,4.16},{x+4.138,.173})
         .Q({x+3.79,-4.549},{x+.249,-4.319});
    paint(upper,m.ground,m.edge,width(.394));
    {
       Clip mask(upper);
       paint(Stroke({-7.513,.846}).Q({-6.637,6.726},{1.447,5.416})
           .B({7.278,4.678},{11.307,6.049},{17.219,3.651})
           .Q({21.548,4.309},{x+3.792,2.857}).L({x+4.263,9.125}).L({-8.328,9.31}),m.shadow);
       blade({.041,-5.516},{8.318,-6.149},{17.384,-4.879},1.062,m.high);
       sprigs(upper,p,-4.972,-4.461,x+2.4,5.848,4.343,4.272,true);
       vein({-6.664,-3.327},{-5.036,-6.363},{1.603,-7.633},{5.18,-5.231},m.high,1.266);
       hair({-.212,-6.048},{5.922,-5.196},{7.319,-1.824},{8.63,-1.037},m.tuck,.239,.038);
       vein({.456,6.144},{4.864,4.834},{6.293,1.781},{9.147,.847},m.fold,1.206);
       vein({1.947,5.733},{6.009,4.256},{5.796,1.827},{9.019,-.794},m.tuck,.164);
       if(p.wet>.001){
           C soaked=p.red?0x836351:0x060e26;
           inkblot(p,{-5.827,-2.367},{9.248,-2.648},3.382,soaked,16);
           inkblot(p,{2.721,-.429},{14.971,.348},1.171,soaked,27);
           inkblot(p,{-4.817,4.917},{13.471,3.278},1.544,soaked,18);
           inkblot(p,{10.927,-4.07},{x+.33,-2.833},2.024,soaked,36,.734);
           inkblot(p,{15.041,.57},{x+1.014,.111},1.453,soaked,31,.829);
       }
       for(int j=0;j<4;j++){
          double a=x-1.647-j*1.782;
          double w=j%2?-1.:1.;
          vein({a+1.192,-5.191*w},{a,-3.864*w},{a-1.217,-1.626*w},{a+2.062,2.221*w},m.shadow,.682,.011);
          hair({a+.426,-5.143*w},{a,-2.011*w},{a-.881,1.384*w},{a+1.627,1.534*w},m.tuck,.197,.041);
       }
    }
    if(!far){
       armlet(12.028,6.267,p,p.red?3.716:4.189);
       jewelledBuckle({12.838,.118},1.746,p.red,.171);
       for(int j=0;j<2;j++)thread({13.5+j*.426,1.212},{13.79+j*.816,3.883},{12.17+j*.826,5.914},trace,.186,.039);
    }
}
inline void foreSleeve(const Act& p,const Cloth& m,P from,P a,P b,bool far=false){
    P u=(b-a).unit();double x=(b-a).len();
    if(!visible(mix(a,b,.5),x*.51+9.))return;
    double elbow=acos(std::clamp(dot((a-from).unit(),u),-1.,1.));
    Place pose(a,u,u.perp());
    double r=p.red?1.:1.103;
    Place fuller({0,0},{1.,0},{0,r});
    Stroke arm({-.397,-4.423});
    arm.B({4.857,-6.182},{x*.64,-3.828},{x-1.418,-2.857})
       .Q({x-.732,0},{x-1.309,2.826})
       .B({x*.777,3.329},{8.748,4.928},{.917,4.806})
       .Q({-4.883,4.322},{-4.621,.613}).Q({-4.626,-3.245},{-.397,-4.423});
    paint(arm,m.ground);
    {
      Clip mask(arm);
      paint(Stroke({-4.77,.677}).Q({3.127,4.041},{13.364,2.003})
            .Q({20.262,2.22},{x+2.161,.532}).L({x+1.014,10.33}).L({-5.246,10.103}),m.shadow);
      sprigs(arm,p,-1.73,-3.011,x,4.99,4.23,3.134,true);
      blade({.148,-3.737},{9.963,-4.624},{21.723,-2.691},.819,m.high);
      if(p.wet>.001){
         C soaked=p.red?0x675044:0x050d23;
         inkblot(p,{1.481,-3.676},{1.27,4.827},2.689,soaked,24);
         inkblot(p,{4.875,-5.726},{5.126,4.221},1.164,soaked,22);
         inkblot(p,{10.921,-5.17},{9.793,4.474},2.381,soaked,48);
         inkblot(p,{13.911,-3.84},{13.296,4.113},.806,soaked,96);
         inkblot(p,{x-7.314,-1.883},{x-8.1,3.93},2.134,soaked,30,.9);
      }
      double wrinkle=step(.69,2.17,elbow);
      for(int i=0;i<4;i++){
        double off=1.167*i+.837*wrinkle,mult=(i%2?-.941:1.)*(.783+.232*wrinkle);
        vein({-.772+off,-3.717*mult},{2.937+off,-2.294*mult},{1.741+off,-.118},{6.798+off,2.427*mult},m.fold,.712);
        hair({-.793+off,-3.499*mult},{2.139+off,-2.674*mult},{1.893+off,-.137},{5.226+off,1.871*mult},m.tuck,.24,.032);
      }
    }
    // Leave the sleeve uninterrupted over the bend. Only draw the outer
    // edge as far as the tangent to the upper arm and run the opposing
    // ink line back into the cloth, where the inner crease gathers.
    P a0={-.397,-4.423},a1={4.857,-6.182},a2={x*.64,-3.828},a3={x-1.418,-2.857};
    auto inset=[&](double t){return bez(a0,a1,a2,a3,t);};
    double offset=far?0.:std::clamp((4.331*tan(.5*elbow)-1.023)/(x*.93),0.,.469);
    Stroke upper;
    for(int j=0;j<=16;j++)upper.L(inset(mix(offset,1.,j/16.)));
    pen(upper,m.edge,width(.324));
    P point=inset(offset);
    vein(point+P{.151,.073},point+P{-1.394,.567},point+P{-2.176,1.045},point+P{-2.386,2.187},m.tuck,.22);
    Stroke hem({x-1.309,2.826});
    hem.B({x*.777,3.329},{8.748,4.928},{.917,4.806});
    auto turn=[](double u){
       return u<1.?quad({.917,4.806},{-4.883,4.322},{-4.621,.613},u)
                  :quad({-4.621,.613},{-4.626,-3.245},{-.397,-4.423},u-1.);
    };
    double across=far?1.37:min(1.91,(.326+elbow)/1.627);
    for(int i=1;i<=13;i++)hem.L(turn(across*i/13.));
    pen(hem,m.edge,width(.376));
    thread(turn(across),turn(across+.118),turn(across+.187)+P{.192,.379},m.tuck,.271,.026);
    if(!far){
       armlet(x-6.119,3.879,p,5.336,true);
       for(int j=0;j<2;j++)rim(Stroke({x-11.043+j*1.429,-4.259}).Q({x-10.193+j*1.387,.008},{x-11.423+j*1.438,3.771}),trace,j?gold:leaf,glint,.63);
    }
}
inline void cuff(P last,P end,const Act& p,bool fine=true){
    auto u=(end-last).unit();
    Place close(end,u,u.perp());
    double r=p.red?3.16:3.36;
    const Skin k=skinFor(p.red,!fine);
    paint(Stroke({-4.181,-r*.812}).Q({-.143,-r*.879},{1.247,-2.127}).Q({2.417,.118},{1.788,2.38})
          .Q({-.313,r*.849},{-4.111,r*.839}),k.body,k.ink,width(.213,.5));
    if(fine)armlet(-1.697,r,p,2.362,false);
    else rim(Stroke({-1.152,-r*.826}).Q({-.44,-.338},{-1.069,r*.844}),trace,brass,gold,.551);
}
inline void arm(const Act& p,bool behind){
   Cloth m(p,behind);
   bool r=p.red;
   P from=p.shoulder;
   P elbow=p.elbow;
   P wrist=p.hand;
   Fingers f=p.knuckles;
   if(behind){
      from=p.chest({4.14,-52.92});wrist=p.chest({14.787,-12.241});
      elbow=p.chest({13.695,-33.13});
      f={.437,.448,.01,.092,.074,0.,0.};
   }
   if(!visible((elbow+from+wrist)/3.,61.31))return;
   if(!behind&&p.grip>.026){
      // The gold of the knob is only in shadow directly beneath his hand.
      Stroke knob;
      knob.A({40.,-27.},{5.16,0},{0,5.16},0,tau,29);Clip crop(knob);
      Opacity touch(.58*p.grip);
      ellipse({39.837,-28.60},6.98,4.691,bark);
   }
   upperSleeve(p,m,from,elbow,behind);
   auto k=skinFor(r);P w=(wrist-elbow).unit(),n=w.perp(),u=vec(f.angle),v=u.perp();
   Stroke skin(wrist-w*4.331-n*2.621);
   skin.B(wrist-w*1.712-n*2.521,wrist-v*2.227,wrist+u*1.552-v*2.148)
       .L(wrist+u*1.557+v*2.262)
       .B(wrist+v*2.167,wrist-w*1.277+n*2.463,wrist-w*4.221+n*2.584);
   paint(skin,k.body,k.ink,width(.169,.48));
   foreSleeve(p,m,from,elbow,wrist,behind);
   {
      Place turn(wrist,1.,f.angle);
      hand(f,skinFor(r),p.t,true,r);
   }
   auto dir=(wrist-elbow).unit();Place ring(wrist,dir,dir.perp());
   armlet(-1.791,p.red?3.116:3.368,p,2.31,false);
}
}
