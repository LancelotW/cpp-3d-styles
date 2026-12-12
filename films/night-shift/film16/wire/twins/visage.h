#pragma once
#include "figure.h"
namespace wire::twins {
// The officers only come close for an instant. The nose, the mouth and
// the lid all grow out of the same turned section, so the profile reads
// even when it is just two or three strokes above the coat collar.
struct Visage{
    const Cut& draw;
    const Officer& o;
    Canvas& c;
    Basis b;
    const Dye& face;
    const Dye& hair;
    bool first;
    double width,mouth,smile;
    struct Level{double y,x,front,back;};
    static constexpr Level skull[]={
        {-.107,.021,.075,.034},{-.104,.033,.087,.022},{-.099,.044,.094,.006},
        {-.091,.053,.099,-.009},{-.083,.061,.099,-.026},{-.074,.067,.098,-.041},
        {-.067,.071,.096,-.049},{-.06,.073,.099,-.058},{-.055,.075,.103,-.063},
        {-.05,.076,.105,-.067},{-.045,.077,.104,-.071},{-.038,.078,.102,-.074},
        {-.032,.079,.101,-.078},{-.027,.08,.10,-.081},{-.023,.08,.100,-.084},
        {-.019,.081,.101,-.086},{-.014,.082,.101,-.087},{-.008,.082,.102,-.087},
        {-.002,.081,.103,-.088},{.004,.08,.103,-.089},{.012,.079,.101,-.09},
        {.019,.079,.101,-.091},{.026,.08,.101,-.091},{.034,.081,.101,-.091},
        {.041,.081,.10,-.09},{.047,.081,.099,-.09},{.055,.081,.097,-.089},
        {.068,.079,.094,-.087},{.082,.076,.087,-.081},{.097,.065,.071,-.073},
        {.113,.046,.048,-.056},{.12,.019,.028,-.034}
    };
    Visage(const Cut& coat):draw(coat),o(coat.o),c(coat.c),b(o.head),face(coat.complexion),hair(coat.hair),first(coat.leader){
        width=first?1.:1.071;
        b.u*=width;
        smile=smooth(120.384,122.034,o.t);
        mouth=.0068*o.reach+.0037*o.radio+.0019*bump((o.t-119.43)/.591);
    }
    Level span(double y)const{
        y=clamp(y,skull[0].y,skull[std::size(skull)-1].y);
        unsigned i=1;
        while(i+1<std::size(skull)&&skull[i].y<y)i++;
        auto a=skull[i-1],b=skull[i];
        double t=sat((y-a.y)/(b.y-a.y));
        return {y,mix(a.x,b.x,t),mix(a.front,b.front,t),mix(a.back,b.back,t)};
    }
    static double bell(double x,double y){double r=max(.0,1.-x*x-y*y);return r*r;}
    double shapes(double x,double y)const{
        double ax=abs(x),side=x<.0?-1.:1.;
        double z=.0031*bell((ax-.047)/.028,(y+.009)/.029);
        z-=.0054*bell((ax-.032)/.028,(y-.017)/.019);
        z+=.0032*bell((ax-.032)/.031,(y-.038)/.019);
        z-=.0016*bell((ax-.057)/.017,(y+.037)/.023);
        // Nasal bridge, two soft wings, the shallow curve of the philtrum.
        if(y>-.046&&y<.067&&ax<.034){
            double l=smooth(-.032,-.017,y)*smooth(.064,-.026,y);
            double shape=first?.0244:.021;
            z+=shape*l*bump(x/(.017-.0044*smooth(.0,.05,y)));
            z+=.0095*bell((x-.0005)/.012,(y+.016)/.012);
            z+=.009*bell((ax-.013)/.0102,(y+.021)/.009);
            z-=.0025*bell((ax-.005)/.0046,(y+.034)/.012);
        }
        if(y<-.03){
            double above=y+.052-max(0.,side*.002+.008*smile-.002*o.anger)*sat(ax/.033);
            z+=.0034*bell(x/.033,above/.013);
            z+=.0016*bell((ax-.012)/.014,(above-.004)/.005);
            z-=.0016*bell(x/.023,(above+.014)/.005);
            if(!first)z+=.0046*bell(ax/.047,(y+.079)/.041);
        }
        return z;
    }
    V surface(double x,double y,double extra=.0)const{
        auto s=span(y);
        double theta=clamp(x/s.x,-1.,1.);
        double z=(s.front+s.back)*.5+.5*(s.front-s.back)*sqrt(max(0.,1.-theta*theta));
        return b.p(x,y,z+shapes(x,y)+extra);
    }
    V around(double theta,double y,double gap=.0)const{
        auto h=span(y);
        double sn=sin(theta),cs=cos(theta),x=h.x*sn;
        double z=.5*(h.front+h.back)+.5*(h.front-h.back)*cs;
        if(cs>0.)z+=shapes(x,y)*smooth(.0,.321,cs);
        return b.p(x+gap*sn,y,z+gap*cs);
    }
    void turn()const{
        constexpr int cols=68,rows=std::size(skull);
        struct InkPoint {V p,n;C k;};
        InkPoint q[rows][cols];
        auto angle=[](int i){double a=i*tau/cols;return a-.571*sin(a);};
        for(int j=0;j<rows;j++){
            const auto& l=skull[j];
            for(int i=0;i<cols;i++)q[j][i].p=around(angle(i),l.y);
        }
        V view=norm(draw.s.eye-b.o);
        auto dye=[&](V p,V n,double y){
            double x=dot(p-b.o,b.u);
            double lit=sat(.43+.58*dot(n,draw.s.sun)+.169*n.y);
            C complexion=mix(mix(face.shadow,face.day,.189),face.day,smooth(.033,.681,lit));
            complexion=mix(complexion,face.rim,.547*smooth(.527,1.,lit));
            double hat=smooth(.018,.049,y);
            double hollows=bell((abs(x)-.034)/.028,(y-.016)/.013);
            double beard=smooth(-.027,-.085,y);
            complexion=mix(complexion,mix(face.shadow,hair.shadow,.334),.53*hat+.211*hollows+.156*beard);
            double cheek=bell((abs(x)-.044)/.031,(y+.012)/.027);
            return mix(complexion,first?C(0xc26649):C(0xc47456),.169*cheek);
        };
        for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
            V along=q[min(j+1,rows-1)][i].p-q[max(j-1,0)][i].p;
            V around=q[j][(i+1)%cols].p-q[j][(i+cols-1)%cols].p;
            V n=norm(cross(around,along));
            auto& here=q[j][i];
            if(dot(n,here.p-b.p(0,skull[j].y,.5*(skull[j].front+skull[j].back)))<0)n=-n;
            here.n=n;here.k=dye(here.p,n,skull[j].y);
        }
        for(int j=1;j<rows;j++)for(int i=0;i<cols;i++){
            int k=(i+1)%cols;
            auto& a=q[j-1][i];auto& b=q[j-1][k];
            auto& d=q[j][i];auto& e=q[j][k];
            V n=a.n+b.n+d.n+e.n;
            if(dot(n,view)<-.983)continue;
            c.quad(a.p,b.p,e.p,d.p,a.k,b.k,e.k,d.k);
            if(draw.detail&&dot(a.n,view)*dot(b.n,view)<.0&&j>1&&j<23)
                c.nib(mix(a.p,b.p,.5),mix(d.p,e.p,.5),.447,.627,face.shadow.alpha(.669),.223);
        }
        draw.s.plate(b.p(0,-.1066,.054),b.u*.022,b.w*.022,face.shadow,17);
        draw.s.plate(b.p(0,.12,.0),b.u*.019,b.w*.031,hair.shadow,17);
    }
    void sideburn(int j)const{
        // A low nape and a small soft curl in front of the ear.
        int n=27;
        auto wedge=[&](double u,double v){
            double th=mix(1.069,pi,u);
            double y0=(first?-.024:-.015)*(1.-smooth(1.237,1.441,th))+.013*bell((th-1.49)/.37,.0)
                     -.045*smooth(1.574,1.981,th);
            y0+=.0021*sin(th*24.+.547*j)+.0028*cos(th*13.1+2.511);
            double y=mix(y0,.081,v);
            double puff=.0026+.0089*smooth(.0,.68,v)+.0027*sin(11.81*th+4.*v+j*.887);
            return around(th*j,y,puff);
        };
        for(int i=0;i<n;i++){
            double u=i/double(n),z=(i+1.)/n;
            for(int k=0;k<4;k++){
                double v=k*.25,w=(k+1.)*.25;
                C low=mix(hair.shadow,hair.day,.37+.343*sin(i*.883+.6));
                C high=mix(hair.shadow,hair.occlusion,.53);
                c.quad(wedge(u,v),wedge(z,v),wedge(z,w),wedge(u,w),
                       mix(low,high,v),mix(low,high,v),mix(low,high,w),mix(low,high,w));
            }
            V p=wedge(u,.019),q=wedge(u,.475),r=wedge(z,.901);
            c.nib(q,p,.77,.116,hair.occlusion,.21);
            if(i%3==0)c.nib(r,q,.376,.981,hair.rim.alpha(.794),.477);
        }
        for(int i=0;i<9;i++){
            V root=wedge(i*.011,.63),p=wedge(i*.007,.206),tip=wedge(i*.005,.0025);
            c.nib(root,p,.983,.72,i%3?hair.shadow:hair.day,.432);
            c.nib(p,tip,.79,.148,hair.shadow,.475);
        }
        V centre=b.p(j*.0806,-.011,-.002);
        V side=norm(b.u*j+b.w*.161),axis=norm(b.w-b.u*(.161*j));
        auto p=[&](double a,double u,double depth){
            double y=.027*cos(a)*u;
            return centre+axis*(.0138*u*sin(a)-.157*y)+b.v*y+side*depth;
        };
        for(int i=0;i<17;i++){
            double a=tau*i/17.,m=tau*(i+1.)/17.;
            V l=p(a,1.,.0015),r=p(m,1.,.0015),n=p(a,.76,.012),q=p(m,.76,.012);
            c.quad(l,r,q,n,face.shadow,face.shadow,face.day,face.day);
            c.tri(n,q,centre+side*.008,face.day,face.day,face.shadow);
            c.nib(l,r,.7,.51,face.shadow,.287);
            if(i<8)c.nib(n,q,.8,.349,face.rim,.37);
        }
        for(int i=0;i<10;i++){
            double a=.933+i*.358;V m=p(a,.579,.0123),n=p(a+.36,.579,.0123);
            c.nib(m,n,.69,1.28,face.shadow,.478);
        }
        c.nib(p(1.61,.32,.012),p(2.37,.5,.012),1.217,.419,face.occlusion,.52);
    }
    void gaze(int j)const{
        // An almond painted on the curved eye socket. At profile no part
        // of this eye can escape from the far side of the head.
        auto rise=[&](double u){
            double peak=.0057*sin(pi*u)*(1.-o.blink);
            return .0142+.0027*u+peak*(1.071-.257*u)+.0011*(1.-o.anger);
        };
        auto fall=[&](double u){
            return .0141+.0027*u-.0042*sin(pi*u)*(1.-o.blink)+.0011*(1.-o.anger);
        };
        auto p=[&](double u,double y,double d=.00146){return surface(j*(.014+.039*u),y,d);};
        auto ink=mix(face.shadow,hair.shadow,.481);
        auto sclera=mix(C(0xeecaa4),face.day,.196+o.blink*.676);
        for(int i=0;i<11;i++){
            double u=i/11.,v=(i+1.)/11.,left=rise(u),right=rise(v),low=fall(u),bottom=fall(v);
            auto a=p(u,left),b=p(v,right),c0=p(v,bottom),d=p(u,low);
            c.quad(a,b,c0,d,sclera,.192);
            double lid=.0056+.0016*cos(u*pi);
            c.quad(a,b,p(v,right+lid,.00088),p(u,left+lid,.00088),face.shadow.alpha(.663),.136);
            c.nib(a,b,.623+.612*sin(pi*u),.613+.622*sin(pi*v),hair.occlusion,.455);
            c.nib(d,c0,.521,.308,ink.alpha(.713),.482);
            if(i>2&&i<10)c.nib(p(u,low-.0022),p(v,bottom-.0022),.519,.47,face.rim.alpha(.698),.318);
        }
        V aim=b.from(norm(o.aim-b.o));
        double gaze=clamp(.477+j*aim.x*.233,.31,.677);
        double level=mix(rise(gaze),fall(gaze),.41)+clamp(aim.y*.011,-.0021,.0021);
        // A dark pupil cropped by both moving lids.
        for(int k=0;k<2;k++){
            double radius=k?.00362:.00546;
            auto iris=[&](double h,double sign){
                double x=(gaze+.0)+h*radius/.039;
                double z=level+sign*radius*sqrt(max(.0,1.-h*h));
                return p(x,clamp(z,fall(x),rise(x)),.0022+k*.000374);
            };
            for(int m=0;m<8;m++){
                double u=m*.25-1.,v=u+.25;
                c.quad(iris(u,-1),iris(v,-1),iris(v,1),iris(u,1),
                    k?hair.occlusion:hair.shadow,.57+.084*k);
            }
        }
        if(o.blink<.77){
            V glint=p(gaze-j*.045,level+.00081,.00356);
            c.dot(glint,.00121*(1.-o.blink),cream,.886);
        }
        auto brow=[&](double t,double up){
            double tilt=(.0089*o.anger-.0028)*(t-.533);
            double y=.0314+.0056*sin(pi*t)+tilt+.0022*(1.-o.anger);
            return surface(j*(.012+.05*t),y+up*(.0051-.0027*t),.00197);
        };
        for(int i=0;i<8;i++){
            double u=i*.125,v=u+.125;
            c.quad(brow(u,.0),brow(v,.0),brow(v,1.),brow(u,1.),hair.shadow,.287);
            c.nib(brow(u,0),brow(v,.0),.814-.18*u,.834-.261*v,hair.occlusion,.64);
            c.nib(brow(u,1.233),brow(v,.668),.447,.924,hair.day,.496);
        }
        c.nib(p(.563,.0057),p(1.,.0021),.783,.19,face.shadow.alpha(.833),.354);
        c.nib(p(1.,rise(1.)),p(1.163,.021),.713,.13,hair.shadow.alpha(.837),.437);
    }
    void cheek(int j)const{
        auto p=[&](double x,double y,double d=.0017){return surface(x*j,y,d);};
        auto tint=mix(face.day,face.rim,.66),shadow=mix(face.shadow,hair.shadow,.371);
        // The short punctuation mark of the nostril and the sharp plane of
        // the nose. A light, broken line separates it from the cheek.
        c.nib(p(.004,-.024),p(.011,-.023),.581,1.38,shadow,.47);
        c.nib(p(.011,-.023),p(.017,-.024),1.43,.794,hair.shadow,.499);
        c.nib(p(.017,-.024),p(.021,-.02),.824,.392,face.shadow,.451);
        c.nib(p(.013,-.017),p(.02,-.019),.939,.261,tint,.474);
        if(j<0){
            for(int i=0;i<6;i++){
                double u=.02-i*.006;
                c.nib(p(.003,u),p(.003,u-.006),.33+.11*i,.61+.046*i,tint,.392);
            }
            c.nib(p(.002,-.013),p(.006,-.016),1.01,.319,face.rim,.514);
        }
        c.nib(p(.021,-.031),p(.032,-.048),.843,.171,face.shadow.alpha(.684),.39);
        c.nib(p(.026,-.036),p(.034,-.052),.559,.169,tint.alpha(.78),.415);
        c.nib(p(.067,-.045),p(.046,-.082),.42,.681,face.shadow,.423);
        c.nib(p(.045,-.082),p(.018,-.099),.69,.21,shadow,.49);
        R r(j,273);
        for(int i=0;i<20;i++){
            double y=r(-.092,-.045),w=span(y).x;
            double x=r(.039,.92*w);
            c.nib(p(x,y),p(x-.0017,y+.0036),.311,.559,shadow.alpha(.42),.43);
        }
        // Simple upper and lower lip rhythms. The first man's expression
        // softens only after the turn is already over.
        auto lip=[&](double u,double f){
            double crease=smile*(j<0?.009:.0055)-o.anger*.0034;
            double x=.034*u,y=-.052+.00137*sin(1.658*u*pi)+crease*u*u;
            double l=1.-u*u;
            return p(x,y+f*l,.0023);
        };
        C dark=first?C(0x552c27):C(0x643126);
        double space=.0011+.5*mouth;
        for(int i=0;i<9;i++){
            double u=i/9.,v=(i+1.)/9.;
            V a=lip(u,space),b=lip(v,space),f=lip(u,-space),e=lip(v,-space);
            c.quad(a,b,e,f,hair.occlusion,.647);
            c.quad(f,e,lip(v,-space-.004),lip(u,-space-.004),mix(face.day,dark,.224),.492);
            c.nib(a,b,1.1-.41*u,.91-.46*v,dark,.778);
            if(i<5)c.nib(lip(u,-space-.0048),lip(v,-space-.0048),.647,.493,tint,.738);
            if(!first){
                double high=.012-.006*u;
                c.quad(lip(u,.002),lip(v,.002),lip(v,high),lip(u,high),hair.shadow,.737);
                c.nib(lip(u,high+.0007),lip(v,.0019),.611,.927,hair.occlusion,.921);
                c.nib(lip(u,high+.0009),lip(v+.073,.004),.801,.222,hair.day,.917);
            }
        }
        c.nib(lip(.878,.0),lip(1.061,.001),1.098,.397,hair.shadow,.712);
        c.nib(p(.003,-.066),p(.021,-.066),.866,.199,shadow,.357);
        c.nib(p(.006,-.075),p(.023,-.074),1.112,.291,tint.alpha(.594),.362);
    }
    void paint()const{
        turn();
        sideburn(-1);sideburn(1);
        if(!draw.detail)return;
        gaze(-1);gaze(1);cheek(-1);cheek(1);
    }
};
inline void Cut::portrait()const{Visage(*this).paint();}
} // namespace wire::twins
