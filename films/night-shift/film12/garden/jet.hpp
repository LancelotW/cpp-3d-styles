// This file is part of spring.hpp. The three material constants and the
// axial stroke/teardrop brushes are part of the same small painter.
struct WaterTop{P at;double release,surge;};
inline WaterTop centralJet(double t){
    P rest={fx+1.64*sin(9.4*t),-67.1-5.48*sin(7.13*t+.52)};
    constexpr double free=.267;
    P cap=marble(2.50+std::clamp(t,.0,free))+P{0,10.85};
    double follow=step(-.141,-.009,t);
    double u=max(0.,t-free);
    if(u>0.){
        P v=(marble(2.50+free)-marble(2.50+free-.0001))*10000.;
        cap=cap+v*u+P{-u*u*336.,u*u*1892.};
        // The core dwindles before the disconnected drops return to the pool.
        follow*=step(.914,.704,t);
        cap.y=min(-63.,cap.y);
    }
    return {mix(rest,cap,follow),step(.188,.411,t)*step(.927,.789,t),step(-.031,.154,t)*step(.91,.69,t)};
}
inline void climbingWater(P root,P control,P top,double scale,int i,double pulse,C jadeC){
    double t=timeL;
    // An irregular blue line, wet colour, a fore-edge of silver, and several
    // pieces left in reserve as the column thins into foam.
    auto on=[&](double s){return mix(mix(root,control,s),mix(control,top,s),s);};
    auto normal=[&](double s){return norm(mix(control-root,top-control,s)).perp();};
    auto joint=[&](double s){
       double angle=i*11.54+23.43*s-10.74*t;
       double dx=scale*sin(pi*s)*pulse*(.33*sin(angle)+.21*cos(2.14*angle));
       return on(s)+normal(s)*dx;
    };
    auto rad=[&](double u){
       double width=(.77+.26*cos(3.12*u)+.28*sq(u*u))*(.934+.135*sin(12.*u-15.12*t+i*2.));
       return scale*width;
    };
    int n=std::clamp(int(length(top-root)*.148),12,69);
    Stroke shape,high,thread;
    for(int j=0;j<=n;j++){
       double u=j/double(n);
       P a=joint(u),s=normal(u)*rad(u);
       shape.L(a+s);
       high.L(a-s*.39);
       thread.L(a+s*.63);
    }
    for(int j=n;j>=0;j--){double s=j/double(n);shape.L(joint(s)-normal(s)*rad(s));}
    paint(shape,jadeC,wateredge,.84);
    pen(high,0xe0ecd1,.95);
    pen(thread,0x479baf,.64);
    for(int j=0;j<6;j++){
       double v=fract(t*(2.47-.75*pulse)+j*.173+i*.117);
       double d=1.65*rad(v)*cos(7.94*i+.91*j);
       P a=joint(v)+normal(v)*d;
       P b=joint(min(1.,v+.059))+normal(v)*d;
       blade(a,mix(a,b,.51)+P{.17,0},b,1.56,j%2?foam:ivory);
    }
}
inline void jetCrown(double t){
    auto jet=centralJet(t);
    double a=jet.surge;
    // The silver plume supports the ball for just over a quarter second.
    // Seven principal streams peel away at slightly different heights.
    for(int j=0;j<7;j++){
       int i=j%2?j/2:6-j/2;
       double phase=i*1.779+timeL*8.419;
       double pos=(i-3)/3.,deflect=11.01*pos;
       P p={fx+deflect,-54.61};
       double depth=(8.2+4.1*sin(phase))*(.68+.32*jet.release);
       double side=pos*(6.9+jet.release*(29.+7.*sin(i*7.4)))+jet.release*4.*sin(phase*.78);
       double sag=(3.12+depth*abs(pos))*(1.-a)+jet.release*(abs(pos)*(22.61+11.34*cos(phase))+5.91*sin(phase));
       P end=jet.at+P{side,sag};
       if(t>.41){
          double fall=step(.41,.88,t);
          end.y+=fall*32.*cos(phase*.671+i);
          end.y=min(-56.3,end.y);
       }
       P mid={mix(p.x,end.x,.27)+a*(pos*12.46+3.72*cos(phase*.6)),mix(p.y,end.y,.580+.051*sin(phase))};
       double r=(2.10+.22*cos(phase))*(1.+.39*a);
       if(t>.488)r*=1.-.30*sin(pi*sat((t-.488)/.41));
       climbingWater(p,mid,end,r,i,a,i%2?0x61afb7:0x99cebe);
       teardrop(end,end-mid,r*1.59,foam);
       if(jet.release<.031)continue;
       double q=jet.release,dir=pos>=0?1.:-1.;
       double f=(5.7+3.*cos(phase*.41))*q;
       P contact=end-P{dir*f*.29,-f*1.17};
       P crest=end+P{dir*f,-f*(1.39+.72*sin(phase))};
       P drop=end+P{dir*f*2.3,f*(.21+cos(phase*.53))};
       Stroke hook(contact);hook.Q(end-P{0,4.*q},crest,8)
           .Q(mix(crest,drop,.64)+P{dir*f*.5,-f},drop,9);
       pen(hook,wateredge,2.07*q);pen(hook,foam,1.28*q);
       disk(drop,r*.91*q,foam,wateredge,.64);
       for(int j=0;j<4;j++){
           double h=fract(6.22*t+1.367*i+j*.243);
           P star=end+P{dir*q*h*(20.+5.32*j),-q*(11.-2.81*sin(phase)+h*(50+3.42*j)-h*h*68.)};
           double radius=(.66+.94*sin(pi*h))*q;
           disk(star,radius,ivory,wateredge,.45);
       }
    }
    if(t<-.02||t>.98)return;
    // A many-fingered splash uncurls around the red ball just at release.
    for(int i=0;i<14;i++){
       double delay=.002+.151*rnd(i,731);
       double v=(t-delay)/(.43+.44*rnd(i,732));if(v<=0.||v>=1.)continue;
       double side=i%2?-1.:1.;
       P p=marble(2.5+delay)+P{side*(5.8+6.5*rnd(i,711)),9.8};
       double launch=137.+131.*rnd(i,818);
       P u=p+P{side*mix(38.,191.,rnd(i,71)), -launch};
       P target={fx+side*mix(81.,215.,rnd(i,72)),15.1+34.*rnd(i,91)};
       auto along=[&](double q){return mix(mix(p,u,q),mix(u,target,q),q);};
       P head=along(v),tangent=along(v+.003)-head;
       double size=(1.06+2.93*rnd(i,52))*step(1.,.71,v);
       if(v<.74){
           double before=v-(.026+.225*step(.49,.0,v))*step(.74,.52,v);
           filament(p,u,target,max(.0,before),v,max(.36,size*.66),foam,11);
       }
       if(size>.24)teardrop(head,tangent,size,foam);
    }
}
inline void impactRing(P center,double radius,double intensity,double start,int i,C c){
   if(intensity<.004||!visible(center,radius*1.24))return;
   Place squash(center,{radius,0},{0,radius*.411});
   double end=start+1.72+.42*sin(i*-71.);
   arc({0.,0},{1,0},{0,1},start,end,c,max(.34,1.33*intensity)/radius,19);
   arc({0.,0},{1.11,0},{0,1.11},start+.47,end,foam,max(.19,.71*intensity)/radius,13);
}
inline void toeSplash(P p,double start,int seed,bool arrival){
    double t=timeL-start;
    if(t<0.||t>.83)return;
    double e=step(.831,.211,t);
    for(int j=0;j<5;j++){
       double u=t-.027*j;
       double h=step(0.,.057,u)*e;
       if(u<0.||h<.01)continue;
       impactRing(p,15.+77.*u,h,.83*j+1.2*t,j,j%2?foam:ripple);
    }
    for(int i=0;i<18;i++){
        double a=(t-.062*rnd(i,seed))/(.255+.309*rnd(i,seed,13));
        if(a<0||a>1.)continue;
        double s=(arrival?1.:-1.)*(i%2?.66:1.);
        P a0=p+P{(i%2?1.:-1.)*(11.+rnd(i,seed)*4.3),-4.};
        P c=a0+P{s*(7.+rnd(seed,i)*19.),-32.-52.*rnd(seed,27,i)};
        P d=a0+P{s*(24.+rnd(seed,i,9)*35.),8.+24.*rnd(seed,i,8)};
        double k=sin(pi*a),r=(1.26+2.19*rnd(seed,i,208))*k;
        P q=mix(mix(a0,c,a),mix(c,d,a),a);
        if(i%4==0&&a<.59&&r>.31)filament(a0,c,d,max(.0,a-.33),a,r*.76,foam,10);
        if(r>.26)teardrop(q,mix(c-a0,d-c,a),r,i%2?foam:ivory);
    }
}
