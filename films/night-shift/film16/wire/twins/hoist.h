#pragma once
#include "plant.h"
namespace wire::twins {
// The two little travelling gantries are folded in different attitudes.
// Nothing breaks the sky between the landing points.
inline void Roofer::hoist()const{
    bool n=t.northward;
    V foot=b.p(n?23.68:19.57,0,n?17.036:-14.08);
    V out=norm(-b.u*(n?.33:.74)+Z*(n?.93:-.67));
    V across=cross(out,Y);
    Basis a{foot,across,Y,out};
    double w=n?2.44:2.83,d=n?3.12:3.49;
    double eye=n?1.632:1.837;
    V end=a.p(.0,n?4.41:5.39,n?6.616:6.87);
    if(!shadow&&!window(s.f,a.p(0,2.9,.89),a.u*5.27,Y*3.81,a.w*7.22))return;
    double scale=s.scale(a.p(0,2.7,0));
    C paint=n?C(0xbc8548):C(0xb97745),iron=n?C(0x594e47):C(0x51434a);
    C wear=mix(paint,ink,.48),edge=bleach(paint,.54);
    auto p=[&](double x,double y,double z=0.){return a.p(x,y,z);};
    // Two light I-beams carry four flanged wheels on each bogie. Tie
    // plates disappear into little islands of roofing asphalt.
    V run=n?gridN:gridE;
    if(abs(dot(run,out))>.858)run=perp(run);
    Basis way{foot,run,Y,perp(run)};
    for(int j:{-1,1}){
        double z=1.173*j;
        for(int k=-3;k<=3;k++)box(way,{k*1.093,.052,z},{.48,.102,.669},C(0x665244));
        box(way,{0.,.154,z},{8.164,.122,.098},iron);
        box(way,{0.,.209,z},{8.18,.039,.154},C(0x998975));
        for(int k:{-1,1}){
            box(way,{k*4.088,.256,z},{.109,.32,.276},oxide);
            box(way,{k*1.32,.412,z},{.986,.202,.38},iron);
            for(double offset:{-.296,.296}){
                V q=way.p(k*1.32+offset,.343,z);
                pipe(q-way.w*.196,q+way.w*.196,.251,C(0x4d4548),false);
                if(!shadow){
                    for(int l:{-1,1})bolt(q+way.w*(l*.205),.072,.79);
                }
            }
        }
    }
    for(int k:{-1,1}){
        box(way,{k*1.27,.546,.0},{.241,.207,3.108},iron);
        box(way,{0.,.651,k*.96},{3.751,.185,.306},wear);
    }
    V plinth=p(0,.678),hub=plinth+Y*.298;
    if(!shadow){
        s.tube(plinth,hub,1.124,C(0x594e4d),18);
        s.tube(hub,hub+Y*.074,.972,mix(paint,slate,.554),18);
        for(int i=0;i<12;i++){
            double u=tau*i/12.;
            V r=(a.u*sin(u)+a.w*cos(u))*1.123;
            bolt(plinth+r+Y*.116,.047,.78);
        }
    }
    box(a,{0.,1.068,-.293},{w,.178,d+.38},paint,.92,.61);
    box(a,{0.,1.186,-.291},{w+.043,.061,d+.406},C(0x574a44));
    // Slate counterweights, individual lifters and the small control desk.
    for(int i=0;i<4;i++)
        box(a,{.093,1.311+.227*i,-1.751},{1.977,.211,.804},i&1?C(0x6a615b):C(0x776759));
    for(int j:{-1,1}){
        double x=j*.862;
        brace(p(x,1.119,-2.192),p(x,2.248,-2.192),.118,.091,iron,a.w);
        brace(p(x,1.119,-1.268),p(x,2.248,-1.268),.118,.091,wear,a.w);
        brace(p(x,2.218,-1.268),p(x,2.218,-2.192),.116,.108,wear,Y);
        box(a,{j*w*.45,1.631,.64},{.189,.844,.697},paint);
    }
    Basis desk=a.off(-w*.346,0,-.537);
    box(desk,{0,1.623,0},{.639,.781,.714},C(0x71604b));
    box(desk,{0.,2.057,.028},{.766,.096,.819},paint);
    if(!shadow){
        for(double x:{-.162,.0,.151}){
            V v=desk.p(x,2.061,.153);
            pipe(v,v+Y*.218+a.w*.077,.028,oil,false);
            c.dot(v+Y*.218+a.w*.077,.041,ink);
        }
    }
    // The winch drum still has a red identification stripe along its hub.
    V reel=p(.146,1.574,-.387);
    pipe(reel-a.u*.616,reel+a.u*.616,.498,iron);
    for(int j:{-1,1}){
        pipe(reel+a.u*(.58*j),reel+a.u*(.686*j),.652,wear);
        bolt(reel+a.u*(.696*j),.09,.31);
    }
    if(!shadow){
        for(int i=-7;i<=7;i++){
            double k=i*.062;
            V q=reel+a.u*k;
            pipe(q,q+a.u*.029,.511,i==4?signalRed:basecoat,false);
        }
    }
    double peak=n?4.603:5.148;
    for(int j:{-1,1}){
        V high=p(.347*j,peak,-.612),back=p(.863*j,1.232,-1.26),front=p(.834*j,1.227,1.023);
        brace(back,high,.113,.143,paint,a.u);
        brace(front,high,.129,.132,paint,a.u);
        V A=back,B=front;
        for(int m=1;m<=5;m++){
            V C0=mix(back,high,m/5.),D=mix(front,high,m/5.);
            brace(m%2?A:B,m%2?D:C0,.052,.061,wear,a.u);
            if(m<5)brace(C0,D,.043,.054,iron,a.u);
            A=C0;B=D;
        }
        for(double u:{.23,.51,.76}){
            V q=mix(back,high,u);
            pipe(q,p(-dot(q-foot,a.u),q.y-foot.y,dot(q-foot,a.w)),.052,iron,false);
        }
        V head=p(.393*j,peak+.031,-.612);
        pipe(head,head+a.u*(j*.175),.449,iron);
        bolt(head+a.u*(j*.188),.078,.55);
        // Two splayed sets of stays, always under tension.
        for(double k:{.018,.109})pipe(head+Y*(.126+k),end+a.u*(.12*j)+Y*k,.026,iron,false);
        pipe(head-Y*.048,reel+a.u*(j*.47),.022,iron,false);
    }
    // Tapered triangular lattice, assembled from units of diminishing size.
    V root=p(0.,eye,.763);
    V up=norm(cross(a.u,end-root));
    if(up.y<0)up=-up;
    constexpr int bays=9;
    auto braceNode=[&](int i,int j){
        double u=i/double(bays);
        double spread=mix(.487,.179,u),height=mix(.834,.312,u);
        return mix(root,end,u)+a.u*(spread*j)+up*((j==0?.681:-.319)*height);
    };
    for(int i=0;i<bays;i++){
        V P=braceNode(i,0),Q=braceNode(i+1,0);
        brace(P,Q,.079,.093,paint,a.u);
        for(int j:{-1,1}){
            V A=braceNode(i,j),B=braceNode(i+1,j);
            brace(A,B,.082,.094,paint,a.u);
            brace(i%2?P:A,i%2?B:Q,.045,.057,i%2?wear:paint,a.u);
            if(!(i%2))brace(P,A,.049,.051,wear,a.u);
            if(i%2)brace(A,braceNode(i,-j),.039,.047,iron,up);
            if(!shadow&&scale>6.7){
                c.nib(A+up*.05,B+up*.05,.79,.58,edge,.28);
                bolt(A+a.u*(j*.043),.042,.37);
            }
        }
    }
    pipe(end-a.u*.341,end+a.u*.341,.429,iron);
    for(int j:{-1,1}){
        pipe(end+a.u*(.281*j),end+a.u*(.333*j),.463,paint,false);
        bolt(end+a.u*(.349*j),.082,.633);
    }
    V hang=end+Y*(n?-2.13:-2.51)+
         a.w*(.072*sin(time*.832+.241))+a.u*(.055*sin(time*.923+.663));
    for(int j:{-1,1})pipe(end+a.u*(.121*j),hang+a.u*(.047*j),.018,ink,false);
    box({hang,a.u,Y,a.w},{0,0,0},{.273,.323,.173},paint,.82,.61);
    if(!shadow){
        c.line(hang-Y*.162,hang-Y*.253,.046,iron);
        Basis curve{hang-Y*.337,a.u,Y,a.w};
        s.arc(curve,0,0,0,.097,.112,.568,4.91,.038,iron,10);
        c.line(hang-a.u*.118+Y*.054,hang+a.u*.118-Y*.014,.041,ink);
        c.line(hang-a.u*.118-Y*.019,hang+a.u*.118-Y*.087,.041,ink);
    }
}
} // namespace wire::twins
