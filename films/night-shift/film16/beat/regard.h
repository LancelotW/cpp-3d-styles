#pragma once

namespace gazette::beat {
// Lids close over the moving eye. The upper edge carries more ink than
// the lower edge. A small piece of unprinted stock stays in the iris.
inline void Head::eyeCut(int sign)const{
    double s=sign,mid=(wireless?32.5:31.9)-s*.69,half=call?17.9:17.35;
    double y=.71*s-.7,opening=(1.-a.blink)*(.922-.156*a.bite+.107*a.wonder+.109*a.lift-.109*a.happy);
    double pupilX=mid+s*(7.6*a.look)-.77,pupilY=y+.25+a.high*4.1;
    struct Aperture{double x,y0,y1;};
    auto lid=[&](double q){
        double arch=pow(max(0.,1.-q*q),.76);
        double slant=y+q*(1.291+a.bite)-.521*q*q-.22;
        return Aperture{mid+half*q,
            slant-arch*(3.66+.63*q)*opening-1.89*(1-opening)*arch,
            slant+arch*(6.63+.71*q)*opening-1.89*(1-opening)*arch};
    };
    auto dome=[&](double x,double yy,double raise=.0){
        double q=(x-mid)/half;
        double bulge=1.16+4.45*(1.-q*q)-.047*sq(yy-y);
        return surface(x*s,yy,max(.93,bulge)+raise);
    };
    constexpr int m=30,n=9;
    V old[n+1];double tone[n+1];
    for(int i=0;i<=m;i++){
        double q=i*2./m-1.;auto w=lid(q);V now[n+1];double val[n+1];
        for(int j=0;j<=n;j++){
            double y0=mix(w.y0,w.y1,j/double(n));
            double r2=sq((w.x-pupilX)/5.95)+sq((y0-pupilY)/6.21);
            now[j]=dome(w.x,y0);
            val[j]=r2<1.08?(r2>.67?27.:10.):(j==n?111.:193.);
            if(i&&j) c.quad(old[j-1],old[j],now[j],now[j-1],grey(tone[j-1]),grey(tone[j]),grey(val[j]),grey(val[j-1]),.31);
        }
        for(int j=0;j<=n;j++){old[j]=now[j];tone[j]=val[j];}
    }
    for(int side:{1,-1}){
        auto lip=[&](double q){
            auto e=lid(q);
            return dome(e.x,side>0?e.y1:e.y0,.4);
        };
        V start=lip(-1.);
        for(int i=1;i<=22;i++){
            double q=(i-11.)/11.;
            V next=lip(q);
            double R=(1.-q*q);
            double w=side>0?2.31+1.24*R+.81*q:.86+.57*R+.17*q;
            ribbon(start,next,w*.001,w*.00099,K,.61);start=next;
        }
    }
    if(opening>.58&&at>295.){
        double px=pupilX-.82*s;
        V p=dome(px,pupilY+1.81,1.1);
        c.dot(p,.00134,W,.81);
    }
    double force=.46+.54*(s>0);
    double lift=1.2+force*a.lift*6.1+.56*s+2.99*a.wonder-3.1*a.bite;
    auto brow=[&](double x,double dy){
        return surface(s*x,dy+lift-1.+.082*(x-18),1.67);
    };
    double brush=wireless?1.33:1.;
    pencil(brow,{{9,13.,.35},{14,14.,5.3},{23,16.2,7.7},{31,17.6,7.84},{42,17.3,5.8},{53,13.8,3.37},{59,9.4,.19}},K,brush,.69);
    pencil(brow,{{13,16.4,.15},{26,20.6,1.72},{38,20.7,1.8},{51,17.1,.18}},s>0?B:T,1.,.69);
    auto plane=[&](double x,double dy){return surface(s*x,dy,.929);};
    pencil(plane,{{16,-4.21,.24},{24,-7.6,1.7},{36,-8.2,1.8},{45,-5.82,.51}},call?K:B,1.,.45);
    pencil(plane,{{43,-4.17,.5},{48,-2.61,1.6},{54,-.52,.131}},K,1.,.568);
    pencil(plane,{{20,6.81,.24},{30,9.7,1.65},{43,8.77,1.11},{56,3.42,.37}},K,1.,.61);
    pencil(plane,{{18,9.8,.411},{28,11.8,1.87},{39,11.58,.19}},s>0?T:W,1.,.47);
    if(!call&&at>395.){
        pencil(plane,{{28,-11.1,.23},{36,-10.8,.97},{47,-7.2,.31}},B);
        pencil(plane,{{50,-2.47,.61},{58,-3.71,1.34},{62,-5.7,.22}},K);
        pencil(plane,{{52,-4.64,.44},{59,-8.52,.31}},K);
        pencil(plane,{{53,2.63,.65},{61,4.44,.37}},K);
        pencil(plane,{{10,20.43,.32},{10.7,12.,1.38},{12.68,8.,.121}},K);
    }
}
inline void Head::expression()const{
    auto atFace=[&](double x,double y){return surface(x,y,.98);};
    double stroke=at<370.?1.44:1.;
    // Ridge, one torn shadow by the bridge, full comma at the nostril.
    pencil(atFace,{{7.7,14.,.31},{6.4,5.,2.49},{8.61,-12.,2.7},{11.2,-23.,.91}},K,.963*stroke,.62);
    pencil(atFace,{{5.2,-13.,.12},{4.3,-20.,.91},{5.61,-26.5,.42}},B);
    pencil(atFace,{{9.44,-28.9,.15},{10.69,-33.,1.68},{9.44,-36.3,2.74},{4.31,-39.4,2.63},{.16,-40.3,1.77},{-3.6,-39.4,.26}},K,stroke,.57);
    for(int j:{1,-1}){
        auto face=[&](double x,double y){return surface(x*j,y,1.26);};
        double a1=call?4.:0.;
        pencil(face,{{4+a1,-41.2,.31},{9+a1,-38.44,2.38},{13+a1,-37.2,3.71},{16.8+a1,-38.6,1.98},{19.11+a1,-38.7,.31}},K,stroke,.68);
        pencil(face,{{16.2+a1,-30.2,.4},{20.8+a1,-32.7,j>0?1.8:1.2},{20.2+a1,-38.7,2.11},{18.1+a1,-40.8,.4}},j>0?K:B,stroke,.46);
        if(j>0||!call)pencil(face,{{20.2+a1,-40.71,.27},{25.3+a1,-45.,1.91},{31.76+a1,-56.6,2.04},{35.7+a1,-64.5,.31}},j>0?K:B,stroke,.64);
        if(!call&&at>400.){
            pencil(face,{{35.,-65.,.11},{37.7,-69.4,1.38},{37.66,-75.8,.29}},B);
            pencil(face,{{22.,-41.86,.19},{29.17,-47.2,1.21},{34.52,-56.4,.34}},B);
        }
    }
    pencil(atFace,{{3.,-42.,.34},{4.82,-49.,2.3},{5.3,-54.63,.53}},B,1.12,.46);
    // A corner lifts before the rest of the mouth can answer.
    double span=(call?28.1:30.)-3.87*a.open;
    auto mouth=[&](double x,double dy){return surface(x,lip(x)+dy,1.7);};
    double g=.83+a.open*(call?9.8:3.99);
    V low{},high{},bottom{};
    for(int i=0;i<=35;i++){
        double u=-1+i*(2./35),x=u*span,h=pow(max(0.,1.-u*u),.65);
        double bow=.928+.41*cos(1.2*u*pi)-.46*fall(x/6.);
        double top=h*g*.372,base=-h*g*1.57;
        V sky=mouth(x,top),shade=mouth(x,base),edge=mouth(x,top+h*(2.41*bow+.68));
        if(call){sky+=b.w*.0051;shade+=b.w*.0061;edge+=b.w*.0042;}
        if(i){
            quad(low,high,sky,shade,K,.52);
            quad(high,bottom,edge,sky,call?K:B,.32);
            ribbon(high,sky,.0026*stroke,.0024*stroke,K,.71);
            if(a.open>.51&&abs(u)<.44){
                ribbon(high,sky,.00113,.00105,W,.77);
            }
        }
        low=shade;high=sky;bottom=edge;
    }
    pencil(mouth,{{-18.,-6.68-g*1.32,.38},{-7.,-7.-g*1.34,1.73},{7.,-6.83-g*1.31,2.48},{19.,-4.37-g*1.22,.285}},K,1.15*stroke,.596);
    pencil(mouth,{{-12.,-3.8-1.23*g,.24},{0.,-4.76-1.33*g,2.1},{10.,-4.51-1.21*g,.3}},call?B:W,1.,.37);
    pencil(mouth,{{24.,.0,.42},{29.,1.48,2.31},{31.,-3.45,.33}},K,1.,.44);
    if(wireless){
        for(int s:{-1,1}){
            auto stamp=[&](double x,double y){return surface(x*s,lip(x*s)+y,3.96);};
            pencil(stamp,{{.39,7.36,6.2},{6.54,8.12,12.06},{15.05,7.72,12.91},{23.,5.11,11.71},{30.21,.92,8.8},{35.9,-5.,2.6}},K,1.12,.86);
            for(int k=0;k<5;k++)pencil(stamp,{{8.+3.4*k,11.-.44*k,.13},{12.+3.1*k,5.-1.23*k,1.21},{14.+2.9*k,3.-1.3*k,.32}},B);
        }
    }else{
        pencil(atFace,{{-9.,-92.,.38},{-1.,-89.3,1.56},{11.,-89.2,.37}},B);
        if(at>380.)for(int j=0;j<6;++j){
            double x=39.72+4.06*j;
            pencil(atFace,{{x,-62.+.91*j,.19},{x-.96,-66.8+1.14*j,1.7},{x-2.61,-70.7+1.69*j,.16}},j>2?K:B,.68,.68);
        }
    }
}
}
