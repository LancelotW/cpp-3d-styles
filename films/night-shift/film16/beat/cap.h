#pragma once
namespace gazette::beat {
inline void Head::back()const{
    // The cap bears on a ridge of hair. At the nape it fans downward in
    // little groups, shorter behind each ear and just long enough to catch
    // against the collar. No flat cutoff along the occiput.
    auto end=[&](double z){
        double q=abs(z);
        return 29.-56.*smooth(.88,1.211,q)+44.*smooth(1.34,1.54,q)
           -66.*smooth(1.61,2.032,q)-33.*smooth(1.96,2.72,q)
           -5.1*sin(8.52*z+1.71)-2.4*sin(14.37*z)
           +(call?7.:0.)+(wireless?-4.:0.);
    };
    auto find=[&](double r,double f,double lift){
        double y=mix(69.,end(r),f);
        double bend=(3.63+3.91*sin(f*pi)+4.1*smooth(.76,.95,f))*(call?.53:1.);
        return polar(r,y,bend+lift);
    };
    int m=far?19:116;
    V prev[10];double value[10];
    for(int j=0;j<=m;j++){
        double r=mix(.929,tau-.929,j/double(m));if(r>pi)r-=tau;
        V now[10];double val[10];
        for(int k=0;k<10;k++){
            double f=k/9.;
            now[k]=find(r,f,0.);
            val[k]=16.+12.*sin(r*5.9-.7*f)+43.*lake((abs(r)-1.285)/.273,(k-6.)/2.6);
            if(wireless)val[k]-=8.;
            if(j&&k)c.quad(prev[k-1],prev[k],now[k],now[k-1],grey(value[k-1]),grey(value[k]),grey(val[k]),grey(val[k-1]));
        }
        for(int k=0;k<10;k++)prev[k]=now[k],value[k]=val[k];
    }
    if(far)return;
    R r(419,id);
    for(int i=0;i<116;i++){
        double rad=r(.937,5.32);if(rad>pi)rad-=tau;
        double bottom=clamp(end(rad),-94.,41.);
        double l=r(7.6,26.),depth=r(.2,4.);
        double advance=(rad>0?1.:-1.)*r(.021,.099);
        V start=polar(rad-advance*.6,bottom+l,5.14+depth),
          knuckle=polar(rad,bottom+r(0.,4.),10.6+depth),
          finish=polar(rad+advance*.72,bottom-r(1.7,9.9),7.93+depth);
        wedge(start,knuckle,finish,r(.002,.006),r(.002,.0065),.00014,K,.4,4);
    }
    for(int j:{-1,1})for(int i=0;i<29;i++){
        double angle=r(1.013,1.47),k=i*.0128+.42;
        V from=find(angle*j,k-.206,1.874);
        V to=find((angle+.109)*j,min(.996,k+.261),3.214);
        V turn=find((angle+.053)*j,.161+k,2.873);
        C color=i%7==0&&!call?(wireless?T:W):(call?N:i%3?B:K);
        wedge(from,turn,to,.00021,r(.00081,.00261),.00009,color,.57,5);
    }
    // At the reverse angle the hair is a larger mass than the face.
    // Cut a few combed locks of reflected sky, leaving the crown black.
    if(sergeant&&at>364.)for(int side:{-1,1}){
        for(int i=0;i<21;++i){
            double angle=side*(1.552+.056*i+.011*sin(1.787*i));
            double k=.52+.163*sin(.66*i+1.126)+.043*sin(i*3.83);
            double x=1.3+.4*(i%3);
            V start=find(angle-side*.062,k-.126,x);
            V mid=find(angle+side*.098,k+.058,x+1.1);
            V end=find(angle+side*(.111+.022*sin(4.*i)),min(1.,k+.261),x+1.72);
            C tone=i%6==1?B:i%7==2?T:N;
            wedge(start,mid,end,.00014,.00176+.00147*(i%6==1),.000076,tone,.64,8);
            if(i%4==1)wedge(start+Y*.004,mid+Y*.0036,end+Y*.003,.000085,.00127,.00021,B,.58,8);
        }
    }
    if(at>464.)for(int i=0;i<26;i++){
        double angle=-r(2.297,3.56);if(angle<-pi)angle+=tau;
        double j=r(.28,.73);
        V from=find(angle,j,1.31);
        V over=find(angle-.066,j+.137,1.82);
        V to=find(angle-.085,j+.292,2.46);
        wedge(from,over,to,.00007,r(.00063,.00147),.00012,i%3?N:B,.48,5);
    }
}
inline void Head::earAndHair(int side)const{
    double j=side;
    // A tilted, cupped shell. Its rim rolls forward and bends at the root.
    V l=norm(b.u*j*.971+b.w*.243),x=norm(b.u*j*.243-b.w*.971),y=b.v;
    V e=local(76.9*j,-14.52,-10.94);
    double q=call?.893:(wireless?1.086:1.);
    auto P=[&](double X,double Y,double Z){return e+(x*X+y*Y+l*Z)*(.001*q);};
    auto path=[&](double r,double t){
        double u=cos(r),v=sin(r);
        double Y=(31.62+v*1.83)*v*t;
        double X=(16.61+3.49*v)*u*t+Y*.193-1.42;
        double rise=5.26+2.7*u-1.231*v+6.1*fall((t-.79)/.19)-2.91*fall((t-.19)/.2)-8.5*smooth(.84,1.,t);
        return P(X,Y,rise);
    };
    turn([&](int i,double r){
        double t=(i+.01)/10.01;
        double value=(call?14.:65.)+(!call?91.:57.)*smooth(.39,.77,t)-61.*smooth(.857,.98,t)-43.*cos(r+1.23);
        return Daub{path(r,t),grey(value)};
    },36,10,1.16,false);
    // The back of the pinna is visible over his left shoulder. Its
    // smaller counter-curve, the crease against the temple and the roll
    // of the helix survive separately in the reverse shot.
    auto shell=[&](double r,double t){
        double a=cos(r),b=sin(r);
        double y=(31.62+b*1.83)*b*t;
        double x=(16.61+3.49*b)*a*t+y*.193-1.42;
        auto q=P(x+1.38*t*a,y+.43*b,-6.13+3.4*a*t+4.1*sq(t));
        return mix(q,path(r,1.),smooth(.837,1.,t));
    };
    turn([&](int i,double r){
        double t=i/9.;
        double a=cos(r),b=sin(r);
        double light=17.+46.*smooth(.0,.722,a)-21.*smooth(.68,.22,t);
        light+=74.*smooth(.57,.98,t)*smooth(-.33,.59,a+.023*b);
        return Daub{shell(r,t),grey(light)};
    },36,9,.97,false);
    auto edge=[&](double r){return path(r,1.);};
    trace(edge,-1.84,1.29,.00187,.0029,K,.57,23);
    trace([&](double r){return shell(r,.82)-l*.0006;},-1.048,1.14,.00032,.0019,call?B:W,.63,20);
    trace([&](double r){return shell(r,.626)-l*.00093;},-.95,.615,.00118,.00272,K,.73,16);
    trace([&](double r){return path(r,.79)+l*.00088;},-.94,1.37,.00078,.00222,call?B:W,.62,22);
    auto pin=[&](double u,double v){return P(u,v,11.18);};
    pencil(pin,{{-11.,8.,1.28},{-6.,17.,4.49},{1.,21.1,3.93},{11.,19.,2.92},{13.,11.,2.31},{11.,-1.4,1.16}},K,1.,.38);
    pencil(pin,{{-8.41,7.16,.71},{-2.62,5.9,4.1},{.71,.26,6.86},{-.7,-9.,6.01},{-5.,-12.1,2.7}},K,1.,.61);
    pencil(pin,{{4.2,15.3,.17},{4.9,8.37,2.73},{6.91,2.,3.29},{4.54,-6.37,2.42},{2.1,-12.1,.68}},call?B:W,1.,.49);
    pencil(pin,{{-10.,-1.,.24},{-9.,-6.,3.23},{-5.,-7.,1.18}},call?B:W,1.,.49);
    pencil(pin,{{-5.1,-16.,.36},{3.61,-16.7,1.79},{8.,-12.,.71}},K,.83,.47);
    pencil(pin,{{-5.,-21.,.44},{0.,-24.,4.6},{4.,-21.,.31}},call?B:W,.91,.38);
}
inline void Head::cap()const{
    // A low, stiff braid around the temples, soft nap above it and the
    // downturned, slightly concave patent peak. The back has a small sag.
    // The wool crown trails each change of direction by a few frames.
    double roll=sergeant?.021*pulse(48.318,48.581,48.713,49.109,t)
                          -.014*pulse(51.035,51.425,51.515,52.144,t)
                          +.012*pulse(32.796,33.098,33.19,33.588,t):0.;
    Basis v=b.lean((sergeant?-.033:wireless?.04:-.017)+.012*a.listen+roll);
    V origin=v.o;
    auto P=[&](double x,double y,double z){
        return origin+v.u*(.001*x*broad)+v.v*(.001*(y*stretch+.071*z)) +v.w*(.001*z);
    };
    struct Levels{double y,x,r,z,bank,gore;};
    constexpr Levels forms[]={
        {29.,80.,99.,-9.,.0,0.},{31.1,84.11,102.,-9.,.0,0.},
        {37.,84.2,103.,-8.,.0,0.},{51.,85.,104.,-7.,.0,0.},
        {64.,86.,104.,-6.,.0,0.},{67.,87.,105.,-5.,.02,.0},
        {70.,89.,107.,-6.,.035,.007},{83.,101.,114.,-2.,.085,.012},
        {95.,106.,119.,-1.,.11,.024},{100.,107.6,121.,-1.,.111,.028},
        {104.4,106.7,120.,-1.3,.111,.028},{108.1,103.1,117.,-1.6,.112,.029},
        {114.,91.,106.,-1.3,.104,.023},{119.,69.,78.,1.,.094,.017},
        {121.,41.,44.,2.,.083,.016},{122.,12.,12.,3.,.051,.004},{121.,1.,1.,3.,0.,0.}
    };
    auto net=[&](int j,double angle,double extra=0.){
        auto f=forms[j];double u=sin(angle),z=cos(angle);
        double shrink=1.-f.gore*(.71*cos(8.*angle+.11)+.31*sin(angle*3.));
        double x=(f.x*shrink+extra)*u+f.gore*136.;
        double d=(f.r*shrink+extra)*z+f.z;
        double sag=smooth(5.,10.,double(j))*(wireless?-1.31:-.42);
        double y=f.y+f.bank*d+sag*(6.32-1.4*z)+9.7*smooth(10.,15.,j)+f.gore*(65.*u-42.*cos(3.*angle));
        return P(x,y,d);
    };
    int count=far?20:68;
    turn([&](int i,double r){
        V p=net(i,r);
        double u=sin(r),d=cos(r),w=d*.78-u*.79;
        double c=18.;
        if(i<6)c=16.+44.*smooth(.32,.61,w)+8.*(i==4);
        else if(i<10)c=20.+69.*smooth(-.44,.08,w)+9.*sin(r*3.14);
        else c=64.+(1.-smooth(10.,15.,i))*(25.*smooth(-.81,.26,w)+22.*smooth(.34,.94,w)+3.1*sin(r*3.-i*.41)-18.*smooth(-.02,-.64,w));
        if(i==10)c+=17.;if(i==5)c=12.;
        return Daub{p,grey(c)};
    },count,int(std::size(forms))-1,far?0.:1.41,true);
    if(!far){
        for(int band:{1,5,9})trace([&](double r){return net(band,r,.39);},-pi,pi,.0015,.00168,K,.72,58);
        trace([&](double r){return net(10,r,.36);},-2.368,.683,.00028,.00189,T,.71,33);
        trace([&](double r){return net(9,r,.68);},-1.724,-.131,.00019,.00183,W,.86,26);
        for(int j=0;j<8;j++){
            double k=tau*(j+.48)/8.;
            for(int i=6;i<10;i++)rule(net(i,k,.64),net(i+1,k,.64),1.23,.8,K,.53);
            rule(net(10,k,.42),net(12,k,.42),.93,.17,N,.31);
        }
    }
    if(!far&&at>424.){
        // The quarters end in a turned seam hidden under the piping.
        // A break at the side button keeps this distinct from the braid.
        for(double j:{-1.,1.}){
            trace([&](double u){return net(7,j*u,.72);},1.617,2.57,.00242,.00023,N,.51,19);
            trace([&](double u){return net(6,j*u,.82);},1.734,2.932,.00082,.00151,K,.48,21);
            trace([&](double u){return net(8,j*u,1.02);},1.697,2.145,.00023,.00128,T,.57,13);
            V dart=net(11,1.92*j,.97)+v.v*.0011;
            V bend=net(12,1.921*j,.39)+v.v*.00112;
            V point=net(14,1.812*j,.17)+v.v*.00049;
            wedge(dart,bend,point,.00141,.00071,.00018,N,.49);
            V sew=net(3,1.957*j,2.04),a=norm(v.u*.35+v.w*(.937*j));
            boss(sew,a*.00352,v.v*.00317,K,N);
            ribbon(sew-a*.0029+v.v*.00083,sew+v.v*.00253,.00051,.0013,B,.72);
        }
    }
    auto brim=[&](double a,double q,double dy=0.){
        double u=sin(a),d=cos(a);
        double x=u*mix(81.,85.,q);
        double z=mix(41.+49.*d,41.+115.*d,q);
        double y=34.-q*(7.+24.*pow(d,1.02))+3.4*d+.82*u;
        return P(x,y+dy,z);
    };
    for(int j=0;j<37;j++){
        double u=mix(-1.567,1.567,j/37.),d=mix(-1.567,1.567,(j+1.)/37.);
        for(int i=0;i<4;i++){
            double a=i*.25,t=(i+1)*.25;
            quad(brim(u,a),brim(d,a),brim(d,t),brim(u,t),i==3&&u<-.62?B:K,.19);
            quad(brim(u,a,-3.7),brim(d,a,-3.7),brim(d,t,-3.7),brim(u,t,-3.7),K,.144);
        }
        quad(brim(u,1.),brim(d,1.),brim(d,1.,-3.7),brim(u,1.,-3.7),K);
    }
    if(far)return;
    trace([&](double u){return brim(u,.964,1.02);},-1.4,.336,.00039,.00164,W,.59);
    trace([&](double u){return brim(u,.76,.69);},-.631,1.15,.00218,.00015,B);
    auto chain=[&](double r,double outside,double ht){return P((85.+outside)*sin(r),38.6+3.6*(1.-cos(r))+ht,(103.+outside)*cos(r)-6.);};
    trace([&](double u){return chain(u,2.,.0);},-1.11,1.11,.0097,.0097,K,.47);
    trace([&](double u){return chain(u,4.,.0);},-1.11,1.11,.0047,.0046,sergeant?W:B,.71);
    for(int j:{-1,1}){
        V origin=chain(1.144*j,4.1,1.8);
        V x=norm(v.u*.54-v.w*.84*j);
        boss(origin,x*.0086,v.v*.0086,K,W);
        c.dot(origin,.002,K,1.);
    }
    // Small die-struck cap device, different from the breast shield.
    V badge=P(0,83.,108.8),x=v.u*.001,y=(v.v+v.w*.449)*.001;
    V screw=badge-v.w*.016;
    spot(screw+v.w*.012,x*16.,y*16.,K,.41);
    for(int j=-1;j<=1;j+=2)quad(badge+y*(j*18.)-x*9.,badge+y*(j*18.)+x*9.,screw+y*(j*18.)+x*9.,screw+y*(j*18.)-x*9.,K,0.);
    for(int j=-1;j<=1;j+=2)quad(badge+x*(j*17.)-y*11.,badge+x*(j*17.)+y*14.,screw+x*(j*17.)+y*14.,screw+x*(j*17.)-y*11.,K,0.);
    auto Q=[&](double a,double d){return badge+x*a+y*d;};
    area(Q,{{-20.,14.,0},{-11.,16.,0},{0.,19.,0},{10.,16.,0},{20.,14.,0},{18.,-6.,0},{12.,-15.,0},{0.,-22.,0},{-12.,-15.,0},{-18.,-6.,0}},W,.36);
    spot(Q(0,.4),x*13.,y*14.,K,.81,23);
    spot(Q(0,.8),x*10.,y*10.7,W,1.06,23);
    for(int i:{-1,1}){
        quad(Q(1.1*i,-5.76),Q(1.1*i,6.34),Q(5.41*i,6.34),Q(5.41*i,-5.76),B,1.39);
        pencil(Q,{{0.,16.,5.},{8.8*i,19.,5.1},{19.1*i,23.,2.3}},W,.93,.8);
    }
    ribbon(Q(-9.,-7.),Q(9.,-7.),.0023,.0021,B,1.34);
    ribbon(Q(-9.,-10.),Q(9.,-10.),.0014,.0014,K,1.34);
}
}
