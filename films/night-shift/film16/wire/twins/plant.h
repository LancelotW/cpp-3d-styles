#pragma once
#include "gallery.h"

namespace wire::twins {
inline void Roofer::railing(Basis a,double width,double h,C paint)const{
    if(!shadow&&!window(s.f,a.p(0,h*.5,0),a.u*(.5*width),Y*(.5*h+.1),a.w*.155))return;
    int n=max(1,int(ceil(width/1.813)));
    for(int i=0;i<=n;i++){
        double u=(i/double(n)-.5)*width;
        pipe(a.p(u,0),a.p(u,h),.041,paint);
        box(a,{u,.042,0},{.139,.083,.116},C(0x675c55),.85,.46,false);
    }
    for(double y:{.513*h,h})pipe(a.p(-.5*width,y),a.p(.5*width,y),.042,paint);
    box(a,{0.,.055,-.012},{width,.083,.024},dark(paint,.22),.86,.47);
}
inline void Roofer::fan(Basis a,double r,double phase)const{
    if(!shadow&&!s.seen(a.o,r+.38))return;
    if(shadow){
        box(a,{0,.147,0},{r*1.78,.287,r*1.78},oil);
        return;
    }
    double d=s.scale(a.o)*r;
    bool near=d>12.1;
    V y0=a.p(0,.007,0),y1=a.p(0,.226,0);
    int n=near?28:14;
    s.tube(y0,y1,r,C(0x54575e),n);
    s.plate(y1+Y*.005,a.u*r*.923,a.w*r*.923,0x303645,n);
    if(s.eye.y<y1.y||d<4.61)return;
    auto p=[&](double angle,double k,double h){
        return a.p(cos(angle)*k*r,.226+h,sin(angle)*k*r);
    };
    // Four wide blades under steel mesh. Motion barely stirs the black.
    for(int j=0;j<4;j++){
        double q=j*pi*.5+phase;
        V A=p(q-.311,.113,.017),B=p(q+.311,.176,.018);
        V D=p(q+.673,.771,.021),E=p(q+.267,.832,.011);
        c.quad(A,B,D,E,0x383c44,0x565659,0x6e635c,0x454a52);
    }
    if(near){
        for(double k:{.464,.728,.926,1.})for(int i=0;i<n;i++){
            double h=k>.92?.04:.033;
            V A=p(tau*i/n,k,h),B=p(tau*(i+1)/n,k,h);
            c.line(A,B,k>.92?.026:.011,k>.92?nickel:greyPaint,.11);
        }
        for(int i=0;i<16;i++){
            double q=tau*i/16;
            c.line(p(q,.156,.051),p(q,.917,.04),i%4?.009:.025,i%4?slate:zinc,.19);
        }
    }
    s.tube(y1+Y*.032,y1+Y*.137,r*.207,greyPaint,12);
    c.line(y1+Y*.14-a.u*(.21*r),y1+Y*.14+a.u*(.21*r),.024,pewter,.35);
}
inline void Roofer::condenser(Basis a,double width,double height,double depth,int number)const{
    if(!shadow&&!window(s.f,a.p(0,height*.5+.15),a.u*(width*.5+.319),Y*(height*.5+.43),a.w*(depth*.5+.518)))return;
    box(a,{0,.1,0},{width-.32,.202,depth-.229},C(0x484649));
    box(a,{0,.5*height+.082,0},{width,height-.146,depth},C(0x89918c));
    collar(a,0,height+.041,0,width+.113,depth+.121,greyPaint,.104);
    double step=width/number;
    for(int i=0;i<number;i++){
        double x=-.5*width+step*(i+.5);
        fan(a.off(x,height+.122,0),min(.416*depth,.41*step),time*(1.894+.137*i)+2.317*i);
        for(int j:{-1,1}){
            Basis front=a.off(x,.5*height+.084,j*(.5*depth+.006));
            front.w*=j;
            vent(front,step-.153,height-.36,0x76807e,13);
        }
    }
    for(int j:{-1,1}){
        Basis side{a.p(.5*width*j,0,0),a.w,Y,a.u*j};
        for(int k:{-1,1}){
            double u=.271*depth*k;
            V p=side.p(u,.211*height,.256),q=side.p(u,.76*height,.256);
            C paint=k>0?C(0x8c6753):C(0x46636d);
            pipe(p,q,.096,paint);
            pipe(side.p(u,.76*height,0),q,.096,paint);
            pipe(p,side.p(0,.211*height,.256),.096,paint);
            pipe(q-Y*.06,q+Y*.038,.139,zinc);
        }
        box(side,{0,height*.5,.048},{.43,.577,.121},zinc,.93,.64);
    }
}
inline void Roofer::penthouse()const{
    Basis main=t.northward?g:g.spun(pi*.5);
    if(!shadow&&!window(s.f,main.p(0,2.47),main.u*20.14,Y*3.46,main.w*15.739))return;
    // Orthogonal service cores. Expansion gap, gantry, two ranks of
    // machinery and a steel frame holding the lift overruns.
    for(int j:{-1,1}){
        double width=j<0?33.46:30.411,depth=j<0?9.217:9.946;
        double height=(j<0?3.18:2.739)-(t.northward?0.:.264);
        Basis a=main.off(j<0?-.481:1.27,0,j<0?-5.094:4.602);
        shell(a,width,height,depth,j<0?C(0xb4a896):C(0xa9a599),0,t.seed+278*j);
        Basis face{a.p(0,0,depth*.5*j),a.u,Y,a.w*j};
        for(int k:{-1,1}){
            Basis end{a.p(width*.5*k,0,0),a.w,Y,a.u*k};
            vent(end.off(-2.119,.57*height,.023),2.878,height*.591,zinc,16);
            vent(end.off(1.354,.57*height,.023),2.801,height*.591,zinc,16);
            ladder(end.off(3.746,0,.008),.57,height+.109,.227,false);
            for(int e=0;e<3;e++){
                double x=(e*4.93+2.243)*k;
                vent(face.off(x,.522*height,.012),3.927,height*.623,basecoat,16);
                if(e==1)lamp(face.off(x,.949*height,.009),false);
            }
        }
        Basis top=a.off(0,height+.104,0);
        // Parapet, guard and transverse ventilator pipes.
        railing(top.off(.361,.0,j*depth*.392),width-1.619,.963,C(0x6a6d6c));
        for(int k:{-1,1}){
            Basis rail=top.off(k*(width*.5-.58),0,0).spun(.5*pi);
            railing(rail,depth*.756,.963,C(0x77736a));
        }
        double y1=.307;
        for(int i=0;i<3;i++){
            double z=(i*.338+1.373)*j;
            V p=top.p(-width*.427,y1,z),q=top.p(width*.43,y1,z);
            pipe(p,q,i==1?.176:.142,i==0?C(0x827b70):C(0x696969));
            for(int k:{-1,1}){
                V j=k<0?p:q;
                pipe(j,j-Y*.326,.141,C(0x676568));
            }
        }
        for(int i=-3;i<=3;i++){
            box(top,{i*4.11,.106,1.671*j},{.151,.196,1.166},C(0x655b54));
            if(i%2){
                V k=top.p(i*4.11,.244,1.706*j);
                brace(k+top.u*.051+top.w*.61,k+top.u*.052-top.w*.59,.094,.064,tar,Y);
            }
        }
        for(int f=-2;f<=2;f++){
            double x=f*5.877;
            Basis box0=top.off(x,.0,-j*.917);
            double h=f==0?1.391:.876;
            if(f==0&&t.northward)continue;
            box(box0,{0,.5*h,0},{4.506,h,2.309},j<0?C(0x999183):C(0x948b7d));
            collar(box0,0,h+.036,0,4.628,2.409,zinc,.061);
            for(int i:{-1,1}){
                Basis f0=box0.off(0,.528*h,i*1.17);
                f0.w*=i;
                vent(f0,3.989,.7*h,0x8a8b85,7);
            }
        }
    }
    // New footings before there was a mast. A low steel grillage, its
    // red primer still visible where the spanners rubbed the enamel off.
    if(t.northward){
        Basis a=main.off(-.482,3.284,-.617);
        for(int i:{-1,1}){
            box(a,{0,.125,i*1.84},{6.947,.193,.322},oxide);
            box(a,{i*2.51,.316,.0},{.318,.232,4.583},oxide);
            for(int j:{-1,1}){
                V P=a.p(i*2.489,.291,1.838*j),Q=a.p(i*1.854,1.672,1.312*j);
                brace(P,Q,.18,.234,C(0x675751),a.w);
                V B=a.p(-i*2.489,.291,1.838*j),V0=a.p(i*2.489,.291,-1.838*j);
                brace(B,Q,.091,.084,C(0x79574b),a.w);
                brace(V0,Q,.083,.072,C(0x6d534a),a.u);
                box(a,{i*2.489,.29,1.838*j},{.721,.199,.764},slate);
            }
            box(a,{.0,1.687,1.303*i},{4.14,.174,.207},oxide);
            box(a,{1.852*i,1.687,.0},{.181,.18,2.761},oil);
        }
        if(!shadow){
            V P=a.p(0,1.677),Q=P+Y*.322;
            s.tube(P,Q,1.239,C(0x896e5f),16);
            s.plate(Q+Y*.011,a.u*.994,a.w*.994,0x4b4649,16);
            for(int i=0;i<13;i++){
                double u=tau*i/13;
                V pin=Q+(a.u*cos(u)+a.w*sin(u))*1.148;
                pipe(pin,pin+Y*.086,.072,oxide);
            }
        }
    }
    for(int i=0;i<3;i++){
        condenser(main.off(-10.17+i*9.66,0,-12.733),7.133,1.688,2.974,3);
        condenser(main.off(-9.821+i*9.838,0,12.356),7.597,2.014,2.953,3);
    }
}
inline void Roofer::skylights()const{
    // Exhaust slots with a wide rain cap. Each corner gets its own small
    // variation of the same catalogue parts, differently caught in light.
    for(int j:{-1,1})for(int i=0;i<4;i++){
        double u=-17.01+11.23*i;
        R r(i+t.seed,j+13);
        double w=1.56,d=1.893,h=r(1.09,1.438);
        Basis a=g.off(u,0,j*20.635);
        if(shadow||s.seen(a.p(0,.674),2.437)){
            box(a,{0,.077,0},{w+.18,.157,d+.17},C(0x655f5a));
            box(a,{0,h*.5+.067,0},{w,h-.111,d},C(0x87877d));
            collar(a,0,h+.083,0,w+.227,d+.213,zinc,.157);
            for(int k:{-1,1}){
                Basis f{a.p(w*.501*k,h*.53+.09,0),a.w,Y,a.u*k};
                vent(f,d-.233,h*.64,C(0x978d7a),8);
            }
            if(i%2){
                Basis f{a.p(0,h*.53+.09,d*.501*j),a.u,Y,a.w*j};
                vent(f,w-.188,h*.693,C(0x8b8575),8);
            }
        }
        Basis k=g.off(j*21.17,0,u);
        if(!shadow&&!s.seen(k.p(0,.73,0),2.593))continue;
        double z=3.14;
        box(k,{0,.227,.0},{1.328,.456,z},C(0x665e57));
        box(k,{0,.648,0},{1.213,.431,z-.052},basecoat);
        collar(k,0,.896,0,1.39,z+.069,zinc,.107);
        for(int m:{-1,1}){
            Basis f{k.p(m*.617,.614,0),k.w,Y,k.u*m};
            vent(f,2.876,.441,greyPaint,5);
        }
        for(int m:{-1,1}){
            V p=k.p(.0,1.012,m*.699),q=p+Y*r(.241,.379);
            pipe(p,q,.208,basecoat);
            box({q},{0.,.027,0.},{.317,.076,.323},zinc);
        }
    }
}
} // namespace wire::twins
