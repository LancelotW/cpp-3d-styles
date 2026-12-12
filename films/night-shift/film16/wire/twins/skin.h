#pragma once
#include "atelier.h"
#include "tenants.h"
namespace wire::twins {

// Geometry is in metres. The vertical datum is the finished roof, positive
// downward inside the curtain wall. Each face has 59 silver fins on a 40 inch
// module. Deep reveals change the apparent colour before the glass does.
constexpr double storey=3.66,skirt=1.038,recess=.249,lip=.038;
constexpr double finFront=.147,finShoulder=.193,finRoot=.216;
constexpr double bottomEdge=104*storey;

inline bool machinery(int floor){
    return (floor>=108&&floor<=109)||(floor>=75&&floor<=76)||
           (floor>=41&&floor<=42)||(floor>=7&&floor<=8);
}
inline C keyed(C a,C b,double val){return mix(a,b,sat(val));}

enum Stock:int{Glass,Flute,FaceSlope,Return,Corner,Shoulder,Shadow};
struct Cladding {
    const Frame& scene;
    const Tower& t;
    Basis f;
    int key;
    V view,sun,remote;
    double ratio,flip,sideLight,chase,resolution;
    V look;
    C light,shade,tone;
    double origin,cell,width,age,stamp;
    double rub=.0,bloom=.0,bearing=.0;
    struct Block {double x,z,half,top;C colour;};
    std::array<Block,4> district{};
    int landmarks=0;
    bool watch=false;
    Stock type;
    int rib;
    Cladding(const Frame& scene,const Tower&t,Basis f,int key):
     scene(scene),t(t),f(f),key(key),view(f.inverted(scene.cam.eye)),sun(f.from(scene.sun)),remote(f.inverted(t.remote())){
        watch=key==t.seed+(t.northward?0:317);
        ratio=1./max(.118,abs(view.z+recess));
        look=f.from(scene.cam.forward);resolution=clamp(designW/scene.w,.73,4.);
        flip=sun.x>0?1.:-1.;
        sideLight=smooth(-.21,.78,sun.z);
        chase=sun.z>.01?sun.x*recess/sun.z:(flip*33.);
        light=mix(C(0x97abb2),C(0xf2d39f),sideLight);
        shade=mix(C(0x465571),C(0x917a6b),sideLight);
        tone=mix(C(0x728590),C(0xd3b693),sideLight);
        // The first blocks of Church and Vesey Streets provide a secondary
        // reflection below the one of the other tower. Their massing is in
        // the same rotated street grid as the city and plaza.
        auto building=[&](double e,double n,double h,double half,C k){
            V q=f.inverted(G(e,n,concourse-plaza+h));
            if(q.z>43.&&landmarks<int(district.size()))
                district[landmarks++]={q.x,q.z-half,half,q.y,k};
        };
        if(watch&&t.northward){
            building(183,-46,226.,30.,0x394c60);
            building(173,34,157.,27.,0x586378);
            building(93,-36,36.,16.,0x565354);
            building(84,89,39.,21.,0x585762);
        }else if(watch){
            building(-53,169,152.,31.,0x6d5e59);
            building(60,172,86.,38.,0x6e6b68);
            building(-53,96,32.,15.,0x5c5153);
            building(75,96,39.,18.,0x354558);
        }
        origin=cell=width=age=stamp=0.;type=Glass;rib=0;
    }
    void set(Stock s,int col,double x,double w,int sign=0){
        type=s;rib=col;origin=x;width=w;cell=sign;
        age=hash(col,key,6917);
        stamp=hash(col/3,key,825)*.69+age*.31;
        V n=s==FaceSlope?norm(V{double(sign),0.,.61}):s==Return?norm(V{double(sign),0.,.084}):V{0,0,1};
        double l=dot(n,sun);
        double warmth=sat(.269+.916*l);
        double q=(view.x-x)*ratio;
        double r=q+sun.x/std::max(.206,sun.z);
        rub=bump(r*.48);
        bloom=bump((q+.224)*2.92);
        bearing=q;
        double north=t.northward?.023:-.031;
        switch(s){
            case Flute:
                light=mix(C(0xb1c4c6),C(0xfae2bd),warmth);
                tone=mix(C(0x8f9fae),C(0xd5bf9e),sat(warmth+north));
                shade=mix(C(0x58667a),C(0xb08266),warmth);
                break;
            case FaceSlope:
                light=mix(C(0x7993a5),C(0xffecb8),warmth);
                tone=mix(C(0x576779),C(0xedd5aa),warmth);
                shade=mix(C(0x384358),C(0xa78567),warmth);
                break;
            case Return:
                light=mix(C(0x607488),C(0xd2ae80),warmth);
                tone=mix(C(0x374556),C(0x917059),warmth);
                shade=mix(C(0x272c3c),C(0x6a5452),warmth);
                break;
            default:break;
        }
    }
    double worldU(V p)const{return dot(p-f.o,f.u);}
    C lowerCity(double u,double y,double du,double dv,C sky)const{
        double a=(u-view.x)*ratio,h=(y-view.y)*ratio;
        if(h>-.012)return sky;
        double heading=a/sqrt(1.+a*a);
        double city=-.081-.041*noise(12.12*heading,key);
        double shadow=smooth(city+.071,city-.125,h/sqrt(1.+a*a));
        double run=noise(heading*19.7,key+3);
        C sea=mix(C(0x4d6478),C(0x8b8d8b),.342+.284*run);
        C k=mix(sky,sea,shadow);
        if(h>-.45)return k;
        for(int i=0;i<landmarks;i++){
            auto q=district[i];
            double otherY=y+q.z*h-q.top;
            double x=u+q.z*a-q.x;
            double blur=max(.241,(1.+q.z*ratio)*du);
            if(abs(x)>q.half+blur||otherY>blur)continue;
            double edge=smooth(q.half+blur,q.half-.45*blur,abs(x));
            double top=smooth(blur,-blur,otherY);
            double band=stroke(centred(otherY/3.81)*3.81,.451,max(.61,dv*(1.+q.z*ratio)));
            C block=mix(q.colour,C(0xc6aaa0),band*.244);
            k=mix(k,block,.687*edge*top);
        }
        return k;
    }
    // Intersect the reflection ray with the other tower's box in its
    // local grid. The four walls are aligned to the very same grid here.
    C image(double u,double y,double px,C sky,double& opposite)const{
        // Mirror of the eye with respect to the *glass*, behind the ribs.
        double nx=view.z+recess,ex=u-view.x,ey=y-view.y;
        double gx=remote.x-u,gz=remote.z+recess;
        if(gz+hside<=0.||nx<=0.)return sky;
        double z0=(gz-hside)/nx,z1=(gz+hside)/nx;
        if(z1<.01)return sky;
        double a=1./(abs(ex)>.0001?ex:.0001);
        double x0=(gx-hside)*a,x1=(gx+hside)*a;
        if(x0>x1)std::swap(x0,x1);
        double h=max(.001,max(z0,x0)),end=min(x1,z1);
        if(h>end)return sky;
        double xh=ex*h-gx,zh=nx*h-gz;
        bool flank=x0>z0;
        double x=flank?zh:xh;
        bool bevel=abs(x)>hface;
        if(bevel){
            // The shiny narrow diagonal has a real place in the reflection.
            double d=(xh<0?-ex:ex)+(zh<0?-nx:nx);
            if(d>-.001)return sky;
            double depth=max(0.,abs(xh)+abs(zh)-side+cornerCut);
            h-=depth/d;
            if(h>end)return sky;
            xh=ex*h-gx;zh=nx*h-gz;
        }
        double otherY=y+h*ey-remote.y;
        if(otherY>1.13||otherY<-417.)return sky;
        double blur=max(.016,px*(h+1.)*(flank?clamp(abs(nx*a),.767,3.3):1.));
        double rim=bevel?.89:smooth(-.109,1.14*blur,hside-abs(x));
        rim*=smooth(1.12,1.12-1.24*blur,otherY);
        double flute=1.-smooth(.153-.5*blur,.188+.5*blur,abs(centred(x/bay))*bay);
        flute=mix(flute,.417,smooth(.104,.771,blur));
        bool belt=machinery(110-int(floor(-otherY/storey)));
        C glass=flank?C(0x434a58):C(0x34485c);
        C rib=flank?C(0xc5a98c):C(0xa8b8b8);
        C k=bevel?mix(rib,C(0x768698),.41):mix(glass,rib,flute);
        if(belt)k=mix(k,C(0x2e3b52),.469);
        if(otherY>-.16)k=mix(k,C(0xe7c393),.3);
        k=mix(k,C(0x86939b),.126);
        opposite=rim;
        return mix(sky,k,.878*rim);
    }
    // A pixel looking almost down the wall sees portions of many aluminium
    // sections. Use the gradients of that particular projected plane, not
    // the apparent height of a floor, to mix in the mean of a complete bay.
    struct Sample {
        double du,dv,slope,unify;
    };
    Sample footprint(double u,double y,double size)const{
        double k=resolution*size;
        double slope=(u-view.x)*ratio,rise=(y-view.y)*ratio;
        double ax=1.+slope*slope-sq(look.x+look.z*slope);
        double ay=1.+rise*rise-sq(look.y+look.z*rise);
        double du=k*std::sqrt(max(.225,ax));
        double dv=k*std::sqrt(max(.225,ay));
        double un=smooth(.122,.696,du)+.091*smooth(.061,.211,du);
        return {du,dv,slope,min(1.,un)};
    }
    C average(const Sample& box,double x,double down)const{
        double a=abs(box.slope);
        double louvres=max({stroke(down-storey*2,storey,box.dv+.014),
            stroke(down-storey*35,storey,box.dv+.014),stroke(down-storey*69,storey,box.dv+.014),
            stroke(down-storey*103,storey,box.dv+.014)});
        double gloss=smooth(-.176,.914,sun.z);
        C flutes=mix(C(0x9daeb8),C(0xead0a8),gloss);
        C reveals=mix(C(0x5a697a),C(0xbca27e),smooth(-.21,.88,box.slope>0?-sun.x:sun.x));
        C glass=mix(C(0x54667a),C(0x636b70),gloss);
        double weight=sat(.063+.315*a);
        C k=mix(flutes,mix(glass,reveals,weight),.621);
        double shade=hash(int((x+31.)*2.47),key);
        // Reduce broad mechanical stripes gracefully as the eye drops along
        // the building. Some warm/cold separation survives in the deepest air.
        double cast=.54+.46*smooth(.0,96.,down);
        k=mix(k,C(0x344355),louvres*.395);
        k=add(k,(shade-.5)*2.9*smooth(.907,.157,box.du)
              +4.7*noise(x*.264-down*.023,key+13)*smooth(2.,.0,box.du));
        // At a distance the tooth of the print holds groups of columns
        // after the individual uprights have disappeared into the haze.
        double band=smooth(1.81,.31,box.du);
        double trio=centred((x+.478)/(bay*3.))*bay*3.;
        double seam=stroke(trio,.231,.85*box.du+.057);
        double grain=noise(x*.157+down*.00184,key+43);
        k=add(k,band*(8.14*grain-12.51*(seam-.161))+2.91*grain);
        return mix(k,C(0x7d96a9),.15*cast);
    }
    C fixed(C k,const Sample& grain,double x,double down)const{
        if(grain.unify>.0001)k=mix(k,average(grain,x,down),grain.unify);
        return k;
    }
    static C pane(V w,double foot,const void* ptr){
        const auto& b=*static_cast<const Cladding*>(ptr);
        double u=b.worldU(w),y=w.y-b.f.o.y;
        const auto m=b.footprint(u,y,foot);
        if(m.unify>.9999)return b.average(m,u,-y);
        double du=m.du,dv=m.dv;
        double module=u/bay;
        int col=int(floor(module)),row=int(floor(-y/storey));
        double z=(-y-row*storey);
        bool veil=machinery(110-row);
        double cell=(module-col)*bay,border=min(cell,bay-cell);
        double reveal=max(.0,border-finRoot);
        double q=hash((col+34)/4,row,b.key+311);
        double cloud=hash(col,row,b.key+719);
        double screen=du*.77+.003,screenV=dv*.773+.003;
        double pan=abs(u-b.view.x)*b.ratio;
        double up=(y-b.view.y)*b.ratio;
        if(y>-.179){
            // The dark backing in the top bays returns a much fainter image
            // of sun and tower than the glazing on the occupied storeys.
            double same=smooth(-.82,.336,up);
            double t=band(y,-.113,-.039,screenV);
            double w=band(y,.872,.913,screenV);
            C sky=mix(C(0x425668),C(0x929898),same);
            double other=0;
            sky=b.image(u,y,du,sky,other);
            C k=mix(C(0x354452),sky,.416+.327*other);
            double tape=stroke(reveal-.021,.009,screen);
            k=add(k,10.7*(q-.5)+4.6*(cloud-.5)+3.6*(cell-.5));
            k=mix(k,C(0x182637),tape*.774+.103*(1.-smooth(.02,.063,reveal)));
            k=mix(k,C(0xa9a58f),.631*t+.274*w);
            double shade=b.sideLight*(1.-smooth(.04,.24,y));
            k=mix(k,C(0x33394b),.216*shade);
            if(du<.046){
                double trace=stroke(centred(cell/.067+y*.014)*.067,.002,du+.001);
                k=add(k,trace*9.8-3.78*bump(centred(y*4.17-cell*.731)*5.017));
            }
            return b.fixed(k,m,u,-y);
        }
        if(veil){
            // The four two-floor mechanical belts are bronze-grey in the
            // morning. Each register has a deep-black undercut.
            double blade=centred((z+.003)/.148)*.148;
            double hit=stroke(blade,.019,screenV);
            double reed=(.5+blade/.148)*smooth(.223,.039,dv);
            double rowBand=1.-smooth(.032,.121+screenV*.5,min(z,storey-z));
            C k=mix(C(0x293241),C(0x506377),.33+.405*b.sideLight+.14*q);
            k=add(k,9.*reed+3.*(cloud-.5)-13.*rowBand);
            k=mix(k,C(0xbcb194),hit*(.154+.293*b.sideLight));
            double borderInk=1.-smooth(.021,.068+screen,reveal);
            return b.fixed(mix(k,C(0x252d3c),.57*borderInk),m,u,-y);
        }
        double far=smooth(-.38,.114,up);
        double grit=bump((up+.341)*6.6);
        C sky=mix(C(0x536b7d),C(0xb8c9c7),far);
        sky=mix(sky,C(0xe3b289),.24*b.sideLight*grit);
        double opposite=0.;
        sky=b.lowerCity(u,y,du,dv,sky);
        sky=b.image(u,y,du,sky,opposite);
        // Pale diagonal sweeps are broken by the reflected floors. The
        // different working offices shut their blinds to different levels.
        double fall=hash((col+36)/6,row,b.key+217);
        double office=sat(.69*q+.31*cloud);
        double blind=smooth(.43,.578,fall);
        double bandY=band(z,.192,1.94*office+.227,screenV);
        double lighting=smooth(.72,.88,q+.103*(cloud-.5));
        C inside=mix(C(0x344052),C(0x92775e),.237+.43*office);
        if(lighting>0.)inside=mix(inside,C(0xffcd79),lighting*.823);
        C glass=mix(inside,sky,sat(.438+.114*pan+.279*opposite));
        glass=mix(glass,mix(C(0xaca79b),C(0xf9d494),lighting),.48*blind*bandY);
        double skyLine=centred(.25*z+.083*u+.03*row);
        double slash=bump((skyLine+.041)/.087)*smooth(1.9,.013,dv);
        glass=add(glass,7.01*(cloud-.5)+7.9*slash);
        if(du<.057&&dv<.311){
            double hold=smooth(.057,.013,du)*smooth(.32,.071,dv);
            double wav=noise(u*28.7+y*.242,b.key)-.016;
            double polish=bump(centred(y*.654+cell*.14+cloud)*6.73);
            double glint=stroke(centred(.127*y+.44*cell+cloud)*.562,.016,du+.001);
            glass=add(glass,hold*(9.81*wav+6.4*polish+7.34*glint));
        }
        double seal=.87*stroke(z-.57,.021,screenV)+.51*stroke(z-2.849,.022,screenV);
        double spandrel=1.-band(z,.484,2.975,screenV);
        spandrel=mix(spandrel,.324,smooth(1.27,4.61,dv));
        C beam=mix(C(0x334152),C(0x605c61),b.sideLight);
        beam=add(beam,5.71*(q-.5)+11.*stroke(z-3.079,.047,screenV));
        glass=mix(glass,beam,.767*spandrel);
        glass=mix(glass,C(0x222b3b),.58*seal);
        double rail=stroke(reveal-.027,.017,screen);
        double shine=stroke(reveal-.048,.006,screen);
        glass=mix(glass,C(0x1f2736),.84*rail);
        glass=mix(glass,C(0xfdcc8b),.53*b.sideLight*shine);
        double gap=b.chase>0?bay-cell-finRoot:cell-finRoot;
        double light=b.sideLight*smooth(abs(b.chase)-screen,abs(b.chase)+screen,gap);
        glass=add(glass,-9.+13.*light+7.*b.sideLight);
        if(b.watch&&row<=4&&tenantAt(b.t.northward,row,col)!=Empty){
            double open=band(z,.603,2.837,screenV)*smooth(.037,.059+du*.25,reveal);
            double frost=.269+.051*pan+.029*opposite;
            C top=mix(sky,C(0x8ba0ae),.33);
            glass=mix(glass,top,open*(.49+.12*slash));
            C wash=b.fixed(glass,m,u,-y);
            wash.a=1.-open*(1.-min(.91,frost))*(1.-m.unify);
            return wash;
        }
        return b.fixed(glass,m,u,-y);
    }
    static C metal(V w,double foot,const void* ptr){
        const auto& b=*static_cast<const Cladding*>(ptr);
        double down=b.f.o.y-w.y;
        double u=b.worldU(w)-b.origin;
        const auto m=b.footprint(u+b.origin,-down,foot);
        if(m.unify>.9999)return b.average(m,u+b.origin,down);
        double du=m.du,dv=m.dv;
        double f=u/b.width;
        int row=int(floor(down/storey));
        double y=down-row*storey;
        double local=hash(b.rib,row/3,b.key+417);
        double wet=hash(b.rib/2,row/4,b.key*3);
        double t=.587+.211*(b.stamp-.5)+.117*(wet-.5);
        double drift=.273*noise((down+.793*b.rib)*.071,b.key)+.147*(local-.5);
        double line=(b.view.y+down)*b.ratio;
        double sheen=b.rub*(.27+.73*bump((line+.239)*.78));
        C k=mix(b.tone,b.light,t+drift);
        if(b.type==Flute){
            double spec=smooth(-.48,.45,b.flip*f);
            double rim=stroke(u-.437*b.width*b.flip,.011,du);
            double ink=stroke(u+.451*b.width*b.flip,.008,du);
            k=add(k,3.86*(b.age-.5)+(spec-.5)*(9.51+6.*b.sideLight)+6.58*drift+
                     10.51*sheen-3.14*b.bloom);
            double flex=bump((line+.16+centred(b.rib*.332)*.064)*2.75);
            k=mix(k,C(0xffe9b7),flex*b.sideLight*.232);
            k=mix(k,b.light,.518*rim);
            k=mix(k,b.shade,.472*ink);
            if(du<.055){
                double swipe=centred((f+.004*down)*6.1+.45*b.age);
                double detail=smooth(.058,.008,du);
                double grain=noise(u*49.61+.013*down,b.key+b.rib*35);
                double tone=.445*swipe+.52*grain;
                double value=centred(f*.625+down*.122+local+.041*grain);
                double chamber=stroke(value,.032,du+.003);
                k=add(k,detail*((.5-abs(swipe))*7.81+9.58*tone+5.69*chamber));
            }
        }else if(b.type==Return){
            // Long shadows in the steel fins are what separate two faces
            // when they are seen almost edge-on.
            double inset=dot(w-b.f.o,b.f.w);
            k=mix(b.shade,k,sat((inset+recess)*4.2));
            double edge=stroke(inset+recess-.063,.011,du);
            k=mix(k,C(0x242c3c),edge*.76);
        }
        double banding=machinery(110-row)?1.:0.;
        if(banding>.0){
            double delta=stroke(centred(y*.678)*1.475,.028,dv);
            k=mix(k,b.shade,b.type==Flute?.514:.72);
            k=mix(k,C(0x414959),delta*.307);
        }
        double cut=stroke(centred((down/storey+((b.rib+36)/3)%3)/3.)*(3*storey),.009,dv+.001);
        if(row==0&&y<.53)k=mix(k,b.shade,.22*(1-smooth(.01,.52,y)));
        if(down<-.01)k=mix(k,b.light,.1);
        if(cut>.001)k=mix(k,C(0x313748),cut*.81);
        return b.fixed(k,m,u+b.origin,down);
    }
};

inline void flutes(Studio& s,const Tower& t,Basis a,int key){
    V eye=a.inverted(s.eye);
    if(eye.z<-.003)return;
    if(!window(s.f,a.p(0,-bottomEdge*.5,0),a.u*(hface+.24),Y*(bottomEdge*.5+1.21),a.w*.31))return;
    Cladding skin(s.f,t,a,key);
    auto point=[&](double x,double d,double y){return a.p(x,y,d);};
    auto course=[&](double x0,double d0,double x1,double d1,Stock coat,int idx,int turn=0){
        double mid=(x0+x1)*.5;
        skin.set(coat,idx,mid,max(.021,x1-x0),turn);
        s.c.surface(point(x0,d0,-bottomEdge),point(x1,d1,-bottomEdge),
                    point(x1,d1,skirt),point(x0,d0,skirt),Cladding::metal,&skin);
    };
    double height=skirt+bottomEdge;
    // Paint the ribs first. Far panes behind them then incur no shading cost.
    for(int i=-29;i<=29;i++){
        double x=i*bay;
        if(!window(s.f,a.p(x,.5*(skirt-bottomEdge),-.106),a.u*.232,
                  Y*(height*.5+.048),a.w*.172,5))continue;
        course(x-finFront,.0,x+finFront,.0,Flute,i);
        for(int e:{-1,1}){
            double reach=(eye.x-x)*e;
            double x0=x+e*finFront,x1=x+e*finShoulder,x2=x+e*finRoot;
            if(reach+eye.z*.61>.091)
                course(min(x0,x1),e>0?0:-.06,max(x0,x1),e>0?-.06:0,FaceSlope,i,e);
            if(reach+eye.z*.12>.143)
                course(min(x1,x2),e>0?-.06:-recess,max(x1,x2),e>0?-recess:-.06,Return,i,e);
        }
    }
    for(double q:{-1.,1.}){
        double x=q*(hface-.197);
        course(x-.198,0,x+.198,0,Flute,int(30*q));
        course(q>0?x-.221:x+.198,q>0?-recess:0,q>0?x-.198:x+.221,q>0?0:-recess,Return,int(30*q),int(-q));
    }
    if(skin.watch&&eye.z>.021){
        for(int row:{0,3,4}){
            for(int i=-29;i<29;i++){
                auto role=tenantAt(t.northward,row,i);
                if(role==Empty)continue;
                double x=(i+.5)*bay,y=-row*storey-.51;
                Basis bayFrame=a.off(x,y,-recess);
                if(!s.seen(bayFrame.p(0,-1.28,-.764),1.937))continue;
                Watcher(s,t,bayFrame,role,key+i*13+row*753).paint();
            }
        }
    }
    s.c.surface(a.p(-hface,-bottomEdge,-recess),a.p(hface,-bottomEdge,-recess),
      a.p(hface,skirt,-recess),a.p(-hface,skirt,-recess),Cladding::pane,&skin);
}
} // namespace wire::twins
