#pragma once
#include "iron.h"
namespace wire::town {
inline double harbourMinute(const Brush& s){return 15.91+s.f.t/60.;}
inline void hands(Brush& s,V hub,P right,double r){
    double minute=harbourMinute(s);
    V d=axis(right);
    auto mark=[&](double phase,double length){return hub+(d*std::sin(phase)+Y*std::cos(phase))*(length*r);};
    s.p.pen(hub,mark(tau*minute/60.,.887),.593,ink,.543);
    s.p.pen(hub,mark(tau*(7.+minute/60.)/12.,.596),.774,ink,.579);
    s.p.dot(hub,r*.073,ink,.614);
}
inline void bollards(Brush& s,P a,P b,double z,int n,U id,double r=.39){
    double k=s.detail((a+b)*.5,z);
    if(k*r<.061)return;
    for(int j=0;j<=n;j++){
        P p=mixP(a,b,j/double(n));
        double ht=r*(1.6+nrand(j,id));
        s.p.line(W(p,z),W(p,z+ht),r*1.82,ink);
        s.p.dot(W(p,z+ht),r*1.03,0xd0a678,.364);
    }
}
inline void floats(Brush& s,P a,P b,U id){
    P d=unit(b-a);
    double l=size(b-a);
    s.edge(a,b,water-.3,water+.642,0x39343c);
    s.line(a,b,water+.701,1.881,0x5e4b4b,.217);
    s.pen(a+d*1.047,b-d*1.79,water+.812,.817,0xb79862,.423);
    bollards(s,a,b,water+.84,std::max(1,int(l/7.82)),id,.49);
}
inline void cargoStack(Brush& s,Rect r,double h,int rows,U key,int levels=1){
    int n=std::max(1,int(r.w/7.36));
    double xstep=r.w/n,ystep=r.h/rows,k=s.detail(r.p,h);
    if(!s.see(r.p,.61*(r.w+r.h)+6.,h))return;
    if(k<.098)return;
    constexpr U paint[]={0x745554,0xbe7654,0x925847,0x60696b,0x75635a,0x84694e,0x865146,0xc78652,0x83473b,0x4d6a73,0xd5b782,0xb3845c};
    for(int i=0;i<n;i++)for(int j=0;j<rows;j++){
        Dice d(key,i*31+j);
        if(d.chance(.177))continue;
        P pos=r.a((i+.5)*xstep-r.w*.5,(j+.5)*ystep-r.h*.5);
        double base=h,pile=1+d.pick(levels);
        for(int z=0;z<pile;z++){
            C col=paint[d.pick(12)];
            Rect c{pos,xstep-.273,std::min(2.65,ystep-.284),r.u};
            s.solid(c,base,base+2.61,tint(col,20.),col,tint(col,-25.));
            if(k>.419){
                s.pen(c.l(),c.d(),base+2.635,.46,C(0x383445,.749));
                s.pen(c.q(),c.j(),base+2.655,.66,C(0xf1be8d,.538));
            }
            base+=2.61;
        }
    }
}
inline void ripple(Brush& s,Patch deck,double length,double width,U key){
    Dice r(key,62);
    for(int j=0;j<159;j++){
        double side=r.sign(),x=r(-.44,.577)*length;
        double y0=side*width*.5;
        double d=sq(r())*20.;
        double y=y0+side*d;
        double shake=.48*std::sin(s.f.t*1.4+key+x*.74);
        P p=deck.b(x+shake,y+.29*shake);
        s.line(p,p+deck.u*r(1.13,5.36)+deck.v*r(-.49,.33),water+.052,r(.24,1.43),C(r.chance(.27)?0xfce3b2:0x253747,r(.12,.6)*(1.-d*.05)),.036);
    }
}
struct Pier {
    P land;
    double len,width,yaw;
    int what;
    U key;
    void paint(Brush& s)const{
        P d=bearing(yaw);
        double h=.28;
        Patch deck{land+d*(len*.5),d,d.turn(),h};
        if(!s.see(deck.p,len*.587+width*.589+52.,h))return;
        double k=s.detail(deck.p,h);
        if(k<.061)return;
        Dice r(key,924);
        Rect face{deck.p,len,width,d};
        bool ruined=what<0,open=what==0,cargo=what==1;
        C concrete=tint(C(0xa38a71),r(-13.,13.));
        if(k>.131)ripple(s,deck,len,width,key);
        if(!ruined){
            bleed(s,face,water+.024,5.14,C(0x364659,.52));
            s.solid(face,water-.43,h-.62,0x5a4544,0x5e5050,0x363745);
            s.solid(face,h-.589,h,concrete,0x8e765e,0x635157);
            s.pen(face.d(),face.q(),h,.815,0xf1bc82);
            s.pen(face.l(),face.d(),h,.91,ink);
            s.pen(face.j(),face.q(),h,.753,0xecc18f);
            if(k>.167){
                for(int x=0;x<len/4.43;x++){
                    P a=deck.b(-len*.5+x*4.43,-width*.49),b=deck.b(-len*.5+x*4.43+1.2,width*.49);
                    s.pen(a,b,h+.01,.52,C(0x62525a,.423));
                }
                int posts=max(1,int(len/7.38));
                for(int j:{-1,1}){
                    bollards(s,face.r(-.927,.96*j),face.r(.956,.96*j),h,posts,key,.598);
                    for(int x=0;x<posts;x++){
                        P p=face.r((x+.43)/posts*2.-1.,j);
                        s.p.line(W(p,water+.044),W(p,h+.723),.731,0x46373f);
                    }
                }
            }
            if(k>.283)for(int j=0;j<53;j++){
                P x=face.r(r(-.97,.913),r(-.939,.94));
                s.line(x,x+d*r(2.31,11.67),h+.025,r(.17,1.47),C(0x56424c,r(.119,.433)),.32);
            }
        }else{
            int nx=int(len/3.15),ny=int(width/4.47);
            for(int x=0;x<nx;x++)for(int y=0;y<ny;y++){
                double u=x/double(nx),v=y/double(ny);
                if(r.chance(.127)||sq(u-.52)*11.+sq(v-.11)<.192)continue;
                P p=face.r(2.*u-1.,2.*v-1.);
                double top=r(water+1.3,h+.635);
                V a=W(p,water-.11),b=W(p+P{r(-.51,.53),r(-.381,.38)},top);
                s.p.line(a,b,.74,0x423941);
                s.p.dot(b,.42,0xb18d67,.319);
                s.line(p,p-s.light.to*3.93,water+.041,.59,C(0x344656,.71),.072);
            }
            if(what==-2)floats(s,face.j(),face.q(),key);
            return;
        }
        if(what==5)return; // The raised plant has its own structure.
        // Empty, solid shed, partially rebuilt pier, freight yard.
        if(cargo){
            int count=max(1,int(len/46.4));
            for(int j=0;j<count;j++){
                double x=((j+.5)/count-.5)*len;
                Rect pile{face.a(x,width*.228),len*.833/count,width*.314,d};
                bleed(s,pile,h+.026,2.61,C(0x493c49,.39));
                cargoStack(s,pile,h+.047,max(1,int(width*.115)),key+j,2);
            }
            for(int i:{-1,1}){
                s.line(face.r(-.97,-.42+.193*i),face.r(.93,-.42+.193*i),h+.032,.529,0x564c52);
            }
            crane(s,face.r(.68,-.44),h+.041,d.turn()*-1.,r(34.,57.),r(.43,.825),key,0,false);
            if(len>157.)crane(s,face.r(-.29,-.44),h+.047,unit(d.turn()*-1.-d*.43),r(41.,49.),.48,key+5);
        }else if(!open){
            double v=what==3?.612:what==4?.84:.734;
            double length=len*r(.78,.928),broad=width*v;
            Rect g{face.a((length-len)*.24,0),length,broad,d};
            double height=r(5.9,11.81),rise=r(1.84,4.31);
            bleed(s,g,h+.019,height,C(0x40353d,.52));
            C roof=what==3?C(0x77636a):r.chance(.464)?C(0x9a795e):C(0x9c9280);
            C wall=what==4?C(0x87645f):C(0x9c5e46);
            shed(s,g,h+.03,height,rise,wall,tint(roof,r(-15.,13.)),key,true);
            if(what==3){
                for(int side:{-1,1})floats(s,face.r(.85,.87*side),face.r(1.37,.87*side),key);
                for(int side:{-1,1})floats(s,face.r(1.,.134*side),face.r(1.29,.176*side),key+1);
            }
            if(what==4){
                for(int i=0;i<7;i++){
                    double x=(i-3)*.216;
                    Rect cap{g.r(x,0.),length*.148,broad*.243,d};
                    s.solid(cap,h+height+.097,h+height+rise+.761,0xc29d76,0x925c46,0x56404a);
                    s.pen(cap.l(),cap.d(),h+height+rise+.77,.68,ink,.287);
                }
            }
        }else{
            double x=0;
            for(int i=0;i<12;i++){
                x=r(-.87,.87);
                P p=face.r(x,r(-.75,.75));
                double size=r(1.9,4.87);
                s.solid({p,size*1.7,size,d},h,h+size*.71,0xb38957,0x876647,0x654847);
            }
            if(width>30.)crane(s,face.r(.32,.58),h,d.turn(),37.5,.72,key,1);
        }
    }
};
// The riverfront fan opens towards the ferry slips. Rails divide before
// the switches, and the boxcars leave little punches of vermilion.
inline void railFan(Brush& s,P origin,P axis,double reach,double span,int n,U id,int density,bool moving=false){
    if(!s.see(origin+axis*(reach*.5),reach*.62+span,3.))return;
    double k=s.detail(origin,3.);if(k<.078)return;
    P v=axis.turn();double z=-.241;
    // The ballast thins at both throats. We can see the pale clay, oil
    // and dormant grass beneath, particularly in the disused sidings.
    auto pad=[&](double at,double radius,double side){
        return W(origin+axis*(reach*at)+v*(span*.5*side*radius),z);
    };
    double station[]={-.113,.0,.249,.733,1.,1.033};
    double taper[]={.281,.358,1.07,1.07,.802,.661};
    for(int i=0;i<5;i++){
        C a=C(i<2?0x54494a:0x715a55,.39),b=C(i<2?0x907461:0xab8363,.531);
        auto point=[&](int j,double side){return pad(station[j],taper[j],side);};
        s.p.quad(point(i,-1.),point(i+1,-1.),point(i+1,1.),point(i,1.),a,b,a,b,.02);
    }
    for(int i=0;i<93;i++){
        Dice r(id,407+i);
        double x=r(.171,.946)*reach;
        P p=origin+axis*x+v*r(-.446,.483)*span;
        s.line(p,p+axis*r(6.,46.),z+.01,r(.8,5.14),
            C(i%3?0xa9754c:0x463946,r(.12,.47)),.029);
    }
    Dice r(id);
    constexpr U coats[]={0x8e4b41,0x8a5c41,0x806250,0xc68545,0xc28861,0x9f6352,0x70423c,0x68595b,0xa05e48,0xad5b43,0x7d837e,0x81706a,0xb78859,0x79534a};
    for(int j=0;j<n;j++){
        double y=((j+.5)/n-.5)*span;
        double k0=r(.12,.279),k1=r(.638,.79);
        P a=origin+v*(.201*y),b=origin+axis*(k0*reach)+v*y,c=origin+axis*(k1*reach)+v*y,d=origin+axis*reach+v*(.74*y);
        auto stroke=[&](P p,P q){
            s.line(p,q,z+.052,3.17,C(0x514a51,.823),.063);
            s.pen(p+v*.72,q+v*.72,z+.066,.577,C(0xd6a870,.789),.083);
            s.pen(p-v*.72,q-v*.72,z+.073,.728,C(0x383544,.93),.087);
        };
        stroke(a,b);stroke(b,c);stroke(c,d);
        if(r.pick(100)>=density)continue;
        int count=clamp(int((k1-k0)*reach/15.77),1,24);
        double gap=r(.25,.91);
        if(moving&&j==n/2){
            count=max(2,count/2);gap=.242+.233*std::sin(1.71+s.f.t*.051);
        }
        int num=r.pick(count)+1;
        P old=b+axis*((count-num)*15.47*gap);
        for(int i=0;i<num;i++){
            P loc=old+axis*((i+.5)*15.17);
            if(!s.see(loc,13.,2.31))continue;
            Dice g(id+j,i);C w=coats[g.pick(14)];
            Rect r{loc,14.27,3.07,axis};
            if(g.chance(.19)){
                s.line(loc-axis*5.44,loc+axis*5.44,2.31,3.12,0x3b3b43);
                s.pen(loc-axis*5.44+v*.61,loc+axis*5.44+v*.61,3.117,.655,0xd7b58a);
                s.p.dot(W(loc,4.02),.582,0x605052);
            }else{
                s.solid(r,.491,4.19,tint(w,27.),w,tint(w,-17.));
                s.pen(r.l(),r.d(),4.208,.478,0x402f37);
                if(k>.38){
                    s.pen(r.q(),r.j(),4.23,.471,C(0xffcd90,.7));
                    s.pen(r.l(),r.j(),4.23,.531,C(0x52343a,.7));
                    if(i%3==1)s.line(r.r(.32,1.),r.r(.41,1.),2.293,1.16,C(0xf1dba2,.74));
                }
            }
        }
    }
}
inline void terminal(Brush& s,P centre,P direction,U id,bool copper){
    if(!s.see(centre,274.,19.3))return;
    Patch b{centre,direction,direction.turn(),.61};
    Rect quay=b.rect(-59.,0,252.,172.);
    s.solid(quay,water-.24,.24,0xa58c71,0x796057,0x4a404b);
    C brick=copper?C(0x9f745e):C(0xad6048),roof=copper?C(0x637e73):C(0x615560);
    for(int i=-3;i<=3;i++){
        shed(s,b.rect(-104.,i*21.5,153.,19.7),.28,6.44,3.73,0x845a4d,i%3?C(0x786963):C(0x696064),id+i);
    }
    Rect hall=b.rect(-2.,0,48.,152.);
    s.solid(hall,.285,14.42,roof,tint(brick,-4.),0x6a4650);
    shed(s,hall,13.9,.8,5.42,brick,roof,id+946);
    for(int side:{1,-1}){
        Rect wing=b.rect(17.,side*58.7,19.35,27.);
        s.solid(wing,.29,19.45,roof,brick,0x724047);
        for(int j=-3;j<=3;j++){
            V a=b.a(26.838,side*58.7+j*3.471,4.6);
            s.p.line(a,a+Y*8.83,1.629,0x374353);
            s.p.line(a+Y*9.91,a+Y*11.1,1.47,0x504553);
        }
        for(int u:{-1,1}){
            P p=b.b(24.6,side*58.7+u*12.4);
            drum(s,p,1.2,20.75,2.75,2.56,brick,roof,9);
            drum(s,p,20.75,27.46,2.73,.113,roof,roof,9);
            s.p.line(W(p,26.9),W(p,30.26),.274,ink);
        }
    }
    for(int i=-12;i<=12;i++){
        double y=i*3.698;
        s.p.line(b.a(22.228,y,2.),b.a(22.228,y,11.779),2.06,0x433846);
        s.p.line(b.a(22.47,y,9.1),b.a(22.47,y,9.419),2.31,0xdfbd90);
    }
    P cap=b.b(15.,0.);
    s.solid({cap,18.8,20.41,direction},.25,25.,brick,brick,0x6d4247);
    s.solid({cap,20.12,22.12,direction},24.27,26.2,0xe9bd86,0x623e40,ink);
    s.p.dot(b.a(24.84,0,20.627),3.47,0x3c3d48);
    s.p.dot(b.a(24.97,0,20.627),2.77,0xe4c68e,.38);
    hands(s,b.a(25.05,0,20.627),b.v,2.71);
    drum(s,cap,26.,36.,11.2,5.31,roof,roof,8);
    drum(s,cap,35.92,41.6,4.29,3.56,brick,roof,8);
    drum(s,cap,41.56,50.52,4.34,.54,roof,roof,8);
    s.p.line(W(cap,49.),W(cap,58.51),.497,ink);
    pennant(s,W(cap,57.8),7.88,0xa64337,id,true);
    for(int i=-3;i<=3;i++){
        double y=i*24.3;
        floats(s,b.b(63.,y),b.b(127.+1.4*i,y+.74*i),id+i);
        if(i<3&&i%3!=1){
            Rect shed0=b.rect(56.,y+12.15,44.,21.);
            shed(s,shed0,.244,6.77,3.37,brick,roof,id+22+i);
        }
    }
}
template<class F> inline void mainPiers(F visit){
    // Exchange Place, Pavonia, the New Jersey Central and the closed
    // southern float bridges. These jetties carry on almost to Hoboken.
    struct Work {double x,y,l,w,angle;int type;};
    static constexpr Work works[]={
        {-2067,-1946,85,24,-.184,-1},{-2020,-1781,101,42,-.276,0},
        {-1958,-1623,174,41,-.28,2},{-1918,-1482,179,37,-.247,5},
        {-1864,-1364,114,32,-.16,-1},
        {-1714,-1143,163,32,-.245,2},{-1838,-874,313,45,-.27,1},
        {-1922,-799,178,27,-.213,-1},{-1933,-722,131,43,-.219,3},
        {-1969,-647,152,34,-.173,2},{-1981,-574,131,39,-.184,0},
        {-1777,-477,244,31,-.267,3},{-1668,-403,182,29,-.203,2},
        {-1658,-327,137,42,-.235,4},{-1661,-244,174,61,-.202,4},
        {-1664,-142,178,57,-.191,4},{-1677,-37,191,42,-.19,1},
        {-1708,48,176,31,-.254,2},{-1738,121,148,34,-.22,-1},
        {-1764,199,181,61,-.288,0},{-1772,289,198,34,-.239,2},
        {-1801,361,117,25,-.222,-1},{-1796,456,206,61,-.224,1},
        {-1834,541,161,51,-.223,1},{-1844,686,192,33,-.24,-2},
        {-1869,765,181,32,-.174,2},{-1878,843,158,38,-.186,2},
        {-1849,951,136,52,-.214,1},{-1861,1071,169,38,-.212,3},
        {-1883,1191,236,39,-.218,1},{-1902,1314,151,31,-.173,2},
        {-1954,1451,142,31,-.17,0},{-1997,1616,185,38,-.183,3},
        {-2069,1747,263,46,-.23,4},{-2085,1833,208,34,-.18,3},
        {-2074,1959,176,29,-.182,2},{-2057,2419,122,27,-.187,-1},
        {-2027,2518,172,36,-.172,2},{-2016,2605,151,28,-.136,3},
    };
    int i=0;
    for(auto& w:works)visit(Pier{{w.x,w.y},w.l,w.w,w.angle,w.type,hash(++i,734)});
}
template<class F> inline void otherPiers(F visit){
    int i=0;
    for(i=0;i<27;i++){
        double y=2748.+i*141.56,x=banks(jersey,y).e-33.;
        U key=hash(i,565);Dice r(key);
        visit(Pier{{x,y},r(107.,216.),r(23.,54.),r(-.25,-.07),r.pick(6)-1,key});
    }
    for(i=0;i<27;i++){
        double y=-2219.-i*135.17,x=banks(jersey,y).e-54.;
        U key=hash(i,985);Dice r(key);
        visit(Pier{{x,y},r(151.,286.),r(35.,74.),r(-.34,-.118),r.pick(6)-1,key});
    }
    // Manhattan finger piers outside the reclamation and along the Kill.
    for(i=0;i<39;i++){
        double y=844.+i*115.,x=banks(island,y).w+27.;
        U key=hash(i,765);Dice r(key);
        visit(Pier{{x,y},r(116.,257.),r(38.,63.),pi+r(-.196,.115),r.pick(6)-1,key});
    }
    for(i=0;i<45;i++){
        double y=-1456.-i*136.,x=banks(brooklyn,y).w+43.;
        U key=hash(i,712);Dice r(key);
        visit(Pier{{x,y},r(124.,263.),r(32.,71.),pi+r(-.37,.13),r.pick(6)-1,key});
    }
}
inline void piers(Brush& s){
    auto paint=[&](const Pier& p){p.paint(s);};
    mainPiers(paint);
    terminal(s,{-1662.,-1007.},bearing(-.222),554,false);
    terminal(s,{-2014.,2185.},bearing(-.192),915,true);
    railFan(s,{-2515.,-823.},bearing(-.225),713.,192.,31,512,67);
    railFan(s,{-2562.,-1251.},bearing(-.172),731.,202.,38,815,41);
    railFan(s,{-2583.,772.},bearing(-.226),746.,205.,31,571,62);
    railFan(s,{-2592.,1083.},bearing(-.275),708.,166.,28,761,67,true);
    railFan(s,{-2686.,1393.},bearing(-.242),781.,184.,29,531,58);
    railFan(s,{-2769.,2247.},bearing(-.183),623.,262.,41,531,82);
    otherPiers(paint);
}
}
