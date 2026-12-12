#pragma once
#include "faces.hpp"
namespace muster {
using namespace ford;
struct Step {
    P sole{},ankle{},knee{},ground{};
    double tilt=0,lift=0;
    bool planted=false;
};
struct Stance{
    P hip{};
    double gait=0,cycle=0,breathe=0;
    double twist=0,head=0,dip=0;
    Step foot[2];
    P body(P q)const {return hip+spin(q,twist);}
    P ear()const {return body({1.5,-66.8+dip});}
    P shoulder(bool near)const {return body({near?-3.68:4.62,-48.65+.69*dip});}
    P mouth(const Thought& t)const {return ear()+spin(lip(t),head);}
};
// The gait is parameterised by signed ground *distance*, not by seconds.
// For 59% of a cycle a sole travels backwards at exactly the speed of its
// owner. At the end of the file both shoes enter their double support phase.
inline Stance walk(double t,int id,double remaining,double pace=1.,double stride=109.,double slope=.041,P drift={}){
    Stance p;
    double stop=.031+.037*rnd(id,211);
    if(rnd(id,13)>.53)stop+=.5;
    p.cycle=fract(stop-remaining/stride);
    p.gait=sat(pace);double breathe=.71*sin(3.15*t+id)+.29*sin(1.12*t+.43*id);
    p.breathe=breathe;
    p.hip={.27*breathe,-88.42+1.64*cos(tau*(2*p.cycle-.114))*p.gait};
    for(int k=0;k<2;k++){
        Step& f=p.foot[k];
        double u=fract(p.cycle+k*.5),reach=stride*.296;
        double x=0,h=0,w=0;
        if(u<=.592){
            f.planted=true;
            x=reach-u*stride;
            w=-.191*step(.051,0.,u)+.391*step(.49,.592,u);
        } else {
            double s=(u-.592)/.408;
            x=herm(-reach,reach,-stride,-stride,s,.408);
            h=sin(pi*s)*(8.22+5.35*(1-s));
            w=.391+.54*bell(s,0.,.21,.57)-.58*step(.28,.93,s);
        }
        double blend=step(0.,.52,pace);
        h*=blend;w*=blend;
        // Roll on the heel at first contact, on the ball at toe-off.
        double pivot=w>0?15.31:-5.81;
        f.ground=P{x,x*slope}+drift*x;
        P foot=f.ground+P{pivot,-h}-spin({pivot,0},w);
        f.sole=foot;f.tilt=atan(slope)+w;f.lift=h;
        f.ankle=foot+spin({0,-7.18},f.tilt);
        f.knee=limbJoint(p.hip+P{k?-2.7:1.64,0},f.ankle,44.,43.,-1);
    }
    p.twist=p.gait*(.041+.018*cos(tau*p.cycle))+.0087*breathe;
    p.head=p.twist*.52-.0067*breathe;
    p.dip=-.37*breathe+.67*p.gait*cos(2*tau*p.cycle-.93);
    return p;
}
inline void slipper(const Dress& a,const Step& f,int d,bool near) {
    Place at(f.sole,1.,f.tilt);
    C hide=near?(a.herald?0x914325:0x6c3a2c):0x59271e;
    C hem=a.herald||a.friendOf?gilt:0xcf8740;
    Stroke sole({-6.87,-.16});
    sole.B({-7.06,-3.28},{-6.74,-5.47},{-4.82,-7.48},6)
        .Q({.73,-4.72},{6.12,-7.28},6)
        .B({8.35,-6.42},{9.12,-4.2},{12.47,-4.03},6)
        .Q({18.47,-3.01},{19.83,-6.81},5)
        .Q({20.34,-7.41},{20.48,-6.48},4)
        .B({20.33,-.09},{14.73,.32},{11.48,.19},6).L({-6.36,.19});
    paint(sole,hide,walnut,.46);
    if(d>=1) {
        quill({-5.98,-1.38},{2.34,-.81},{17.79,-.19},{19.31,-4.88},hem,.72,.44);
        quill({-5.43,-6.62},{.16,-3.97},{5.63,-9.12},{8.99,-5.19},a.trim,.77,.35);
        rosette({10.2,-3.62},1.52,a.trim,bark,0,5);
        if(d>=2){
            for(int k=0;k<8;k++)
                disk({-5.17+k*1.67,-2.79-.34*sin(k*.87)},.26,cream);
            jet({-5.56,-4.39},{-1.84,-3.64},{.56,-4.03},0xd7945c,.73);
        }
    }
}
inline void oneLeg(const Dress& a,const Stance& p,int k,int d){
    const Step& f=p.foot[k];
    C cloth=k?a.pants:shade(a.pants,.78), shadow=shade(cloth,.7),l=shade(cloth,1.23), contour=shade(cloth,.39);
    P h=p.hip+P{k?-2.7:1.64,0},n=f.knee,A=f.ankle;
    P Y=(n-h).unit(),X={Y.y,-Y.x},v=(A-n).unit(),r={v.y,-v.x};
    double s1=.58*(A-n).len();
    Stroke leg(h-X*10.);
    leg.B(h-X*14.8+Y*14.,n-X*7.-Y*10.,n-r*6.8,8)
       .B(n-r*11.+v*9.,A-r*3.8-v*8.,A-r*4.37+v*.71,8)
       .Q(A+v*2.64,A+r*5.+v*.71,5)
       .B(A+r*5.3-v*9.,n+r*6.5+v*16.,n+r*6.7,8)
       .Q(n+X*9.+Y*1.3,n+X*9.3-Y*2.8)
       .B(n+X*6.8-Y*10.1,h+X*15.4+Y*13.4,h+X*10.,8);
    paint(leg,cloth,contour,d>=2?.41:.75);
    if(d==0){
        jet(n-r*3.98,n-r*7.37+v*(.58*s1),A-r*2.13,shadow,4.82,.79,6);
        jet(n+r*4.73,n+r*5.04+v*15.61,A+r*3.11,l,1.61,.52,6);
        jet(n-X*4.13,n-X*2.66-Y*4.01,n+X*3.79,shadow,2.06,.4,5);
        line(A-r*3.52-v*4.24,A+r*4.14-v*3.41,shadow,1.22);
    }
    if(d>=1){
        Clip crop(leg);
        leafMark(n-r*5.6,n-r*12.36+v*(.58*s1),A-r*2.4,shadow,5.1);
        quill(n+r*5.21,n+r*6.+v*11.,A+r*3.2-v*9.,A+r*4.7,l,1.38,.31);
        jet(h+X*4.75+Y*7.,n+X*7.3-Y*21.,n+X*4.2,shadow,2.,.16);
        blade(n-X*5.8,n-X*3.47-Y*3.2,n+X*4.3,3.82,shadow);
        for(int j=0;j<(d>=2?9:4);j++){
            double t=(j+.3)/(d>=2?9:4);P q=mix(n,A,.56+.441*t);
            double dir=j%3?1:-1;
            quill(q-r*(3.9*dir)-v*2.1,q-r*(3.7*dir)-v*.59,q+v*1.13,q+r*(3.7*dir),
                  j%3?shadow:contour,.56,.097,6);
            jet(q-r*(3.7*dir)-v*.41,q+v*1.68,q+r*(2.2*dir)+v*.71,l,.68,.187,4);
        }
    }
    slipper(a,f,d,k);
}
inline void flyingHem(P pos,double width,double height,C base,C edge,double fold,double sagging,int n,int d){
    // Tails are attached at the knot, then each bend is delayed with length.
    C low=shade(base,.66),hi=shade(base,1.27);
    auto point=[&](double q,double r){
        return pos+P{r*width*(.53+.47*q)+fold*q*(1.41-.41*q)+1.81*sin(n+8.*q+timeL*3.6)*q,
                   height*q+q*(r*2.91*(.3+sagging)+2.*cos(.34*n+r*2.))};
    };
    Stroke s;for(int j=0;j<=9;j++)s.L(point(j/9.,-.5));for(int j=9;j>=0;j--)s.L(point(j/9.,.5));
    paint(s,base,shade(base,.38),.42);
    if(d>=1){
        for(int k=0;k<5;k++) {
            double r=mix(-.4,.38,k/4.);
            Stroke z;for(int j=0;j<=9;j++)z.L(point(j/9.,r));
            taper(z,k%2?low:hi,k%2?1.29:.69,k%2?.46:1.29);
        }
        for(double z:{.81,.86,.94}) {
            Stroke row;for(int k=0;k<=5;k++)row.L(point(z,k/5.-.5));
            pen(row,edge,z==.86?.79:.34);
        }
        for(int j=0;j<8;j++){
            P u=point(.99,j/7.-.5);jet(u,u+P{-.48,1.71},u+P{.71,1.8+1.31*rnd(j,n)},j%2?edge:low,.31,.09);
        }
    }
}
inline void jama(const Dress& a,const Stance& p,int d){
    C cloth=a.coat, low=shade(cloth,.7), deepFold=shade(cloth,.49), lit=shade(cloth,1.19), trim=a.trim;
    P h=p.hip,wa=p.body({0,-10.9});
    double stride=p.gait*19.4, frontReach=max(6.,max(p.foot[0].knee.x,p.foot[1].knee.x)-h.x);
    double tr=sin(p.cycle*tau+.5)*p.gait;
    P r=h+P{max(23.,frontReach+7.31),34.36-.29*frontReach},l=h+P{-22.87-stride+3.1*tr,30.18-4.3*p.gait+1.9*tr};
    Stroke skirt(wa-P{14,1.68});
    skirt.B(h+P{-15.8,4.4},l+P{6.3,-11.},l,7)
         .B(l+P{15.83,7.6},h+P{1.11,35.75},h+P{4.82,36.11},7)
         .Q(h+P{14.85,35.65},r,7)
         .B(r+P{-4.2,-10.7},h+P{15.73,6.73},wa+P{12.,-1.21},7);
    paint(skirt,cloth,walnut,.55);
    if(d==0){
        for(int j=0;j<5;j++){
            double f=(j+.69)/5.54;
            P a=wa+P{21.61*f-10.6,1.31},z=mix(l,r,f)+P{1.36,-.47};
            P b=mix(a,z,.62)+P{2.61-5.41*f,-3.63};
            blade(a,b,z,4.37,j%2?low:shade(cloth,.81));
            jet(a+P{1.34,3.14},b+P{1.84,-3.13},z+P{1.43,-1.46},lit,.66,1.24,5);
        }
        Stroke stripe(l+P{1.09,-3.21});
        stripe.B(l+P{15.11,3.61},h+P{.31,31.77},h+P{4.81,32.41},5)
              .Q(h+P{14.84,32.72},r+P{-1.31,-3.31},6);
        pen(stripe,deepFold,3.4);pen(stripe,trim,1.83);
    }
    if(d>=1){
        Clip fold(skirt);
        for(int i=0;i<13;i++){
            double j=(i+.5)/13.,n=1.64*cos(i*2.42+tr);
            P origin=wa+P{-11.12+22.72*j,0};
            P foot=mix(l,r,j)+P{n,7.7-.37*n};
            P mid=mix(origin,foot,.36)+P{2.14-4.84*j,-1.87};
            blade(origin,mid,foot,4.7+2.1*rnd(a.id,i),i%3?low:shade(cloth,.84));
            quill(origin+P{1.86,0},mid+P{2.6,0},mix(mid,foot,.61)+P{.68,0},foot+P{2.11,0},lit,.57,1.56,7);
            jet(origin,mid,foot,deepFold,.61,.19);
        }
        if(d>=2)for(int k=0;k<6;k++)for(int i=0;i<13;i++){
            double j=(i+.41+.46*(k%2))/13.,u=(k+.31)/6.;
            P q=mix(wa+P{-11.12+22.72*j,0},mix(l,r,j)+P{2.16,1.7},u);
            if(k%2&&i%2)rosette(q,1.04,trim,sindur,0,4,.18);
            else disk(q,.26,shade(cloth,1.46));
        }
        Stroke piping(l);piping.B(l+P{15.83,7.6},h+P{1.11,35.75},h+P{4.82,36.11},9).Q(h+P{14.85,35.65},r,9);
        pen(piping,deepFold,9.72);pen(piping,trim,7.72);pen(piping,low,6.69);pen(piping,trim,3.78);pen(piping,cloth,1.9);
        if(d>=2)for(int i=1;i<18;i++)disk(piping.p[i]+P{.31,-2.61},.38,white);
    }
    pen(skirt,walnut,.398);
    if(d>=1) {
        double wind=.56*sin(timeL*4.4+a.id)+.38*sin(1.91*timeL+.5);
        flyingHem(wa+P{-6.,-1.4},8.91,48.4,a.sash,trim,-7.-19.*p.gait+3.21*wind,wind,1,d);
        flyingHem(wa+P{-3.29,-2.39},10.4,41.6,a.scarf,trim,-2.98-11.39*p.gait+2.36*wind,wind,4,d);
    }
}
inline void torso(const Dress& a,const Stance& p,int d){
    Place at(p.hip,1.,p.twist);
    double breath=p.breathe, n=p.dip*.69;
    C coat=a.coat, light=shade(coat,1.19), shade1=shade(coat,.74), shade2=shade(coat,.56), trim=a.trim;
    P left={-12.4,-48.46+n};
    Stroke silk({-12.41,-8.94});
    silk.B({-11.47,-18.93},{-16.11,-27.72},left)
        .Q({-10.54,-53.79+n},{-5.7,-54.91+n},6)
        .L({-.74,-57.38+n}).L({9.18,-53.52+n})
        .B({17.59,-49.82+n},{18.33+breath,-40.41},{14.03+.4*breath,-31.17})
        .B({11.78,-23.16},{12.38,-18.25},{13.81,-8.57},8)
        .Q({-.27,-6.05},{-12.41,-8.94});
    paint(silk,coat,walnut,.44);
    if(d==0){
        jet({-9.39,-44.13+n},{-8.5,-30.24},{1.21,-13.91},shade1,7.31,2.56,6);
        jet({13.52,-43.33+n},{15.14,-37.96},{11.14,-25.32},light,2.17,.28,5);
        Stroke edge({8.16,-52.64+n});
        edge.B({6.26,-45.31+n},{-3.47,-42.81+n},{.97,-32.61+n},5)
            .Q({4.17,-25.51},{9.2,-15.26},4);
        pen(edge,shade2,2.19);pen(edge,trim,1.01);
        line({-8.27,-26.17},{4.77,-19.31},shade1,1.53);
    }
    if(d>=1){
        Clip jacket(silk);
        Stroke red({-14.34,-58.21});red.L({-9.14,-54.52+n}).Q({-1.46,-32.6},{6.72,-29.38})
            .Q({1.22,-19.97},{3.74,-1.29}).L({-23.4,7.4});
        paint(red,shade1);
        blade({-7.91,-44.33},{-5.07,-29.73},{6.67,-20.69},7.94,shade2);
        blade({-11.47,-32.7},{-5.46,-20.36},{11.42,-14.96},6.57,shade2);
        blade({1.06,-45.13},{-1.63,-38.79},{5.29,-37.33},3.,light);
        quill({14.99,-45.41},{16.36,-39.11},{11.57,-35.15},{10.61,-26.41},light,1.79,.25);
        for(int i=0;i<6;i++){
            double x=i*.79-7.63,y=-36.7+3.11*i;
            quill({x-2.,y},{x+.81,y+5.4},{x+10.75,y+7.13},{16.38-i*.79,y+5.} ,i%2?shade1:light,1.73,.17);
        }
        if(d>=2){
            // Alternating broken florets in the hand-blocked ground.
            for(int j=0;j<9;j++)for(int i=0;i<7;i++){
                P q={-14.1+i*4.53+(j%2)*2.4,-54.35+j*5.12+.79*sin(i*.7+j*.33)};
                C dye=i%2?shade(coat,1.38):tint(coat,trim,.6);
                if((i+j)%2==0){
                    rosette(q,1.16,dye,shade1,0,5,i*.13);
                    jet(q+P{-.26,.61},q+P{.47,1.81},q+P{1.21,1.54},dye,.21,.054,4);
                } else{
                    disk(q,.27,dye);disk(q+P{.47,.51},.127,cream);
                }
            }
        }
        for(double shift:{0.,1.46}) {
            Stroke edge({9.36+shift,-58.61+n});
            edge.B({7.51+shift,-48.3+n},{-4.49+shift,-43.92+n},{.92+shift,-32.07+n})
                .Q({4.19+shift,-25.66},{11.56+shift,-9.54});
            pen(edge,shade2,1.83);pen(edge,trim,.76);
            if(d>=2&&shift>0.)for(int i=3;i<14;++i)boss(edge.p[i]+P{1.34,0},.5,gilt,tea,false);
        }
    }
    // Low embroidered collar and border of folded silk.
    P pivot={1.5,-66.8+p.dip};
    P nape=pivot+spin({-7.19,-.73},p.head-p.twist);
    P chin=pivot+spin({5.77,4.92},p.head-p.twist);
    Stroke neck(nape);
    neck.L(pivot+P{.6,-5.61}).L(chin)
         .Q({5.32,-55.28+n},{10.24,-52.86+n},5)
         .Q({7.95,-49.7+n},{4.31,-49.45+n},5)
         .Q({-.08,-49.45+n},{-7.16,-54.27+n},6).Q({-4.38,-56.45+n},nape,5);
    paint(neck,shade(a.skin,.87),walnut,.35);
    blade({-4.31,-60.19+n},{2.51,-59.82+n},{7.16,-55.04+n},4.97,shade(a.skin,.59));
    jet({-5.42,-57.88+n},{-4.31,-52.3+n},{5.34,-51.51+n},shade(a.skin,.57),.24);
    P a0={-8.21,-55.55+n},b={-2.45,-53.41+n},c={4.09,-49.2+n},z={9.56,-53.27+n};
    ribbon(a0,b,c,z,walnut,3.6);ribbon(a0,b,c,z,trim,2.83);ribbon(a0,b,c,z,a.sash,1.54);
    if(d>=2) {
       beadString({-4.52,-55.47+n},{1.48,-49+n},{6.77,-41.61+n},{13.61,-48.51+n},.476,25,cream,tea,true);
       boss({10.07,-46.21+n},1.21,gilt,tea);
       disk({10.07,-46.17+n},.47,a.sash,tea,.14);
    }
    Stroke sash({-13.49,-16.78});
    sash.Q({-.83,-15.68},{13.44,-18.24},7).Q({15.54,-13.06},{14.11,-7.48},5)
        .Q({1.72,-6.06},{-13.31,-8.04},7).Q({-14.11,-12.21},{-13.49,-16.78},5);
    paint(sash,a.sash,walnut,.46);
    if(d==0){
        line({-12.11,-9.94},{12.08,-9.19},shade(a.sash,.67),1.42);
        jet({-12.06,-15.46},{1.21,-14.87},{12.46,-16.81},trim,1.08,.62,6);
        disk({-4.97,-11.83},2.74,gold,walnut,.53);
    }
    if(d>=1){
        for(int i=0;i<5;i++){
            double u=i*1.64;
            quill({-13.04,-16.+u},{-7.37,-13.27+u},{4.26,-16.02+u},{13.18,-17.19+1.23*u},
                i%4==0?trim:i%2?shade(a.sash,.63):shade(a.sash,1.21),i%4==0?.71:1.31,.19);
        }
        boss({-4.92,-11.19},3.09,a.scarf,walnut,true);
        boss({-4.94,-11.38},1.83,gilt,walnut,d>=2);
    }
}
} // namespace muster

namespace muster {
struct Reach {
    P root,hinge,wrist,fist;
    double angle;
    bool near;
};
inline Reach reach(const Stance& p,bool near,P fist,double twist,double bend=1.,double slide=0.){
    P h=p.shoulder(near);
    P hand=fist+spin({-3.81+slide,6.61},twist);
    P joint=limbJoint(h,hand,31.08,26.7,bend);
    return {h,joint,hand,fist,twist,near};
}
inline void sleeve(const Dress& a,const Reach& r,int d){
    // A tapering, close-fitting sleeve. The shoulder piece and forearm
    // cross inside the tucked fold at the elbow.
    C coat=r.near?a.coat:shade(a.coat,.871), low=shade(coat,.72),dark=shade(coat,.54),hi=shade(coat,1.227);
    P u=r.hinge-r.root,v=r.wrist-r.hinge;
    double L=u.len(), B=v.len();u/=L;v/=B;
    P x=u.perp(),y=v.perp();

    {
      Place arm(r.root,u,x);
      Stroke sleeve({-6.29,1.94});
      sleeve.B({-8.53,-4.11},{-2.4,-8.61},{5.14,-8.4},7)
          .B({11.69,-8.16},{L-7.3,-4.47},{L-2.13,-5.04},7)
          .B({L+2.81,-5.35},{L+6.4,-3.06},{L+5.21,.44},5)
          .Q({L+5.32,5.08},{L-.45,5.42},6)
          .Q({L-6.71,5.83},{L-9.88,6.42},5)
          .B({9.03,8.97},{-3.63,10.04},{-6.29,1.94},9);
      paint(sleeve,coat,walnut,d>=2?.41:.65);
      if(d==0){
          jet({-2.8,3.41},{9.76,7.51},{L-1.97,2.14},low,2.81,.75,5);
          jet({-.41,-4.14},{4.64,-8.16},{11.01,-6.71},hi,1.81,.45,5);
          line({11.89,-7.04},{11.38,7.24},a.trim,1.69);
          line({14.43,-6.88},{14.1,6.82},a.trim,1.16);
      }
      if(d>=1){
          Clip clips(sleeve);
          Stroke flank({-5.29,2.61});
          flank.B({4.36,7.17},{11.17,-.44},{L+3.49,3.98}).L({L+6.41,8.44}).L({-8.46,9.44});
          paint(flank,low);
          blade({-4.12,-4.31},{.46,-8.73},{12.87,-6.08},2.43,hi);
          quill({1.64,8.47},{9.43,2.14},{20.15,6.01},{L-4.73,.43},low,2.3,.28);
          jet({-3.37,1.83},{-1.76,-5.96},{9.14,-6.71},shade(coat,1.37),.91,.09);
          for(int i=0;i<6;i++){
              double k=i*.84;
              P p={L-2.-k,-6.83+.56*k},q={L-9.16-k,-1.21+.87*k},m={L-12.41-k,.86+.91*k};
              jet(p,q,m,i%2?dark:hi,i%2?1.31:1.53,.09);
          }
          if(d>=2){
              for(int i=0;i<4;i++)for(int j=0;j<6;j++){
                  P q={.91+4.71*j+2.1*(i%2),-6.26+i*4.39-.49*sin(j*.84)};
                  if((i+j)%2==0)rosette(q,.96,tint(coat,a.trim,.56),low,0,5,i*.3);
                  else{disk(q,.34,shade(coat,1.47));disk(q+P{.44,.53},.12,cream);}
              }
          }
          for(double z:{11.,15.11}){
              ribbon({z+.55,-8.89},{z+.6,-3.9},{z+1.38,2.39},{z-1.34,8.58},dark,2.14);
              ribbon({z+.55,-8.89},{z+.6,-3.9},{z+1.38,2.39},{z-1.34,8.58},a.trim,.973);
          }
          if(d>=2){
              for(int j=0;j<9;j++){
                  double s=(j+.5)/9.;P q=bez({13.59,-8.89},{13.67,-3.9},{14.4,2.39},{11.7,8.58},s);
                  disk(q,1.057,murex);boss(q,.66,a.trim,tea,true);
              }
          }
      }
    }
    {
        Place fore(r.hinge,v,y);
        Stroke lower({-.75,-5.33});
        lower.B({6.73,-6.32},{11.14,-4.48},{B-2.91,-3.44},7)
            .L({B+.39,-3.58}).Q({B+1.28,.13},{B+.12,3.85},5)
            .B({B-9.91,3.24},{8.67,6.42},{1.71,5.41},8)
            .B({-1.61,5.6},{-5.61,3.37},{-5.4,-.46},6).Q({-5.21,-4.11},{-.75,-5.33},6);
        paint(lower,coat);
        // The inside contour disappears into its own tucked cloth.
        Stroke seam({-.75,-5.33});
        seam.B({6.73,-6.32},{11.14,-4.48},{B-2.91,-3.44},7)
            .L({B+.39,-3.58}).Q({B+1.28,.13},{B+.12,3.85},5)
            .B({B-9.91,3.24},{8.67,6.42},{1.71,5.41},8)
            .B({-1.61,5.6},{-5.61,3.37},{-5.4,-.46},6);
        pen(seam,walnut,d>=2?.39:.64);
        if(d==0){
            line({B-2.9,-3.43},{B-3.04,3.57},a.trim,1.81);
            jet({1.09,3.84},{12.14,4.29},{B-5.,1.26},low,2.24,.78,5);
            jet({1.24,-3.11},{5.46,.19},{4.47,3.14},low,.86,1.26,5);
        }
        double exposed=step(-.33,.28,dot(u,(-v-y)*.7071));
        if(exposed>.02){
            Opacity turn(exposed);
            arc({0,0},{5.4,0},{0,5.39},pi+.081,pi*1.5-.139,walnut,d>=2?.39:.64,9);
        }
        if(d>=1){
            Clip foreClip(lower);
            blade({-4.,1.88},{7.42,4.13},{B,2.26},3.32,low);
            jet({3.02,-4.19},{12.87,-5.06},{B-3.1,-2.56},hi,1.13,.31);
            int n=d>=2?9:4;
            for(int i=0;i<n;i++){
                double q=i/double(n-1),x=mix(.33,B-3.92,q);
                double y=mix(5.62,3.68,q)*(i%3?1:-1);
                quill({x,y},{x-.86,y*.41},{x-.5,y*.12},{x+1.67,-y*.79},i%2?low:dark,
                    .53+.84*(1-q),.13,7);
                jet({x+1.51,y},{x-1.21,.55},{x+2.28,-y*.64},i%2?shade(coat,1.13):hi,.72,.09);
            }
            if(d>=2){
                for(int j=0;j<4;j++){
                    double x=B-10.45-4.03*j;
                    rosette({x,-.32+.69*cos(j)},.96,tint(coat,a.trim,.46),low,0,5,j*.36);
                    disk({x+2.2,-1.99},.24,tint(coat,a.trim,.46));
                }
            }
            for(double x:{B-5.33,B-1.31}){
                ribbon({x+.12,-4.45},{x+1.91,-.84},{x+1.13,2.14},{x-.2,4.43},dark,2.36);
                ribbon({x+.12,-4.45},{x+1.91,-.84},{x+1.13,2.14},{x-.2,4.43},a.trim,1.21);
            }
            ribbon({B-3.48,-4.39},{B-1.93,-.51},{B-2.38,2.06},{B-3.35,4.64},a.sash,1.52);
            if(d>=2)for(int i=0;i<6;i++){
                P q=bez({B-3.48,-4.39},{B-1.93,-.51},{B-2.38,2.06},{B-3.35,4.64},(i+.37)/6.);
                disk(q,.49,a.trim,tea,.154);
            }
        }
        if(d>=1){
            jet({-2.17,-4.39},{.46,-1.93},{6.1,-1.67},dark,.69,.09);
            jet({-3.47,-3.51},{-1.21,-1.33},{3.4,.13},low,.96,.23);
            jet({-4.21,-2.01},{-.42,.17},{2.64,3.29},shade(coat,1.12),1.16,.18);
        }
    }
}
inline void grip(const Dress& a,const Reach& r,int d,bool front,bool reverse=false) {
    if(!visible(r.fist,12.))return;
    Place hand(r.fist,1.,r.angle,reverse);
    C skin=shade(a.skin,r.near?1.:.89),sh=shade(skin,.76),shadeL=shade(skin,.6),rim=walnut,light=shade(skin,1.21);
    P from=spin(r.wrist-r.fist,-r.angle);if(reverse)from.x=-from.x;
    P axis=spin(r.wrist-r.hinge,-r.angle).unit(); if(reverse)axis.x=-axis.x;
    P tangent=axis.perp();
    if(dot(tangent,from.unit().perp())<0)tangent=-tangent;
    if(!front){
        P left=from+tangent*3.14-axis*.24,right=from-tangent*3.01-axis*.19;
        if(reverse)std::swap(left,right);
        Stroke palm(left);
        palm.Q({-5.86,1.73},{-5.46,-.93},5)
            .Q({-4.62,-4.91},{-2.69,-4.36},6)
            .Q({-1.92,-4.03},{-2.72,-2.86},5)
            .L({-3.1,-1.03})
            .Q({.91,-1.54},{4.34,-1.23},6)
            .B({5.13,3.19},{2.84,3.84},{.51,5.63},6)
            .Q({-.45,6.22},right,5);
        paint(palm,skin);
        taper(palm,rim,.39,.29);
        if(d>=1) {
            quill({-.63,4.67},{1.02,4.01},{4.8,1.46},{4.36,.94},sh,.76,.13);
            blade({-4.96,1.79},{-4.49,2.91},{-4.43,4.96},1.53,light);
            jet({-2.61,3.49},{-.44,3.54},{1.11,2.23},shadeL,.28,.067);
            jet({-1.69,4.81},{.41,4.24},{1.96,2.64},shadeL,.33,.089);
        }
        return;
    }
    Stroke flesh({-4.29,1.01});
    flesh.Q({-4.89,-1.46},{-3.66,-3.16},5).L({2.69,-2.89}).Q({4.44,-2.41},{4.04,.37},5)
       .Q({3.92,2.26},{1.44,3.11},5).L({-2.73,4.16}).Q({-4.71,3.78},{-4.29,1.01},5);
    paint(flesh,skin,rim,.32);
    for(int k=0;k<4;k++) {
        int j=reverse?k:3-k;
        double t=j/3.,x=-3.59+2.11*j,y=-3.74+.66*sq(t-.48)*3.+.23*sin(j*2.91);
        double u=.84+.15*cos(t*3.81-1.74);
        double h=4.36+.57*sin(j*1.47)-.37*t;
        Place finger({x,y},u,-.026+.08*(t-.5));
        Stroke q({-1.19,2.36});
        q.Q({-1.16,-.21},{-.11,-.084},5).Q({1.28,-.11},{1.12,1.11},5)
            .L({1.21,2.71}).Q({1.39,h-.09},{.76,h+.63},5).Q({-.08,h+1.14},{-.62,h+.66},5)
            .Q({-1.47,h-.48},{-1.19,2.36},5);
        paint(q,skin,rim,.229);
        if(d>=1) {
            jet({-.89,.94},{-.62,.02},{.45,.33},light,.41,.18,5);
            jet({-.98,1.87},{-.29,1.37},{.57,1.61},shadeL,.18,.08,4);
            Stroke nail({-.64,h-.55});nail.Q({-.04,h-1.09},{.61,h-.68},4).Q({.98,h+.59},{.1,h+.58},4)
                  .Q({-.64,h+.57},{-.64,h-.55},4);
            paint(nail,tint(skin,0xffd7a7,.53),shadeL,.145);
            jet({-.49,h+.06},{.01,h+.43},{.51,h+.13},light,.17,.072,4);
            if(j==1&&r.near){
                jet({-.9,2.54},{.06,2.01},{1.1,2.29},tea,.94,.68);
                jet({-.9,2.54},{.06,2.01},{1.1,2.29},gilt,.64,.37);
                disk({.28,2.34},.46,malachite,goldink,.18);
            }
        }
    }
    Place over(P{0,0},1.,0,!r.near);
    Stroke thumb({-4.79,2.87});
    thumb.Q({-5.28,1.11},{-4.81,-.51},5)
         .Q({-4.49,-1.12},{-3.73,-.73},4)
         .Q({-2.21,.19},{-1.58,1.62},5)
         .Q({-.93,2.64},{-1.76,3.19},4)
         .Q({-2.91,3.91},{-4.01,2.58},5);
    paint(thumb,skin);taper(thumb,rim,.294,.19);
    if(d>=1){
        ellipse({-2.27,2.01},.63,.94,tint(skin,0xffd1ae,.56),shadeL,.132,-.67);
        jet({-4.29,.17},{-3.69,.21},{-3.58,.57},light,.34,.084);
        jet({-4.2,1.91},{-3.61,1.38},{-2.97,1.32},sh,.23);
    }
}
} // namespace muster
