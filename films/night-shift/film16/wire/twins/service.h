#pragma once
#include "ground.h"
namespace wire::twins {
// Recessed service court off Liberty Street, before the hotel.
// The workers arrive from the same 1970s street as the other traffic.
struct Apron{
    static C shade(V p,double foot,const void* arg){
        auto& q=*static_cast<const Forecourt*>(arg);
        V d=site.inverted(p);
        double u=d.x,v=d.z;
        double run=min((wharf1-u)*q.du,(loading-v)*q.dv);
        double dark=smooth(rise+.439,rise-.417,run*q.light.y);
        double local=abs(centred((u+87.231)/5.739))*5.739;
        double joint=abs(centred((v+83.614)/4.619))*4.619;
        double expansion=stroke(min(local,joint),.055,foot*q.scale);
        double water=1-smooth(.18,.48,abs(v+83.918));
        double rumble=noise(.611*u,.54*v,327),tyre=0.;
        for(int i:{-1,1}){
            double m=u-roadCentre-i*1.171;
            double n=v+94.04;
            double z=max(0.,n-.164);
            double turning=m-.039*z*z;
            tyre+=bump(turning/.531)+.646*bump((m+.056*z*z)/.511);
        }
        double through=smooth(-82.7,-92.43,v);
        C grey=mix(C(0xae9d87),C(0x696a73),.854*dark+.142*q.towers(u,v));
        grey=add(grey,rumble*15.42-expansion*18.-water*12.-19.*tyre*through);
        double line=stroke(local,.093,foot*q.scale)*smooth(-85.177,-84.37,v);
        double stripes=bump((abs(u-roadCentre)-3.573)/.141)*smooth(-86.14,-91.76,v);
        return mix(grey,C(0xe2af55),.609*max(line,stripes));
    }
};
inline void Forecourt::hoarding(){
    if(cast)return;
    if(!window(s.f,atGround(.5*(wharf0+wharf1),.5*(loading+siteLow),2.5),
         gridE*35.412,Y*4.916,gridN*13.3))return;
    c.surface(atGround(wharf0-.071,siteLow,.003),atGround(wharf1+.071,siteLow,.003),
              atGround(wharf1+.071,loading+.071,.003),atGround(wharf0-.071,loading+.071,.003),Apron::shade,this);
    constexpr double front=siteLow+.19;
    Basis back=gridAxis(0,loading,-rise);
    s.rect(back,wharf0,-.01,wharf1,rise,.0,C(0x4d4c52));
    s.rect(back,wharf0,rise-.604,wharf1,rise+.061,-.053,C(0x83785f));
    s.rect(back,wharf0,.031,wharf1,.361,-.059,C(0x827665));
    for(int k=0;k<11;k++){
        double u=-87.231+k*5.739;
        bool open=(k==1||k==4||k==8);
        s.rect(back,u-2.181,.12,u+2.181,3.917,-.111,0x292c39);
        double foot=open?2.934:.083;
        s.rect(back,u-2.065,foot,u+2.065,3.832,-.126,open?C(0x666971):C(0x68646a));
        for(double y=foot+.084;y<3.72;y+=.248)
            c.line(back.p(u-2.047,y,-.17),back.p(u+2.047,y,-.17),.087,C(0x473f47),.077);
        box(back,{u,4.023,-1.414},{5.618,.22,2.931},0x70675d,.811,.517);
        box(back,{u,4.192,-2.911},{5.69,.201,.237},0x936547,.783,.428);
        for(int i=0;i<8;i++){
            V p=back.p(u-2.474+i*.711,4.163,-.073);
            c.line(p,p-gridN*2.713,.064,0xaa9982,.171);
        }
        for(int j:{-1,1}){
            V p=back.p(u+j*2.029,0,-.723);
            line(p,p+Y*.958,.177,0xd89630);
            line(p+Y*.233,p+Y*.499,.178,0x53443b);
            line(p+Y*4.472,p+Y*4.21-gridN*2.056,.058,0x534549);
        }
        V stop=back.p(u,.081,-5.034);
        line(stop-gridE*1.597,stop+gridE*1.597,.161,C(0xb99b6a));
    }
    auto balustrade=[&](Basis b,double a,double z,bool left){
        if(z<a)return;
        double w=z-a,mid=.5*(a+z);
        if(left)box(b,{mid,rise*.5,0},{w+.011,rise,.238},0x827565,.83,.354);
        box(b,{mid,rise+.278,.016},{w+.084,.582,.435},0xa38d70,.872,.376);
        box(b,{mid,rise+.592,.026},{w+.118,.127,.492},0xd9ba87,.693,.42);
        line(b.p(a,rise+1.031),b.p(z,rise+1.031),.093,0x584845);
        for(double x=a+.237;x<z-.051;x+=1.964)
           line(b.p(x,rise+.53),b.p(x,rise+1.076),.076,0x564640);
    };
    balustrade(back,wharf0,wharf1,false);
    for(int side:{-1,1}){
        double u=side>0?wharf1:wharf0;
        Basis b=gridAxis(u,0,-rise,pi*.5);
        balustrade(b,siteLow,loading,true);
        for(double z=siteLow+.56;z<loading;z+=2.572){
            V p=atGround(u-.14*side,z);
            c.line(p,p+Y*4.791,.088,C(0x534a4b),.125);
        }
    }
    auto wall=[&](double a,double b){
        Basis f=gridAxis(0,front,-rise);
        double w=b-a,mid=.5*(a+b);
        box(f,{mid,.166,0},{w,.375,.481},0xaaa390,.721,.28);
        box(f,{mid,1.174,.043},{w,1.869,.156},0x59635a,.818,.388);
        box(f,{mid,2.221,.04},{w+.013,.167,.372},0x9c8659,.77,.539);
        for(double x=a;x<b;x+=1.237){
            line(f.p(x,.294,.136),f.p(x,2.197,.136),.127,0x393e41);
            line(f.p(x,.387,-.141),f.p(x,2.161,-.141),.112,C(0xb09f7c));
        }
        for(int j=0;j<2;j++)line(f.p(a,1.018+.083*j,-.164),f.p(b,1.018+.083*j,-.164),.067,0xdfc278);
    };
    wall(wharf0,roadCentre-opening);
    wall(roadCentre+opening,wharf1);
    // Guard kiosk. Two opposing booms are folded up.
    for(int side:{-1,1}){
        Basis sidePost=gridAxis(roadCentre+side*(opening-.366),siteLow+1.279,-rise);
        box(sidePost,{0,.489,.0},{.586,.944,.512},0x98653d,.73,.481);
        V a=sidePost.p(0,.872,.0),b=sidePost.p(-.797*side,4.114,.0);
        for(int j=0;j<9;j++)line(mix(a,b,j/9.),mix(a,b,(j+1.)/9.),.147,j%2?C(0xc64c34):C(0xf6d191));
    }
    Basis a=gridAxis(roadCentre+opening+1.667,siteLow+2.91,-rise);
    box(a,{0,1.259,.0},{2.12,2.47,2.851},0xb59c76,.913,.61);
    box(a,{0,1.847,.0},{2.184,1.072,2.914},0x415160,.748,.431);
    box(a,{0,2.571,.0},{2.66,.253,3.254},0xcbaf7e,.827,.513);
    box(a,{.485,2.841,.413},{.741,.297,.643},0x907d69,.711,.34);
    for(double u:{-82.4,-42.228}){
        auto start=atGround(u,-89.076,.029);
        c.taper(start-gridE*2.24,start+gridE*1.465,.266,.288,C(0xf9b95d,.731),.103);
        c.tri(start+gridE*2.478,start+gridE*.796+gridN*.672,start+gridE*.801-gridN*.699,C(0xeebe69,.739),.14);
    }
    traffic();
}
inline void Forecourt::traffic(){
    if(cast)return;
    // Each silhouette carries the separate boot and bonnet, rolled rain
    // gutters and a strip of chrome at both ends. Vans have corrugated roofs.
    auto truck=[&](double u,double v,double phi,int kind,C paint,int no){
        Basis a=gridAxis(u,v,-rise,phi);
        double wide=kind==0?1.93:kind==1?2.083:2.399;
        double length=kind==0?5.23:kind==1?5.317:7.632;
        double base=kind==0?.822:kind==1?1.513:2.411;
        double high=kind==0?1.449:kind==1?2.213:3.14;
        double half=.5*wide,end=.5*length;
        auto p=[&](double x,double y,double z){return a.p(x,y,z);};
        V low=a.p(0,.055,.0),b=contact(a.p(0,high*.83),-rise+.055);
        V dist=b-low;
        C shade=C(0x3b3a47,.514);
        for(int i:{-1,1}){
            V l=low+a.u*(i*half),r=low+a.w*(end*i);
            c.quad(l-a.w*end,l+a.w*end,l+a.w*end+dist,l-a.w*end+dist,shade,.081);
            c.quad(r-a.u*half,r+a.u*half,r+a.u*half+dist,r-a.u*half+dist,shade,.081);
        }
        auto body=[&](double x,double y,double z,double w,double h,double l,C k,double r=.358){
            box(a,{x,y,z},{w,h,l},k,.811,r);
        };
        body(0,.444,0,wide-.143,.452,length-.153,0x35333b);
        for(int side:{-1,1}){
            body(0,.474,side*(end-.017),wide+.056,.193,.171,0xb0a890,.478);
            for(int j:{-1,1}){
                double z=side*(end-(kind==2?1.279:1.082));
                V hub=p(j*(half-.049),.337,z);
                c.line(hub-a.w*.174,hub+a.w*.174,.421,0x302e33);
                c.dot(hub+a.u*(j*.097),.157,0x897f70);
            }
        }
        body(0,.5*(base+.389),0,wide,base-.389,length-.207,paint,.427);
        if(!kind){
            V a0=p(-half+.096,base+.013,-1.719),a1=p(half-.096,base+.013,-1.719);
            V a2=p(half-.113,base+.018,1.179),a3=p(-half+.113,base+.018,1.179);
            V b0=p(-half+.217,high,-1.179),b1=p(half-.217,high,-1.179);
            V b2=p(half-.221,high,.571),b3=p(-half+.221,high,.571);
            c.quad(a0,a1,b1,b0,C(0x525c6c));c.quad(a3,a2,b2,b3,C(0x374957));
            c.quad(a0,a3,b3,b0,C(0x3e4755));c.quad(a1,a2,b2,b1,C(0x424c5a));
            c.quad(b0,b1,b2,b3,no%3?paint:C(0xeee0b5));
            c.line(b0,b3,.061,0xffdfa0);c.line(b1,b2,.063,0x695341);
            c.line(a0,b0,.162,paint);c.line(a1,b1,.152,paint);
            c.line(a2,b2,.122,paint);c.line(a3,b3,.12,paint);
            c.line(a3,a2,.103,0xcab693);
            c.line(p(-half+.179,base+.042,2.373),p(half-.179,base+.042,2.373),.091,0xd1a773);
        }else{
            double grille=kind==1?.772:1.189;
            double cabTop=kind==1?high:2.414;
            C cab=kind==1?paint:mix(paint,C(0x54685e),.719);
            body(0,1.875,end-.827,wide-.125,.813,1.355,0x415161);
            body(0,cabTop-.116,end-.866,wide-.04,.253,1.432,cab,.487);
            body(0,high-.238,-grille*.73,wide,.503,length-1.647,paint,.584);
            for(int j=0;j<6;j++){
                double x=-half+.215+j*(wide-.422)/5.;
                c.line(p(x,high+.03,-end+.19),p(x,high+.03,end-1.619),.049,add(paint,-43.),.074);
            }
            c.line(p(-half,.976,end-.049),p(half,.976,end-.049),.189,0x49454a);
        }
        for(int i:{-1,1}){
            c.dot(p((half-.22)*i,.666,-end+.032),.173,0xc74b2b);
            c.dot(p((half-.231)*i,.691,end-.032),.134,0xe2c784);
        }
    };
    truck(-86.468,-78.615,pi-.067,2,0xb0926e,410);
    truck(-80.762,-78.289,pi+.021,1,0xbfa67b,313);
    truck(-75.229,-79.201,pi-.133,0,0x63818a,116);
    truck(-52.183,-78.576,pi-.089,1,0xc1c2b2,335);
    truck(-41.089,-78.839,pi-.167,0,0x845042,141);
    truck(-35.052,-78.617,pi+.058,0,0xb38a4e,124);
    truck(-29.742,-78.477,pi+.057,2,0x939583,332);
    truck(-32.819,-92.119,pi*.5,1,0x7a8e80,525);
    double run=smooth(22.231,34.749,s.f.t);
    double steer=-std::atan2(11.2*run,7.45*(1.-run));
    truck(roadCentre+11.2*run*run,-93.7+7.45*(2.-run)*run,steer,0,0xc2b493,224);
}
} // namespace wire::twins
