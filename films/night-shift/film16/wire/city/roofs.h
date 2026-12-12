#pragma once
#include "district.h"
namespace wire::town {
inline bool glass(Type t){return t==Type::Glass||t==Type::Office||t==Type::Steel;}
struct Facade {
    const Brush& s;
    P start,along;
    double wide,high,base,light,step,story,breaks,slant,resolution;
    Type type;
    C material,sill,window,sky,average;
    U key;
    int family;
    double blend=1.;
    P face;
    Facade(const Brush& s,const Mass& m,P a,P d,double bright,double k):s(s),start(a),along(unit(d-a)),
        wide(size(d-a)),high(m.high),base(m.foot),light(bright),type(m.type),key(m.key){
        family=m.family;
        face=along.turn()*-1.;
        bool tower=glass(type);
        double spacing=tower?1.81:type==Type::Warehouse?3.5:type==Type::Telephone?2.55:2.913;
        if(family==3)spacing=2.738;
        if(family==76)spacing=2.217;
        if(family==4)spacing=3.368;
        if(family==74||family==73)spacing=2.72;
        step=wide/max(1.,std::round(wide/spacing));
        story=high/max(2.,std::round(high/(tower?3.965:type==Type::Warehouse?4.7:3.48)));
        if(family==3)story=4.469;
        if(family==4)story=3.914;
        if(family==74)story=4.331;
        if(family==76)story=3.933;
        breaks=tower?9:5+nrand(m.key,17)*4;
        P f=along.turn()*-1;
        slant=dot2(unit(s.eye-m.lot.p),along);
        resolution=k*max(.05,std::abs(dot2(f,unit(s.eye-m.lot.p))));
        material=mix(m.colour,mix(C(0x5c5461),m.colour,.42),.675-.663*light);
        if(tower)material=mix(m.colour,C(0x475769),.35+.29*(1.-bright));
        sill=mix(material,C(0xfce0a6),.47+.19*light);
        U h=hash(key,283);
        window=mix(C(0x333c49),C(0x475666),.29+.17*bright+.33*nrand(h));
        if(tower)window=mix(C(0x394456),C(0x748c95),.23+.37*bright+.19*nrand(h));
        sky=mix(C(0xa8b8b9),C(0xd3c8ad),.38+.33*bright);
    }
    static C paint(V world,double fp,const void* ptr){
        const Facade& a=*static_cast<const Facade*>(ptr);
        double y=world.y-concourse;
        P site=G(world);
        double x=dot2(site-a.start,a.along);
        double row=y/a.story,col=x/a.step;
        int j=(int)row,i=(int)col;
        double u=col-i,v=row-j;
        double f0=std::abs(u-.5);
        double bend=.015*trig(x*.221+y*.2395);
        double shadow=a.s.light.query(site,y);
        bool shop=glass(a.type);
        double pencil=trig(.314*x-.413*y+.49*u+.24*bend);
        U id=hash(a.key,i,j);double change=(id&127)/127.;
        double pattern=.012*(change-.5);
        double centre=shop?.437:a.type==Type::Warehouse?.371:.258+.037*((i%3)==1);
        double lower=shop?.048:.222+pattern,upper=shop?.821:.798;
        bool old=deco(a.family)||a.family==73;
        if(a.family==3){centre=.317;lower=.177;upper=.811;}
        if(a.family==76||a.family==74){centre=.311;lower=.132;upper=.791;}
        if(a.family==4){centre=.281;lower=.099;upper=.877;}
        C body=a.material;
        double sun=a.light;
        double wash=-7.6+4.83*trig(y*.033)+3.08*trig(x*.341+y*.006)+3.6*change;
        if(!shop)wash+=3.8*trig(y*1.71+.03*u);
        body=tint(body,wash);
        double q=fp*std::max(1.,1.+1.31*std::abs(a.slant));
        double edge=(centre-f0)*a.step;
        double rise=min(v-lower,upper-v)*a.story;
        double aperture=max(.032,.345*q);
        double fill=sat(.5+min(edge,rise)/aperture);
        C masonry=body;
        if(old){
            double t=a.family==76?3.04:a.family==3?2.91:3.0;
            double rhythm=trig(col/t);
            double relief=trig(.047*y+col*.151);
            C ornament=mix(a.sill,C(0xa96041),.28+.26*(1.-sun));
            masonry=tint(masonry,8.*relief-5.2*trig(.581*x-.121*y));
            if(v<lower-.061||v>upper+.031)masonry=tint(masonry,-12.71);
            if(rhythm<.253)masonry=mix(masonry,ornament,.51);
            if(rhythm<.066)masonry=mix(masonry,ink,.28);
        }
        if(v<lower&&v>lower-.056&&f0<centre+.076)masonry=a.sill;
        if(v<lower-.057&&v>lower-.093&&f0<centre+.121)masonry=mix(masonry,ink,.47);
        if(shop&&f0>.449)masonry=mix(masonry,ink,.55);
        if(!shop&&(f0>.473||trig(y*.186)<.043))masonry=tint(masonry,-8.4);
        if(!shop&&(j%5==0)&&v>.94)masonry=tint(a.sill,5.7);
        body=masonry;
        if(fill>0.){
            bool half=(id%21)<4;
            double film=trig(.037*x+.009*y)*.4+trig(.012*y-.014*x)*.38+trig(.087*x+.017*y)*.1;
            double gleam=shop?.51*film+.18*change:.17*film+.21*change;
            C p=mix(a.window,a.sky,gleam);
            if(half&&v>.36+.43*((id>>20)&15)/16.)p=mix(p,C(0xc5b191),.64);
            if((id%91)==1)p=mix(p,C(0xffbd68),.7+.26*sun);
            if(shop&&a.type==Type::Steel)p=p*.74;
            if(a.family==5)p=acrossLiberty(a.s,world,a.face,mix(p,C(0x253445),.42),q);
            if(old&&change>.94)p=mix(p,C(0xd18750),.27);
            if(v>upper-.095+(shop?.11:0.)||u<.58-centre)p=mix(p,C(0x2d3341),.71);
            if(!shop&&v>lower+.04&&v<lower+.363&&change>.74)p=mix(p,a.sky,.23);
            if(u>.5+centre-.063||v<lower+.049)p=mix(p,a.sill,.73);
            if(!shop&&std::abs(v-.53)<.019)p=mix(p,ink,.59);
            body=mix(masonry,p,fill);
        }
        double band=smooth(.327,2.729,q);
        if(band>0)body=mix(body,mix(a.material,a.window,shop?.695:.311),band*.79);
        if(!shop&&a.light<.62&&pencil<.127)body=mix(body,ink,.255);
        if(y>a.high-.337)body=a.sill;
        else if(y>a.high-1.083)body=mix(body,ink,.44);
        if(y<3.87&&a.type!=Type::Warehouse){
            if(f0<.369&&v<.835)body=mix(a.window,ink,.47);
            if(y<.76)body=mix(body,ink,.55);
        }
        body=darken(body,shadow*.71);
        if(a.blend<.999){
            double v=sat((y-a.base)/(a.high-a.base)),u=sat(x/a.wide);
            C flat=tint(a.average,-12.+23.*v+(6.-8.1*v)*u);
            body=mix(flat,body,a.blend);
        }
        return body;
    }
};
inline void windowWall(Brush& s,const Mass& m,P a,P d,double k){
    P v=d-a;
    P front=unit(v).turn()*-1.;
    double lit=sat(dot2(s.light.to,front)*1.18);
    auto& p=s.p;
    P mid=(a+d)*.5;
    double ht=m.high-m.foot;
    double broad=size(v),span=std::abs(dot2(unit(s.eye-mid),front))*broad;
    bool modern=glass(m.type);
    double height=(m.high+m.foot)*.5;
    C brick=mix(m.colour,C(0x544a58),.535-.54*lit);
    C paint=mix(brick,modern?C(0x416179):C(0x364257),modern?.57:.23);
    paint=s.wash(paint,mid,height,.61);
    V l=W(a,m.foot),r=W(d,m.foot),tl=W(a,m.high),tr=W(d,m.high);
    double detail=smooth(.406,.811,k)*smooth(2.92,9.76,broad*k)*smooth(4.26,11.5,ht*k);
    double relief=smooth(.123,.249,k)*smooth(2.6,6.6,ht*k);
    if(detail>.001){
        Facade sh(s,m,a,d,lit,k);
        sh.average=paint;sh.blend=detail;
        p.surface(l,r,tr,tl,Facade::paint,&sh);
    }else if(relief>.002){
        C base=tint(paint,-12.*relief),top=tint(paint,11.*relief);
        p.quad(l,r,tr,tl,base,tint(base,6.*relief),top,tint(top,-2.1*relief));
    }else p.quad(l,r,tr,tl,paint);
    // A wall with its edge to the lens still has two very long corner
    // strokes. Let the turn of the wall lift the nib from the paper, so
    // the adjacent face can supply the silhouette on its own.
    double nib=smooth(.0,3.72,span*k);
    if(nib<.001)return;
    if(detail<.996&&relief>.003){
        double alpha=smooth(.13,.48,k);
        double weight=(1.-detail)*relief*nib;
        int n=std::clamp(int(ht/4.),1,36);
        for(int j=1;j<=n;j++){
            double u=(j-.68)/n;
            double cut=.145*nrand(m.key,j);
            V q=mix(l,tl,u),e=mix(r,tr,u);
            p.pen(mix(q,e,cut),mix(q,e,1-cut*.63),.36+.45*alpha,C(0x2c3744,(.25+.21*lit)*weight));
        }
        int mulls=clamp(int(broad/5.4),2,24);
        double mull=weight*smooth(.224,.353,k)*smooth(3.1,6.25,span*k);
        if(mull>.01)for(int j=1;j<mulls;j++){
            double u=j/double(mulls);
            p.pen(mix(l,r,u),mix(tl,tr,u),.53,C(0xdad3b8,.19*alpha*mull));
        }
    }
    if(k>.185||ht*k>23.){
        auto col=C(0x292c39,smooth(3.,11.,ht*k)*.78*nib);
        p.pen(l,tl,min(1.04,.32+.139*k),col,.164);
        p.pen(r,tr,min(.946,.26+.11*k),col,.164);
        p.pen(tl,tr,.63,col,.248);
    }
    if(k>1.13&&broad*k>8.4&&ht*k>3.2){
        // Recesses continue down into the reflected light of the shops.
        int n=std::max(2,int(broad/(modern?7.4:8.94)));
        for(int i=0;i<=n;i++){
            double u=i/double(n);
            if(modern&&i&&i<n){
                p.line(mix(l,r,u),mix(tl,tr,u),.286,C(0x293846,.67*nib));
                p.line(mix(l,r,u+.002),mix(tl,tr,u+.002),.069,C(0xeac690,.72*nib));
            }
        }
        if(!modern){
            p.line(tl-Y*.483,tr-Y*.483,.316,C(0x613f3e,.83*nib));
            p.pen(tl-Y*.736,tr-Y*.736,.57,C(0xffd58c,.73*nib));
        }
    }
}
inline void tank(Brush& s,const Rect& roof,const Rect& r,double base,U seed,double k){
    auto& p=s.p;Dice d(seed,81);
    double radius=d(1.64,2.287),wood=d(3.29,4.28),frame=d(1.89,3.64);
    C top=s.wash(mix(C(0x7c8685),C(0x745c45),d()),r.p,base+frame+wood+1.4);
    auto point=[&](double a,double y,double rad=1.){return W(r.p+bearing(a)*(radius*rad),base+y);};
    // Timber hoop tank on an open, diagonally braced iron stand.
    V peak=W(r.p,base+frame+wood+radius*.53);
    P offset=s.light.reach*(-.63*(frame+wood));
    std::array<P,10> shape;
    for(int i=0;i<10;i++){
        P q=bearing(tau*i/10.);
        shape[i]=r.p+offset+P{radius*1.84*q.x,radius*.806*q.y};
    }
    roofWash<10>(s,roof,shape,base+.117,C(0x43384b,.35),.104);
    int n=k>1.1?12:7;
    for(int i=0;i<n;i++){
        double u=i*tau/n,v=(i+1.)*tau/n;
        double sun=sat(dot2(bearing((u+v)/2),s.light.to));
        C timber=s.wash(mix(C(0x4e4242),C(0xc38b55),sun),r.p,base+frame+.41*wood);
        auto a=point(u,frame),b=point(v,frame),c=point(v,frame+wood),e=point(u,frame+wood);
        p.quad(a,b,c,e,tint(timber,d(-9,9)));
        p.tri(point(u,frame+wood,1.09),point(v,frame+wood,1.09),peak,tint(top,32.*sun-15.2));
        if(k>.96){
            p.pen(a,e,.38,C(0x2c2332,.64));
            for(double t:{.09,.36,.706,.94})p.pen(mix(a,e,t),mix(b,c,t),.41,C(0x211c2a,.81));
        }
        p.pen(e,c,.68,ink);
    }
    for(int j=0;j<4;j++){
        double a=j*pi*.5;
        V z=point(a,0.,.84),v=point(a,frame,.76),w=point(a+pi*.5,frame,.81);
        p.line(z,v,.238,0x312e3a);p.line(z,w,.113,0x302e37);
    }
    p.line(peak,peak+Y*.61,.11,ink);
    p.line(point(.15,.0),point(.15,frame+wood),.141,0x3a2d31,.44);
}
inline void roofPainting(Brush& s,const Mass& m,double k,bool last){
    Rect r=m.lot;double h=m.high;U seed=m.key;
    auto& p=s.p;Dice d(seed,45);
    bool modern=glass(m.type);
    C base=mix(C(0x726565),C(0xd3b794),d(.19,.88));
    if(modern)base=mix(C(0x808d91),C(0xbeb7a8),d());
    if(m.type==Type::Warehouse)base=mix(C(0x9d7963),C(0xceae85),d());
    if(r.p.x<-1180.){
        double chance=nrand(seed,416);
        if(chance<.24)base=mix(C(0x554955),C(0x728688),nrand(seed,311));
        else if(chance<.45)base=mix(C(0x4b4548),C(0x69615f),nrand(seed,311));
        else base=tint(base,-13.+nrand(seed,53)*17.);
    }
    C c=s.wash(base,r.p,h,.96);
    double clarity=smooth(.674,1.77,k)*smooth(8.1,26.,r.w*k);
    if(clarity>.001&&r.p.x>-1300.){
        TarPaper coat{s,current(),r,base,c,h,clarity,seed};
        p.surface(W(r.l(),h),W(r.d(),h),W(r.q(),h),W(r.j(),h),TarPaper::pigment,&coat);
    }else if(k>.319&&r.w*k>6.7&&r.p.x<=-1300.){
        double amount=smooth(.319,.619,k)*smooth(6.7,11.,r.w*k);
        auto K=[&](P p,double delta){return mix(c,s.wash(tint(base,delta),p,h,.91),amount);};
        p.quad(W(r.l(),h),W(r.d(),h),W(r.q(),h),W(r.j(),h),K(r.l(),-5.),K(r.d(),3.),K(r.q(),4.),K(r.j(),.5));
    }else s.rect(r,h,c);
    if(k*min(r.w,r.h)<4.3)return;
    auto rim=[&](const Rect& q,double rise,C k,double width){
        s.pen(q.l(),q.d(),rise,width,k);
        s.pen(q.d(),q.q(),rise,width,k);
        s.pen(q.q(),q.j(),rise,width,k);
        s.pen(q.j(),q.l(),rise,width,k);
    };
    double strength=smooth(3.91,17.4,min(r.w,r.h)*k);
    rim(r,h,ink.alpha(.52*strength),min(1.,.42+.12*k));
    if(k<.182||!last)return;
    if(k>.679){
        auto inner=r.grow(-.817);
        rim(inner,h+.12,C(0xffe3b1,.66),.79);
        rim(r.grow(-1.57),h+.16,C(0x534048,.81),.68);
        // Rows of roof felt, overlapping seams and stray arcs of white tar.
        for(int j=1;j<r.h*.26;j++){
            double v=-r.h*.5+j*3.65;
            P a=r.a(-r.w*.5+.68,v),e=r.a(r.w*.5-.68,v);
            s.pen(a,e,h+.02,.416,C(0x393344,.394),.13);
            if(j%3)s.line(mixP(a,e,.13),mixP(a,e,.78),h+.035,.163,C(0xd8c69b,.29),.18);
        }
    }
    if(monument(m.family)||r.w<6.4||r.h<7.98)return;
    int role=lofts::kind(m);
    if(role>0&&role<=4){lofts::Terrace(s,m,k).custom(role);return;}
    if(role>=5)lofts::Terrace(s,m,k).parapets();
    int count=clamp(int(r.w*r.h/(modern?231.:156.)),1,19);
    if(k<.59)count=min(4,count);
    if(k<.39)count=1;
    bool cistern=!modern&&r.w>9.4&&r.h>10.8&&d.chance(.43);
    // A maintenance walk around every housing. Reserve the eave of the
    // tank as well as its stand, so the next ventilator cannot grow into it.
    std::array<Rect,19> fittings;
    int fitted=0;
    for(int i=0;i<count;i++){
        U key=hash(m.key,i,211);
        Dice v(key);
        double dx=min(r.w*.42,v(1.56,modern?8.8:5.4)),dy=min(r.h*.416,v(1.898,modern?7.24:5.19));
        double height=v(.55,modern?4.9:3.5);
        bool raised=i==0&&cistern&&k>.55;
        if(raised)dx=dy=4.99;
        P o=r.a(v(-.35,.35)*(r.w-dx),v(-.356,.349)*(r.h-dy));
        bool clear=true;
        for(int j=0;j<fitted;j++){
            const Rect& b=fittings[j];
            if(std::abs(dot2(o-b.p,r.u))<.52*(dx+b.w)+.47&&
               std::abs(dot2(o-b.p,r.v()))<.52*(dy+b.h)+.47){clear=false;break;}
        }
        if(!clear)continue;
        Rect u={o,dx,dy,r.u};
        fittings[fitted++]=u;
        if(raised){tank(s,r,u,h,key,k);continue;}
        if(k>.49)castToRoof(s,r,u,h+.038,min(height,2.723)*.791,C(0x443845,.379*smooth(.49,.84,k)));
        C top=s.wash(v.chance(.51)?C(0xbba78a):C(0xbac1b6),o,h+height);
        s.solid(u,h,h+height,top,mix(c,C(0xc28c60),.39),mix(c,ink,.67));
        if(k>.92){
            rim(u,h+height,ink.alpha(.76),.62);
            if(v.chance(.46)){
                P a=u.r(-.37,-.78),b=u.r(-.37,.76);
                for(int j=0;j<4;j++){
                    P o=u.u*(j*.138*dx);s.pen(a+o,b+o,h+height,.56,C(0x385160,.79),.46);
                }
                s.pen(a,b,h+height,.74,chalk,.57);
            }else{
                V c=W(o,h+height+.11);
                p.dot(c,min(dx,dy)*.31,C(0x2f3542,.79));
                p.dot(c,min(dx,dy)*.223,C(0xa3a395,.87),.41);
                p.dot(c,min(dx,dy)*.137,C(0x373e46,.87),.46);
            }
        }
    }
    if(k>.725){
        int n=clamp(int(r.w/4.77),2,13);
        for(int j=0;j<n;j++){
            P a=r.a(d(-.458,.458)*r.w,r.h*d(.391,.458));
            double tall=d(.92,3.11);
            auto top=W(a,h+tall);
            castToRoof(s,r,{a,.552,.552,r.u},h+.014,.52*tall,C(0x39344c,.423));
            p.line(W(a,h),top,.514,0x583e3b);p.dot(top,.286,0xb18a72);
            if(d.chance(.352)){
                auto u=top+Y*d(1.6,4.7);p.pen(top,u,.65,ink);
                for(int z=0;z<5;z++){
                    V q=u-Y*(z*.247);p.pen(q-axis(r.u)*1.361,q+axis(r.u)*.774,.39,ink);
                }
            }
        }
    }
}
inline void buildings(Brush& s){
    auto& map=s.map;
    for(auto& o:map.lots){
        if(!s.see(o.p,o.r+o.h*.51,o.h*.5))continue;
        double k=s.detail(o.p,o.h*.61);
        if(k*o.r<.39)continue;
        for(int i=o.count-1;i>=0;i--){
            auto& m=map.mass[o.first+i];
            if(m.mark==1)continue;
            auto& r=m.lot;
            P dx=s.eye-r.p;
            double x=dot2(dx,r.u),y=dot2(dx,r.v());
            if(x>r.w*.5)windowWall(s,m,r.d(),r.q(),k);
            if(x<-r.w*.5)windowWall(s,m,r.j(),r.l(),k);
            if(y>r.h*.5)windowWall(s,m,r.q(),r.j(),k);
            if(y<-r.h*.5)windowWall(s,m,r.l(),r.d(),k);
            if(s.height>=m.high)roofPainting(s,m,k,i==o.count-1);
            masonry::ornament(s,m,k,i==o.count-1);
            if(i==0&&o.exposed)lofts::fireEscape(s,m,o.exposed);
        }
    }
}
}
