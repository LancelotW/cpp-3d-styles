#pragma once
#include "commands.hpp"
namespace muster {
using namespace ford;

// In the distant companies the drawing is abbreviated in descending
// order of size. Motion, bearing and proportion still use the main rig.
inline void fractionFace(const Dress& a,const Stance& p,const Thought& e,int d){
    bool slight=d<-1, tiny=d<-2;
    C hair=a.beard==4?0x503938:0x2d1f21, rim=slight?0:walnut;
    P h=p.ear();
    if(tiny){
        line(h+P{.1,-7.1},h+P{3.1,7.4},a.skin,14.4);
        line(h+P{-5.46,-12.3},h+P{5.76,-13.7},a.cap,14.41);
        line(h+P{1.6,5.41},h+P{8.36,7.4},hair,5.82);return;
    }
    Place at(h,1.,p.head);
    if(slight){
        paint({{-8.2,-10.41},{8.6,-9.42},{13.62,2.17},{9.9,2.65},{9.28,9.17},
                 {3.86,10.51},{-.91,16.9},{-6.61,14.1}},a.skin);
        paint({{-8.2,-9.11},{-1.52,-5.4},{.4,1.02},{4.03,6.71},{11.26,7.51},
                 {7.26,13.1},{-2.04,9.48},{-9.77,2.61}},hair);
        line({-5.81,-10.44},{4.72,-12.81},a.cap,13.24);
        line({-9.4,-7.2},{9.16,-12.46},shade(a.cap,.61),1.93);
        disk({6.61,-1.98},1.55,soot);
        return;
    }
    paint({{-8.46,-7.61},{5.05,-10.41},{10.36,-6.42},{10.42,-1.33},{13.29,2.85},
             {10.59,3.16},{10.41,7.24},{9.18,10.06},{4.38,10.19},{1.38,14.04},
             {-6.26,13.19},{-6.7,6.33},{-9.3,2.14}},a.skin,rim,.84);
    if(a.beard!=2){
        double h=a.beard==1?13.86:a.beard==3?10.51:16.94;
        Stroke chin({-9.88,-7.04});
        chin.L({-1.4,-5.33}).L({-.91,1.16}).Q({3.4,8.49},{10.53,7.77},4)
            .L({7.9,h}).Q({-4.33,9.41},{-9.93,4.44},4);
        paint(chin,hair);
    }else paint({{-9.88,-7.04},{-.91,-5.33},{-1.81,3.33},{-10.11,3.41}},hair);
    disk({-.77,.28},2.46,a.skin,tea,.63);
    line({4.16,-1.84},{8.43,-1.96},ivory,2.14);
    disk({6.96+.42*e.gaze,-1.85},1.24,soot);
    line({3.31,-3.83-e.brow},{8.51,-4.38-e.brow},hair,1.13);
    if(e.awake<.37)line({3.3,-1.88},{8.71,-1.88},walnut,1.52);
    jet({10.07,4.01},{8.23,3.1},{4.31,4.37-.41*e.smile},hair,1.37,.42,3);
    line({7.41,5.43-.77*e.smile},{10.99,5.76},e.smile>.18?0xffdfba:0x743029,.88);
    double puff=rnd(a.id,142);
    C wrap=a.cap;
    Stroke cap({-10.33,-3.55});
    cap.Q({-16.24,-11.84},{-7.64,-16.37-1.3*puff},4)
       .Q({3.72,-22.61-1.84*puff},{10.69,-14.74},5)
       .Q({13.57,-10.47},{10.2,-6.64},3)
       .Q({.33,-8.47},{-10.33,-3.55},4);
    paint(cap,wrap,rim,.87);
    jet({-11.09,-8.01},{-3.68,-13.74},{10.51,-11.85},shade(wrap,.58),1.45,.42,5);
    jet({-8.33,-14.42},{2.41,-15.44},{9.44,-7.83},shade(wrap,.73),1.23,.54,5);
    line({-9.27,-5.41},{6.63,-9.49},a.trim,.82);
    disk({5.67,-10.41},1.39,gilt,walnut,.49);
}
inline void lightLeg(const Dress& a,const Stance& p,int k,int d){
    const Step& s=p.foot[k];
    P thigh=p.hip+P{k?-2.71:1.64,.37};
    C cotton=k?a.pants:shade(a.pants,.77);
    if(d<-2){
        line(thigh+P{.14,21.32},s.ankle,cotton,10.81);
        line(s.ankle,s.sole+P{12.61,-3.11},0x4a2b28,7.15);return;
    }
    if(d<-1){
        line(thigh,s.knee,cotton,13.12);line(s.knee,s.ankle,cotton,9.13);
        line(s.sole+P{-1.84,-4.1},s.sole+spin({13.78,-3.11},s.tilt),0x5e372a,6.34);
        return;
    }
    P u=(s.knee-thigh).unit().perp(),v=(s.ankle-s.knee).unit().perp();
    Stroke trouser({thigh+u*8.13,s.knee+u*6.29,mix(s.knee,s.ankle,.51)+v*5.26,s.ankle+v*4.12,
                   s.ankle-v*4.21,mix(s.knee,s.ankle,.41)-v*5.74,s.knee-u*6.47,thigh-u*8.14});
    paint(trouser,cotton,walnut,.75);
    jet(s.knee+v*4.18,mix(s.knee,s.ankle,.37)+v*4.76,s.ankle+v*2.04,shade(cotton,.66),2.36,.7,4);
    P w=s.sole+spin({16.84,-3.63},s.tilt);
    line(s.ankle+P{-1.77,.28},w,walnut,6.36);
    line(s.ankle+P{-2.4,.31},w,0x995131,4.29);
    line(w,w+P{1.61,-2.36},walnut,1.84);
    line(s.ankle+v*4.61-v*8.4,s.ankle+v*3.81,old,1.39);
}
inline void shortArm(const Dress& a,const Reach& r,int d){
    C cloth=r.near?a.coat:shade(a.coat,.79);
    if(d<-2) {
        line(r.root,r.fist,cloth,11.62);return;
    }
    if(d==-1){
        line(r.root,r.hinge,walnut,14.01);line(r.hinge,r.wrist,walnut,11.4);
    }
    line(r.root,r.hinge,cloth,12.31);line(r.hinge,r.wrist,shade(cloth,1.065),9.06);
    if(d==-1){
        P x=(r.wrist-r.hinge).unit(),y=x.perp();
        P a0=mix(r.wrist,r.hinge,.17);
        line(a0-y*4.11,a0+y*4.31,a.trim,1.88);
        line(r.root+x*1.11,r.hinge-x*1.37,shade(cloth,.77),1.83);
    }
    line(r.wrist,r.fist,a.skin,6.33);
}
inline void shortCoat(const Dress& a,const Stance& p,int d,bool seat=false){
    P hips=p.hip,neck=p.body({1.32,-54.41+.55*p.dip}),belt=p.body({0,-10.9});
    if(!seat){
        double dx=16.3*p.gait,spread=max(23.,max(p.foot[0].knee.x,p.foot[1].knee.x)+5.41);
        P lowL=hips+P{-25.3-dx,31.47-.47*dx};
        P lowR=hips+P{spread,32.47-.26*spread};
        P mid=hips+P{1.14,36.04};
        Stroke flare({belt+P{-13.51,-1.13},lowL,mid,lowR,belt+P{12.14,-1.91}});
        paint(flare,a.coat,d==-1?walnut:0,.86);
        if(d>=-2){
            pen({lowL+P{2.62,-4.16},mid-P{0,3.87},lowR+P{-2.61,-3.04}},a.trim,1.71);
            if(d==-1){
                for(int j=1;j<5;j++){
                    P p=j>=3?mix(mid,lowR,(j-2)*.4):mix(lowL,mid,(j-.48)*.469);
                    jet(belt+P{4.3*j-10.15,0},mix(belt,p,.56)+P{1.71,1.82},p+P{0,-4.19},
                        shade(a.coat,.58),.57,2.63,4);
                }
                line(belt-P{6,0},hips+P{-4.79-dx,29.47},a.sash,5.13);
                line(belt-P{5,0},hips+P{.97-dx,27.84},a.scarf,2.59);
            }
        }
    }
    C outline=d==-1?walnut:0;
    P L=neck+P{-12.62,3.31},R=neck+P{12.48,2.01};
    if(d<-2)line(neck+P{-.61,8.01},belt+P{0,4.17},a.coat,29.31);
    else{
        Stroke tunic({belt+P{-12.86,3.91},L,neck-P{.13,3.16},R,R+P{4.72,9.11},belt+P{12.87,3.74}});
        paint(tunic,a.coat,outline,.82);
        if(d==-1){
            jet(R-P{4.11,1.01},neck+P{-12.3,13.64},belt+P{9.,.49},a.trim,1.61,.65,7);
            line(L+P{2.41,7.61},belt-P{9.42,1.89},shade(a.coat,.66),3.26);
            for(int j=1;j<=3;j++)disk(mix(R,belt,.18*j)+P{.03,.3},.78,cream);
        }
    }
    P w=spin({13.27,-1.14},p.twist);
    line(belt-w,belt+w,a.sash,d==-1?10.78:9.84);
    if(d>=-1){
        line(belt-w+P{.06,-4.39},belt+w+P{.04,-4.47},leaf,1.36);
        line(belt-w+P{.16,4.43},belt+w+P{.04,4.37},shade(a.sash,.66),.86);
        disk(belt+P{4.23,-.55},3.08,warmGold,tea,.86);
    }
    line(neck,neck+P{1.51,-8.06},a.skin,12.61);
}
inline void smallShield(P p,double r,const Dress& a,int d){
    C hide=a.id%4==1?0x49332b:a.id%5==3?0x24463c:0x28252b;
    if(d<-2){disk(p,r*.93,hide);disk(p,r*.21,old);return;}
    ellipse(p,r*.846,r,hide,d==-1?walnut:old,d==-1?2.18:1.53);
    if(d==-1){
        ellipse(p,r*.763,r*.92,0,a.trim,1.82);
        arc(p,{r*.677,0},{0,r*.75},2.4,4.19,old,1.13,5);
    }
    if(d==-2)disk(p,r*.29,old);
    else for(int i=0;i<4;i++)disk(p+vec(i*pi*.5+.76)*(r*.46),r*.143,warmGold,tea,.85);
}
inline void scimitar(P p,double angle,double k,int,int d){
    P v=vec(angle)*k,u=v.perp();
    if(d<=-2){
        line(p,p+v*76.-u*14.6,0x4f4140,3.85);
        line(p+v*8.31,p+v*77.-u*14.61,0xd9dcc7,1.86);return;
    }
    Stroke blade({p-u*2.08,p+v*41.12-u*3.61,p+v*63.47-u*10.12,p+v*82.72-u*19.34,
                 p+v*64.3-u*6.01,p+v*41.+u*.3,p+u*2.26});
    paint(blade,0xc2cec5,0x392b30,1.14);
    line(p+v*4.71-u*6.31,p+v*4.71+u*6.31,gold,2.42);
    line(p-v*8.47,p+v*9.,old,3.17);
}
} // namespace muster
