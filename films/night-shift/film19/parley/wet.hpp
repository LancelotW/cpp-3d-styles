#pragma once
#include "events.hpp"
#include "wash.hpp"

namespace current {
using namespace court;
constexpr C darkLip=0x1d5458,wave=0x348583,film=0x70b5a6,clear=0xa2d7bf,bubble=0xf2f8d7,bright=0x96fff9da;
inline double life(double t,double total){return between(t,0.,.083*total,.61*total,total);}
template<class F>inline Stroke path(double lo,double hi,int count,F point){
    Stroke h;h.p.reserve(count+1);
    for(int i=0;i<=count;i++)h.L(point(mix(lo,hi,double(i)/count)));
    return h;
}
template<class F>inline void swipe(double lo,double hi,double thick,C c,int n,F point){
    if(thick<=.00001||n<=1)return;
    Stroke h;
    for(int i=0;i<2*n;i++){
        int k=i<=n?i:2*n-i;
        double u=k/double(n),a=mix(lo,hi,u);
        P b=point(a-.0003),d=point(a+.0003),side=norm(d-b).perp();
        double weight=std::max(0.,4*u*(1.-u));
        h.L(mix(b,d,.5)+side*((i>n?-1.:1.)*thick*.52*weight*(1.1-.19*u)));
    }
    paint(h,c);
}
inline void shadeAt(const Pose& g){
    if(!visible(g.shoulder+P{0,247.*g.scale},483.*g.scale))return;
    double sc=g.scale;
    double depth=bed(g.shoulder.x);
    double wet=step(0.,16.,depth);
    P center={g.shoulder.x-g.side*80.*sc+76*sc,min(0.,depth)+19.*sc};
    C hue=tint(0x5e392b,0x153e48,wet);
    if(visible(center,369.*sc)){
        for(int k=0;k<7;k++){
            Opacity shade((.023-k*.0013)*(g.calf?.84:1.));
            ellipse(center+P{(6.3-k)*2.,(k-4.)*1.28}*sc,(330.-k*16.)*sc,(52.-k*4.391)*sc,hue,0,0,.049);
        }
        if(!g.calf&&wet<.99){
            Opacity shade(.062*(1.-wet));
            auto a=g.shoulder+P{112.*g.side+64.,-1.*g.shoulder.y+min(depth,0.)+31.};
            ellipse(a,83.,29.,hue);
            line(a,a+P{88.*g.side,-14},hue,23.);
        }
    }
    for(int i=0;i<4;i++){
        P foot=g.foot[i];
        if(!visible(foot,94.*sc))continue;
        double level=bed(foot.x),farY=(i&1?-11.:0.)*sc;
        double water=step(.0,14.,level);
        P surface={foot.x,min(.0,level)+farY};
        double weight=step(52.,1.,g.gait[i].lift);
        for(int j=0;j<5;j++){
            double q=j*.25;
            Opacity a((.025+.071*weight)*(.97-.71*q));
            double r=(25.+q*18.+g.gait[i].lift*.471)*sc;
            ellipse(surface+P{3.+1.4*j,.33*j}*sc,r,(4.5+q*7.)*sc,tint(0x4f2c25,0x103432,water));
        }
        if(level<.08&&weight>.2){
            Opacity falloff(.36*weight);
            ellipse({foot.x+1.,surface.y+.91},28.*sc,2.363*sc,0x4d3021);
        }
    }
}
struct Bath {
    int first,last;
    double unit,clock;
    vector<C> saved;
    struct Toe {double surf,force,shimmer,body;};
    vector<Toe> range;
    Bath(const View& v,const Pair& pair):first(0),last(0),unit(v.span/page.w),clock(v.t){
        if(v.t<47.7||v.bottom()<-19.||v.top()>39.||v.shot==Shot::regalia)return;
        if(!reaches(pair.red)&&!reaches(pair.blue))return;
        first=std::clamp(int((-17.5-v.top())/unit),0,page.h);
        last=std::clamp(int((39.5-v.top())/unit)+1,0,page.h);
        if(first>=last)return;
        auto row=page.raster.data();
        saved.assign(row+first*page.w,row+last*page.w);
        range.resize(page.w);
        const double t=v.t;
        for(int i=0;i<page.w;i++){
            double x=v.left()+(i+.5)*unit;
            auto& z=range[i];
            auto&g=x<0?pair.red:pair.blue;
            double sc=g.scale,near=0.,far=0.;
            for(int k:{0,1,2,3}){
                double u=step(sc*29.,sc*20.,abs(x-g.foot[k].x));
                if(k&1)far=max(far,u);else near=max(near,u);
            }
            double waves=sin(.214*x+2.92*t)*.5+.371*sin(.347*x-3.13*t)+.2*sin(.528*x+5.13*t);
            z.surf=sc*(.6-9.43*far*(1.-near))+.617*waves;
            z.force=step(.0,3.1,bed(x)+.114);
            z.body=.745+.09*sin(.211*x+1.42*t)+.03*waves;
            z.shimmer=.56*sin(.31*x-.61*t)+.25*cos(.51*x+.97*t);
        }
    }
    void close(const View& v)const{
        if(saved.empty())return;
        vector<C> line(page.w);
        double t=v.t;
        for(int j=first;j<last;j++){
            auto row=page.raster.data()+page.w*j;
            auto base=saved.data()+(j-first)*page.w;
            std::copy_n(row,page.w,line.begin());
            const double y=v.top()+(j+.5)*unit;
            double phase=sin(y*.71-2.96*t)+.38*sin(y*2.16+t*1.45)+.336*cos(y*.32+2.81*t);
            double light=sin(y*1.814+t*4.06)*.034+.026*phase;

            for(int k=0;k<page.w;k++){
                auto a=range[k];double h=y-a.surf;
                if(h<0||a.force<.03)continue;
                double q=step(0.,6.,h)*a.force;
                int m=std::clamp(k+int(q*(a.shimmer+phase)*1.01/unit),0,page.w-1);
                C c=line[m];if(c==base[m]){row[k]=base[k];continue;}
                double wet=step(0.,1.017,h)*a.force;
                double volume=1.-step(0.,36.,h);
                double through=.261+.456*volume+.132*a.body+.87*light;
                int alpha=int(256*mix(1.,through,wet));
                int jade=int(wet*(54.+(1.-volume)*42.));
                C pigment=over(c,y>5.?0x52988f:0x479889,jade);
                C bedColour=over(base[k],0x367c75,int(108.*wet));
                row[k]=over(bedColour,pigment,alpha);
            }
        }
    }
};
// Small broken threads of paint around a moving rim. Full ellipses make
// mechanical-looking ripples. Each crest here contains a changing economy
// of fat and thin strokes and breaks where it turns away from the light.
inline void ring(P p,double R,double depth,double phase,double power,int seed,double rate=0.,double front=-1.){
    if(R<.271||power<.006||!visible(p,R+4.))return;
    Dice d(seed);
    double sway=phase+.16*sin(seed*.17);
    double fine=min(1.36,max(.17,.011*R));

    P axis{R,rate*R},lateral{0,depth};
    auto at=[&](double u){
        double a=u;
        double r=1.+.021*sin(5*u+sway)+.014*sin(9*u-.7*sway)+.009*cos(17*u+.34*sway);
        return p+axis*(r*cos(a))+lateral*(r*sin(a))+
          P{0,fine*(.38*sin(11*u-sway)+.237*sin(31*u+.731*sway))};
    };
    int pieces=9+int(hash(uint32_t(seed))%3);
    double begin=front==1?.025:front==0?pi+.015:d.f(-.773,1.43);
    double coverage=front<0?tau:pi-.04;
    if(front>=0)pieces=max(3,pieces/2+1);
    double period=coverage/pieces;
    for(int j=0;j<pieces;j++){
        double a=begin+period*(j+d.f(-.061,.212)),b=begin+period*(j+d.f(.541,1.214));
        double h=d.f(.57,1.33);
        if(d.p(.13))continue;
        double sparkle=sat(.52+.45*sin(sway+4.058*j)+.147*d.f());
        double weight=fine*min(1.,power*2.9);
        {Opacity veil(.723*power);
            swipe(a,b,1.39*weight*h,darkLip,10,at);
        }
        auto hi=[&](double u){return at(u)+P{.21,-.805*weight};};
        {Opacity sheen(power*min(1.,sparkle+.11));
            swipe(a+.035,b+.032,1.126*weight*h,j%3?waterPearl:foam,9,hi);
        }
        if(d.p(.43)){
            double lo=d.f(a,b-.012),dist=d.f(.018,.126);
            auto loat=[&](double u){return at(u)+P{0,fine*2.095};};
            Opacity trace(power*(.54+.46*sparkle)*step(16.,31.,screen(R)));
            swipe(lo,lo+dist,.535*weight,h>1.12?gold:pearl,6,loat);
        }
    }
}
inline Stroke riverCove(const View& v,double width=0.){
    Stroke shape;
    for(int side:{RED,BLUE})for(int i=0;i<=144;i++){
        double z=mix(-4400.,6398.,side==RED?i/144.:1.-i/144.);
        shape.L(v.bank(side,z)-P{width*side,0.});
    }
    return shape;
}
inline void ripples(const View& v,const vector<Wake>& q,int before){
    if(q.empty())return;
    Clip intoRiver(riverCove(v));
    double t=v.t;
    double pitch=.227+.241*v.pitch;
    for(auto& w:q){
        double age=w.age(t),s=w.scale;
        if(age<0.)continue;
        double active=w.strength*step(3.02,.313,age);
        P p=w.p;
        for(int k=0;k<3;k++){
            double u=age-.126*k*sqrt(s);if(u<=.0)continue;
            double r=w.span(w.birth+u);
            double hold=active*step(.0,.083,u)*(1.-.347*k);
            double level=pitch*r*(1.+.014*k);
            ring(p,r,level,age*3.13+k*1.89,hold,w.seed+k*173,.006*k,before?0.:1.);
        }
    }
}
// At the half-step the sole never clears the surface. The submerged
// toes carry a low bow of water, travelling on when the foot settles.
inline void bowAtAnkle(const Pose& g){
    double t=g.s;
    if(g.side!=BLUE||g.calf||t<92.21||t>94.99)return;
    P foot=g.foot[1];
    double q=step(7.,46.,g.foot[0].x-foot.x)*between(t,92.31,92.77,93.38,94.29);
    if(q<=.002)return;
    double lift=g.gait[1].lift;
    double past=step(93.176,94.41,t);
    double high=q*(1.4+lift*.153+1.34*wavelet((t-93.388)/.198));
    P base={foot.x-.7,-9.62};
    for(int i=0;i<3;i++){
        double span=25.6+lift*.35+(.491+.283*i)*past*66.+i*4.86;
        auto lip=[&](double a){
            double w=.28*sin(6.88*a-t*4.17)+.424*cos(8.22*a+1.88*t)+.18*sin(20.11*a+t*5.1);
            double dx=(span+.55*w)*cos(a);
            double dy=(4.82+.243*(span-25.))*sin(a)-high*wavelet((a-3.054)/.68)*(1.-.28*i)+.496*w;
            return base+P{dx,dy};
        };
        auto crest=[&](double a){return lip(a)+P{-.43,-.73};};
        double thickness=(.887-.156*i)*q;
        {Opacity shade(.70*thickness);
         swipe(1.651,4.274,2.58*thickness,darkLip,37,lip);
         swipe(1.692,4.527,1.43*thickness,clear,37,crest);}
        {Opacity light(thickness);
           swipe(1.716+.19*i,2.892+.118*i,.927*thickness,bubble,24,crest);
           swipe(2.979+.118*i,4.266-.21*i,.81*thickness,i?clear:foam,24,crest);}
        for(int j=0;j<8;j++){
            double pulse=fract(.601*t+rnd(j,439,i));
            double a=mix(2.796,3.971,pulse)+.264*sq(rnd(j,i));
            P at=crest(a)+P{.24,-.309}*high;
            double r=q*sin(pi*pulse)*(.18+.452*rnd(i,933,j));
            if(r>.031)ellipse(at,r,r*.77,wave,bubble,r*.24);
        }
    }
}
inline void waterline(const Pose& g){
    double t=g.s,sc=g.scale;
    for(int idx:{1,3,0,2}){
        P foot=g.foot[idx];double bedY=bed(foot.x);
        if(bedY<.04||!visible(foot,77.*sc))continue;
        double far=(idx&1?-10.:0.)*sc;
        double wet=step(.02,5.,bedY)*step(-3.7*sc,1.46*sc,foot.y-far);
        if(wet<.01)continue;
        if(idx&1){
           double nearX=abs(g.foot[idx-1].x-foot.x);
           wet*=step(4.*sc,45.*sc,nearX);
        }
        P p={foot.x,far+1.04*sc};
        double radius=(idx>=2?24.:25.)*sc;
        double v=t*(1.69+.087*idx)+g.side*1.18+idx;
        double roll=g.gait[idx].cycle;
        double rolloff=sin(pi*roll);
        double turn=1.28*sin(.714*v)+.59*sin(2.149*v);
        double dx=-(idx>1?4.1:1.6)*sc*g.side;
        p.x+=dx+.87*turn;
        ring(p,radius*1.184,4.92*sc,v,.91*wet,int(idx*3335+912),.017*sin(v),1.);
        ring(p,radius*(1.69+.105*sin(.6*v)),6.82*sc,1.201*v,.404*wet,idx*11411+3,.01,1.);
        for(int i=0;i<3;i++){
            double phase=.58*i+v;
            double y=i*.578;
            auto lip=[&](double u){
                return p+P{radius*u,sc*(y+.859*sin(4.579*u+phase)+.613*cos(7.221*u-.93*phase)+
                    .223*sin(19.72*u+1.662*phase)+1.517*sqrt(sat(1.-u*u)))};
            };
            double mid=.2+.147*sin(v);
            Opacity wetpaint(wet*(i?.654:.91));
            swipe(-1.17,mid,(i?.633:1.211)*sc,i?film:bubble,19,lip);
            swipe(mid+.055,1.14,(i?.614:.833)*sc,i?darkLip:clear,16,lip);
        }
        if(rolloff>.06){
            for(int i=0;i<2;i++){
                double w=radius*(1.34+.572*i+rolloff*.22);
                ring(p+P{-.37*w*rolloff*g.side,0},w,w*.204,turn*1.27,
                     wet*rolloff*(.814-.231*i),37+idx*7781+i*26712,0.,1.);
            }
        }
    }
}
inline void sip(const Pose& g){
    if(!visible(g.tip,111.*g.scale))return;
    double sc=g.scale,t=g.s,active=step(-9.*sc,4.*sc,g.tip.y);
    if(active<.006||t<90.)return;
    P p={g.tip.x,0.};
    for(int j=13;j<28;j++){
        P a=g.chain[j],b=g.chain[j+1];
        if(a.y<0.&&b.y>=0.){p.x=mix(a.x,b.x,-a.y/(b.y-a.y));break;}
    }
    for(int i=0;i<6;i++){
        double u=fract(t*1.115+.20*i);
        double span=(11.+u*49.)*sc;
        ring(p,span,span*.216,2.7*u+.91*i,active*(1.-u)*.633,477+i*163);
    }
    auto inlet=[&](double u){return p+P{13.*u,(.85+.608*sin(6.49*u+6.*t)+.336*sin(11.*u-4.2*t))}*sc;};
    Opacity veil(active*.91);
    swipe(-1.12,.712,.797*sc,bubble,34,inlet);
    swipe(.64,1.33,.76*sc,film,9,inlet);
    for(int j=0;j<19;j++){
        double u=fract(1.17*t+.0923*j);
        P a=inlet(mix(-1.,1.31,rnd(j,214)))+P{2.4*u,-4.29*u}*sc;
        double r=sc*(.18+.41*rnd(j,715))*sin(u*pi);
        if(r>.031)disk(a,r,clear,bubble,.148*sc);
    }
}
}
