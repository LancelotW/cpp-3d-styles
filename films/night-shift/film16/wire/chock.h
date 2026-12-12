#pragma once
#include "casting.h"

namespace wire::rig {
// Local +X goes out from a tower over the gulf. All working dimensions
// here are in metres. The shoulder of the saddle itself is at y = 0.
struct Saddle {
    Canvas& p;
    const Frame& f;
    const Cast& occlusion;
    bool north;
    double dir;
    V o;
    double scale;
    Saddle(Canvas& p,const Frame&f,const Cast& c,bool n):p(p),f(f),occlusion(c),north(n),
        dir(n?-1:1),o(n?V{span,northRise,0}:V{}),scale(f.cam.focal/max(.1,len(f.cam.eye-o))){}
    V at(double x,double y,double z)const{return o+V{x*dir,y,z};}
    V at(V v)const{return at(v.x,v.y,v.z);}
    void box(V a,V b,C t,C x,C z){
        V u=at(a),v=at(b);
        if(dir<0)std::swap(u.x,v.x);
        p.box(u,v,t,x,z);
    }
    void mark(V a,V b,double w,C c,double bias=.16){
        p.line(at(a),at(b),w,c,bias);
    }
    void cut(V a,V b,double w,double h,C c,double bias=.28){
        p.taper(at(a),at(b),w,h,c,bias);
    }
    void drawBolt(double x,double z,double angle){
        // A loose washer and a hammered hexagonal nut with the last few
        // turns of the threaded stud above it. Each one turned by hand.
        constexpr double y=-.01165;
        auto v=[&](double a,double r,double h){
            return at(x+r*std::cos(a),y+h,z+r*std::sin(a));
        };
        V root=at(x,y+.000014,z);
        double r=.021+std::sin(angle+z)*.0017;
        // The long shadow across the plate belongs to the height of the nut.
        V D=-f.sun+Y*f.sun.y;
        V shadow=root+D*(.0127/f.sun.y);
        V W=norm(cross(D,Y))*.0123;
        C violet(0x2d2940,.48);
        p.quad(root-W,root+W,shadow+W,shadow-W,violet,.04);
        for(int j=0;j<30;++j){
            double a=j*tau/30,b=(j+1)*tau/30;
            double L=sat((std::sin(a)-dir*.29*std::cos(a))*.56+.45);
            p.tri(root,v(a,r+.0017,.0003),v(b,r+.0018,.0003),0x493e3c,.08);
            p.quad(v(a,r,.0003),v(b,r,.0003),v(b,r,.0027),v(a,r,.0027),
                mix(C(0x2a292d),C(0x906134),L));
            p.tri(root+Y*.0028,v(a,r,.0027),v(b,r,.0027),mix(C(0x9a7547),C(0xe5c988),L),.13);
            p.line(v(a,r-.0009,.00291),v(b,r-.0009,.00288),.00108,
                mix(C(0xc89b64),C(0xffefc7),L),.18);
            p.line(v(a,r*.74,.00284),v(b,r*.74,.00284),.00132,0x725238,.16);
            p.line(v(a,r*1.04,.0019),v(b,r*1.04,.0019),.00051,C(0x271e22,.82),.19);
        }
        for(int j=0;j<6;++j){
            double a=j*tau/6+angle,b=(j+1)*tau/6+angle;
            double L=sat(.58*std::sin(a+pi/6)-.22*dir*std::cos(a+pi/6)+.47);
            C side=mix(C(0x473137),C(0xbb8c50),L);
            C top=mix(C(0xc59c64),C(0xffe3a9),.14+.62*L);
            V a0=v(a,.01467,.0029),b0=v(b,.01467,.0029),
                a1=v(a,.0143,.01095),b1=v(b,.0143,.01095);
            V a2=v(a,.01277,.01288),b2=v(b,.01277,.01288);
            p.quad(a0,b0,b1,a1,side);
            p.quad(a1,b1,b2,a2,mix(side,C(0xffebbd),L*.7+.17));
            p.tri(a2,b2,root+Y*.01288,top);
            p.line(a0,b0,.00077,0x392a29,.17);
            p.line(a0,a1,.00044,mix(C(0x312a2d),C(0xffce80),L*.81),.18);
            p.line(a2,b2,.00074,mix(C(0x7c5a42),C(0xfff0c5),L*.81),.23);
            if(j%2==0)p.taper(mix(a0,b1,.6),b1,.0001,.00081,C(0x292333,.64),.31);
        }
        for(int j=0;j<18;++j){
            double a=j*tau/18,b=(j+1)*tau/18;
            double L=.46+.43*std::sin(.5*(a+b));
            auto ring=[&](double h,double r,C c,double k){
                p.tri(root+Y*h,v(a,r,h),v(b,r,h),c,k);
            };
            ring(.013,.0093,0x443638,.16);
            p.quad(v(a,.00781,.0129),v(b,.00781,.0129),v(b,.00781,.0158),v(a,.00781,.0158),
                mix(C(0x242433),C(0x82614b),L));
            p.line(v(a,.00788,.0144),v(b,.00788,.0144),.00058,C(0xf2d5a4,L),.17);
            ring(.0158,.00784,0xb79e7e,.18);
            p.line(v(a,.00782,.0157),v(b,.00782,.0157),.00074,mix(C(0x5c4742),C(0xffeabd),L),.25);
        }
        p.line(v(angle+.19,.0049,.01586),v(angle+pi+.13,.0046,.01586),.00117,0x4e4543,.21);
        p.line(v(angle+.31,.0051,.01592),v(angle+pi+.07,.004,.01592),.00039,0xfce2b0,.32);
    }
    void steel(){
        constexpr double y=-.01165;
        const V side[]={{-.157,y,-.214},{-.142,y,-.230},{-.003,y,-.230},
            {.010,y,-.217},{.010,y,.213},{-.004,y,.230},{-.145,y,.230},{-.157,y,.215}};
        Face plate{occlusion,o,dir,0.,0,{}};
        V centre=at(-.071,y,0.);
        for(int j=0;j<8;++j){
            V a=at(side[j]),b=at(side[(j+1)%8]);
            V drop=Y*.0307;
            p.quad(a,b,b-drop,a-drop,j==4?0x494042:0x373639);
            p.facet(centre,a,b,Face::metal,&plate);
            p.line(a,b,.00231,0x333034,.17);
            p.line(mix(a,b,.093)+Y*.00073,mix(a,b,j%2?.71:.85)+Y*.00091,
                .00133,mix(C(0xc3ae8b),C(0xffedb9),j==4?.9:.41),.22);
            p.line(a-drop,b-drop,.0021,0x2b2830,.28);
        }
        // The bands go down the end of the timber and return under it.
        box({-.143,-.185,-.226},{-.087,-.04,.226},0x87867d,0x574c46,0x414048);
        box({-.052,-.166,-.219},{-.008,-.038,.219},0x696969,0x524b44,0x413a39);
        box({-.139,-.188,-.225},{-.012,-.161,.225},0x574f4c,0x312e32,0x433636);
        for(int j:{-1,1}){
            double s=j;
            // A thin burnished channel, clear of the hollow in a leather sole.
            mark({-.156,y+.001,.0128*s},{.009,y+.001,.0128*s},.0043,0x413638);
            mark({-.156,y+.003,.0133*s},{.010,y+.003,.0133*s},.0024,0xb8a890);
            cut({-.156,y+.004,.0133*s},{.007,y+.004,.0133*s},.0014,.00047,0xffefc5);
            mark({-.154,y+.00035,.216*s},{.005,y+.00035,.216*s},.00147,0x3c3539);
            double scuff=smooth(164.,326.,scale);
            if(scuff>0.)for(int i=0;i<145;++i){
                double x=-.152+random(i,97+j)*.148;
                double z=.016+random(i,510-j)*.194;
                double w=.00012+.00064*random(i,196+j);
                double len=.002+.045*random(i,698+j);
                double r=random(i,163+j);
                C c=r>.43?0x35303b:0xffe4ac;
                double X=min(.007,x+len),Z=min(.215,z+(random(i,905)-.55)*len*.39);
                cut({x,y+.00004,s*z},{X,y+.00004,s*Z},w,w*(.05+.27*r),c.alpha(scuff*(.24+.508*random(i,177+j))),.12);
            }
            // Hard crosshatching in the unpolished part of the plate.
            if(scuff>0.)for(int i=0;i<30;++i){
                double x=-.151+i*.00428,w=.00027+.00042*random(i,46);
                double z=(.126+.0037*std::sin(1.6*i))*s;
                cut({x,y+.00006,z},{x+.021,y+.00006,z+.034*s},.00006,w,C(0x241f2b,.34*scuff),.13);
            }
            for(int nut=0;nut<2;++nut){
                double x=nut==0?-.105:-.041;
                drawBolt(x,s*.166,.12+.58*random(nut,483+int(s)));
            }
            mark({-.127,-.045,s*.227},{-.128,-.162,s*.227},.0052,0x956e4d);
            mark({-.095,-.047,s*.227},{-.096,-.173,s*.227},.0022,0xb09d7b);
            p.dot(at(-.116,-.107,s*.228),.0121,0x312c2a);
            p.dot(at(-.116,-.105,s*.230),.0088,0xd7ac6a);
        }
        // An engraved front lip projects a hair beyond the parapet.
        mark({.0096,y-.002,-.217},{.0096,y-.002,.214},.0035,0x2b2b31,.17);
        mark({.0107,y-.001,-.217},{.0107,y-.001,.213},.0016,0xf3dcab,.24);
        mark({.0101,y-.009,-.212},{.0101,y-.009,.209},.0019,0xaa8c69,.16);
        mark({.0101,y-.024,-.215},{.0101,y-.024,.213},.0018,0x231f26,.16);
    }

    void boards(){
        // Coarse thickness under three much paler planks. The camera sees
        // both their long edge and the middle of the face at the start.
        box({-2.197,-.153,-.219},{-.030,-.061,.219},0xba804f,0x573d31,0x805640);
        for(int k=0;k<3;++k){
            double z=-.218+k*.146;
            constexpr double y=-.014;
            C top=k==0?0xc49762:k==1?0xdeb277:0xd5a570;
            box({-2.168,-.062,z},{-.025,-.0143,z+.143},top,0x986343,0x906345);
            Face grain{occlusion,o,dir,z,k,top};
            p.surface(at(-2.168,y,z),at(-.025,y,z),at(-.025,y,z+.143),at(-2.168,y,z+.143),Face::fir,&grain,.042);
            mark({-2.168,y,z+.143},{-.034,y,z+.143},.00291,0x553927,.13);
            mark({-2.160,y+.00035,z+.1411},{-.032,y+.00035,z+.1411},.00163,0xffda95,.20);
            mark({-2.160,y,.001+z},{-.034,y,.001+z},.0018,0x79513e,.19);
            double fibre=smooth(105.,223.,scale);
            if(fibre>0.)for(int i=0;i<235;++i){
                double x=-.152-random(i,87+k)*1.631;
                double q=z+.005+random(i,54-k)*.135;
                double l=.011+random(i,638+k)*.40;
                double h=.00009+.00124*random(i,391+k);
                double slant=(random(i,146)-.5)*.010;
                C c=i%7==2?0xffedb3:(i%3==1?0x5e3830:0x965437);
                c=c.alpha(fibre*(.21+.46*random(i,620)));
                V a{x,y+.00014,q},b{x-.59*l,y+.00014,q+slant+.0019*std::sin(.79*i)},
                    d{x-l,y+.00014,q+slant*.21};
                cut(a,b,h*.16,h,c,.19);cut(b,d,h,.000015,c,.19);
            }
        }
        // Dark, splintering patch at the near edge. Three short crooked cuts
        // in the grain pick up the violet of the metal.
        for(int k=0;k<3;++k){
            double x=-.258+.031*k,z=.039+.0029*k;
            for(int j=0;j<4;++j){
                double nx=x-.027-.012*random(j,431+k),nz=z-.004+.008*random(j,27+k);
                cut({x,-.01384,z},{nx,-.01384,nz},.0003,.0012,C(0x402735,.81),.32);
                cut({x,-.01391,z+.0011},{nx,-.01391,nz+.0011},.0011,.00014,C(0xffddab,.9),.37);
                x=nx;z=nz;
            }
        }
        // End grain under the tongue.
        mark({-.026,-.063,-.218},{-.026,-.063,.216},.0061,0x583e31);
        for(int i=0;i<29;++i){
            double z=-.207+i*.0148;
            cut({-.024,-.062,z},{-.024,-.019,z+.0019},.001,.0027,C(0x442d28,.71));
        }
        for(double z:{-.218,.218}){
            mark({-2.191,-.061,z},{-.041,-.061,z},.0054,0x45312c);
            mark({-2.191,-.066,z},{-.041,-.066,z},.0034,0xd69e5c);
            mark({-2.191,-.151,z},{-.041,-.151,z},.0056,0x372734);
            double grain=smooth(36.,79.,scale);
            if(grain>0.)for(int j=0;j<97;++j){
                double x=-.14-1.61*random(j,87);
                double y=-.070-.068*random(j,145);
                cut({x,y,z*1.009},{x-.026-.34*random(j,56),y+.013*random(j,169)-.006,z*1.009},
                    .00081,.0044*random(j,627),C(j%5?0x3f292c:0xe5b178,.64*grain));
            }
        }
    }
    void stool();
    void hemp();
    void draw(){
        if(!p.visible(o-2.35*dir*X-Y*.49,2.79))return;
        stool();
        if(p.visible(o-X*dir-Y*.051,1.31)){
            boards();steel();
            if(!north)hemp();
        }
    }
};
}
