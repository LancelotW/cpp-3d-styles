#pragma once
// Gazette portrait. Move the cuts of the three printing plates over the
// turned sections of the head. A single paper shape opens from the eye
// socket down to the chin, changing its contour when he turns in profile.
namespace gazette::watch {
using namespace wire::twins;
struct Portrait {
    const Cut& cut;
    Canvas& p;
    const Officer& o;
    Visage head;
    double call;
    const C carbon=0x131821,blackout=0x283348,blue=0x354b69,tone=0x797780,stock=0xfff6e5;
    explicit Portrait(const Cut& d,double voice=0):cut(d),p(d.c),o(d.o),head(d),call(voice){}
    struct Land {double y,left,right,tint,jaw;};
    static constexpr Land plates[]={
        {-.107,-1.22,.44,.85,2.01},
        {-.102,-1.24,.69,.87,1.83},
        {-.093,-1.11,.72,1.09,1.73},
        {-.078,-1.05,.623,.78,1.55},
        {-.067,-1.17,.575,.615,1.47},
        {-.047,-1.209,.56,.8,1.405},
        {-.035,-1.304,.79,.98,1.32},
        {-.022,-1.34,.946,1.12,1.302},
        {-.014,-1.281,.955,1.197,1.221},
        {-.008,-1.201,.769,.95,1.11},
        { .003,-1.19,.573,.68,1.12},
        { .010,-1.17,.56,.745,1.13},
        { .021,-1.14,.613,.88,1.116},
        { .026,-1.1,.447,.828,1.111},
        { .036,-1.045,.251,.417,1.12},
        { .056,-.89,.18,.291,1.14},
        { .12,-1.018,.321,.404,1.085}};
    static Land edge(double y){
        int k=1;while(k<int(std::size(plates))-1&&plates[k].y<y)++k;
        auto a=plates[k-1],b=plates[k];
        double v=sat((y-a.y)/(b.y-a.y));
        return {y,mix(a.left,b.left,v),mix(a.right,b.right,v),
               mix(a.tint,b.tint,v),mix(a.jaw,b.jaw,v)};
    }
    void planes(){
        // Shared vertices leave no hairlines between adjacent inked planes.
        static constexpr int cells[]={9,6,8,14,8,4,6,9};
        auto row=[&](double y,V* pts){
            auto t=edge(y);
            double ends[]={-pi,-1.373,t.left,-.197,.067,t.right,t.tint,t.jaw,pi};
            for(int k=0;k<8;++k)for(int j=0;j<cells[k];++j){
                double v=j/double(cells[k]);
                *pts++=head.around(mix(ends[k],ends[k+1],v),y);
            }
            *pts=head.around(-pi,y);
        };
        V a[65],b[65];
        int n=std::size(Visage::skull);
        row(Visage::skull[0].y,a);
        for(int j=1;j<n;j++){
            double y=Visage::skull[j].y;
            row(y,b);
            // The peak of the cap throws one wide unbroken shadow.
            C field=y>.041?blackout:y>.032?blue:y>.026?tone:stock;
            C side=y>.023?blue:tone;
            C pal[]={carbon,blue,field,field,field,side,blue,carbon};
            int j0=0;
            for(int k=0;k<8;k++)for(int i=0;i<cells[k];i++){
                int h=j0++;
                p.quad(a[h],a[h+1],b[h+1],b[h],pal[k]);a[h]=b[h];
            }
            a[j0]=b[j0];
        }
        auto& b0=head.b;
        cut.s.plate(b0.p(0,-.1066,.054),b0.u*.022,b0.w*.022,blue,17);
        cut.s.plate(b0.p(0,.12,.0),b0.u*.019,b0.w*.031,carbon,17);
    }
    struct Point{double x,y,w;};
    void mark(std::initializer_list<Point> pen,C c,int sign=1,double lift=.0016,double gain=1.){
        auto i=pen.begin();Point a=*i;
        auto pt=[&](double x,double y){return head.surface(x*sign*.001,y*.001,lift);};
        for(++i;i!=pen.end();++i){
            Point b=*i;
            int count=std::clamp(int(1.+std::hypot(a.x-b.x,a.y-b.y)*.31),1,13);
            V u=pt(a.x,a.y);double w=a.w;
            for(int j=1;j<=count;++j){
                double t=j/double(count);
                auto v=pt(mix(a.x,b.x,t),mix(a.y,b.y,t));double d=mix(a.w,b.w,t);
                p.taper(u,v,.001*w*gain,.001*d*gain,c,.56+lift*133.);
                u=v;w=d;
            }
            a=b;
        }
    }
    void ear(int j){
        auto& b=head.b;
        V centre=b.p(.0808*j,-.011,-.002);
        V side=norm(b.u*j+b.w*.145),along=norm(b.w-b.u*(.17*j));
        auto at=[&](double a,double v,double depth){
            double y=.026*std::cos(a)*v;
            return centre+along*(.0142*v*std::sin(a)-.171*y)+b.v*y+side*depth;
        };
        for(int i=0;i<19;i++){
            double a=tau*i/19.,b=tau*(i+1.)/19.;
            auto q=at(a,1.,.0031),r=at(b,1.,.0031);
            V x=at(a,.78,.0105),y=at(b,.78,.0105);
            p.quad(q,r,y,x,blue);p.tri(x,y,centre+side*.0095,tone);
            if(i==3||i==4||i==5)p.taper(x,y,.0039,.0024,stock,.44);
            p.line(q,r,.0023,carbon,.36);
            if(i<7||i>=13)p.taper(at(a,.544,.0114),at(b,.544,.0114),.0024,.0019,carbon,.53);
        }
        p.taper(at(5.12,.546,.012),at(2.02,.437,.012),.0028,.001,carbon,.58);
        p.taper(at(1.39,.85,.012),at(1.16,.55,.012),.0021,.0039,carbon,.58);
    }
    void eyelid(int j){
        double lid=1.-o.blink;
        double stretch=o.captain?.0:1.7;
        double high=3.3*lid,move=2.5*(1.-o.anger)+stretch;
        mark({{12,24+move,1.6},{24,31+move,6.6},{43,34+move,5.2},{59,28+move,.89}},carbon,j,.0025);
        mark({{16,15,1.4},{25,15+high,2.9},{39,16+high,3.7},{54,18,.96}},carbon,j,.0026);
        mark({{21,13,1.1},{34,12.7-lid,1.5},{49,14.7,.65}},blue,j,.0022);
        double glance=mix(5.,-1.3,smooth(121.76,122.84,o.t));
        V iris=head.surface((32+j*glance)*j*.001,.0145+.00036*o.breath,.00212);
        if(lid>.11)p.dot(iris,.0041*lid,carbon,.859);
        if(cut.at>350.){
            mark({{50,12,.46},{58,9.6,1.26},{63,8,.24}},carbon,j,.0024);
            mark({{16,8,.42},{32,5,.83},{46,6,.49}},blue,j,.0021);
            mark({{57,18,1.51},{63,17,.22}},carbon,j,.0021);
        }
    }
    void features(){
        double w=smooth(120.26,123.76,o.t);
        double line=mix(-53.,-51.,w),tension=o.reach*2.7+o.radio*1.4;
        mark({{10,23,.48},{9,12,2.7},{12,-5,2.1},{14,-16,1.2}},blue,1,.0019);
        mark({{5,3,.8},{6,-7,1.3},{5,-16,2.9},{-2,-22,3.6},{-8,-22,.71}},carbon,1,.0023);
        mark({{18,-15,.37},{17,-22,2.4},{10,-23,3.07},{7,-25,.72}},carbon);
        mark({{-9,-20,.44},{-13,-22,2.8},{-19,-20,.73}},carbon);
        mark({{7,-29,.32},{6,-36,1.5},{4,-39,.3}},blue);
        mark({{-34,line-.2+2.1*w,.62},{-28,line+.6+w,2.72},{-19,line+1.07,2.6},
              {-5,line+1.58,3.8+tension},{6,line+1.08,3.42+tension},{23,line+.16,2.7},
              {30,line+2.2*w,1.8},{33,line-.6+w,.29}},carbon,1,.0026);
        if(call>.001){
            mark({{-28,line-.32,.78},{-20,line-.83,6.6},{-9,line-1.8,13.7},{3,line-2.,14.4},
                  {14,line-1.7,11.58},{23,line-.75,4.21},{29,line,.31}},carbon,1,.0029,call);
        }
        mark({{-14,line-7.,.5},{-7,line-7.1,1.3},{11,line-6.5,2.02},{20,line-6.6,.31}},blue);
        mark({{18,-25,.24},{26,-32,1.38},{36,-48,1.05},{40,-59,.34}},carbon,1,.0017);
        mark({{-20,-30,.39},{-28,-36,.96},{-36,-51,.11}},blue);
        if(!o.captain){
            for(int j:{-1,1})
                mark({{2,line+5.,4.9},{11,line+5.6,7.45},{24,line+3.46,6.3},{38,line-4.,1.43}},carbon,j,.0031);
        }
        if(cut.at>270.){
            mark({{-17,-73,.19},{-4,-73,1.41},{10,-72,1.9},{24,-70,.15}},blue);
            for(int i=0;i<7;i++){
                double y=i*3.1;
                mark({{51-3.4*i,-55.-y,.25},{43-3.4*i,-63.-y,.95}},carbon);
            }
        }
    }
    void print(){
        planes();
        if(cut.at>32.)for(int j:{-1,1})ear(j);
        if(cut.at>59.){
            eyelid(-1);eyelid(1);features();
        }
    }
};
}
