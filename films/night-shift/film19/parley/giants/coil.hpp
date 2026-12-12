#pragma once
namespace giants {
inline P cardinalPoint(P p,P q,P r,P w,double u){
    double v=1-u;
    return mix(q,r,u*u*(3.-2.*u))+((r-p)*v-(w-q)*u)*(.5*u*v);
}
template<size_t N> inline P along(const std::array<P,N>&a,double u){
    double f=sat(u)*(N-1);
    int i=min(int(N)-2,int(f));
    P p=i?a[i-1]:a[0]*2-a[1],d=i<int(N)-2?a[i+2]:a[N-1]*2-a[N-2];
    return cardinalPoint(p,a[i],a[i+1],d,f-i);
}
inline P Pose::trunk(double u)const{return along(chain,u);}
inline double Pose::width(double u)const{
    double k=sat(u);
    double draw=1.-.053*knot*step(.239,.638,k)*step(.984,.868,k);
    return draw*scale*((54.1-65.1*k+22.27*k*k)+1.11*bump((k-.981)/.03)+
           1.2*call*bump((k-.4)/.21)+1.99*sip*bump((k-.65)/.217))*(side>0?1.:.965);
}
using Gesture=std::array<P,9>;
inline void reachFor(Gesture& a,const Gesture&b,double weight){
    if(weight<=0)return;
    for(int j=0;j<9;j++)a[j]=mix(a[j],b[j],weight);
}
// Between a scoop and a throw some of the tip's fibres turn by more
// than a half circle. Follow the turn from the root out. Interpolating
// Cartesian handles there would shorten the arm almost to nothing.
inline void blend(Gesture& a,const Gesture&b,double weight){
    if(weight<=0.)return;
    if(weight>=1.){a=b;return;}
    Gesture old=a;
    double aa=0.,bb=0.;
    for(int j=1;j<9;j++){
        P d=old[j]-old[j-1],e=b[j]-b[j-1];
        aa=angleAfter(d,aa);bb=angleAfter(e,bb);
        double theta=mix(aa,bb,weight);
        a[j]=a[j-1]+vec(theta)*mix(length(d),length(e),weight);
    }
}
template<class F,class G>
inline void clasp(Pose& g,F before,G after,double f){
    // Roll about the touching fingertips. The visible loop borrows
    // length from the suspended belly of the trunk as it opens.
    constexpr int n=Pose::rings,start=n*4/7;
    std::array<P,n+1> dst{},path{};
    double a=0.,b=0.;
    for(int j=start+1;j<=n;j++){
        double t=j/double(n),r=(j-1.)/n;
        P d=before(t)-before(r),e=after(t)-after(r);
        a=angleAfter(d,a);b=angleAfter(e,b);
        dst[j]=vec(mix(a,b,f))*mix(length(d),length(e),f);
    }
    P nav={13.14*sin(pi*f),-2.96*sin(pi*f)};
    if(g.side<0)nav.y+=4.67*sin(pi*f);
    path[n]=mix(before(1.),after(1.),f)+nav;
    for(int j=n-1;j>=start;j--)path[j]=path[j+1]-dst[j+1];
    P parent=mix(before(start/double(n)),after(start/double(n)),f);
    P shift=path[start]-parent;
    for(int j=0;j<=n;j++){
        double t=j/double(n);
        P p=j>=start?path[j]:mix(before(t),after(t),f)+shift*step(.219,start/double(n),t);
        g.chain[j]=g.world(p);
    }
}
inline void drawPath(Pose&g,double spray,double drink,double reply){
    bool red=g.side>0;
    double s=g.s,side=g.side;
    double sway=sin(g.phase-.53)*g.vigour;
    double v=.41+g.vigour*.59;
    double idle=sin(s*1.184+.511*side);
    double arc=4.8*idle+(red?24.:29.)*sway+g.pull*49.;
    double floor=-g.shoulder.y/g.scale;
    double reach=step(red?70.68:72.11,red?78.37:80.03,s);
    if(g.calf)reach=step(88.,93.,s)*step(118.74,118.02,s);
    else reach*=step(145.74,142.83,s);
    g.reach=reach;
    P root=g.face({146.,52.});
    Gesture p={root,g.face({159.,78.}),g.face({164.,108.}),
        P{166.+arc*.27,136.},P{170.+arc*.54,165.+3.11*idle},
        P{177.+arc*.82,192.},P{190.+arc,212.+7.74*v*idle},
        P{211.+arc,221.+8.1*v*idle},P{230.+arc,212.+8.5*v*idle}};
    double lift=window(s,demand(g.side)-.7,demand(g.side)+.63,arrest(g.side)-1.1,arrest(g.side)+1.23);
    if(!g.calf&&lift>0){
        Gesture ward={root,g.face({164.,80.}),g.face({179.,104.}),
            P{196.+.21*arc,129.},P{218.+.47*arc,147.+4*sway},P{244.+.57*arc,158.+7*sway},
            P{269.+.64*arc,154.+15*sway},P{279.+.7*arc,131.+17*sway},P{266.+.7*arc,113.+17*sway}};
        blend(p,ward,lift);
    }
    double attune=step(97.55,99.97,s);
    double loose=g.calf?step(118.03,116.83,s):step(144.19,142.22,s);
    g.knot=attune*loose;
    Gesture braided{};
    std::array<P,7> hooks{};
    if(reach>0){
        double h=red?track(s,{{74,31},{79.46,14.9},{81.47,12.18},{85.63,11.46},{87.83,9.38},
               {94.34,7.8},{96.71,3.68,-5.15},{97.55,0}}):
               track(s,{{75,66},{82.24,55.2},{87.8,53.79},{91.85,52.03},{93.97,9.56},{95.7,7.37},{97.55,0}});
        // The lip sits a fraction ahead of the nostril. Compensate as they
        // approach so that the inked fingertips meet on the intended beat.
        h+=.745*step(96.47,97.205,s)*step(97.88,97.219,s);
        if(g.calf)h+=(-g.side*g.shoulder.x/g.scale-(red?344.:343.))*step(116.93,118.31,s);
        double space=g.calf?.48:1.;
        double x=-side*h*space;
        double off=red?-6.:5.;
        double y=-128.+off*step(97.55,93.41,s)+2.01*sin(s*.87)+
                (red?-2.:2.)*g.call;
        auto fixed=[&](double xx,double yy){return g.local({xx*space,32.+space*(yy-32.)});};
        P tip=g.local({x,32.+space*(y-32.)});
        double breath=3.36*sin(.84*s+.4*side);
        Gesture follow={root,g.face({161.,79.}),g.face({173.,101.}),
            mix(g.face({193.,121.}),tip,.08),mix(P{212.,137.+breath},tip,.17),
            mix(P{232.,148.+breath},tip,.317),mix(P{252.,150.+breath},tip,.508),
            tip+P{-21.,4.67+2.1*g.call-3.6*step(93.41,97.48,s)},tip};
        reachFor(p,follow,reach);
        double touch=g.knot;
        if(touch>0){
            double sway=step(98.14,100.22,s);
            double tide=5.74*sin(1.019*s-.32)*sway, caress=step(100.17,101.37,s)*step(103.35,101.74,s);
            double cx=3.33*sin(1.637*s)+4.31*caress;
            double cy=-122.+tide+5.6*caress;
            // The old greeting. The lower hand of the grey animal comes
            // forward first. At the upper turn it gives way to the other's
            // investigating finger. Their curls and nudges never mirror.
            double close=window(s,99.93,100.47,100.86,101.53);
            double nuzzle=window(s,101.37,102.53,102.76,103.68);
            if(g.calf){
                close+=window(s,107.83,109.81,110.13,111.76);
                nuzzle+=window(s,111.07,112.8,113.61,115.96);
            }
            double a=(red?1.3:-1.1)*sin(1.814*s+side*.752);
            double rx=red?1.7*close-1.1*nuzzle:-1.3*nuzzle+1.21*caress;
            double ry=red?3.31*close-1.6*nuzzle:-1.94*nuzzle+.57*caress;
            double a1=red?-1.41:1.12;
            braided={root,g.face({163.,79.}),g.face({180.,104.}),
                fixed(cx-side*110.,cy-16.),fixed(cx-side*75.,cy+2.),
                fixed(cx-side*40.,cy+8.),fixed(cx+side*1.55,cy+.64+a1),
                fixed(cx+side*18.67,cy-19.+a1+.45*a),fixed(cx-side*7.34,cy-37.)};
            hooks[0]=braided[6];
            auto finger=[&](double x,double y,double k){
                return fixed(cx+side*x+rx*k,cy+y+(ry+.82*a)*k);
            };
            hooks[1]=finger(12.31,-5.81+a1,.05);
            hooks[2]=finger(18.21,-15.14+a1,.113);
            hooks[3]=finger(17.26,red?-28.76:-24.21,.32);
            hooks[4]=finger(red?9.73:10.65,red?-39.81:-30.61,.61);
            hooks[5]=finger(red?-2.26:.52,red?-44.46:-32.6,.88);
            hooks[6]=finger(red?-13.24:-11.62,red?-42.75:-29.54,1.);
            braided[8]=hooks[6];
            auto loop=[&](double u){return u<=.75?along(braided,u):along(hooks,(u-.75)*4.);};
            clasp(g,[&](double u){return along(p,u);},loop,touch);
        }
    }
    if(g.calf&&s>=116.8&&s<141.){
        double hop=window(s,118.03,118.68,119.1,120.19);
        Gesture lift={root,g.face({165.,78.}),g.face({178.,103.}),
          P{196.,130.},P{224.,142.},P{249.,137.},P{269.,116.},P{270.,91.},P{255.,69.}};
        blend(p,lift,hop);
    }
    double swill=window(s,drink-(g.calf?.99:1.97),drink,spray-.041,spray+.33);
    if(swill>0){
        double v=sin(s*3.49+side);
        double floorEnd=floor+(g.calf?20.:11.)+2.17*v;
        Gesture scoop={root,g.face({156.,80.}),g.face({158.,110.}),
            P{157.,141.},P{155.,172.},P{153.,mix(172.,floorEnd,.298)},
            P{150.,mix(172.,floorEnd,.66)},P{143.+1.6*v,floorEnd-5.},
            P{126.+2.36*v,floorEnd}};
        blend(p,scoop,swill);
    }
    double throwUp=window(s,spray-(g.calf?.994:1.859),spray-.043,
                  spray+(g.calf?(red?.45:.599):(red?1.1:1.48)),spray+(g.calf?1.32:3.03));
    if(throwUp>0){
        double aim=(g.calf?(red?-.8:-.76):(red?-.90:-.92))+.078*sin((s-spray)*5.2);
        double y=-32.+4.87*sin(s*4.+.78);
        P end={319.+3.19*sin(3.38*s),y};
        P crest={231.,67.46+.32*(root.y-42.)};
        P dir=norm(g.face({192.,145.})-root);
        Gesture high{};
        for(int i=0;i<=3;i++)high[i]=bez(root,root+dir*41.,crest-P{33.16,0.},crest,i/3.);
        for(int i=4;i<=8;i++)high[i]=bez(crest,crest+P{34.61,0.},
            end-vec(aim)*54.16,end,(i-3.)/5.);
        high[7]=end-vec(aim)*25.11;
        blend(p,high,throwUp);
    }
    double flinch=window(s,reply-.076,reply+.35,reply+.76,reply+1.85);
    if(flinch>0){
        Gesture surprised={root,g.face({160.,82.}),g.face({159.,114.}),
            P{186.,118.},P{206.,140.},P{238.,146.},P{262.,132.},
            P{266.,107.},P{255.,84.}};
        blend(p,surprised,flinch);
    }
    double play=g.calf?window(s,red?129.72:130.23,red?131.41:131.83,141.04,142.86):0.;
    if(play>0){
        double f=sin(s*2.869+.51*side),tw=sin(3.169*s-.33*side);
        Gesture tease={root,g.face({165.,78.}),g.face({192.,88.}),
            g.face({221.2,83.+2.6*f}),g.face({242.+4.*tw,59.+4.76*f}),
            g.face({249.+8.*tw,27.+4.56*f}),g.face({240.+8.2*tw,-4.33+4.11*tw}),
            g.face({219.+9.6*tw,-26.14+5.4*f}),g.face({191.+6.3*tw,-32.3+6.1*f})};
        blend(p,tease,play);
        if(g.clinch>0.){
            double centre=.24*(juvenile(s,1)-juvenile(s,-1));
            double gap=-.24*(juvenile(s,1)+juvenile(s,-1))-69.1;
            double reach=max(0.,gap-16.);
            double push=8.76*sin(1.972*s+.17)+3.27*sin(3.57*s);
            double height=9.1*sin(2.71*s-.46)+2.1*sin(3.8*s)+.35*reach;
            // Once in each clinch the pair lifts clear of the grey calf's
            // forehead. Both movements share the same loop in space.
            double lead=window(s,132.472,132.909,133.073,133.749);
            double heave=window(s,134.29,135.231,135.46,136.387);
            height-=13.43*lead+11.41*heave;
            push+=1.97*lead+2.01*heave;
            double inner=-77.13+1.74*tw+5.23*side;
            auto place=[&](double x,double y,double k){
                return g.local({centre+side*x+push*k,y+height*k});
            };
            Gesture wrestle={root,
                g.face({159.81,76.1}),
                place(4.63-.51*reach,inner,.06),
                place(11.73-.23*reach,inner-10.11,.28),
                place(10.42,inner-24.71,.57),
                place(2.13,inner-38.61,.82),
                place(-9.41,inner-49.6,1.04),
                place(-18.6+3.9*f,inner-61.32+2.14*tw,1.3),
                place(-17.31+7.43*f,inner-74.44+3.67*tw,1.54)};
            reachFor(p,wrestle,g.clinch);
        }
    }
    if(s>165.12){
        double memory=g.calf?.167:0.;
        double lift=.48+.361*sin(s*1.303+side*1.14+memory)+.117*sin(2.49*s-.4*side);
        double k=sin(1.779*s+.847*side);
        P tip={224.+15.41*k,213.4-33.21*lift+3.6*k};
        P curl=tip+vec(.337-1.25*lift)*24.2;
        Gesture swing={root,g.face({159.,79.}),g.face({165.,107.}),
                  P{174.+5.7*k,135.4},P{186.+9.14*k,163.-8.74*lift},
                  P{201.+10.71*k,190.-20.31*lift},tip,curl,curl+vec(-.17-1.71*lift)*23.73};
        blend(p,swing,step(165.12,167.62,s));
        for(auto& play:game)if(g.side==play.side&&s>play.sip-1.141&&s<play.stop+1.54){
            double wet=window(s,play.sip-1.141,play.sip,play.send-.014,play.stop+.49);
            double offer=window(s,play.send-1.23,play.send-.014,play.stop+.191,play.stop+1.54);
            double water=floor+(g.calf?14.8:10.02)+1.368*sin(3.76*s+side);
            Gesture tuck={root,g.face({158.,79.}),g.face({161.,110.}),
                P{161.,140.},P{159.,169.},P{158.,mix(169.,water,.321)},
                P{156.,mix(169.,water,.644)},P{150.,water-5.71},P{132.53+1.74*k,water}};
            blend(p,tuck,wet);
            double elapsed=s-play.send;
            double th=play.tilt-.071*sin(6.91*elapsed);
            P mark=play.spout+P{4.13*side*sin(6.49*elapsed),-6.41*sin(4.81*elapsed)};
            if(g.calf)mark={mark.x*.48,32.+(mark.y-32.)*.48};
            P end=g.local(mark);
            // Sag at the lowest point in the run follows the aim of the
            // tip. Let the last two hand spans remain straight under pressure.
            P d=vec(th),pivot=end-P{69.82,d.y*63.1-1.4};
            P axis=norm(g.face({174.,142.})-root);
            Gesture liftTo{};
            for(int j=0;j<=5;j++)liftTo[j]=bez(root,root+axis*(.609*(pivot.y-root.y)),
                                  pivot-P{47.07,.0},pivot,j*.2);
            liftTo[6]=end-d*48.1+P{-.77,3.12};
            liftTo[7]=end-d*23.76;liftTo[8]=end;
            blend(p,liftTo,offer);
        }
    }
    if(g.knot<=0.)for(int j=0;j<=Pose::rings;j++){
        double u=j/double(Pose::rings);
        g.chain[j]=g.world(along(p,u));
    }
    for(int pass=0;pass<3;pass++){
        auto the=g.chain;
        for(int j=1;j<=19;j++){
            double f=(1.-g.knot)*step(20.,13.,j);
            g.chain[j]=mix(the[j],mix(the[j-1],the[j+1],.5),f*.6);
        }
    }
    g.tip=g.chain.back();g.jet=norm(g.tip-g.trunk(.989));
}
}
