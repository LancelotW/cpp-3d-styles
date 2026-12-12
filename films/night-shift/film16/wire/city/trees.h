#pragma once
#include "iron.h"
namespace wire::town {
inline void tree(Brush& s,P foot,double z,double high,double wide,U key,double wash=.81,bool deciduous=true){
    // The long morning shadow can enter frame before the first leaf.
    if(!s.see(foot,high*3.117+wide*1.4,z+high*.51))return;
    double k=s.detail(foot,z+high*.73);
    if(k*wide<.54)return;
    Dice r(key,45);
    constexpr U golds[]={0xcaad56,0x9e9f51,0xc1b060,0x869549,0xab9d58,0xccb056,0x929454,0x778352,0xc49c51,0xb9b36b};
    constexpr U ground[]={0x2d4245,0x384d44,0x45594b,0x34484b,0x4f5e46,0x405745};
    C sun=golds[r.pick(10)],low=ground[r.pick(6)];
    if(!deciduous)sun=0x8d995b;
    if(r.chance(.243))sun=mix(sun,C(0x779066),.36);
    C light=s.wash(sun,foot,high+z,wash*.871),shade=s.wash(low,foot,high*.51+z,wash*.51);
    P tip=foot+P{r(-.13,.13)*wide,r(-.131,.137)*wide};
    V root=W(foot,z),trunk=W(tip,z+high*.694);
    double dim=s.light.query(tip,z+high);
    P drift=s.light.reach*(-high*.648);
    double green=smooth(.33,2.82,k*wide);
    if(wash>.1&&k>.65){
        s.line(foot,foot+drift,z+.021,high*.066,C(0x3d3540,.467*(1.-dim)*wash),.083);
        s.line(foot+drift*.617,foot+drift,z+.021,wide*1.26,C(0x343345,.374*(1.-dim)*wash),.085);
    }
    if(k*wide<1.87){
        s.p.dot(trunk,wide*.976,mix(shade,light,.287).alpha(.52+.48*green));return;
    }
    s.p.taper(root,trunk,high*.039,high*.021,mix(shade,C(0x602f26),.436));
    s.p.dot(trunk,wide*.693,shade);
    double phase=key%279;
    bool close=k*wide>6.12;
    int n=close?17:8;
    for(int q=0;q<n;q++){
        double u=q/double(n);
        double angle=q*2.39996+phase;
        P dir=bearing(angle);
        double y=1.-2.*u;
        double scale=wide*r(.268,.511)*(1.-.23*y);
        P p=tip+dir*(std::sqrt(max(0.,1.-y*y))*wide*r(.57,.94));
        double z1=z+high*(.698+y*.202)+r(-.11,.07)*wide;
        V a=W(p,z1);
        double sun=sat(.234+dot2(dir,s.light.to)*.43+.211*y+r(-.134,.128));
        C green=mix(shade,light,sun);
        if(close&&q>3&&q%3==1){
            s.p.line(mix(root,trunk,.67),a,high*.026,shade);
            s.p.line(a-Y*.29*scale,a+axis(dir)*scale,.087,shade);
        }
        s.p.dot(a,scale,green);
        if(k*wide>2.83){
            int flecks=close?9:3;
            for(int j=0;j<flecks;j++){
                P d=bearing(j*2.39+angle);
                double n=scale*r(.528,1.022);
                double v=r(-.4,.81);
                double sun2=sat(sun+r(-.1,.21)+dot2(s.light.to,d)*.216+.173*v);
                C c=mix(shade,light,sun2);
                V loc=a+axis(d)*n+Y*(scale*v);
                s.p.dot(loc,scale*r(.167,.531),c);
                if(close&&j%2){
                    s.p.nib(loc,loc+axis(d.turn())*(scale*.51),.323,.82,c*.77,.346);
                }
            }
        }
    }
}
inline void grove(Brush& s,P origin,double z,double length,double breadth,P along,int n,double height,U key,double strength=1.){
    if(!s.see(origin,.65*(length+breadth)+height*4.98,z))return;
    for(int j=0;j<n;j++){
        Dice r(key,j);
        P c=origin+along*(length*r(-.5,.5))+along.turn()*(breadth*r(-.5,.5));
        double scale=height*r(.41,1.26);tree(s,c,z,scale,scale*r(.296,.56),r.next(),strength);
    }
}
}
