#pragma once
#include "velvet.hpp"
namespace muster {
using namespace ford;
inline void switchTail(const Mount& a,const Canter& c,int d){
    P base=c.barrel({-92.6,-137.31});
    if(!visible(base+P{-24.,52.},123))return;
    Place at(base);
    double s=c.speed,hair=.44*c.wind+.28*sin(timeL*4.+a.id);
    double swish=sin(timeL*3.19+a.id*2.);
    double beat=c.phase*tau;
    double bend=18.42*hair-29.*s-17.7*bell(fract(timeL*.16+a.id*.31),.54,.67,.811);
    C deep=shade(a.mane,.71),low=shade(a.mane,.88),light=shade(a.mane,1.13);
    P b={-22.7,-2.76+4.68*s*sin(beat)},
      m={-21.46+9.6*swish,52.34-8.31*s},z={-21.71+.81*bend,108.31-11.*s+6.83*hair};
    Stroke hairline({0.,-4.97});
    hairline.B(b+P{3.81,-6.18},m+P{-8.64,-8.82},z+P{-.46,-10.},
               15).L(z+P{.34,-12.71})
        .B(m+P{7.34,6.71},b+P{.3,4.39},{1.66,6.41},15);
    paint(hairline,a.mane,a.ink,.41);
    int n=d>=2?84:d==1?31:14;
    Dice seed(8457+a.id);
    for(int i=0;i<n;i++){
       double u=i/double(n-1)-.5,v=seed.f(-2.61,2.61),j=seed.f(-1,1);
       P tip=z+P{u*22.96+5.81*j,13.41*j-2.39*sin(i*.77)+8.3*u};
       P y=b+P{u*17.34+v,-1.67+u*12.37};
       P x=m+P{u*23.76+v-5.18*hair+j*swish*8.91,9.81+5.43*u};
       quill({.41,u*10.2},y,x,tip,i%4==0?light:i%3==0?low:deep,seed.f(.41,1.18),.11,14);
       if(d>=1&&i%5==0) {
           P airy=tip+P{-5.31*hair,4.19};
           quill({-1.43,7.9*u},y+P{-3.1,-3.08},x+P{-7.32,1.72},airy,shade(a.mane,1.24),.21,.049,12);
       }
    }
    if(d>=1) {
        for(int j=0;j<6;j++){
            P p=bez({0.,0.},b,m,z,.13+j*.026);
            Place cuff(p,1.,.27+hair*.11);
            ellipse({0,0},4.56+j*.57,1.41,j%2?gilt:a.thong,tea,.47);
        }
        P point=bez({0.,0.},b,m,z,.29);
        tassel(point+P{5.12,-.41},20.,a.thong,.21*c.wind+.27*s,d>=2,72);
    }
}
inline void barrel(const Mount& a,const Canter& c,int d){
    C color=a.hide,low=shade(color,.76),dark=shade(color,.58),lit=shade(color,1.17),high=shade(color,1.31);
    auto B=[&](double x,double y){return c.barrel({x,y});};
    auto H=[&](double x,double y){return c.head({x,y});};
    P st=c.hoof[2].joint,f=c.hoof[0].joint,S=c.hoof[0].root;
    P u=norm(c.hoof[0].knee-f),r=P{u.y,-u.x},h=norm(c.hoof[2].knee-st),k=P{h.y,-h.x};
    double breath=c.flank,turn=c.wind;
    P withers=B(29.17,-152.44),top=H(2.71,-3.4);
    P elbow=f+u*4.22, thigh=st+h*5.14;
    P neck1=B(43.76,-168.37),neck2=H(-32.11,-10.16);
    Stroke shell(B(-98.81,-120.26));
    shell.B(B(-99.76,-148.21),B(-76.63,-159.63),B(-54.22,-155.94),11)
         .B(B(-36.58,-154.21),B(-27.32,-147.38),B(-8.38,-148.11))
         .Q(B(13.68,-148.21),withers,7)
         .B(neck1,neck2,top,15)
         .L(H(8.26,20.62)).Q(H(5.34,38.17),H(-3.18,38.41),9)
         .B(H(-12.9,44.74),S+P{28.11,-10.73},S+P{19.44,6.09},11)
         .B(S+P{17.04,17.14},B(76.71,-97.61),B(68.31,-94.21),9)
         .B(B(56.6,-89.51),B(29.85,-80.96),B(11.14,-80.26+breath),12)
         .B(B(-8.6,-78.21+breath),B(-27.52,-82.1+breath),B(-37.94,-89.86),9)
         .Q(B(-56.81,-89.24),B(-70.71,-90.69),6)
         .B(B(-87.48,-91.91),B(-94.84,-97.24),B(-97.33,-107.12),9)
         .Q(B(-99.24,-113.72),B(-98.81,-120.26),6);
    paint(shell,color,a.ink,.54);
    {
        Clip crop(shell);
        Stroke shade1(B(-106.3,-129.71));
        shade1.B(B(-84.38,-120.21),st-P{11.,7.46},B(-36.26,-119.74))
           .B(B(-35.13,-100.14),B(-7.51,-90.33),B(24.73,-102.21))
           .Q(B(39.4,-111.53),B(37.44,-146.04))
           .Q(B(43.78,-116.7),f-r*6.46-u*6.24)
           .Q(f+P{17.21,10.2},B(95.38,-124.12))
           .L(B(87.,-53.)).L(B(-107.5,-39.8));
        paint(shade1,low);
        blade(B(-86.84,-104.1),st+P{-19.74,21.1},thigh+u*1.76,16.49,dark);
        quill(B(-31.82,-93.52),B(-16.61,-83.19+breath),B(18.61,-83.57+breath),B(32.94,-96.43),dark,5.61,.44);
        quill(B(-35.38,-88.53),B(-2.11,-76.34+breath),B(17.21,-75.38),elbow-r*12.41,dark,3.28,.19);
        // Haunch. The large sweep follows the point of the stifle.
        Stroke rump(B(-94.74,-122.73));
        rump.B(B(-91.23,-153.12),B(-65.86,-154.17),B(-47.2,-144.63))
            .B(B(-76.03,-147.49),B(-79.67,-120.58),st+P{7.18,-16.03})
            .B(st+P{-7.2,-15.74},B(-70.14,-117.43),B(-76.13,-131.31))
            .Q(B(-89.51,-136.92),B(-94.74,-122.73));
        paint(rump,lit);
        blade(B(-91.47,-131.09),B(-78.71,-154.16),B(-60.21,-147.09),6.56,high);
        blade(B(-54.33,-132.07),B(-44.31,-119.46),st+P{7.49,1.13},8.34,lit);
        quill(B(-86.61,-130.39),B(-78.16,-116.62),st+P{-20.51,-.81},st+P{3.73,-4.31},low,6.1,.47);
        quill(B(-90.3,-126.11),B(-84.23,-111.86),thigh+P{-25.11,1.04},thigh+P{-6.94,.19},dark,2.06,.33);
        quill(st+P{3.11,-8.43},st+P{8.14,-5.73},st+P{9.17,-1.34},st+k*5.71+h*3.27,
              shade(color,1.24),2.43,.43);
        // The skin rolls over the moving shoulders and catches one seam of light.
        P shoulder{B(38.6,-144.24)},biceps=S+P{17.18,-1.48};
        Stroke muscle(shoulder);
        muscle.B(S+P{-12.97,-20.61},S+P{21.71,-21.7},biceps)
              .B(S+P{12.96,11.47},f+r*9.83,f+P{1.37,-2.81})
              .B(f+r*7.23-u*11.1,S-P{8.21,11.19},shoulder);
        paint(muscle,lit);
        blade(S+P{-12.31,-17.31},S+P{18.26,-10.78},S+P{12.89,4.37},8.6,high);
        quill(shoulder,S+P{-22.33,-15.22},f+P{-4.82,-9.8},elbow-r*7.26,low,8.94,.51);
        quill(B(37.7,-126.11),B(41.03,-112.11),elbow-r*10.27-u*11.11,elbow-r*5.01,dark,2.41,.54);
        blade(f-r*9.8-u*4.13,f-r*7.04+u*7.21,f+u*12.,7.28,dark);
        blade(f+r*.43,f+r*15.1-u*7.63,biceps,4.32,low);
        // Compressed folds just below the throat.
        Stroke neck(H(-3.21,-4.68));
        neck.Q(H(-32.42,7.94),B(48.24,-144.04))
            .Q(B(64.41,-135.33),B(79.44,-146.31))
            .B(H(-17.94,24.56),H(4.02,38.24),H(16.11,39.33)).L(H(13.48,-29.21));
        paint(neck,tint(color,a.mane,.28));
        quill(B(41.81,-147.46),B(65.34,-163.41),H(-15.41,14.4),H(-4.81,11.73),high,5.94,.58);
        quill(B(37.03,-151.14),B(65.79,-164.73),H(-26.91,8.62),H(-10.46,3.34),lit,12.37,1.64);
        quill(S+P{12.3,-9.44},H(-15.61,47.1),H(-18.47,24.14),H(-8.13,18.47),dark,3.26,.28);
        blade(H(-8.36,35.23),H(-13.91,48.63),S+P{14.8,-5.71},7.41,low);
        if(d>=1){
            for(int j=0;j<8;j++){
                double k=j/8.,y=k*13.;
                P near=H(-14.11-6.61*k,30.42+y*.16);
                quill(near,H(-17.41-4.11*k,41.71+y*.34),S+P{20.31-y*.74,-19.63+y*.4},
                      S+P{20.92-y*.74,-4.11+y*.8},j%3?low:dark,1.06,.17);
            }
            blade(S+P{12.76,-19.81},S+P{17.11,7.42},f+r*10.61,2.21,high);
            blade(B(-91.31,-117.38),B(-93.73,-129.11),B(-82.73,-140.32),2.86,lit);
        }
        if(d>=2){
            Dice seed(a.id*15);
            for(int i=0;i<630;i++){
                double x=seed.f(-100,95),y=seed.f(-202,-84),z=.21+.52*sin(y*.11+x*.047);
                // Take a whole tuft from the stream before clipping. A
                // hair entering the frame must not move any other hair.
                double l=seed.f(.3,1.9);
                bool fair=seed.p(.51);
                double width=seed.f(.049,.163);
                P p=B(x,y);
                if(!visible(p,6.41))continue;
                P tangent={cos(z),-sin(z)};
                jet(p,p+tangent*l,p+tangent*(l*2.3)+P{-.26,-.23},shade(color,fair?1.16:.81),width,.034,4);
            }
            for(int i=0;i<48;i++){
                double f=rnd(i,a.id);
                P p=mix(H(-19.1,41.51),S+P{16.4,-10.1},f)+P{0,1.81*turn};
                jet(p,p+P{.53,.31},p+P{1.81,2.64*rnd(i)},i%3?low:lit,.143,.031,4);
            }
        }
    }
    // A plane of warm reflected light connects each large moving joint
    // to the mass of the shoulder or hip during a high step.
    for(bool front:{true,false}){
        P p=front?f:st,v=front?u:h,n=front?r:k,root=front?S:c.hoof[2].root;
        double w=front?1.:1.15;
        P left=p-n*9.71*w,right=p+n*9.91*w;
        P A=front?B(40.,-136.14):B(-87.91,-121.72);
        P D=front?S+P{10.42,-1.23}:B(-43.71,-126.4);
        Stroke shingle(A);
        shingle.B(A+P{-1.41,10.55},left-v*11.63,left+v*1.54,9)
               .B(left+v*8.96,p+v*12.04,right+v*1.37,7)
               .Q(right-v*9.1,D,7)
               .Q(root+P{.61,-9.04},A,8);
        paint(shingle,color);
        {
            Clip cropped(shingle);
            Stroke plane(A);
            plane.Q(root+P{-11.01,8.43},p-v*8.47,7).Q(p-n*5.17+v*3.34,right+v*6.77,7)
                 .L(p+v*17.41).L(left-n*26.01+v*12.1).L(A-P{18.,-5.3});
            paint(plane,low);
            blade(left-v*12.18,left+v*9.31,p+v*10.4,6.41,dark);
            quill(A,root-v*7.91,left-n*.41,p+v*4.46,tint(low,color,.52),4.1,.62);
            quill(right-v*.76,right+v*3.61,p+v*10.28,p-n*5.66+v*8.71,dark,.54,.31);
            jet(right-n*.39-v*2.83,right+v*2.37,p+v*5.12,lit,2.2,.29);
            blade(D,right-v*15.3,p+v*4.91,6.11,lit);
            if(d>=1){
                quill(A,root+P{-4.26,-7.42},right-v*13.42,p+v*2.4,low,1.18,.32);
                quill(D,D+P{-1.41,8.51},right-v*17.42,right-v*6.7,high,1.31,.26);
            }
        }
    }
}
inline void mane(const Mount& a,const Canter& c,int d){
    P start=c.head({-.58,-4.27}),p1=c.head({-34.22,-12.81}),p2=c.barrel({41.46,-159.78}),end=c.barrel({23.57,-151.2});
    Stroke patch(start);patch.B(p1,p2,end,17)
        .B(end+P{15.72,2.87},p1+P{15.,14.41},start+P{-.06,14.18},12);
    C base=a.mane,dark=shade(base,.74),lit=shade(base,1.19);
    paint(patch,base,a.ink,.42);
    int N=d>=2?58:d>=1?31:13;
    for(int i=N-1;i>=0;i--) {
        double u=(i+.16)/N,phi=6.47*u+.38;
        P p=bez(start,p1,p2,end,u);
        double f=c.wind*.64+.27*sin(4*timeL+2.14*u)+.11*sin(6.*timeL-12.61*u);
        double L=(.64+.36*cos(7.*u-3.33))*(1.-.53*u)*(1.+.17*rnd(i,21));
        P tip=p+P{(-16.31-8.19*c.speed+7.61*f-2.8*rnd(i,63))*L,(21.46+6.1*sin(phi)+3.72*f)*L};
        P cp1=p+P{-12.12,-6.21}*L,cp2=tip+P{6.84,-9.33}*L;
        quill(p,cp1,cp2,tip,i%3?base:dark,(d>=2?3.12:5.46)*L,.26,9);
        if(d>=1){
            quill(p+P{-.12,-1.16},cp1+P{-1.14,.61},cp2+P{1.1,-1.14},
                tip+P{1.47,.61},i%3?lit:shade(a.mane,1.29),.31,.067,9);
            if(d>=2)quill(p,cp1+P{-2.34,-1.21},cp2-P{.73,1.03},tip+P{2.11,3.16},dark,.39,.04,8);
        }
    }
    if(d>=1){
        for(int k=0;k<6;k++){
            double u=.13+k*.12;
            P q=bez(start,p1,p2,end,u)+P{-4.21,2.15};
            boss(q,1.12,a.side==RED?warmGold:pearl,tea,d>=2);
            rattle(q+P{.32,.57},.89,c.wind*.21-.16,a.side==RED?gilt:pearl,d>=2);
        }
    }
}
inline void charger(const Mount& a,const Canter& c,int d){
    switchTail(a,c,d);
    for(int id:{3,1,2,0})horseLeg(a,c,id,d);
    if(visible({0,-133},181)){
        barrel(a,c,d);mane(a,c,d);
    }
    facehorse(a,c,d);
}
} // namespace muster
