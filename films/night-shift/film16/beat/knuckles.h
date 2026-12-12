#pragma once
#include "arm.h"

namespace gazette::beat {
// Hand-local planes of the portable. The same pattern defines the
// receiver in handset.h and the soft contact at the ball of the thumb.
struct Casing {
    static constexpr double levels[][3]={{-95.,20.,21.},{-91.,23.,23.},{-86.,23.8,24.1},{-82.,22.8,22.6},
               {36.,22.8,22.6},{39.,24.3,25.1},{41.,24.3,24.9},{43.,23.71,23.7},{102.,23.71,23.7},
               {107.,24.1,24.1},{113.,22.1,22.1},{115.,19.3,19.3}};
    static V extent(double y){
        int i=0;while(i<10&&y>levels[i+1][0])++i;
        auto a=levels[i],b=levels[i+1];
        double k=sat((y-a[0])/(b[0]-a[0]));
        return {y,mix(a[2],b[2],k),mix(a[1],b[1],k)};
    }
    static V thenar(V p){
        // As the thumb opposes the forefinger the pad rides round the
        // nearer of the two long arrises. The negative diagonal guarantees
        // that both faces in the intervening corner remain supported.
        if(p.y<41.8||p.z> -11.)return p;
        auto section=extent(p.x);
        double along=section.y-(69.-p.y),normal=section.z-(39.+p.z);
        double distance=.5*(along+normal-sqrt(sq(along-normal)+.43))+.092+.384*fall((p.x-39.4)/3.7);
        double glide=.5*(distance+sqrt(distance*distance+.044));
        return p+V{0.,-glide,glide};
    }
};
struct Finger {
    V base,one,two,tip;
    double diameter;
};
struct Palm:Member {
    V r,d,n; // thumb side, distal direction and back of the hand
    double unit,spread,flex,heel,come,flat,rank,press;
    bool radio;
    Palm(const Litho& l,int i):Member(l,i){
        d=norm(h.tip-h.wrist);n=plane(h.up,d);r=norm(cross(d,n))*(-sign);
        unit=.001*o.scale*(wireless?1.034:call?.978:1.);
        spread=h.spread;flex=h.fold;heel=0.;
        radio=wireless&&!i;
        press=ledge?pressed(o,pg):0.;
        if(press>0.){
            flex=mix(flex,.083,press);spread=mix(spread,.43,press);
        }
        come=sergeant&&!i&&pg.shot==Beckon ?pulse(22.68,23.04,23.15,23.57,t)+pulse(23.689,23.991,24.124,24.622,t):.0;
        flat=sergeant&&!i&&pg.shot==Hush?pulse(48.374,48.848,49.136,49.603,t):.0;
        rank=sergeant&&!i&&pg.shot==Hush?pulse(48.928,49.744,50.836,51.854,t):.0;
    }
    V world(V x)const{
        return clear(wrist+(r*x.x+d*x.y+n*x.z)*unit);
    }
    V world(double x,double y,double z)const{return world(V{x,y,z});}
    V dir(V v)const{return norm(r*v.x+d*v.y+n*v.z);}
    Finger joint(int idx)const{
        if(idx==4)return pollex();
        // MCP heads follow a shallow arc. Each has its own three flexion
        // angles. In a reluctant open palm the little finger bends first.
        constexpr double roots[]={29.6,9.9,-10.8,-29.2};
        constexpr double depth[]={-.88,1.85,1.23,-2.73};
        constexpr double rows[]={88.7,91.1,87.4,80.12};
        constexpr double lengths[4][3]={{42.1,23.42,19.11},{45.4,27.74,20.19},{42.11,25.71,19.89},{33.9,20.2,16.41}};
        constexpr double thick[]={10.12,10.26,9.68,8.76};
        constexpr double diverge[]={.181,.021,-.093,-.389};
        constexpr double bias[]={.006,.016,.003,-.064};
        constexpr double curl[]={.846,.942,1.077,1.17};
        auto L=lengths[idx];
        double k=idx/3.;
        V root{roots[idx],rows[idx],depth[idx]-4.11*flex};
        double flare=bias[idx]+diverge[idx]*spread+.042*sq(k);
        double m=.027+flex*1.31*curl[idx]+.087*k*k-.021*(idx==1);
        double p=.042+flex*1.342*curl[idx]+.127*k*k;
        double f=.03+.665*flex*curl[idx];
        // Stagger both summons by a fraction of a beat from index to little.
        if(sergeant&&!i&&pg.shot==Beckon){
            double l=.049*k;
            double stagger=.934*pulse(22.733-l,23.069-l,23.166-l,23.552-l,t)+pulse(23.731-l,24.01-l,24.133-l,24.601-l,t);
            double use=pulse(21.813,22.479,25.09,25.93,t);
            m=mix(m,.154+.053*k+(.688+.146*k)*stagger,use);
            p=mix(p,.152+.083*k+(.896+.183*k)*stagger,use);
            f=mix(f,.073+(.328+.106*k)*stagger,use);
            flare=mix(flare,-.052+.089*k,stagger);
        }
        if(sergeant&&!i&&pg.shot==Reach){
            double wind=pulse(26.296,26.981,30.42,31.217,t);
            double ease=.5+.5*sin(5.86*t-1.246*k);
            // His offer lingers, then two fingers close over empty air.
            // The little one softens before the thumb does.
            double delay=(1.-k)*.084;
            double ask=.473*pulse(27.74+delay,28.07+delay,28.122+delay,28.565+delay,t)
                        +pulse(29.238+delay,29.724+delay,29.851+delay,30.393+delay,t);
            m+=ask*(.021+.089*k+.081*k*k);
            p+=ask*(.069+.244*k*k);
            f+=ask*(.034+.122*k);
            flare+=ask*(k-.47)*.113;
            m+=wind*(k*k*.125+.049*ease-.018);
            p+=wind*(.066*k+.089*ease*k-.046);
            f+=wind*(.111*k*ease);
            flare+=wind*((idx==0?.016:idx==1?.043:idx==3?-.044:-.017)+.019*ease);
        }
        if(flat>0.){m-=.044*flat;p-=.047*flat;f-=.038*flat;flare+=flat*(idx==0?.036:idx==1?.014:idx==3?-.061:.0);}
        if(rank>0.){m+=rank*(-.041+.098*k);p+=rank*(.029+.097*sq(k));f+=rank*.038;}
        if(radio){
            // The forefinger sits a little higher on the spring key.
            constexpr double knuckle[]={.903,1.046,1.042,.937};
            constexpr double bend[]={1.140,1.064,1.031,.933};
            constexpr double pad[]={.803,.803,.779,.558};
            constexpr double rise[]={4.78,.87,4.18,11.68};
            m=knuckle[idx];p=bend[idx];f=pad[idx];
            flare=idx==0?.143:(idx==1?.027:idx==2?-.033:-.093);
            root.x+=idx==0?3.32:idx==1?1.4:.0;
            root.y+=rise[idx];
            root.z-=idx==0?1.9:idx==3?2.87:3.21;
        }
        auto bone=[&](double angle,double howFar,double fan){
            return V{sin(fan)*howFar,cos(angle)*cos(fan)*howFar,-sin(angle)*cos(fan)*howFar};
        };
        V q1=root+bone(m,L[0],flare);
        V q2=q1+bone(m+p,L[1],flare*.77-.026);
        V q3=q2+bone(m+p+f,L[2],flare*.52-.037);
        if(press>0.){
            // Find the loaded knuckle positions in the tangent plane.
            // Each proximal phalanx bridges the roll by its own length.
            // The next two fold over the front. The ring finger makes
            // contact first, the little finger disengages first.
            constexpr double mcp[]={17.2,20.3,18.4,16.5};
            constexpr double pip[]={8.27,7.3,6.7,11.91};
            constexpr double flare[]={.176,.113,.069,-.033};
            constexpr double angle[]={1.391,1.754,1.635,1.137};
            constexpr double closing[]={2.221,2.204,2.093,1.917};
            V axis=norm(-X+Z*flare[idx]);
            auto local=[&](V v){
                V R=(v-planted)/unit;
                V side=-norm(cross(handaxis,handback));
                return V{dot(R,side),dot(R,handaxis),dot(R,handback)};
            };
            V base=planted+(handaxis*rows[idx]-norm(cross(handaxis,handback))*roots[idx])*unit;
            base.y=northRise+mcp[idx]*unit;
            double rise=pip[idx]-mcp[idx];
            V knot=base+axis*(sqrt(sq(L[0])-sq(rise))*unit)+Y*(rise*unit);
            V end=knot+(axis*cos(angle[idx])-Y*sin(angle[idx]))*(L[1]*unit);
            V last=end+(axis*cos(closing[idx])-Y*sin(closing[idx]))*(L[2]*unit);
            double engage=smooth(idx==3?.102:.017,idx==2?.833:.951,press);
            root=mix(root,local(base),press);
            q1=mix(q1,local(knot),press);
            q2=mix(q2,local(end),engage);
            q3=mix(q3,local(last),engage);
        }
        return {root,q1,q2,q3,thick[idx]};
    }
    Finger pollex()const{
        V j0{18.1,16.3,-5.6};
        double apart=clamp(.39+.47*spread-.38*flex+.09*flat,.13,.909);
        V j1{41.+14.*apart,37.2+8.*apart,-11.-10.11*flex};
        V j2{44.1+30.38*apart-14.5*flex,71.12+6.6*apart,-24.1-17.*flex};
        V j3{37.82+47.*apart-38.*flex,96.13+6.*apart,-30.35-16.68*flex};
        if(sergeant&&!i&&(pg.shot==Beckon||pg.shot==Reach)){
            double offer=pulse(21.833,22.532,30.473,31.887,t);
            double want=pulse(25.39,26.934,30.59,31.38,t);
            j1=mix(j1,{47.2,38.7,-13.1},offer);
            j2=mix(j2,{66.-3.7*come,65.-1.37*come,-23.5-8.*come},offer);
            j3=mix(j3,{78.33-16.1*come+2.5*want,89.71+3.1*come+1.86*want,-31.1-12.3*come+8.9*want},offer);
        }
        j1+=V{6.1,-.7,1.1}*press;
        j2=mix(j2,{67.1,62.,-13.97},press);
        j3=mix(j3,{80.1,88.7,-16.2},press);
        if(radio){j1={42.,32.1,-17.};j2={49.1,31.09,-49.83};j3={47.51,46.12,-75.57};}
        if(call&&t<50.62){
            double q=smooth(50.6,49.27,t);
            j1=mix(j1,{33.,37.,-14.},q);j2=mix(j2,{43.,66.,-36.},q);j3=mix(j3,{45.1,88.41,-56.6},q);
        }
        return {j0,j1,j2,j3,13.3};
    }
    struct Station {double y,width,depth,x,z;};
    inline static constexpr Station metacarpus[]={
        {-11.,23.,15.,.0,.0},{-5.,27.8,17.6,.0,.0},{.5,30.9,20.8,.0,-.3},
        {9.1,31.3,21.3,-1.,-.99},{21.,33.1,21.7,-.92,-2.65},{31.,35.88,21.69,.29,-3.71},
        {41.,37.12,21.4,1.96,-3.16},{54.,38.1,19.3,2.01,-1.7},{63.,39.,17.11,1.,-.1},
        {74.,39.9,15.84,.12,.61},{83.,39.8,14.,.0,.77},{89.,37.8,12.5,.0,.67},
        {92.5,34.1,10.,.0,-.1},{93.61,34.2,6.2,.0,-1.4}};
    V field(Station f,double u,double lift=.0)const{
        double x=sin(u),z=cos(u);
        double k=smooth(53.,89.,f.y);
        double q=f.x+f.width*power(x,.812);
        double y=f.y+k*(1.97+q*.121-.0047*q*q);
        double arc=-k*.00493*sq(q)+1.5*fall((q-11.)/9.)*k;
        double pressure=press*(1.1+1.7*smooth(9.,29.,f.y)-1.3*smooth(47.,83.,f.y));
        double thick=f.depth*power(z,.778);
        double shape=f.z+thick+arc-4.71*k*flex-pressure;
        shape+=smooth(.33,.88,z)*k*(1.24*cos((q-10.)*.315));
        if(z<-.18)shape-=2.62*lake((q-20.)/14.,(y-39.)/23.);
        if(radio){
            shape-=k*1.5;
            // Compressed hypothenar pad against the flat back.
            double load=smooth(39.,53.,y)*smooth(94.,86.,y);
            if(shape< -15.98)shape+=load*(-15.98-shape);
        }
        return {q+x*lift,y,shape+z*lift};
    }
    void hand()const{
        constexpr int n=std::size(metacarpus);
        turn([&](int j,double z){
            auto f=metacarpus[j];
            V p=world(field(f,z));
            V normal=norm(r*sin(z)+nVec()*cos(z)+d*(smooth(8.,13.,j)*.23));
            double shadow=-.073-.066*fall((j-10.)/3.);
            if(radio)shadow+=.118-.113*fall((j-3.5)/2.1);
            if(f.y<19.)shadow+=.137*press;
            if(sergeant&&!i&&pg.shot==Beckon)shadow+=.623*smooth(.21,.79,-cos(z));
            return Daub{p,grey(skin(p,normal,shadow,1.12))};
        },far?12:32,n-1,far?0.:1.21,true);
        if(far)return;
        // Tendons and two folds at the heel of the hand are thin curved
        // cuts, not four ruled bars parallel to the fingers.
        auto dorsal=[&](double x,double y,double side){
            int i=0;while(i<n-2&&y>metacarpus[i+1].y)++i;
            auto a=metacarpus[i],b=metacarpus[i+1];double t=sat((y-a.y)/(b.y-a.y));
            auto p=[&](Station f){double u=asin(power(clamp((x-f.x)/f.width,-.99,.99),1./.812));
              if(side<0.)u=pi-u;return field(f,u,1.02);};
            return world(mix(p(a),p(b),t));
        };
        auto ridge=[&](double x,double y){return dorsal(x,y,1.);};
        auto cup=[&](double x,double y){return dorsal(x,y,-1.);};
        double pen=at<455.?1.74:1.24;
        for(int i=0;i<4;i++){
            double v=(i-1.5)*19.91;
            pencil(ridge,{{.46*v,17.,.16},{.68*v,39.71,1.34},{v-2.,74.,.41}},i==1||i==3?B:T,pen*.87,.49);
            pencil(ridge,{{v-4.4,81.,.12},{v,83.4,1.18},{v+5.1,80.,.24}},B,pen,.57);
        }
        pencil(ridge,{{-29.,16.,.321},{-14.,9.,1.51},{-2.3,5.37,.16}},B,pen,.61);
        pencil(cup,{{33.,17.,.23},{12.,23.,1.41},{-2.,46.,2.12},{26.,77.,.22}},K,pen,.56);
        pencil(cup,{{-31.,66.,.27},{-18.,66.3,1.66},{.47,74.14,.43}},B,pen,.49);
        pencil(cup,{{-18.,7.,.15},{2.6,11.14,1.53},{19.,8.4,.21}},K,pen,.63);
    }
    V nVec()const{return n;}
    void digit(int idx)const{
        Finger f=joint(idx);
        V a=f.base,q=f.one,m=f.two,e=f.tip;
        V d0=norm(q-a),d1=norm(m-q),d2=norm(e-m);
        V d01=norm(d0+d1),d12=norm(d1+d2);
        V A=idx==4?norm(V{-.3,.13,-.945}):V{1.,0.,0.};
        V perpendicular=plane(A,d0);
        if(idx==4)perpendicular=plane(V{-.56,.411,-.73},d0);
        struct Slice{V o,z;double w,h,light;};
        Slice rings[]={
            {a-d0*9.17,d0,1.02,1.06,-.1},{a,d0,1.096,1.043,-.03},
            {a+d0*5.26,d0,1.077,1.056,.0},{mix(a,q,.34),d0,.974,.996,.01},
            {mix(a,q,.68),d0,.911,.954,-.043},{q-d0*4.47,norm(d0*2.+d01),.903,.92,-.031},
            {q,d01,.957,.962,.01},{q+d1*4.1,norm(d1*2.+d01),.9,.921,-.05},
            {mix(q,m,.54),d1,.859,.867,-.041},{m-d1*2.79,norm(d1+d12),.824,.848,.0},
            {m,d12,.843,.864,.01},{m+d2*3.,d2,.805,.844,.0},
            {mix(m,e,.513),d2,.787,.768,.04},{mix(m,e,.727),d2,.696,.702,.03},
            {mix(m,e,.899),d2,.491,.518,.0},{mix(m,e,.9775),d2,.264,.24,-.07},
            {e,d2,.046,.042,-.12}
        };
        constexpr int count=std::size(rings);
        auto get=[&](int j,double z,double depth,double lift){
            auto& g=rings[j];
            V side=norm(carry(d0,g.z,perpendicular)),top=norm(cross(side,g.z));

            double w=f.diameter*g.w,h=f.diameter*g.h;
            V normal=norm(side*sin(z)+top*cos(z));
            V lightNormal=norm(normal+g.z*(.28*smooth(11.,14.,j)+2.16*smooth(12.,16.,j)));
            V p=world(g.o+(side*(w*sin(z))+top*(h*cos(z)))*depth+normal*lift);
            double climb=pg.shot==Beckon&&!i?.209*smooth(-.54,.34,-normal.z):0.;
            if(idx==4&&pg.shot==Beckon&&!i)climb+=.194*smooth(-.37,.794,-normal.z);
            if(radio)climb+=.288+.224*smooth(6.,12.,j);
            if(idx!=4)climb-=.107*fall((j-6.7)/1.31)+.031*fall((j-9.1)/.93);
            double l=skin(p,dir(lightNormal),g.light+.09*smooth(11.,14.,j)+(.108+.124*press)*(idx!=4)+climb,1.056);
            return Daub{p,grey(l)};
        };
        turn([&](int j,double u){return get(j,u,1.,.0);},far?7:16,count-1,far?0.:1.05,true);
        if(far||at<369.)return;
        if(idx!=4){
            // A nail, tucked into the surface, follows the distal joint.
            auto nail=[&](int i,double r){return get(i,r,1.,.71).p;};
            for(int k=11;k<14;k++){
                double a=k==11?.44:.62,b=k==13?.357:.59;
                if(k==12&&idx<3)ribbon(nail(k,-a+.13),nail(k+1,-b+.09),.0008,.00109,call?T:W,.52);
                if(k==11)ribbon(nail(k,-.38),nail(k,-.13),.00062,.00104,B,.61);
                ribbon(nail(k,a),nail(k+1,b),.00044,.00063,B,.54);
            }
            wedge(nail(11,-.39),nail(11,.11),nail(11,.45),.000187,.000947,.00027,B,.56,6);
            for(int j:{6,10}){
                for(int side:{0,1}){
                    double a=.04+pi*side;
                    V u=nail(j,a-.91),q=nail(j,a-.22),v=nail(j,a+.71);
                    wedge(u,q,v,.00018,j==6?.00156:.00089,.00031,B,.63,5);
                }
            }
        }
    }
    // One broad sweep connects the base of the thumb to the wrist crease.
    void cushion()const{
        auto f=joint(4),index=joint(0);
        auto raw=[&](double v,double u,int side){
            double k=sin(pi*v),q=sin(pi*u);
            // The radial swelling of the abductor follows the working
            // position of the thumb. Thin tissue crosses to the index MCP.
            V inside=curve({11.,9.,-7.1},{8.,38.,-7.7},index.base+V{.1,-1.1,-2.1},v);
            V outer=cubicPoint(f.base+V{1.62,-7.51,2.},f.one+V{.6,-20.,1.7},
                     f.one+V{4.8,.3,-.87},mix(f.one,f.two,.59),v);
            V seat=mix(inside,outer,u);
            seat.y+=u*v*(1.-u)*13.2;
            seat.x+=3.46*q*k;
            double pad=mix(14.01,11.87,u)-3.23*sq(v)-1.48*v+3.99*k;
            double fold=.93+3.4*q;
            double rise=pad+fold-3.*smooth(.716,.991,v)*q;
            seat.z+=side*(rise*(.678+.32*smooth(.0,.16,v)));
            if(side>0)seat.z-=4.36+4.29*q;
            else seat.z-=1.66*k*q;
            seat.z+=press*(-.83+1.87*v);
            return radio?Casing::thenar(seat):seat;
        };
        for(int side:{-1,1}){
            Daub before[18];
            for(int row=0;row<=19;row++){
                double v=row/19.;Daub prev{},prevTop{};
                for(int col=0;col<=16;col++){
                    double u=col/16.;
                    V q=raw(v,u,side);
                    V p=world(q);
                    V dx=raw(v,u+.002,side)-raw(v,u-.002,side);
                    V dy=raw(v+.002,u,side)-raw(v-.002,u,side);
                    V nm=norm(cross(dx,dy));
                    if(nm.z*side<0.)nm=-nm;
                    double val=skin(p,dir(nm),-.112-.13*abs(u-.5)+.026*sin(3.76*v),1.16);
                    if(side<0&&pg.shot==Beckon&&!i){
                        val=154.+14.*sin(4.*u)+18.*cos(pi*v)-48.*smooth(.62,1.,u)-46.*smooth(.924,1.,v);
                    }
                    Daub m{p,grey(val)};
                    if(row&&col)c.quad(prevTop.p,before[col].p,p,prev.p,prevTop.val,before[col].val,m.val,prev.val,.16);
                    prevTop=before[col];before[col]=prev=m;
                }
            }
        }
        // A receding fine edge over the heel and the small split at
        // the apex, drawn only on the palmar side.
        if(at>354.){
            auto atCup=[&](double a,double v){return world(raw(v,a,-1)-V{.0,.0,.51});};
            pencil(atCup,{{.09,.093,.227},{.055,.334,1.36},{.021,.512,1.58},{.13,.791,.172}},B,.93,.51,8);
            pencil(atCup,{{.961,.66,.12},{.888,.793,.94},{.786,.912,.31}},B,.99,.53,7);
        }
    }
    void web()const{
        cushion();
        for(int i=0;i<3;i++){
            auto a=joint(i),b=joint(i+1);
            for(double j:{-1.,1.}){
                V L=world(a.base+V{0,0,j*5.}),R=world(b.base+V{0,0,j*5.});
                V q=world(mix(a.base,b.base,.5)+V{0.,13.17,j*3.98});
                tri(L,q,R,j>0?B:N,.06);
            }
        }
    }
    void draw()const{
        if(!alive(wrist,.275))return;
        hand();for(int i=0;i<=4;i++)digit(i);
        if(!far)web();
    }
};
}
