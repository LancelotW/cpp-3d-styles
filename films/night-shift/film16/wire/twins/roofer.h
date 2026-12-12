#pragma once
#include "relief.h"
#include "blocking.h"

namespace wire::twins {
// Roofers' dimensions are local to each machine. Positive z looks out of
// the service face of a cabinet, or through its door.
constexpr C charcoal=0x383641,oxide=0x7f5244,oil=0x50474b,basecoat=0x787a7b;
constexpr C zinc=0xa69f91,creamPaint=0xd6bd90,greyPaint=0x819096;
constexpr C blueSteel=0x506473,finish=0xb79b75,signalRed=0x9e4432;
constexpr C aureolin=0xe3a54c,tar=0x493f41,pine=0x665045;
struct Livery {
    const Relief* relief;
    Basis a;
    C shade,light,edge;
    int seed;
    double length,height,depth;
    double pitch=.621;
    double face=0.;
    int texture=0;
    static C wall(V p,double pixels,const void* data){
        auto& b=*static_cast<const Livery*>(data);
        V v=b.a.inverted(p);
        double x=v.x+b.length*.5,y=v.y;
        double u=x/b.pitch,w=u-floor(u);
        double s=hash(int(floor(u)),b.seed);
        double lo=noise(x*.87,y*.706,b.seed);
        double leather=noise(x*8.23,y*1.047,b.seed+83);
        double paint=noise(x*12.7,y*8.411,b.seed+487);
        double wind=smooth(.24,.012,pixels);
        double toothed=noise(x*54.4+y*.732,b.seed);
        double puddle=lo*.078+leather*.05+paint*.04;
        C k=mix(b.shade,b.light,sat(.214+.54*s+.087*y/b.height+puddle));
        double seam=(w<.5?w:w-1)*b.pitch;
        double step=stroke(seam,.0094,pixels+.001);
        double bevel=stroke(seam-.015,.0061,pixels+.001);
        double band=1.-smooth(.0,.108,min(w,1.-w));
        double lip=b.height-y;
        k=mix(k,b.edge,.536*step);
        k=add(k,18.*bevel+9.*wind*toothed-3.8*band+13.*puddle+8.*paint*wind);
        if(b.texture==1){
            double rib=centred(u*6)*b.pitch/6;
            k=add(k,wind*(6.5*stroke(rib+.026,.009,pixels+.001)-4.7*stroke(rib-.031,.014,pixels+.003)));
        }else if(b.texture==2){
            double d=centred(y/.201)*.201;
            double e=centred((x+.198*int(y/.201))/.405)*.405;
            k=add(k,7.3*hash(int(y/.201),int((x+.198*int(y/.201))/.405),b.seed)-
                  17.*stroke(d,.005,pixels+.001)-13.*stroke(e,.005,pixels+.002));
        }
        // Water has tracked the seams and gone black on the asphalt flashing.
        k=mix(k,b.edge,.22*bump(seam*17.)*smooth(-.32,.12,lo));
        double damp=(1.-smooth(.0,.565+.16*leather,y))*.35;
        double redwash=(1.-smooth(.0,.083+.11*paint,lip))*.26;
        double scratch=bump(centred(y*16.2-x*7.6+lo*.427)*5.64);
        k=mix(k,b.edge,sat(damp+redwash+wind*scratch*.169*smooth(.11,.423,lo)));
        k=add(k,-10.65*stroke(y-1.186,.006,pixels+.002)+5.7*stroke(y-1.174,.004,pixels+.001));
        if(b.relief&&b.face>.07){
            // A lateral offset of one texel keeps a grazing wall clear
            // of its own height samples in the coarse matrix.
            double cell=.085;
            auto& detail=b.relief->detail;
            if(detail.width){
                V c=detail.uv(p);
                double margin=min(min(c.x,c.z),min(detail.width-c.x,detail.height-c.z));
                cell=mix(.085,.015,smooth(1.,29.,margin));
            }
            k=b.relief->wash(k,p+b.a.w*cell,pixels,.683);
        }
        return k;
    }
};
struct Roofer {
    Studio& s;
    const Tower& t;
    Canvas& c;
    double time;
    Basis b,g;
    bool shadow;
    double flip;
    Roofer(Studio& painter,const Tower& tower):
       s(painter),t(tower),c(painter.c),time(s.f.t),b(t.ledge()),g(t.grid()),shadow(s.collecting),flip(t.dir()){}
    void box(Basis f,V at,V size,C col,double grade=.81,double edge=.39,bool cast=true)const{
        if(shadow){
            if(cast)s.relief->box(f,at,size);
            return;
        }
        V p=f.p(at.x,at.y,at.z);
        if(!s.seen(p,len(size)*.51))return;
        s.block(f,at,size,col,grade,edge);
    }
    void pipe(V p,V q,double diameter,C k,bool both=true)const{
        if(shadow){
            if(both&&diameter>.035)s.relief->pipe(p,q,.5*diameter,.5*diameter);
            return;
        }
        V middle=(p+q)*.5;
        if(!s.seen(middle,.5*len(p-q)+diameter))return;
        double w=s.scale(middle)*diameter;
        if(w<3.8){
            c.line(p,q,diameter,k,.17);
            if(w>1.68)c.line(p+Y*(diameter*.29),q+Y*(diameter*.29),diameter*.21,bleach(k,.61),.23);
            return;
        }
        s.tube(p,q,.5*diameter,k,w>17?13:9,true,.093);
        V n=norm(cross(norm(s.eye-middle),q-p));
        if(dot(n,s.sun)<0)n=-n;
        V r=n*(diameter*.404)+norm(s.eye-middle)*(diameter*.318);
        c.nib(p+r,q+r,.69,.38,nickel.alpha(.8),.22);
    }
    void brace(V p,V q,double width,double thick,C colour,V front=Z,bool cast=true)const{
        V up=norm(q-p),side=norm(cross(up,front));
        if(len2(side)<.5)side=norm(cross(up,abs(up.x)<.9?X:Y));
        Basis part{(p+q)*.5,side,up,norm(cross(side,up))};
        box(part,{},{width,len(q-p),thick},colour,.76,.48,cast);
    }
    void bolt(V p,double r,double luminosity=.75)const{
        if(shadow||!s.seen(p,r*1.73))return;
        double d=r*s.scale(p);
        if(d<.327)return;
        c.dot(p,r,ink,.37);
        c.dot(p+Y*(r*.123),r*.659,mix(pewter,bronze,luminosity),.48);
        c.dot(p+Y*(r*.35)+s.sun*(r*.149),r*.319,cream,.57);
    }
    void collar(Basis f,double x,double y,double z,double length,double depth,C a,double h=.132)const{
        box(f,{x,y,z},{length,h,depth},a,.8,.68);
        box(f,{x,y+h*.572,z},{length+.046,h*.191,depth+.057},bleach(a,.18),.84,.459);
        if(shadow)return;
        V p=f.p(x-length*.5,y+h*.352,z+depth*.5+.004);
        c.line(p,p+f.u*length,.007,cream.alpha(.64),.21);
    }
    // Concrete or zinc skin with the bottom eight inches tarred and flashed.
    void shell(Basis a,double width,double height,double depth,C colour,int style,int seed)const{
        bool keep=shadow||window(s.f,a.p(0,height*.5,0),a.u*(.5*width+.16),Y*(.5*height+.38),a.w*(.5*depth+.16));
        if(!keep)return;
        if(shadow){
            s.relief->box(a,{0.,height*.5,0.},{width,height,depth});
        }else{
            s.slab(a,-width*.5,width*.5,-depth*.5,depth*.5,height,0x8a817b);
            for(int i=0;i<4;i++){
                double w=i%2?depth:width,d=i%2?width:depth;
                Basis face=a.spun(i*pi*.5).off(0,0,d*.5);
                if(dot(face.w,s.eye-face.o)<-.001)continue;
                if(!window(s.f,face.p(0,.5*height),face.u*w*.5,Y*height*.5,face.w*.1))continue;
                auto world=[&](double x,double y,double z=0.){return face.p(x,y,z);};
                double sun=dot(face.w,s.sun);
                C pale=s.shade(colour,face.w,.91);
                C shadow=mix(pale,slate,.21);
                C light=mix(pale,cream,.24+.22*max(0.,sun));
                C rim=mix(shadow,C(0x434455),.67);
                double scale=s.scale(world(0,height*.51));
                int panels=int(round(w/(style==1?.655:.83)));
                double pitch=w/max(1,panels);
                if(scale>7.83){
                    Livery paint{s.relief,face,shadow,light,rim,seed+37*i,w,height,d,pitch,sun,style};
                    c.surface(world(-w*.5,0),world(w*.5,0),world(w*.5,height),world(-w*.5,height),Livery::wall,&paint);
                }else s.rect(face,-.5*w,0.,.5*w,height,.0,mix(shadow,light,.5));
                if(scale>4.15){
                    s.rect(face,-.5*w,0,.5*w,.151,.006,C(0x4e4b50),.072);
                    s.rect(face,-.5*w,.149,.5*w,.198,.012,dark(pale,.19),.092);
                    c.line(world(-w*.5,.202,.013),world(w*.5,.202,.013),.012,bleach(pale,.49));
                    c.line(world(-w*.5,height-.055,.005),world(w*.5,height-.055,.005),.016,rim);
                    for(int j:{-1,1}){
                        double x=j*(w*.5-.023);
                        c.line(world(x,.007,.008),world(x,height,.008),.049,pale,.084);
                        c.pen(world(x+j*.022,.007,.014),world(x+j*.022,height,.014),.91,ink.alpha(.69),.22);
                    }
                }
                if(scale<17.1)continue;
                R rand(seed+503*i);
                for(int j=0;j<panels;j++){
                    double left=-w*.5+pitch*j;
                    for(double dx:{.043,pitch-.046}){
                        double x=left+dx;
                        for(double y:{.245,.897,1.152,1.807,height-.176})if(y<height-.062)
                            bolt(world(x,y,.012),.0113,.388);
                    }
                    for(int k=0;k<8;k++){
                        double x=rand(.011,pitch-.013)+left,y=rand(.33,height-.068);
                        V a=world(x,y,.0031);
                        V b=world(x+rand(-.022,.017),y-rand(.052,.254),.0024);
                        c.taper(a,b,rand(.004,.016),.0016,rand()>.5?rim.alpha(.34):white.alpha(.47),.241);
                    }
                }
            }
        }
        collar(a,0,height+.043,0,width+.136,depth+.137,zinc,.102);
    }
    void gallery()const;
    void door(Basis front)const;
    void ladder(Basis panel,double width,double height,double stand,bool cage)const;
    void vent(Basis surface,double width,double height,C border,int blades)const;
    void lamp(Basis front,bool on)const;
    void railing(Basis f,double w,double h,C paint)const;
    void fan(Basis f,double radius,double phase)const;
    void penthouse()const;
    void condenser(Basis shaft,double width,double height,double depth,int fans)const;
    void skylights()const;
    void service()const;
    void hoist()const;
    void curb()const;
    void worksite()const;
    void crew()const;
};
} // namespace wire::twins
