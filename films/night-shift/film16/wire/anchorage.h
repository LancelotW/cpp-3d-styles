#pragma once
#include "chock.h"
namespace wire::rig {

inline void Saddle::stool(){
    // The missing handrail does not support the line. Two sets of cribbing
    // carry it down into broad spreaders, clear of the thin aluminium trim.
    const C timber=0xa7734a,cutEnd=0x754534,light=0xcc9555;
    auto shade=[&](V a,V b,V c,V d,double alpha){
        // Project and clip the cast shape against the three edges of the
        // bevelled corner. Much of the long, raking shadow falls into space.
        V in[12]={a,b,c,d},out[12];
        V sun={f.sun.x*dir,f.sun.y,f.sun.z};
        int n=4;
        for(int j=0;j<n;++j)in[j]-=sun*((in[j].y+1.049)/sun.y);
        for(int k=0;k<3;++k){
            auto distance=[&](V p){
                if(k==0)return -.011-p.x;
                return 1.051-p.x-(k==1?p.z:-p.z);
            };
            int m=0;
            for(int j=0;j<n;++j){
                V from=in[j],to=in[(j+1)%n];
                double u=distance(from),v=distance(to);
                if(u>0.)out[m++]=from;
                if((u>0.)!=(v>0.))out[m++]=mix(from,to,u/(u-v));
            }
            if(m<3)return;
            for(int j=0;j<m;++j)in[j]=out[j];
            n=m;
        }
        for(int i=2;i<n;++i)p.tri(at(in[0]),at(in[i-1]),at(in[i]),C(0x343443,alpha),.034);
    };
    shade({-.025,-.013,.22},{-.025,-.013,-.22},{-2.17,-.013,-.22},{-2.17,-.013,.22},.42);
    auto brace=[&](double x,double y,double bx,double by,double z,double width,C ink){
        V a=at(x,y,z),b=at(bx,by,z),n=norm(cross(Z,b-a))*(.49*width),v=Z*(.33*width);
        p.quad(a+n+v,a-n+v,b-n+v,b+n+v,ink);
        p.quad(a+n-v,a-n-v,b-n-v,b+n-v,ink*.78);
        p.quad(a+n+v,b+n+v,b+n-v,a+n-v,ink*1.21);
        p.quad(a-n+v,b-n+v,b-n-v,a-n-v,ink*.62);
        p.line(a+n+v,b+n+v,width*.069,0xe3b269);
        p.line(a-n+v,b-n+v,width*.092,0x382d2f);
        for(double t:{.058,.941}){
            V q=mix(a,b,t)+v+Z*.003;
            p.dot(q,.0111,0x422e2e,.16);p.dot(q+Y*.0018,.0065,0xb69467,.23);
        }
    };
    for(int k=0;k<2;++k){
        double x=k?-.327:-1.894;
        box({x-.172,-1.05,-.238},{x+.174,-.975,.238},0x966b4d,cutEnd,0x714e3c);
        box({x-.151,-.976,-.232},{x+.144,-.956,.232},0xb59e76,0x49433e,0x574c42);
        box({x-.123,-.226,-.207},{x+.157,-.142,.207},light,cutEnd,0x774b33);
        for(double z:{-.15,.15}){
            double z1=z-.048,z2=z+.048;
            shade({x-.076,-.965,z},{x+.076,-.965,z},{x+.076,-.2,z},{x-.076,-.2,z},.43);
            box({x-.075,-.959,z1},{x+.078,-.219,z2},light,cutEnd,timber);
            mark({x+.063,-.941,z2+.001},{x+.063,-.232,z2+.001},.0111,0xddad68);
            mark({x-.071,-.96,z2+.002},{x-.071,-.229,z2+.002},.0156,0x543637);
            for(int i=0;i<4;++i)cut({x-.056+i*.035,-.922,z2+.001},
                {x-.049+i*.035,-.274+.22*random(i,k),z2+.001},
                .0078,.0018,C(0x573336,.57));
            for(double y:{-.904,-.28}){
                box({x-.083,y-.029,z1-.007},{x+.084,y+.029,z2+.008},
                    0xb9aa8e,0x413d3f,0x565359);
                p.dot(at(x+.002,y,z2+.012),.0193,0x282635);
                p.dot(at(x+.002,y+.004,z2+.014),.0131,0xc1a36f);
            }
            for(int j:{-1,1})p.dot(at(x+.113*j,-.952,z),.0202,0x443a3a);
        }
    }
    for(double z:{-.179,.179}){
        brace(-1.892,-.899,-.295,-.266,z,.084,0x8e6441);
        brace(-1.869,-.253,-.336,-.892,z*.713,.061,0x764a36);
    }
    // Three galvanised clips on the standing part. The heavy line turns
    // over its shoe and is seized back by the two bolted eyes at deck level.
    for(int i=0;i<3;++i){
        double x=-1.617-i*.19;
        box({x-.032,-.017,-.052},{x+.032,-.007,.052},0x797369,0x484142,0x37353a);
        for(double z:{-.029,.029}){
            mark({x,-.074,z},{x,.024,z},.012,0x4c4744);
            mark({x,-.015,z},{x,.004,z},.026,0xaa8a5f);
            p.dot(at(x,.024,z),.0081,0x806952);
        }
        for(int j=0;j<12;++j){
            auto turn=[&](int k){double a=pi*k/12;return V{x+std::sin(a)*.002,.021+.016*std::sin(a),.029*std::cos(a)};};
            mark(turn(j),turn(j+1),.013,0x4d4542);
            mark(turn(j)+Y*.004,turn(j+1)+Y*.004,.004,0xedd29e);
        }
    }
    box({-4.662,-1.05,-.206},{-4.07,-.991,.206},0x827463,0x3b3437,0x4d4540);
    box({-4.563,-.993,-.179},{-4.177,-.976,.179},0xb39f7b,0x4c4947,0x4a4440);
    for(double z:{-.119,.119})for(double x:{-4.46,-4.256}){
        p.dot(at(x,-.966,z),.0311,0x453a38);
        p.dot(at(x,-.962,z),.0188,0xdbb77b);
    }
    auto loop=[&](double a){return V{-4.36+.103*std::cos(a),-.982+.124*std::sin(a),.005};};
    for(int j=0;j<16;++j){
        V a=loop(pi*j/16),b=loop(pi*(j+1)/16);
        mark(a,b,.041,0x453f3f);
        mark(a+V{.001,.013,.011},b+V{.001,.013,.011},.0111,0xc2a074);
    }
    V base{-2.195,0,0},head{-4.36,-.872,.007};
    for(int j:{-1,1}){
        V u=base+V{-.043,-.007,j*.014},v=head+V{-.036,-.011,j*.021};
        mark(base,u,.0217,0x272731);
        mark(u,v,.0196,0x302f38);
        cut(u+Y*.005,v+Y*.005,.0051,.0038,0xc3a379);
        mark(v,head,.0197,0x5b534c);
        for(double t:{.26,.321,.819}){
            V a=mix(u,v,t),b=mix(u,v,t+.018);
            mark(a,b,.063,0x413c3d);
            mark(a+Y*.014,b+Y*.014,.0211,0xa47f55);
        }
    }
}

// The line used to bring the wire across. It is a single rope rather than
// stacked ellipses. Each turn rests on the one below and the tail falls
// over the far edge of the timber. The working hand has left a waxed end.
inline void Saddle::hemp(){
    V centre{-.377,-.0083,-.147};
    if(!p.visible(at(centre),.336))return;
    int turns=5;
    auto coil=[&](double t){
        double a=t*tau-2.08;
        double r=.0064*std::sin(t*1.3)+.004*std::sin(3*a+1.7*t);
        double x=(.124+r)*std::cos(a)-.007*std::sin(1.81*t);
        double z=(.0495+.56*r)*std::sin(a)+.0023*std::sin(2*a-.41*t);
        double y=.00881*t+.0013*std::sin(2*a+.73*t)+.0008*std::sin(7*a);
        return centre+V{x,y,z};
    };
    auto rope=[&](double t){
        if(t<turns)return coil(t);
        double u=t-turns,v=1.-u;
        V a=coil(turns),b=a+V{.085,.0007,-.016},c={-.287,-.024,-.240},d={-.358,-.158,-.231};
        return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);
    };
    // The red whipping comes back into view when we rise above the roof.
    // Hold every bend in place while the fibres merge into a single stroke.
    constexpr int count=988;
    double detail=smooth(163.,294.,scale);
    double phase=0;
    V last=rope(0.);
    V normal=Y;
    for(int j=1;j<=count;++j){
        double t=(turns+1.)*j/count;
        V q=rope(t),d=norm(q-last);
        double len0=len(q-last);
        double angle=phase+tau*len0/.0396;
        V n=norm(normal-d*dot(d,normal));
        V b=cross(d,n);
        if(abs(n.y)<.51&&d.y>-.45)n=norm(Y-d*d.y);
        normal=n;
        V u=at(last),v=at(q);
        C brown(0x584039);
        if(p.visible((u+v)*.5,.025)){
            // A shallow dropout under the lowermost turn.
            if(t<1.08&&q.z>-.209){
                V from=last,to=q;from.y=to.y=-.01382;
                mark(from,to,.0145,C(0x472c33,.63),.33);
                mark(from+Z*.004,to+Z*.004,.0031,C(0x402733,.52),.38);
            }
            double shade=occlusion.shade((u+v)*.5);
            double high=smooth(.26,4.43,t);
            bool wax=t>5.802;
            p.line(u,v,.0105,wax?C(0x582b28):brown,.01);
            if(detail<1.){
                C lit=wax?C(0xce7944):mix(C(0xb57f46),C(0xe7ad68),.46+.53*high);
                p.line(u+Y*.003,v+Y*.003,.0067,lit.alpha(1.-detail),.017);
            }
            if(detail>0.){
                for(int h=0;h<3;++h){
                    double aa=phase+tau*h/3.,ab=angle+tau*h/3.;
                    V g=n*std::cos(aa)+b*std::sin(aa),m=n*std::cos(ab)+b*std::sin(ab);
                    V A=at(last+g*.00261),B=at(q+m*.00261);
                    double light=sat(.37+.45*(g.y*.55+g.z*.82)+.18*high-.49*shade);
                    C twine=mix(C(0x78512d),C(0xf4cb83),light);
                    if(wax)twine=mix(C(0x6e302b),C(0xd87640),light);
                    p.line(A,B,.00513,twine.alpha(detail),.014);
                    p.taper(at(last+g*.0046),at(q+m*.0046),.00049,.00089,
                        C(wax?0xffb865:0xffe4a6,detail*(.32+.59*light)),.059);
                    if(j%7==0&&h==j%3){
                        V out=at(q+m*(.0052+.0022*random(j,54))+d*.003);
                        p.taper(B,out,.00064,.00005,C(0xffe3ab,.75*detail),.14);
                    }
                }
            }
        }
        last=q;phase=angle;
    }
    // Two little turns of red whipping, crossing the front of the heap.
    for(int j=0;j<3;++j){
        auto atBand=[&](double a){
            return V{-.428+.0026*j+.0018*std::sin(a),.016+.0265*std::cos(a),-.101+.012*std::sin(a)};
        };
        for(int k=0;k<18;++k){
            V a=atBand(k*tau/18),b=atBand((k+1)*tau/18);
            mark(a,b,.00301,0x703527,.075);
            mark(a+V{.0002,.0007,.0008},b+V{.0002,.0007,.0008},.0014,0xd57341,.092);
        }
    }
}
}
