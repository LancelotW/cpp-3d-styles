#pragma once
#include "crew.h"
namespace wire::twins {
inline void Roofer::worksite()const{
    // On one roof a half-tied sheet still catches the air. The free edge
    // rises slightly on a gust but the line tucked under the timber holds.
    Basis a=b.off(t.northward?7.452:9.081,0,t.northward?-5.24:5.718).spun(t.northward?-.448:.429);
    if(!shadow&&!s.seen(a.p(0,.386,0),2.87))return;
    double k=s.scale(a.o);
    auto P=[&](double x,double y,double z){return a.p(x,y,z);};
    R random(t.seed,1285);
    for(int j:{-1,1})
        box(a,{j*.984,.071,0},{.157,.142,1.052},pine);
    for(int i=0;i<4;i++){
        for(int j=0;j<3;j++){
            double offset=random(-.064,.082);
            double span=random(2.836,3.11);
            V centre{offset,.19+.095*i,(j-1)*.302};
            C wood=mix(C(0x72513c),C(0xbe8a55),random(.252,.924));
            box(a,centre,{span,.091,.293},wood,.69,.417);
            // Keep the stack identical in the shadow pass and at every
            // distance. Only the ink in the exposed end grain can fade.
            V end=P(centre.x-span*.5,centre.y,centre.z);
            double detail=shadow?0.:smooth(19.,30.,k);
            for(int q=0;q<6;q++){
                double y=random(-.034,.039);
                V p=end-a.u*.001+Y*y+a.w*random(-.141,-.014);
                V next=p+a.w*random(.021,.135)+Y*random(-.004,.005);
                C mark=random()>.5?tar.alpha(.63*detail):cream.alpha(.58*detail);
                if(detail>.001)c.taper(p,next,.006,.001,mark,.17);
            }
            for(int q=0;q<3;q++){
                double z=random(-.135,.14);
                V start=P(random(.463,1.171),centre.y+.047,centre.z+z);
                V next=start+a.u*random(.071,.413)+a.w*random(-.014,.019);
                if(detail>.001)c.taper(start,next,.004,.001,
                    q==0?cream.alpha(.68*detail):ink.alpha(.54*detail),.141);
            }
        }
    }
    constexpr int n=19,m=16;
    double gust=.43+.35*sin(time*1.737)+.21*sin(time*2.833+.357);
    auto sheet=[&](double x,double y){
        double left=1.-smooth(.0,.311,x),right=smooth(.548,.995,x);
        double lip=smooth(.6,1.,abs(y));
        double u=-1.221+1.738*x+.078*right*sin(3.14*y+1.612)+.024*sin(7*y+4*x);
        double hem=right*lip*(.046+.073*gust);
        double w=y*min(.477+.029*lip,.772);
        double free=lip*right*(.8+.2*sin(y*3+time));
        w+=.03*sin(9*x+4*y)*lip+y*hem;
        double t=std::max(.0,abs(y)-.625);
        double h=.585+.026*sin(11*x+6*y)+.017*cos(35*x-3*y)+.011*cos(27*y-.32)+.012*left;
        h+=free*(.068*gust+.089*sin(time*5.071-11*x+1.281*y))*smooth(.62,.992,abs(y));
        h-=t*(1.021+.124*sin(13*x)+.092*sin(25*x+1.427));
        double fall=t*2.66;
        double drift=.01*cos(29*x-4*y)+.012*sin(21*x-7*y+2.557*time);
        w+=y*(fall>.001?drift*fall:.0);
        // Fold the short edge over the side of the planks.
        if(abs(y)>.625)w=std::copysign(.475+.027*sin(18*x+y)+.053*fall+hem+drift,y);
        else w=.76*y;
        return P(u,h,w);
    };
    for(int j=0;j<m;j++){
        double y=j*(2./m)-1.,z=(j+1)*(2./m)-1.;
        V A=sheet(0,y),B=sheet(0,z);
        for(int i=0;i<n;i++){
            double x=(i+1)/double(n);
            V U=sheet(x,y),W=sheet(x,z);
            if(shadow)s.relief->quad(A,U,W,B);
            else{
                V normal=norm(cross(W-A,B-U));
                if(dot(normal,s.eye-A)<0)normal=-normal;
                C hue=t.northward?C(0x5f706a):C(0x5e666c);
                C tint=s.shade(add(hue,8*(hash(i,j,t.seed)-.5)),normal,.72);
                C lit=mix(tint,C(0xb8a27a),.076*smooth(.16,.94,dot(normal,s.sun)));
                c.quad(A,U,W,B,lit,tint,mix(tint,oil,.112),tint);
                if(i==n-1||!i||j==0||j==m-1){
                    if(i==n-1)c.line(U,W,.012,oil,.19);
                    if(!i)c.line(A,B,.014,zinc,.21);
                    if(!j)c.line(A,U,.013,charcoal,.19);
                    if(j==m-1)c.line(B,W,.017,oil,.246);
                }
                if(j==3||j==13)c.nib(A,U,.37,.869,nickel.alpha(.71),.14);
                if(k>31.9&&((i+3*j)%5==1)){
                    c.nib(mix(A,B,.117),mix(U,W,.342),.71,.127,C(0x9e9b84,.78),.254);
                    c.nib(mix(A,B,.186),mix(U,W,.409),.51,.142,C(0x363a46,.75),.261);
                }
            }
            A=U;B=W;
        }
    }
    // Two turns of yellowed sisal pass over the canvas.
    if(!shadow)for(double x:{.235,.253}){
        V v=sheet(x,-1.);
        c.line(v,v-Y*.152,.016,C(0x9c7752),.192);
        for(int i=1;i<=m;i++){
            V q=sheet(x,i*(2./m)-1.);
            c.line(v+Y*.011,q+Y*.011,.017,C(0xc7a46e),.352);
            c.nib(v+Y*.017,q+Y*.017,.487,.287,cream,.42);
            v=q;
        }
        c.line(v,v-Y*.147,.014,C(0x9c7752));
    }
    // The beam hook is a few strokes next to a tar bucket and its brush.
    V bucket=P(1.107,.556,.046);
    pipe(bucket,bucket+Y*.287,.296,C(0x844634));
    pipe(bucket+Y*.266,bucket+Y*.293,.323,slate);
    pipe(bucket+Y*.073,bucket+Y*.136,.301,C(0xbb935f),false);
    pipe(bucket+Y*.234,bucket+Y*.421+a.w*.088,.037,C(0x865a3e),false);
    if(!shadow){
        s.plate(bucket+Y*.298,a.u*.145,a.w*.145,0x343237,14);
        Basis handle{bucket,a.w,Y,a.u};
        s.arc(handle,0,.219,.008,.151,.197,.031,pi-.031,.008,oil,13);
        c.nib(bucket+Y*.238+a.w*.127,bucket+Y*.049+a.w*.127,1.19,.31,cream.alpha(.68));
        c.nib(bucket+Y*.221-a.u*.153,bucket+Y*.023-a.u*.153,1.07,.28,C(0x422b33,.94));
    }
    // Small spool of insulated cable and a length left on the asphalt.
    V hub=P(-1.862,.0,.017);
    pipe(hub+Y*.027,hub+Y*.418,.42,C(0x51434a));
    for(double y:{.037,.417})pipe(hub+Y*(y-.026),hub+Y*(y+.026),.584,C(0x927456));
    pipe(hub+Y*.444,hub+Y*.458,.129,ink);
    if(shadow)return;
    if(k>13.)for(int i=0;i<11;i++){
        V y=hub+Y*(.062+.031*i);
        pipe(y,y+Y*.013,.429,i%3?C(0x373942):C(0x60554e),false);
    }
    V prev=hub-a.u*.18+Y*.174;
    for(int i=0;i<53;i++){
        double u=i/52.,theta=2.71+u*pi*2.47;
        double x=cos(theta)*(.382-.062*u)+u*.416;
        double z=sin(theta)*(.217+.119*u)+u*.723;
        V q=hub+a.u*x+a.w*z+Y*(.012+.136*(1.-smooth(0.,.176,u)));
        c.line(prev,q,.016,C(0x463a43),.152);
        if(i%4==1)c.nib(prev+Y*.006,q+Y*.006,.65,.31,C(0xaea48c,.71));
        prev=q;
    }
    // Tar splashes on the roof and a scuffed route through this corner.
    R r(t.seed,78);
    for(int i=0;i<90;i++){
        double x=r(-2.417,2.34),z=r(-1.,1.28);
        V q=P(x,.003,z);
        if(!within(q,t.o,-.46))continue;
        c.taper(q,q+a.u*r(.007,.093)+a.w*r(-.011,.012),r(.004,.034),.001,tar.alpha(r(.11,.47)),.151);
    }
}

inline void Roofer::service()const{
    Basis plan=t.northward?g:g.spun(.5*pi);
    // Pairs of primary flows around the mechanical yard and four trunks
    // of cable off the gallery. Leave the parapet track open between them.
    for(int side:{-1,1}){
        double slip=t.northward?.17:.624;
        Basis alley=plan.off(.23,0,side*(15.466+slip));
        if(!shadow&&!window(s.f,alley.p(0,.371),alley.u*16.9,Y*1.1,alley.w*1.71))continue;
        for(int i=-5;i<=5;i++){
            double x=3.071*i;
            box(alley,{x,.086,0},{.173,.173,1.233},C(0x716056));
            for(double z:{-.327,.021,.377})
                box(alley,{x,.217,z},{.092,.163,.307},C(0x716d64),.7,.367,false);
        }
        for(int i=-1;i<=1;i++){
            double z=i*.352+.022,y=.273+.046*i;
            double thick=i==0?.265:.144;
            C tone=i==1?C(0x936c57):i==0?C(0x777878):C(0x6c7d80);
            V p=alley.p(-15.775,y,z),q=alley.p(15.775,y,z);
            pipe(p,q,thick,tone);
            for(int j:{-1,1}){
                V end=j==1?q:p;
                V next=end+alley.u*(j*.177)-alley.w*(side*.227);
                pipe(end,next,thick,tone);
                pipe(next,next-alley.w*(side*2.484),thick,tone);
                pipe(next-alley.w*(side*2.484),next-alley.w*(side*2.484)-Y*y,thick,tone);
            }
            for(int j=-4;j<=4;j++){
                V q=alley.p(j*3.519+.156*i,y,z);
                pipe(q-alley.u*.041,q+alley.u*.043,thick+.061,slate,false);
            }
        }
    }
    // A service curb around the outer run, interrupted by roof access.
    for(int i=0;i<4;i++){
        Basis turn=plan.spun(i*pi*.5);
        for(int j:{-1,1}){
            double x=14.7*j;
            Basis a=turn.off(x,0,26.91);
            bool approach=len2(a.p(j*11.081,0)-t.corner())<sq(12.818);
            // A break in the rails keeps both approaches to the saddle clear.
            double run=approach?11.39:22.163;
            if(approach)a=a.off(-j*5.387,0,0);
            if(!shadow&&!window(s.f,a.o,a.u*(.5*run+.39),Y*.649,a.w*.779))continue;
            int spans=approach?2:4;
            for(int k=-spans;k<=spans;k++){
                V p=a.p(k*2.693,.104);
                box(a,{k*2.693,.047,0},{.421,.094,.602},C(0x716759));
                box(a,{k*2.693,.119,0},{.312,.06,.44},C(0x454852));
                if(!shadow){
                    bolt(p+a.w*.211+Y*.063,.043,.63);
                    bolt(p-a.w*.211+Y*.063,.043,.39);
                }
            }
            box(a,{0,.147,0},{run,.086,.089},C(0x575258),.81,.41,true);
            box(a,{0,.189,0},{run+.017,.03,.142},C(0x9a9082),.79,.319,false);
        }
    }
}
inline void Roofer::curb()const{
    // Scattered short, hollow mounts on the aluminium cap once used for
    // handling facade cradles. Some have only their four fixing bolts.
    for(int j=0;j<4;j++){
        Basis edge=g.spun(j*pi*.5).off(0,0,hside-.189);
        for(int i=-5;i<=5;i++){
            if((i+2*j+8)%3==0)continue;
            double u=i*4.91;
            V p=edge.p(u,1.056);
            if(!shadow&&!s.seen(p,.481))continue;
            if(len2(hori(p-t.corner()))<sq(5.085))continue;
            box(edge,{u,1.07,.0},{.297,.042,.249},C(0x77685c),.85,.62);
            if((i+j+8)%2==0){
                pipe(p+Y*.029,p+Y*.116,.104,C(0x67646a));
                if(!shadow){
                    s.plate(p+Y*.117,edge.u*.051,edge.w*.051,zinc,11,.123);
                    s.plate(p+Y*.119,edge.u*.036,edge.w*.036,C(0x37333b),11,.188);
                }
            }
            if(!shadow){
                for(double x:{-.116,.116})for(double z:{-.091,.091})
                    bolt(p+edge.u*x+edge.w*z+Y*.037,.017,.61);
            }
        }
    }
    // A little morning chalk at the threshold and wear along the tar line.
    if(shadow)return;
    Basis a=b.off(10.742,.004,-3.49);
    V centre=a.p(-2.,0,.714);
    if(!s.seen(centre,4.62))return;
    R r(t.seed,7351);
    for(int i=0;i<112;i++){
        double x=r(-6.1,.0);
        V P=a.p(x,.002,-.234*x+r(-.521,.526));
        V Q=P-a.u*r(.025,.241)+a.w*r(.013,.087);
        c.taper(P,Q,r(.004,.028),.00084,r()>.69?white.alpha(.259):ink.alpha(.176),.068);
    }
    if(t.northward){
        auto prints=[&](const Print* begin,const Print* end,bool leader){
            for(auto step=begin;step!=end;step++){
                if(step->t>time||step->x<span+3.141)break;
                V p=footPoint(*step,leader)+Y*.002;
                double pigment=.153*sat((step->x-span-2.27)/8.);
                double strength=smooth(step->t,step->t+.147,time);
                V f=norm(-X+Z*(leader?.261:.778)),u=cross(f,Y);
                s.plate(p-f*.026,f*.046,u*.042,C(0xebddbf,pigment*strength),9,.119);
                s.plate(p+f*.123,f*.065,u*.047,C(0xf2dbb1,pigment*.81*strength),9,.118);
                c.line(p+f*.128-u*.04,p+f*.116+u*.043,.009,ink.alpha(.66*pigment*strength),.249);
            }
        };
        prints(captainWalk,captainWalk+12,true);
        prints(partnerWalk,partnerWalk+15,false);
    }
}
} // namespace wire::twins
