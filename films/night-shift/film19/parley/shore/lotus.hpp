#pragma once
#include "lily.hpp"
#include "grove.hpp"
namespace shore::lotus {
using namespace ford;
// Distant relations of the first blossom. The water here is seen almost
// edge on, so a leaf curling out of the pool casts a long thin shadow.
struct Skin {
   C ink,shade,tone,frost,edge;
   Skin fog(double mist)const{
       C air=0x8faf80;
       return {tint(ink,air,mist),tint(shade,air,mist),tint(tone,air,mist),
           tint(frost,air,mist),tint(edge,air,mist)};
   }
};
constexpr Skin green{0x17372f,0x23553a,0x518039,0x99b24d,0xe3d572};
constexpr Skin warm{0x343825,0x496234,0x7d983e,0xb7bc56,0xf4d86b};
constexpr Skin blue{0x173b3c,0x1c584b,0x418268,0x7ba970,0xc9dc89};
constexpr Skin russet{0x4e3029,0x85452f,0x9b6940,0xd59a56,0xe2c06b};
constexpr Skin deepGreen{0x113433,0x1d543c,0x427440,0x839d3e,0xc3cb5a};
constexpr Skin newGrowth{0x273827,0x395837,0x618336,0xaec055,0xdcdc6b};
inline Skin choice(int seed){
   double u=rnd(seed,118);
   return u<.061?russet:u<.169?warm:u<.366?blue:u<.672?deepGreen:u<.819?newGrowth:green;
}
struct Rose{C line,root,body,rim,white;};
constexpr Rose paleRose{0x773b3f,0xbc5460,0xe28d8b,0xffc2a8,0xffefcf};
constexpr Rose milk{0x915147,0xcc7c5b,0xf9cc99,0xffebc0,0xfff4d7};
constexpr Rose redRose{0x622735,0x9b233d,0xcf4560,0xf58182,0xffb49d};
constexpr Rose flameRose{0x812535,0xc13d35,0xe8634d,0xfb9680,0xffc7a2};
inline void wake(P q,double width,double flat,double seed,double weight=1.){
    if(screen(width)<3.7)return;
    Place pass(q,width);
    double glint=.5+.5*sin(seed+timeL*1.64);
    auto trace=[&](double theta,double rad){
       return P{rad*cos(theta),flat*rad*sin(theta)+.017*cos(theta*5.3+seed+.86*timeL)};
    };
    for(int i=0;i<3;i++){
       double t=seed*17.+i*2.84;
       double turn=.17*sin(timeL*.913+t);
       double r=1.087+.114*i+.051*cos(timeL*1.64+t);
       double a=cos(t)*pi+turn,b=a+1.32+.71*sin(t-1.93);
       Stroke run;for(int j=0;j<=10;j++)run.L(trace(mix(a,b,.1*j),r));
       Opacity ripple(weight*(.259+.26*glint+.134*cos(t+timeL)));
       taper(run,i==0?0x185858:0xc6dab0,i?.014:.026,.002);
    }
}
inline void bowl(P seat,double w,double flat,double turn,double split,double gap,int seed,Skin skin,double wax){
    if(!visible(seat,1.291*w))return;
    Place canoe(seat,w,turn);
    double pixels=screen(1.);
    if(pixels<.51)return;
    double rib=rnd(seed,149)*tau;
    if(pixels<2.83){
        ellipse({0.,.061},1.021,flat+.071,skin.ink);
        ellipse({0.,.0},1.,flat+.036,tint(skin.tone,skin.frost,.42));
        return;
    }
    nymphaea::Pad leaf{seed,flat,split,gap,skin.shade,skin.tone,skin.frost};
    int n=pixels>16.?43:23;
    Stroke outline;
    P heart=leaf.point(.0,.0);
    outline.L(heart);
    for(int i=0;i<=n;i++)outline.L(leaf.point(i/double(n)));
    outline.L(heart);
    {
        Opacity o(.33);
        paint(offset(outline,{.083,.076}),0x1b4641);
    }
    paint(offset(outline,{.017,.033}),skin.ink);
    paint(offset(outline,{.007,.015}),tint(skin.ink,0x993933,.639));
    paint(outline,skin.tone,skin.ink,.019);
    if(pixels<4.593)return;
    if(pixels>8.13){
       P a=outline.p[1];
       for(int i=0;i<n;i++){
          double u=(i+.5)/n;
          double t=split+u*(tau-gap);
          P b=outline.p[i+2];
          double light=sat(.51-.31*sin(t)-.134*cos(t)+.133*sin(7.*t+rib)+.079*sin(13.*t-rib));
          C c=col3(skin.shade,skin.tone,skin.frost,light);
          paint({heart,a,b},c);
          paint({mix(heart,a,.871),a,b,mix(heart,b,.876)},tint(c,skin.edge,.227));
          if(sin(t)<-.35)line(a,b,tint(c,skin.frost,.71),.016);
          a=b;
       }
       pen(outline,skin.ink,.016);
       int spokes=13+int(5*rnd(seed));
       for(int j=0;j<spokes;j++){
          double u=(j+.54)/spokes;
          P c=leaf.point(u,.561),d=leaf.point(u,.947);
          taper(Stroke(heart).Q(c,d,5),tint(skin.tone,skin.edge,.681),.017,.002);
          if(pixels>18.){
             for(int h:{-1,1}){
                P q=leaf.point(u+h*.41/spokes,.869);
                taper(Stroke(c).Q(mix(c,q,.41)+P{.011,-.016},q,4),tint(skin.tone,skin.frost,.78),.011,.002);
             }
          }
       }
       {double r=.061+.023*rnd(seed,15);ellipse(heart,r,r*.61,skin.frost,skin.ink,.0081);}
       if(pixels>19.){
          Dice d(43u*uint32_t(seed)+1769u);
          for(int j=0;j<21;j++){
              double r=d.f(.006,.041);
              P p=leaf.point(d.f(.016,.971),sqrt(d.f(.012,.986)));
              Opacity stain(d.f(.267,.76));
              ellipse(p,r,r*(.09+flat),d.p(.61)?skin.shade:0x93412b);
          }
       }
    }else{
       blade(outline.p[3],heart,leaf.point(.541,.886),.044,skin.frost);
       line(heart,leaf.point(.91,.881),skin.frost,.019);
    }
    line(heart,outline.p[1],skin.edge,.017);
    line(heart,outline.p[n+1],skin.ink,.021);
    if(pixels>12.4){
       seed+=431;
       for(int i=0;i<4;i++){
           P p=leaf.point(rnd(seed,1,i),.093+.691*rnd(seed,2,i));
           double r=.014+.037*rnd(seed,3,i);
           Opacity o(.317+.63*wax);
           ellipse(p+P{.002,.013},r*1.31,r*.71,skin.shade);
           ellipse(p,r,r*.73,tint(skin.frost,0xb7d992,.693));
           disk(p-P{.41,.21}*r,.446*r,i%2?glisterWhite:0xf9e8ac);
       }
    }
    if(pixels>8.1){
        Opacity sheen(.47+.446*wax);
        for(int i=0;i<5;i++){
           double a=(i+.21+.21*sin(rib+.61*i))/5.;
           P p=leaf.point(a,.999)+P{0.,.054};
           line(p-P{.033,.0},p+P{.079,.0},i%2?0x8cb88e:glisterWhite,.021);
        }
    }
}
inline void bladePetal(P from,P c,P tip,double width,C base,C flank,C lip,C edge){
   P tangent=(tip-from).unit();
   P axis=tangent.perp()*width;
   double px=screen(width);
   if(px<.61){blade(from,c,tip,width*1.161,flank);return;}
   P l=mix(from,c,.77)+axis*.867;
   P r=mix(from,c,.617)-axis*(.983+.076*tangent.y);
   Stroke skin(from);
   skin.B(l,mix(c,tip,.54)+axis*.722,tip,6)
       .B(mix(c,tip,.386)-axis*.672,r,from,6);
   paint(skin,base,px>1.6?edge:0,width*.104);
   Stroke flush(mix(from,c,.334));
   flush.B(l,mix(c,tip,.49)+axis*.617,tip,5).Q(c,r*.31+from*.69,6);
   paint(flush,flank);
   taper(Stroke(mix(c,from,.318)).Q(mix(c,tip,.478)+axis*.573,tip,6),lip,.31*width,.031*width);
   if(px>3.671){
       taper(Stroke(mix(c,from,.67)).Q(c,mix(c,tip,.694),6),tint(base,edge,.46),width*.113,width*.019);
       taper(Stroke(mix(c,from,.813)).Q(c-axis*.417,mix(c,tip,.439)-axis*.216,5),lip,width*.072,width*.012);
   }
}
inline void corolla(double open,int id,const Rose& g,bool mirror=false){
   double px=screen(1.);
   double radius=.319+.677*open;
   double height=1.391-.762*open;
   if(px<2.13){
       ellipse({0.,-.341},radius,.369,g.rim,g.line,.141);
       disk({0.,-.661},.117,g.white);return;
   }
   if(px<4.41){
       for(int i=0;i<7;i++){
          double u=(i-3.)/3.;
          P p={u*radius,-height*(.742-.398*u*u)};
          blade({.01,.01},mix({.01,.01},p,.47)+P{u*.086,.076},p,.431,i%2==0?g.white:g.body);
       }
       ellipse({0.,.0},.234,.073,0x456433);return;
   }
   Dice d(uint32_t(id)*11u+71u);
   for(int s:{-1,1}){
       double r=radius*d.f(.633,1.127);
       P t={r*s,-d.f(.13,.337)*height};
       bladePetal({0.,0.},{s*r*.579,.03},t,.219,0x325939,0x73923c,0xc9ce65,0x294532);
   }
   for(int layer=0;layer<3;layer++){
      int n=layer==0?11:layer==1?8:7;
      double extent=layer==0?1.057:layer==1?.761:.47;
      for(int i=0;i<n;i++){
          double a=(i+.523+d.f(-.196,.19))/n*pi;
          double u=cos(a);
          double x=radius*extent*u*d.f(.9,1.047);
          double y=-height*(.523+.681*sin(a))*d.f(.86,1.026);
          if(layer==1)y*=.83;
          if(layer==2)y*=.656;
          P tip={x,y};
          P p={u*.179,-.053};
          P c={x*.439,-height*d.f(.209,.413)};
          C pale=i%3==1?g.rim:g.white;
          double breadth=d.f(.137,.269)*(.76+.277*open);
          bladePetal(p,c,tip,breadth,layer?g.body:g.root,layer?g.rim:g.body,pale,g.line);
      }
   }
   P pistil={.014,-.378*height};
   ellipse(pistil,.321*radius,.194*height,0xc86f23,g.line,.029);
   if(!mirror){
      int n=px>11.?24:11;
      for(int j=0;j<n;j++){
         double a=d.f(.0,tau);
         P q=pistil+P{cos(a)*radius*d.f(.191,.363),sin(a)*.113*height};
         P r=q+P{.063*cos(a),-d.f(.036,.173)*height};
         line(q,r,0xb9581e,.047);
         disk(r,d.f(.015,.061),j%3?0xffcb35:0xffff9f);
      }
      ellipse(pistil-P{0.,.049},.15*radius,.063,0xe68d18,0x9b441c,.029);
      disk(pistil+P{-.053,-.081},.046,0xffe278);
   }
   for(int layer=0;layer<2;layer++){
      int n=layer?5:7;
      for(int j=0;j<n;j++){
         double u=(j-.5*(n-1))*2./(n-1);
         double r=radius*d.f(.917,1.107)*(layer?.719:1.);
         P q={u*r+.049*d.f(-1,1),-height*(d.f(.28,.49)-.163*u*u+.214*(1.-open))};
         if(layer)q.y+=.117*height;
         P c={q.x*.643,.009-.061*height};
         P p={.147*u,.053};
         double w=(layer?.156:.206)*d.f(.716,1.21);
         bladePetal(p,c,q,w,layer?g.root:g.body,layer?g.body:g.rim,layer?g.rim:g.white,g.line);
      }
   }
   if(open<.32){
      for(int s:{-1,1}){
         P q={.216*s,-.813*height};
         bladePetal({0.,.016},{.39*s,-.237},q,.177,0x455329,0x878230,0xb8b441,0x5e3129);
      }
   }
   ellipse({.0,.019},.181,.064,0x3e6035,0x2b3d27,.018);
   blade({-.161,.027},{-.074,.041},{.131,.016},.043,0xa7ad58);
}
inline void stem(P root,P tip,double thickness,C face,C edge,C shine){
    double bend=cos(root.x*1.56+tip.x*.361);
    Stroke p(root);
    p.B(mix(root,tip,.28)+P{.145*bend,.036},mix(root,tip,.694)-P{.117*bend,.054},tip,12);
    taper(p,edge,1.42*thickness,thickness*.99);
    taper(offset(p,{-.061*thickness,0.}),face,1.073*thickness,thickness*.781);
    taper(offset(p,{-.219*thickness,0.}),shine,.416*thickness,thickness*.11);
}
inline void lily(P foot,double w,double angle,double height,double open,double pitch,int id,const Rose&g){
    if(!visible(foot,w*(3.67+height)))return;
    Place flower(foot,w);double px=screen(1.);
    if(px<.81)return;
    P top={height*sin(angle),-height*cos(angle)};
    double water=.047+.071*pitch;
    double sway=.046*woods::breath(timeL*.79,.563*id);
    {Opacity dark(.46);ellipse({.161,.035},1.13,water*(1.+open*.583),0x163f40);}
    if(px>4.12){
       Opacity mirror(.291);
       Place reflection({.06,.03},P{.907,.003},P{.128+sway,-.617});
       stem({},top,.063,0x474b31,0x163834,0x647038);
       Place petals(top,.947,angle+sway);
       Rose ghost={0x1c4341,0x604942,0x9d6f5a,0xc48e78,0xe9b498};
       corolla(open,id,ghost,true);
    }
    {Opacity ripple(.351);blade({-.731,.173},{.291,-.027},{.917,.028},.073,0xa7cca1);}
    if(px>2.78)wake({},.817,.151+.124*pitch,id,.993);
    stem({},top,.064,0x578442,0x243c2f,0xcbd161);
    Place head(top,1.,angle+sway);
    corolla(open,id,g);
}
}
