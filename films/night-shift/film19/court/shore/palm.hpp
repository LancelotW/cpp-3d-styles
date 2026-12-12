#pragma once
#include "grove.hpp"
namespace shore::woods {
using namespace ford;
// Date palms. The last year's leaves have been cut and left their scales
// on the trunk. Each new leaf is a dark rib carrying two arrays of pinnae.
constexpr Grove date{0x282826,0x966238,0x17352d,0x214c35,0x376d41,0x93a94d,0xebce63,0xf59426};
constexpr Grove palmGreen{0x24262a,0x794931,0x103531,0x154a38,0x286344,0x729943,0xcdd554,0xee8525};
constexpr Grove palmyra{0x1d2926,0x7c5531,0x1f4338,0x32573c,0x4d7742,0x9cac43,0xf3d559,0xe97f23};
inline void palmWood(P base,P c1,P c2,P head,double width,int seed,const Grove&g){
    double px=screen(width);
    Stroke trunk(base);trunk.B(c1,c2,head,26);
    if(px<1.3){pen(trunk,g.bark,width);return;}
    double scale=(head-base).len();
    auto p=[&](double t,double side){
       P q=bez(base,c1,c2,head,t),n=bezder(base,c1,c2,head,t).unit().perp();
       double w=width*(.47-.131*t+.372*exp(-14.8*t)+.183*step(.69,.946,t));
       double land=.92+.096*cos(11.*t+seed)+.03*sin(37.*t+.32*seed);
       return q+n*(side*w*land);
    };
    auto band=[&](double l,double r,C c){
       Stroke h;
       for(int i=0;i<=48;i++)h.L(p(i/48.,l));
       for(int i=48;i>=0;i--)h.L(p(i/48.,r));
       paint(h,c);
    };
    band(-1.11,1.05,g.line);
    band(-.91,.88,g.bark);
    band(-.83,-.251,tint(g.bark,g.light,.364));
    band(.33,.81,tint(g.bark,g.line,.492));
    if(px<2.1)return;
    Dice D(seed);
    int n=int(1.71*scale/width);
    for(int j=0;j<n;j++){
       double v=(j+.183*sin(seed+j*.891))/double(n);
       double b=.541/n;
       if(v+b>.991)continue;
       P a=p(v+.26*b*cos(j*1.71),-.937),q=p(v+.83*b,-.13),r=p(v+.31*b*sin(j*.78),.911);
       Stroke ridge(a);ridge.Q(q,r,6);
       // Keep the same old leaf bases when the camera rises past the grain.
       double dx=D.f(-.281,.268);
       if(px>11.){
          for(int side:{-1,1}){
             P f=p(v-.341*b,dx+.347*side),t=p(v+b*1.81,dx+side*.49);
             P c=p(v+.476*b,dx+side*.171);
             blade(f,c,t,width*.081,tint(g.line,g.bark,.511));
             blade(f,p(v+.269*b,dx+side*.531),t,width*.049,tint(g.light,g.bark,.681));
          }
       }
       {Opacity crack(.63);taper(ridge,g.line,.047*width,.137*width);}
       taper(offset(ridge,{.014*width,-.061*width}),tint(g.bark,g.light,.591),.091*width,.011*width);
       if(v>.546){
          double strength=step(.54,.88,v)*D.f(.42,1.51);
          int side=(j%2)*2-1;
          P root=p(v,.911*side),edge=p(v+.041,side*(.927+strength));
          blade(root,p(v+.031,.99*side),edge,.178*width,g.bark,g.line,.027*width);
       }
    }
    if(px>4)for(int i=0;i<7;i++){
        P q=base+P{D.f(-1.491,1.197),D.f(-.14,.169)}*width;
        P a=p(D.f(.081,.23),D.f(-.77,.619));
        P f=base+P{D.f(-.41,.483),D.f(-.29,.03)}*width;
        blade(q,f,a,width*.277,g.bark,g.line,width*.047);
        taper(Stroke(q).Q(f,a,5),tint(g.bark,g.light,.37),width*.083,width*.013);
    }
}
struct Frond {
    P a,b,c,d;
    double width,light;
    int seed;
    const Grove&g;
    P stem(double t)const{return bez(a,b,c,d,t);}
    void draw()const{
       P mid=stem(.44);
       double span=(b-a).len()+(d-b).len();
       if(!visible(mid,span*1.071))return;
       double s=screen(span);
       if(s<1.21)return;
       C deep=tint(g.deep,g.shade,.171+.417*light);
       C skin=col3(g.shade,g.green,g.sun,light,.58);
       C high=tint(skin,g.light,.147+.49*light);
       Stroke vein(a);vein.B(b,c,d,14);
       auto edge=[&](double u,double side){
           P p=stem(u);
           P tangent=bezder(a,b,c,d,u).unit();
           P n=tangent.perp();
           double f=pow(max(0.,4.*u*(1.-u)),.623)*width;
           return p+n*(f*side);
       };
       if(s<6.){
          taper(vein,skin,width*1.61,.013*width);
          return;
       }
       Stroke body;
       for(int k=0;k<17;k++)body.L(edge(k/17.,-.547));
       for(int k=17;k>=0;k--)body.L(edge(k/17.,.497));
       paint(body,deep);
       double wind=breath(timeL*1.13,seed*1.69);
       int n=19;
       for(int side:{-1,1})for(int i=0;i<n;i++){
          int id=seed*103+i*43+side;
          double u=.083+.847*(i+.43*(1.+side))/n;
          double f=sin(pi*u);
          P p=stem(u);
          P tangent=bezder(a,b,c,d,u).unit(),normal=tangent.perp();
          double direction=side*(.791+.296*rnd(id,4));
          double extent=width*(.171+1.096*pow(f,.531));
          P lateral=normal*(direction*extent),along=tangent*(extent*(.584+.686*u));
          P sag=P{(.168+.092*cos(u*7.01+seed))*wind,.271+.214*u}*extent;
          P tip=p+along+lateral+sag;
          P bend=p+along*.324+lateral*.777+sag*.063;
          double leaf=extent*(.196+.087*rnd(id,313));
          C color=tint(deep,skin,.497+.51*rnd(id,26));
          if(lateral.y<0.)color=tint(color,high,.132+.374*rnd(id,31));
          if(i%7==2)color=tint(color,g.sun,.251);
          if(s<18.){
             blade(p,bend,tip,leaf*1.48,color);
          }else {
             blade(p,bend,tip,leaf,color,s>51.?tint(g.deep,color,.59):0,leaf*.054);
             if(i%2==0||s>31.)taper(Stroke(p).Q(bend,tip,5),tint(high,color,.347),leaf*.159,leaf*.031);
             if(s>99.&&i%3!=1)blade(p,bend-lateral*.019,tip,leaf*.223,tint(high,color,.36));
          }
       }
       taper(vein,g.deep,width*.217,width*.027);
       taper(offset(vein,{0.,-width*.037}),tint(g.sun,g.light,.327),width*.081,width*.013);
       if(s>44.)taper(vein,skin,width*.021,width*.009);
    }
};
inline void dates(P at,double size,int seed,const Grove&g){
    if(screen(size)<2.11)return;
    Place mark(at,size);
    double w=breath(timeL,seed*.79)*.083;
    Stroke stalk({0.,0.});
    P p={w,.43};
    stalk.Q({.173,.287},p,9);
    taper(stalk,g.bark,.041,.019);
    for(int k=0;k<5;k++){
       int id=seed+47*k;
       double x=.073*(k-2)+w;
       P tip={x,.763+.19*rnd(id,7)};
       P bend={x+.107*sin(id),.641};
       line(p,tip,g.bark,.08);
       for(int j=0;j<4;j++){
           P a=quad(p,bend,tip,.316+.214*j);
           C c=tint(0x9c411a,g.bloom,.08+.853*rnd(id,j));
           ellipse(a,.044,.081,c,g.line,.009,.261*cos(id*1.27+j));
           if(screen(1.)>18)disk(a-P{.013,.036},.018,g.light);
       }
    }
}
inline void dateTree(P p,double height,int seed,const Grove&g,double lean=.0,double breadth=1.){
    if(!bounds(p.x-height*(.751*breadth+.36),p.y-1.59*height,p.x+height*(.718*breadth+.36),p.y+.17*height))return;
    Place plot(p,height);
    double size=screen(1.);
    double sway=breath(timeL,seed*.78);
    P head={lean+.016*sway,-.827};
    P c1={-.021+.319*lean,-.246},c2={lean*1.13+.016*sway,-.431};
    {Opacity shadow(.323);
       blade({-.09,.007},{.301,.029},{.659,.036},.077,g.deep);
       ellipse({.041,.0},.097,.018,g.line);
    }
    palmWood({},c1,c2,head,.067,seed,g);
    for(int j=-2;j<=2;j++){
        double x=j*.107+.024*sin(seed*.71+j*3.71);
        P tip=head+P{x,.236+.101*rnd(seed,j)+.033*sway};
        P b=head+P{x*.731,-.037},c=tip+P{x*.717,-.134};
        auto old=g;
        old.green=tint(g.bark,g.green,.41);old.shade=tint(g.bark,g.deep,.51);
        old.sun=tint(g.bark,g.sun,.239);
        Frond{head,b,c,tip,.061,.313,seed+132+j,old}.draw();
    }
    for(int i=0;i<17;i++){
        int id=seed+37*i;
        int side=i%2?1:-1;
        Dice D(4199+id);
        double j=(i/2)/8.;
        double roll=breath(timeL*.923,seed*.541+i*.891);
        double reach=(.49-.21*sq(j-.45)*3.)*D.f(.61,1.221)*breadth;
        double slant=D.f(-.076,.076)+roll*.028;
        double vertical=.393-.692*j-.131*sin(pi*j)+slant;
        double angle=mix(.33,-1.47,j)+.073*cos(id*.139)+.036*roll;
        if(i>=13)reach*=.61;
        if(i==16)reach*=.15;
        P tip=head+P{side*reach+.038*roll,vertical};
        P b=head+P{side*cos(angle),sin(angle)}*D.f(.114,.217);
        P c=tip+P{-.183*side*reach+.011*roll,-.178+.106*j-D.f(.022,.127)};
        double light=D.f(.09,.637)+.23*j-.08*side;
        if(i<4)light*=.46;
        Frond{head,b,c,tip,D.f(.039,.071)*breadth,light,id,g}.draw();
        if(i==9){
           C boot=tint(g.line,g.bark,.311);
           ellipse(head+P{0.,.019},.042,.047,boot,g.line,.004);
           for(int k=-3;k<=3;k++){
              P start=head+P{.009*k,.057-.003*abs(k)};
              P end=head+P{.029*k,-.041+.012*abs(k)};
              blade(start,head+P{.011*k,-.033},end,.021,tint(boot,g.green,.2+.059*k),g.line,.001);
           }
        }
    }
    if(size>22.){
       dates(head+P{-.041,.073},.126,seed+41,g);
       dates(head+P{.052,.041},.153,seed+101,g);
    }
    // Two leaves stand out from the canopy, catching the sun on the rib.
    for(int j:{-1,1}){
       double x=(.268+.091*rnd(seed,j))*j*breadth;
       P tip=head+P{x+.013*sway,.169+.071*sin(seed*.661+j)+sway*.017};
       Frond{head,head+P{x*.4,-.118},tip+P{.047*j,-.193},tip,.059*breadth,.411-.17*j,seed+81+j,g}.draw();
    }
}
inline void fan(P base,P tip,double width,double angle,int id,const Grove&g,double light){
    if(!visible(tip,width*1.49))return;
    double s=screen(width);
    C tone=tint(g.shade,g.green,.37+.611*light);
    C high=tint(tone,g.sun,.321+.41*light);
    P mid=mix(base,tip,.52)+P{0.,-.111*width};
    taper(Stroke(base).Q(mid,tip),g.deep,width*.079,width*.023);
    taper(Stroke(base-P{0.,width*.019}).Q(mid,tip),g.sun,width*.019,width*.004);
    Place palm(tip,width,angle);
    double t=breath(timeL,id*1.39);
    auto rim=[&](double f,double q){
       double a=-1.139+2.267*f+.026*t*f*f;
       double width=1.-.31*sq(f*2.-1.)+.102*cos(f*3.21+id);
       return P{sin(a)+.106*sin(id)*cos(a),-cos(a)*(.873+.151*sin(id))}*(width*q);
    };
    Stroke edge({0.,.13});
    for(int j=0;j<=15;j++)edge.L(rim(j/15.,.739+.107*rnd(id,j)));
    paint(edge,tone);
    if(s<3.)return;
    for(int j=0;j<17;j++){
       double a=j/17.,b=(j+1.)/17.,m=(a+b)*.5;
       double k=.668+.403*rnd(id,j,9)+.057*t*cos(9.*m+id);
       P p=rim(m,k),l=rim(a,k*.81),r=rim(b,k*.629);
       C c=(j%2==1?tint(g.green,high,.23+.53*rnd(j,id)):tint(g.deep,high,.27+.37*rnd(j,id)));
       paint({{0.,0.},l,p,r},c);
       if(s>6.14)taper(Stroke({0.,.043}).L(p),j%2?high:g.deep,.014,.004);
       if(s>19&&j%3==0){
           P split=rim(m-.016,k*.928);
           line(split,rim(m,k*.66),g.deep,.007);
       }
    }
    blade({0.,.079},{-.033,-.046},{.017,-.213},.106,g.bark,g.deep,.014);
}
inline void fanTree(P p,double height,int seed,const Grove&g,double lean=.0,double breadth=1.){
    if(!bounds(p.x-height*(.71*breadth+.39),p.y-height*1.547,p.x+height*(.71*breadth+.39),p.y+height*.19))return;
    Place plot(p,height);
    double sway=breath(timeL,seed*.78);
    P head={lean+.013*sway,-.807};
    {Opacity o(.261);blade({-.036,0.},{.281,.031},{.697,.073},.146,g.deep);}
    palmWood({},{lean*.11,-.246},{lean*1.11,-.576},head,.071,seed,g);
    for(int j=0;j<4;j++){
       int id=seed+348*j;
       double x=(j-1.41)*.09+.029*sin(j*3.3+seed);
       auto old=g;
       old.shade=tint(g.bark,g.green,.431);old.green=tint(g.bark,g.sun,.113);
       old.sun=tint(g.bark,g.light,.247);
       fan(head,head+P{x,.106+.081*rnd(id)},.171,pi-3.514*x,id,old,.24);
    }
    for(int j=0;j<26;j++){
       int id=seed+j*137;
       double depth=(j%5)*.25;
       double a=j*2.3999632+.097*seed;
       double wind=breath(timeL,id*.86);
       double w=(.197+.181*rnd(id))*breadth;
       double pitch=sin(a);
       P tip=head+P{w*cos(a),w*(pitch*.798-.213)}*(1.-.749*depth);
       tip.x+=wind*.019;
       double tilt=atan2(tip.x-head.x,head.y-tip.y)*.916+.184*wind+.147*cos(j+seed);
       fan(head,tip,w*(.614+.297*rnd(id,417)),tilt,id,g,.37+.41*rnd(id,726)-.13*pitch);
    }
    for(int k=0;k<3;k++)dates(head+P{.034*(k-1),.087+.034*sin(k)},.131+.037*rnd(k,seed),seed+43*k,g);
}
}
