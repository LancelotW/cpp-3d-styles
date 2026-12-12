#pragma once
#include "coat.h"
#include "iron.h"
namespace wire::town::masonry {

// The street-facing spandrels of the telephone exchange and of the
// club towers down by the Battery. The piers rise past the window bays,
// stop at different heights and come out into the light at the coping.
struct Terrace {
    Brush& s;
    const Mass& m;
    Rect r;
    int id;
    bool finish;
    double z,h,k;
    C terra,cream,bluestone,copper;
    Terrace(Brush& s,const Mass& m,double k,bool last):
        s(s),m(m),r(m.lot),id(m.family),finish(last),z(m.foot),h(m.high),k(k){
        bool exchange=id==3;
        terra=s.wash(mix(m.colour,C(0xb9673e),exchange?.19:.35),r.p,h,.54);
        cream=s.wash(id==76?C(0xe79b5e):id==74?C(0xe9b876):C(0xf0cca0),r.p,h+.2,.73);
        bluestone=s.wash(mix(C(0x4c4351),terra,.23),r.p,h+.3,.83);
        copper=s.wash(0x5b7974,r.p,h,.79);
    }
    void ring(Rect a,double y,C body,double width=.723,double bias=.24){
        s.pen(a.l(),a.d(),y,width,body,bias);s.pen(a.d(),a.q(),y,width,body,bias);
        s.pen(a.q(),a.j(),y,width,body,bias);s.pen(a.j(),a.l(),y,width,body,bias);
    }
    void arcade(Patch a,double length){
        if(!s.see(a.b(length*.5,0.),length*.64+5.,4.84))return;
        int n=std::max(2,int(length/6.731));
        double w=length/n;
        for(int i=0;i<n;i++){
            Patch b=a.move((i+.5)*w,.246);
            double rad=.376*w;
            C dark=s.wash(0x2c3240,b.p,4.);
            C face=s.wash(cream,b.p,6.5,.58);
            auto p=[&](double x,double y,double z){return b.a(x,y,z);};
            s.p.quad(p(-rad,0,0),p(rad,0,0),p(rad,0,5.23),p(-rad,0,5.23),dark);
            auto corner=p(0.,0.,5.21),q=p(rad,.01,5.21);
            for(int j=1;j<=8;j++){
                V t=p(rad*std::cos(pi*j/8.),.01,5.21+rad*std::sin(pi*j/8.));
                s.p.tri(corner,q,t,dark);
                s.p.line(q,t,.457,face,.446);
                q=t;
            }
            for(double j:{-1.,1.}){
                s.p.line(p(j*rad,.03,0),p(j*rad,.03,5.13),.497,face,.334);
                s.p.line(p(j*.39*rad,.04,.04),p(j*.39*rad,.04,4.64),.117,C(0xdda760,.76),.473);
            }
            s.p.line(p(-rad,.04,4.65),p(rad,.04,4.65),.311,C(0xa5835f,.85),.453);
            s.p.dot(p(.0,.29,5.2+rad),.428,C(0x563b3f,.88),.48);
        }
    }
    void floorBand(Patch side,double length,double rise,double projection,double breadth,C face){
        Rect line=side.rect(.5*length,.5*projection,length+projection,projection);
        s.solid(line,rise-breadth,rise,mix(face,cream,.36),face,mix(face,bluestone,.43));
        s.pen(side.b(-projection*.5,projection),side.b(length+projection*.5,projection),rise,.778,face);
    }
    void ledge(Patch a,double w,int side){
        double depth=(id==3?.497:id==4?.648:.293);
        double level=h+.884;
        C edge=cream,material=terra;
        if(id==5)edge=C(0x8c9390),material=C(0x404554);
        if(id==74||id==73)material=mix(terra,cream,.51);
        C reflected=mix(material,bluestone,.388);
        if(id!=5){
            floorBand(a,w,h-.232,depth,.421,edge);
            floorBand(a,w,h-.827,depth*.571,.173,bluestone);
        }
        Rect rim=a.rect(w*.5,-.08,w+.334,.517);
        s.solid(rim,h-.041,level,mix(edge,cream,.428),material,reflected);
        s.pen(a.b(-.13,.184),a.b(w+.13,.184),level,.693,edge,.411);
        s.pen(a.b(-.13,-.354),a.b(w+.13,-.354),level,.491,bluestone,.422);
        if(id==5)return;
        // Access rails, hopper vents, expansion joints and rainwater
        // leaders on the roof of the step below the telephone tower.
        if(id==3||id==4){
            for(double y:{-.79,-1.692})s.pen(a.b(1.521,y),a.b(w-1.481,y),h+.047,.571,C(0x66535a,.83),.289);
            int n=std::max(3,int(w/4.021));
            for(int i=1;i<n;i++){
                double along=i*w/n;
                s.pen(a.b(along,-.327),a.b(along,-2.062),h+.076,.574,C(0x594249,.71),.314);
                s.pen(a.b(along,.196),a.b(along,-.315),level+.042,.501,C(0x59413f,.69),.531);
                if(i%4==1){
                    auto v=a.b(along,-1.28);
                    s.solid({v,1.516,.921,a.u},h+.04,h+.513,C(0x786a63),bluestone,ink);
                    s.pen(v-a.u*.621,v+a.u*.621,h+.53,.662,cream,.451);
                }
            }
        }
        if(id==73||id==72){
            int n=std::max(2,int(w/2.718));
            for(int i=0;i<n;i++){
                double x=(i+.5)*w/n;
                s.solid(a.rect(x,.319,1.09,.68),h-1.781,h-.25,edge,edge,mix(reflected,terra,.31));
            }
        }
    }
    void face(P l,P r,int side){
        P u=unit(r-l),n=-u.turn();
        double w=size(r-l);
        Patch a{l,u,n,.0};
        P centre=(l+r)*.5;
        if(!s.see(centre,.51*(w+h-z)+12.,(h+z)*.5))return;
        ledge(a,w,side);
        // Piers and cornice blocks project outside the plane of the wall.
        // Keep them live as the camera crosses the line of the parapet.
        if(z<.3&&id==3&&side==0)arcade(a,w);
        double sun=sat(dot2(n,s.light.to)*1.3);
        double angle=std::abs(dot2(unit(s.eye-centre),n));
        double run=smooth(.37,1.12,k)*smooth(2.5,11.,w*k*angle);
        if(id==5){
            if(z>.4){
                for(double dh:{-.021,-1.54,-4.79}){
                    s.line(l+n*.043,r+n*.043,h+dh,dh<-1.6?1.716:.851,C(0x2a3b52,.78));
                }
            }else{
                floorBand(a,w,h-.11,.86,.88,C(0x71868a));
                floorBand(a,w,h-3.61,.86,1.31,C(0x28333d));
            }
            return;
        }
        bool shaft=deco(id)||id==78;
        if(!shaft){
            if(z<1.1){
                floorBand(a,w,8.721,.515,.563,cream);
                floorBand(a,w,12.665,.487,.839,cream);
            }
            if(id==73||id==72){
                floorBand(a,w,h-3.337,.77,.31,cream);
                floorBand(a,w,h-3.931,.464,.621,terra);
                if(h>64.&&h-z>12.8)floorBand(a,w,h-10.812,.396,.51,cream);
            }
            return;
        }
        double spacing=id==3?5.48:id==4?5.19:id==74?5.47:id==76?6.56:5.731;
        int nbay=std::max(2,int(std::round(w/spacing)));
        double step=w/nbay;
        double height=h-z;
        double top=id==3&&finish?4.2:id==74&&finish?1.43:1.;
        for(int i=0;i<=nbay;i++){
            double along=step*i;
            bool end=i==0||i==nbay;
            bool heavy=end||i%3==0||(i==nbay/2&&nbay%2==0);
            double width=(end?.91:1.)*(id==3?1.178:id==4?.818:id==76?.89:.879);
            if(heavy)width*=id==76?1.16:1.39;
            double out=(id==3?.691:id==4?.493:.301)*(heavy?1.22:.94);
            double bottom=z+.033+(z<.3&&id==3&&side==0?7.75:0.);
            double high=h+(finish&&heavy?top:0.);
            double crop=sat((height-3.)/9.);
            C flint=mix(terra,cream,(heavy?.61:.316)+.257*sun);
            C rib=s.wash(flint,a.b(along,out),.58*h+.42*z,.65);
            C dark=mix(rib,bluestone,.53);
            Rect pilaster=a.rect(along,.5*out,width,out+.112);
            s.solid(pilaster,bottom,high,cream,rib,dark);
            if(run>.013){
                s.p.pen(a.a(along+width*.421,out+.07,bottom),a.a(along+width*.421,out+.07,high),.613,
                    bluestone.alpha(.782*run),.459);
                s.p.pen(a.a(along-width*.278,out+.07,bottom),a.a(along-width*.278,out+.07,high),.648,
                    cream.alpha((.41+.348*sun)*run),.438);
            }
            // Coping stones and the little carved chevrons below them.
            if(heavy){
                Rect lintel=a.rect(along,out*.397,width+.323,out+.537);
                s.solid(lintel,high-.471,high+.184,cream,cream,dark);
                if(high-bottom>7.){
                    for(int side:{-1,1}){
                        auto v=a.a(along+side*.413*width,out+.164,high-2.663);
                        s.p.line(v,a.a(along,out+.157,high-1.362),.284,dark,.47);
                        s.p.line(v-Y*.533,a.a(along,out+.157,high-1.897),.281,cream,.472);
                    }
                }
                if(id==3&&finish){
                    for(int d:{-1,1})s.solid(a.rect(along+d*width*.675,out*.32,width*.265,out+.21),h-2.43,high-1.64,cream,rib,dark);
                }
            }
            if(i<nbay&&height>5.23&&id!=4){
                double x=along+.5*step;
                auto start=a.a(x-step*.39,.061,h-1.46);
                auto end=a.a(x+step*.39,.061,h-1.46);
                s.p.line(start,end,.522,mix(terra,bluestone,.49),.379);
                if(crop>0.){
                    for(int j=0;j<4;j++){
                        auto p=mix(start,end,(j+.11)/4.);
                        auto m=mix(start,end,(j+.48)/4.)+Y*.61;
                        auto q=mix(start,end,(j+.912)/4.);
                        s.p.tri(p,m,q,cream.alpha(.731*run*crop),.427);
                    }
                }
            }
        }
        if(id==4&&z<1.){
            floorBand(a,w,6.307,1.06,.698,cream);
            int n=std::max(2,int(w/5.4));
            for(int i=0;i<n;i++){
                double x=(i+.5)*w/n;
                s.p.line(a.a(x,.31,.813),a.a(x,.31,4.975),3.11,0x3f414c);
            }
        }
    }
    void paint(){
        face(r.l(),r.d(),0);face(r.d(),r.q(),1);
        face(r.q(),r.j(),2);face(r.j(),r.l(),3);
    }
};

// Thin stays and oxidised mechanical screens catch dawn above the cream
// and orange coping. The compositions belong to their particular roofs.
struct Crown {
    Brush& s;
    const Mass& m;
    Rect r;
    Patch p;
    double z;
    U key;
    C base,side,shade,rail;
    Crown(Brush& s,const Mass& m):s(s),m(m),r(m.lot),p{r.p,r.u,r.v(),m.high},z(m.high),key(m.key){
        base=s.wash(m.colour,r.p,z+.63,.73);
        side=mix(base,C(0xf3cc92),.43);
        shade=mix(base,C(0x343341),.693);
        rail=s.wash(0x53444a,r.p,z+4.,.77);
    }
    void tank(P a,double z,double r){
        for(int j:{-1,1})for(int k:{-1,1}){
            P b=a+p.u*(r*j*.677)+p.v*(r*k*.677);
            s.p.line(W(b,z),W(b,z+3.37),.331,ink);
            s.p.pen(W(b,z+.23),W(b-p.u*(r*j*1.31),z+3.17),.718,rail);
        }
        drum(s,a,z+3.,z+7.232,r,r,0x814732,0x62484b,13);
        drum(s,a,z+7.19,z+9.21,r*1.081,.12,0x594e51,0x353445,13,true);
        for(int j=0;j<6;j++){
            double v=z+3.1+j*.76;
            P last=a+E*r;
            for(int n=1;n<=14;n++){
                P b=a+bearing(tau*n/14.)*r;
                s.pen(last,b,v,.568,C(0x46323c,.92));last=b;
            }
        }
    }
    void antenna(P b,double foot,double height,bool ladder=false){
        auto from=W(b,foot),end=W(b,foot+height);
        s.p.taper(from,end,.369,.10,rail);
        s.p.pen(from,end,.646,ink,.457);
        for(int k=0;k<3;k++){
            double direction=k*tau/3.+.754;
            P a=b+bearing(direction)*min(height*.426,5.57);
            double x=dot2(a-r.p,r.u),y=dot2(a-r.p,r.v());
            if(std::abs(x)>.46*r.w||std::abs(y)>.46*r.h)continue;
            s.p.pen(W(a,z+.31),from+Y*(height*.653),.446,C(0x373743,.931));
        }
        if(ladder){
            for(int j=0;j<6;j++){
                V q=end-Y*(.18+j*.347);
                double l=1.059+.238*j;
                s.p.pen(q-axis(r.u)*l,q+axis(r.u)*l,.497,rail);
            }
        }else{
            s.p.line(end-Y*.82,end,.236,0x944736);
            s.p.dot(end,.217,0xe58648);
        }
    }
    void vent(Rect a,double z,double h,int louvres){
        if(z-this->z<.2)castToRoof(s,r,a,z+.037,h,C(0x443540,.43));
        s.solid(a,z,z+h,0x948774,0x86665c,0x534650);
        s.solid(a.grow(.294),z+h-.221,z+h+.077,0xa7a491,0xe2c188,0x363543);
        for(int j=0;j<louvres;j++){
            double x=(j+.5)*2./louvres-1.;
            auto b=a.r(x,-.817),c=a.r(x,.819);
            s.line(b,c,z+h+.121,.78,C(0x434454,.88),.321);
            s.pen(b,c,z+h+.139,.576,C(0x614643,.62),.46);
        }
    }
    void butts(Rect a,double z,double h,C body,bool vertical=true){
        if(z-this->z<.2)castToRoof(s,r,a,z+.03,h,C(0x493548,.41));
        s.solid(a,z,z+h,0x755d54,body,mix(body,ink,.57));
        s.solid(a.grow(.531),z+h-.583,z+h+.087,0x958475,side,shade);
        for(int side:{-1,1}){
            int n=std::max(2,int(a.w/2.746));
            for(int j=0;j<n;j++){
                double t=2.*(j+.5)/n-1.;
                P foot=a.r(t,side);
                s.p.line(W(foot,z+.16*h),W(foot,z+.771*h),vertical?1.34:.797,ink);
                s.pen(foot-a.u*.68,foot+a.u*.68,z+.14*h,.733,C(0xffdfa1,.69));
            }
        }
    }
    void plant(){
        int id=m.family;
        double w=r.w,d=r.h;
        C metal=s.wash(0x6f7c75,r.p,z+3.11);
        auto patch=[&](double x,double y,double a,double b){
            return r.grow(-1.).a(x*(w-a)*.5,y*(d-b)*.5);
        };
        if(id==3){
            butts(p.rect(0.,-.62,w*.557,d*.438),z,4.371,base);
            for(int i:{-1,1}){
                vent(p.rect(w*.315*i,0,3.77,d*.326),z,2.753,3);
                for(int j:{-1,1}){
                    Rect a=p.rect(w*.36*i,d*.36*j,4.83,4.17);
                    butts(a,z,4.63,base);
                    s.solid(a.grow(-1.29),z+4.63,z+6.2,side,base,shade);
                }
                antenna(p.b(w*.17*i,-1.09),z+4.43,i==1?12.38:7.89,i<0);
            }
        }else if(id==4){
            // Pairs of clerestories above the sorting floor.
            for(int i=0;i<4;i++){
                double x=(i-1.5)*w*.189;
                Rect a=p.rect(x,0.,11.53,d*.585);
                shed(s,{a.p,a.h,a.w,p.v},z,1.439,1.617,base,metal,911+i);
                for(int j=0;j<16;j++){
                    double v=(j+.5)/8.-1.;
                    s.pen(a.r(-.882,v),a.r(.882,v),z+3.02,.506,C(0x49414a,.671));
                }
            }
            for(int j:{-1,1}){
                vent(p.rect(j*w*.423,6.7,7.11,7.42),z,3.4,6);
                butts(p.rect(j*w*.422,-8.17,7.63,12.34),z,5.48,base);
                antenna(p.b(j*w*.422,-8.17),z+5.52,8.53,true);
            }
        }else if(id==5){
            Rect cap=p.rect(0.,4.61,w*.637,d*.55);
            butts(cap,z,5.63,0x41434a);
            for(int i=0;i<6;i++){
                auto q=cap.r((i-2.5)*.319,.0);
                vent({q,6.81,d*.41,r.u},z+5.69,2.12,6);
            }
            for(int i=0;i<9;i++){
                auto a=p.b((i-4)*6.79,-d*.356);double h=z+2.41;
                drum(s,a,z+.06,h,2.58,2.58,0x8d8f83,0x48444c,17,true);
                s.p.dot(W(a,h+.14),1.58,0xa19d85);
                s.p.dot(W(a,h+.29),.61,0x4f4747);
                for(int a0=0;a0<6;a0++){
                    auto q=a+bearing(a0*pi/3.)*2.09;
                    s.pen(a,q,h+.33,.73,0x44434a,.443);
                }
            }
            antenna(p.b(-.41*w,.26*d),z+.27,19.4);
            antenna(p.b(-.41*w,.36*d),z+.29,12.3);
        }else if(id==74){
            Rect r0=p.rect(.0,.0,w*.621,d*.54);
            butts(r0,z,4.62,base);
            butts(r0.grow(-3.31),z+4.73,2.61,metal,false);
            for(int i:{-1,1}){
                double x=w*.396*i;
                antenna(p.b(x,d*.214),z+.18,i>0?15.41:11.23,true);
                Rect f=p.rect(x,-d*.157,2.673,d*.237);
                vent(f,z,2.646,3);
            }
            antenna(p.p,z+7.31,12.11);
        }else if(id==76){
            Rect r0=p.rect(0.,0.,w*.77,d*.647);
            butts(r0,z,2.73,base,false);
            for(int j:{-1,1}){
                auto a=p.b(j*w*.309,d*.237);
                antenna(a,z+2.83,j<0?9.39:5.31,true);
            }
        }else if(id==78){
            Rect r0=p.rect(0.,-d*.058,w*.48,d*.437);
            butts(r0,z,5.41,base);
            shed(s,r0.grow(.36),z+5.332,.38,4.07,side,metal,794);
            for(double x:{-.376,.376}){
                vent(p.rect(w*x,d*.061,w*.149,7.36),z,2.28,7);
                Rect unit=p.rect(w*x,-d*.246,w*.137,d*.14);
                butts(unit,z,5.21,side);
                antenna(p.b(w*x,-d*.23),z+5.23,11.18,true);
            }
            for(int i=0;i<3;i++)vent(p.rect(w*(i-1)*.231,d*.314,w*.19,5.531),z,3.07,6);
        }else if(id==79){
            Rect r0=p.rect(-w*.113,d*.106,w*.524,d*.433);
            butts(r0,z,5.728,base);
            for(int j:{-1,1}){
                vent({r0.a(r0.w*.211*j,0),r0.w*.382,r0.h*.68,p.u},z+5.837,1.52,5);
                antenna(r0.r(j*.81,.781),z+5.7,j>0?9.01:12.47,j<0);
            }
            tank(p.b(w*.286,d*.17),z,2.73);
            for(int i=0;i<4;i++)vent(p.rect((i-1.5)*6.17,-d*.297,4.82,4.91),z,1.927,3);
        }else{
            Rect a{patch(-.384,.127,w*.421,d*.389),w*.421,d*.389,r.u};
            butts(a,z,4.492,side);
            tank(p.b(w*.282,-d*.12),z,min(2.727,w*.126));
            antenna(a.r(-.21,.236),z+4.56,id==73?15.57:8.33,true);
            vent(p.rect(.0,-.31*d,w*.272,3.981),z,2.7,6);
        }
    }
};
inline void ornament(Brush& s,const Mass& m,double k,bool last){
    if(!monument(m.family))return;
    Terrace(s,m,k,last).paint();
    if(last)Crown(s,m).plant();
}
} // namespace wire::town::masonry
