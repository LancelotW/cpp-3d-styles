#pragma once
// A print stays on the bank after the padded foot rolls off it. The little
// embankment on the leading edge takes the first water, then crumbles.
namespace march {
inline void impress(const View& v,const giants::Pose& g){
    if(v.shot!=Shot::charge||v.take>1)return;
    for(int i=0;i<2;i++){
        const auto& foot=g.gait[i];
        double age=v.t-foot.down;
        if(age<0.||age>2.14)continue;
        auto touchdown=giants::footfall(foot.down+.0001,g.side,i,g.scale);
        P p=touchdown.pad;
        if(!visible(p,91.)||bed(p.x)>2.)continue;
        double wet=step(-8.,1.,bed(p.x));
        double take=step(0.,.098,age)*step(2.14,1.61,age);
        double load=step(0.,.156,age)*step(.713,.187,age);
        Place root(p,g.scale,0,g.side<0);
        int seed=int(foot.down*1.e3)+37*i;
        auto rim=[&](double t) {
            return P{(28.91+1.71*load)*cos(t)+.338*sin(27*t+seed),
                     (7.54+1.2*load)*sin(t)+.49*sin(13*t+.72*seed)+.41};
        };
        {
            Opacity pigment(.39*take);
            ellipse({.4,.56},28.5,7.06,tint(0x875735,0x6d5131,wet));
            for(int k=0;k<7;k++){
                double a=.105+k*.412+.074*sin(3*k+seed);
                swipe(a,a+.417,1.52,k%3?0x694329:0x936442,17,rim);
                swipe(a+.048,a+.391,1.18,0xffe1ae,16,[&](double u){return rim(u)+P{.6,1.04};});
            }
        }
        for(int k=0;k<71;k++){
            Dice d(seed*1747u+k*3613u);
            double angle=d.f(-.29,3.41),delay=d.f(.0,.073),a=age-delay;
            double up=d.f(13.,119.),vx=d.f(28.,131.),size=.16+1.1*sq(d.f());
            double span=2.*up/980.;
            if(a<=0.||a>span+.147)continue;
            P base=rim(angle);
            double dx=cos(angle)*vx*min(a,span);
            double dy=.21*sin(angle)*vx*min(a,span);
            P q=base+P{dx,dy};
            double y=min(0.,490.*a*a-up*a);
            Opacity grain(.79*step(.0,.024,a)*step(span+.147,span,a));
            ellipse(q,size*1.1,.29*size,0x956842);
            q.y+=y;
            ellipse(q,size,.638*size,k%3?0xac713a:0x764531,0x62412e,.18,angle+6.2*a);
            disk(q+P{-.27,-.19}*size,.413*size,0xffdea0);
        }
    }
}
}
