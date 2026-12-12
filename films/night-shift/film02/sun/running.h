#pragma once
#include "polisher_body.h"
#include "choreography.h"
// The tessera running gear with the new path and individual bristle loads.

namespace officina {
struct Odometer {
    static constexpr int rate=48, span=rate*90;
    std::array<float,span+1> accumulated{};
    std::array<float,span+1> caster[2]{},jockey[2]{};
    Odometer(){
        // Integrate the steering and the fork trail on each side of an
        // ellipsis separately. A cut cannot drive the machine sideways.
        auto at=[](double t){
            if(t<75.)return automatic64::pose(t);
            return lamplight::motion(t).p;
        };
        auto a=at(0);
        double heading[]={a.yaw,a.yaw};
        for(int i=1;i<=span;i++){
            double t=i/double(rate);auto b=at(t);
            bool cut=i==82*rate||i==85*rate||i==85*rate+80||i==85*rate+160;
            if(cut){a=b;heading[0]=heading[1]=b.yaw;}
            double yaw=.5*(a.yaw+b.yaw);
            accumulated[i]=accumulated[i-1]+(b.x-a.x)*sin(yaw)-(b.z-a.z)*cos(yaw);
            for(int k=0;k<2;k++){
                double arm=k?.165:-.165;
                double ds=sin(b.yaw)-sin(a.yaw),dc=cos(b.yaw)-cos(a.yaw);
                double dx=b.x-a.x-.254*ds+arm*dc;
                double dz=b.z-a.z+.254*dc+arm*ds;
                double travel=0;
                for(int m=0;m<4;m++){
                    heading[k]+=(dx*cos(heading[k])+dz*sin(heading[k]))/(4*.037);
                    travel+=(dx*sin(heading[k])-dz*cos(heading[k]))*.25;
                }
                caster[k][i]=heading[k];jockey[k][i]=jockey[k][i-1]+travel/.058;
            }
            a=b;
        }
    }
    float sample(float t,const std::array<float,span+1>& a)const{
        int i=max(0,min(span-1,(int)(rate*t)));float k=std::clamp(t*rate-i,0.f,1.f);
        return a[i]*(1-k)+a[i+1]*k;
    }
    float operator()(float t)const{return sample(t,accumulated);}
};
inline void wheels(const Jig& j,const Pose& pose,float t){
    static const Odometer distance;
    int N=j.lod(16,24,40);
    for(int side:{-1,1}){
        float angle=(distance(t)-side*.253f*(pose.yaw-1.57079632679))/.077f;
        V c={side*.253f,.077f,-.037f},n=R*side;
        j.spin(c,n,{
            {-.045f,.046f,soot},{-.042f,.064f,black},{-.036f,.074f,black},
            {-.028f,.077f,graphite},{.017f,.077f,black},{.026f,.074f,graphite},
            {.030f,.066f,black},{.031f,.059f,black},{.031f,.0521f,black},
            {.03f,.050f,graphite},{.028f,.048f,iron},{.0275f,.0465f,iron},
            {.031f,.045f,chrome},{.032f,.043f,nickel},
            {.031f,.041f,zinc},{.030f,.036f,bone},{.031f,.028f,bone},
            {.033f,.025f,nickel},{.036f,.023f,chrome},{.037f,.016f,nickel},
            {.038f,.012f,iron},{.039f,.0f,iron}},N);
        if(j.quality) {
            for(int i=0;i<32;++i) {
                float q=angle+i*tau/32.f;
                V r=wave(U,F,q),u=wave(F,-U,q);
                // Fine worn chevrons on the running face, disappearing
                // inside the flattened patch at wheel contact.
                for(int h:{-1,1}) {
                    V a=c+r*.077f-R*.006f,b=a+n*(.023f*h)+u*.005f-r*.0012f;
                    a.y=max(a.y,.00075f);b.y=max(b.y,.00075f);
                    j.bar(a,b,.0026f,.0010f,r,soot);
                }
            }
            for(int i=0;i<5;i++) {
                V q=wave(U,F,angle+i*tau/5.f);
                j.screw(c+n*.031f+q*.033f,n,.0032f,angle+.83f*i,zinc,false);
            }
            j.trace(c+n*.031f,n,.056f,.0009f,graphite,N,4);
        }
        j.rod(c+n*.034f,c+n*.042f,.0109f,satin,6);
        j.rod(c+n*.04f,c+n*.044f,.0068f,bronze,9);
        j.s.shadow(j.at(c),.113f,.128f,.86f);
    }
    // Exposed cast-aluminium forks with square-edged, solid rubber tyres.
    // The rear contact stays legible beneath the skirt even from standing
    // height, where the driving wheels are largely masked by the chassis.
    for(int k=0;k<2;k++){
        float yaw=distance.sample(t,distance.caster[k])-pose.yaw;
        float odometer=distance.sample(t,distance.jockey[k]);
        Jig fork(j,{k?.165f:-.165f,0,-.254f},turn(R,yaw),U,turn(F,yaw));
        V o={0,.058f,-.037f};
        fork.rod({0,.066f,0},{0,.11f,0},.023f,iron,12);
        fork.rod({0,.070f,0},{0,.075f,0},.029f,zinc,12);
        constexpr Mat rubber(0x343431,.53f,.073f,0,LEATHER);
        int sides=j.lod(16,20,24);
        fork.spin(o,R,{{-.032f,.0f,zinc},{-.032f,.032f,satin},
            {-.031f,.037f,iron},{-.032f,.044f,graphite},{-.031f,.051f,black},
            {-.026f,.056f,rubber},{-.019f,.058f,rubber},
            {-.003f,.058f,rubber},{0,.056f,black},{.003f,.058f,black},
            {.019f,.058f,rubber},{.026f,.056f,rubber},{.031f,.051f,rubber},
            {.032f,.044f,black},{.031f,.037f,iron},{.032f,.032f,zinc},{.032f,.0f,satin}},sides);
        for(int h:{-1,1}) {
            fork.bar(o+R*(h*.034f)-U*.012f,o+R*(h*.034f)+U*.040f+F*.037f,.027f,.005f,R,zinc);
            fork.screw(o+R*(h*.037f),R*h,.009f,1.2f,nickel,true);
            if(j.quality){
                for(int i=0;i<6;i++){
                    V r=wave(U,F,odometer+i*tau/6);
                    fork.orient(o+r*.026f+R*(h*.0321f),R*.0005f,r*.003f,cross(r,R)*.0024f,iron);
                }
            }
        }
        j.s.shadow(fork.at(o),.104f,.113f,.92f);
        j.s.shadow(fork.at(o),.059f,.049f,.98f);
    }
}
// The flexible assembly below is built in rotating coordinates. The tufts
// are folded over into the floor with a tangential drag at their loose ends.
constexpr int fibre[] = {
    0xE4D8BB,0xA98F6B,0xDDC6A0,0xD2AB72,0xCCC3A7,0x937654,
    0xB9AC92,0xEFE1C7,0xD7BD8F,0xA68154,0x9D8D72,0xE0D3B5
};
inline void mop(const Jig& j,int side,const Pose& pose){
    V c={side*.154f,0,.198f};
    int n=j.lod(24,40,64);
    float a=std::remainder((float)(side*pose.spin),tau),pressure=pose.brush;
    // Bell housing fixed to the frame. A spun wheel and coir run underneath.
    j.spin(c,U,{
        {.060f,.120f,soot},{.062f,.145f,iron},{.064f,.150f,graphite},
        {.066f,.151f,zinc},{.069f,.153f,nickel},{.071f,.153f,chrome},
        {.074f,.1523f,zinc},{.075f,.151f,iron},
        {.078f,.1525f,soot},{.080f,.153f,black},{.0835f,.1535f,black},
        {.085f,.1545f,satin},{.087f,.156f,chrome},{.091f,.156f,chrome},
        {.094f,.155f,nickel},{.097f,.152f,zinc},{.102f,.149f,bone},
        {.109f,.141f,cream},{.115f,.127f,bone},
        {.118f,.109f,bone},{.119f,.072f,bone},{.126f,.064f,iron},
        {.127f,.00f,iron}},n);
    j.spin(c,U,{
        {.0014f,.055f,soot},{.002f,.147f,Mat(0x56462F,.84,0,0,BRUSH)},
        {.006f,.154f,Mat(0x6A5637,.91,0,0,BRUSH)},
        {.021f,.150f,Mat(0x8B7453,.79,0,0,BRUSH)},
        {.045f,.142f,Mat(0x745D40,.89,0,0,BRUSH)},
        {.058f,.140f,Mat(0x483A2A,.81,0,0,BRUSH)},
        {.061f,.142f,iron},{.062f,.142f,zinc}},n);
    // Fixed cap fasteners and the moving, discoloured phosphor-bronze band.
    for(int k=0;k<8;++k){
        float q=k*tau/8+.21f;
        V r=wave(R,F,q);
        if(r.z>.26f||r.x*side>.6f) {
            j.screw(c+r*.124f+U*.1154f,norm(U+r*.27f),.0041f,.42f*k,zinc,true);
        }
    }
    for(int k=0;k<12;k++){
        V r=wave(R,F,a+tau*k/12);
        j.orient(c+r*.1498f+U*.0637f,r*.0015f,cross(r,U)*.015f,U*.0014f,k%3==1?bronze:iron);
    }
    // Uneven spacing, pressure, knots, braid radii and wear are fixed to
    // each tuft. The roots narrow into the crimped collet. Stray jute
    // threads drag slightly behind the main turns without tunnelling.
    int groups=j.lod(46,55,62),strands=j.lod(1,2,3);
    const bool macro=j.s.shot=="overtime"&&j.s.eye.y<.81f;
    const V view=norm(j.s.eye-j.at(c+U*.035f));
    for(int i=0;i<groups;i++){
        unsigned seed=256*(side+3)+1279u*i;
        float q=a+tau*(i+.23f*rand64(seed+1))/groups;
        V r=wave(R,F,q),g=wave(-F,R,q)*side;
        bool exposed=dot(view,j.dir(r))>-.13f;
        int rows=j.lod(4,7,macro?(exposed?10:6):10);
        const float tangential=(.014f+.023f*rand64(seed+2))*(.67f+.33f*pressure);
        const float flare=.012f+.012f*rand64(seed+3);
        float twist=6.75f+2.25f*rand64(seed+4);
        float knot=rand64(seed+5)*tau;
        float blend=.8f+.28f*rand64(seed+6);
        auto core=[&](float u){
            float bow=u*u;
            float h=.00174f+.0623f*powf(1-u,1.26f);
            return c+r*(.1435f+flare*bow+.004f*std::sin(pi*u))+g*(tangential*(.28f*u+.72f*bow))+U*h;
        };
        for(int h=0;h<strands;h++) {
            float offset=knot+(tau/strands)*h;
            V row[12];
            for(int l=0;l<=rows;l++){
                float u=l/(float)rows;
                float v=offset+twist*u;
                V p=core(u)+(r*cos(v)+g*sin(v))*(strands==1?.0022f:.0047f)*blend;
                p.y=max(.0011f,p.y+cos(v)*.0011f);
                row[l]=p;
            }
            unsigned k=unsigned(rand64(seed+10+h)*12);
            Mat col(fibre[k],.77f,.0f,.0f,BRUSH);
            float thick=j.quality==0?.0093f:(j.quality==1?.0059f:.0047f);
            j.cable(row,rows+1,thick*blend,col,j.lod(4,5,(macro&&!exposed)?5:6),.84f);
            // Each plied cord has a smaller, reverse-laid set of fibres.
            // They remain embedded in the main ply on the far side of the
            // spindle. Their relief is visible only on the exposed arc.
            if(macro&&exposed) {
                for(int f=0;f<4;f++) {
                    V sub[13];
                    float scatter=rand64(seed+710*f+147*h),start=1.53f*f+offset*.17f;
                    for(int l=0;l<=rows;l++){
                        float u=l/(float)rows,v=start-(8.f+2.6f*scatter)*u;
                        float amp=thick*blend*(.971f-.108f*u+.054f*sin(15.f*u+offset));
                        sub[l]=row[l]+(r*cos(v)+g*sin(v))*amp;
                        sub[l].y=max(.0012f,sub[l].y-.00044f*sin(v));
                    }
                    j.cable(sub,rows+1,.00094f*blend,
                            tint(col,.74f+.48f*scatter),3,.63f);
                }
                if(rand64(seed+9001+h)<.57f){
                    int root=1+int(rand64(seed+830+h)*3);
                    V w=norm(r*.91f+g*(.87f*rand64(seed+862+h)-.35f));
                    V d=row[root+3]+w*.006f;
                    j.wire({row[root],row[root+2]+w*.0062f,d,d+g*.0029f-U*.007f},
                        .00037f,tint(col,1.07f),3,.27f);
                }
            }
        }
        if(j.quality){
            int frays=j.lod(0,2,macro&&!exposed?2:5);
            for(int h=0;h<frays;h++){
                float w=rand64(seed+37+h),v=rand64(seed+52+h),p=rand64(seed+77+h);
                float off=(v-.5f)*.019f;
                V b=core(.51f+.21f*w)+g*(off*.53f);
                V d=core(.82f)+r*(.0042f+.0084f*w)+g*off;
                V e=core(1)+r*(.004f+.0074f*w)+g*off;
                V f=e+g*(.003f+.017f*p)+r*(.013f*(v-.25f));
                e.y=-.0038f-.004f*v;f.y=.00017f+.00065f*w;
                int m=(macro&&exposed)?7:4;
                V bend[8];
                for(int a=0;a<=m;a++){
                    float u=a/(float)m,o=1-u;
                    bend[a]=b*(o*o*o)+d*(3*u*o*o)+e*(3*u*u*o)+f*(u*u*u)
                      +r*(.00172f*sin((6.7f+v*3.4f)*u)*u);
                }
                j.cable(bend,m+1,.00091f+.00049f*p,Mat(fibre[(i+7*h)%12],.81,0,0,BRUSH),3,.31f);
            }
        }
    }
    j.s.shadow(j.at(c),.231f,.232f,.88f);
    j.s.shadow(j.at(c),.176f,.180f,.85f);
}
// The whisker runs in a telescopic pair of brass and hard-chrome guides.
// The mouth is the 34 cm datum that meets each leaf on the floor.
inline void pickup(const Jig& j,const lamplight::Gesture& motion){
    const Pose& pose=motion.p;
    const float slide=.180f*pose.reach;
    const bool macro=j.quality>=1;
    constexpr float f=.346f;
    j.box({0,.059f,.248f},{.135f,.077f,.102f},soot);
    j.box({0,.034f,.317f},{.101f,.049f,.058f},iron);
    j.box({0,.022f,.346f},{.094f,.025f,.003f},soot);
    j.box({0,.039f,.345f},{.104f,.006f,.006f},satin);
    for(int h:{-1,1}){
        float x=.034f*h;
        // Each nested segment keeps a short purchase in the segment behind.
        V a={x,.079f,.223f},b={x,.079f,.324f};
        j.rod(a,b,.0108f,iron,12);
        j.rod(b-F*.013f,b+F*.003f,.0118f,bronze,macro?22:10);
        j.rod(b-F*.015f,b+F*(.008f+.50f*slide),.0080f,nickel,macro?24:12);
        j.rod(b+F*(.003f+.38f*slide),b+F*(.009f+.50f*slide),.0087f,brass,macro?22:10);
        j.rod(b+F*(.008f+.48f*slide),b+F*(.013f+slide),.0058f,chrome,macro?18:10);
        j.wire({{x,.079f,.336f+slide},{x,.0783f,.339f+slide},{x,.0763f,.3419f+slide},
            {x,.0724f,.3435f+slide},{x,.064f,.344f+slide},{x,.052f,.345f+slide}},.0058f,chrome,macro?14:8);
        if(macro){
            // A split bronze bush, two turned lands, a slotted brass
            // shoulder screw and the little end button on the cross-shaft.
            V collar=b+F*(.009f+.5f*slide);
            j.rod(collar-F*.00112f,collar+F*.0001f,.00885f,bronze,24);
            j.rod(collar-F*.00207f,collar-F*.0015f,.00892f,nickel,24);
            V rivet={x,.0665f,.349f+slide};
            j.rod(rivet-F*.002f,rivet+F*.0001f,.0052f,bronze,18);
            j.screw(rivet,F,.0041f,h*.71f,brass,true);
            V cap={h*.0446f,.055f,f+slide};
            j.rod(cap,cap+R*(h*.0012f),.00765f,bronze,18);
            j.rod(cap+R*(h*.0012f),cap+R*(h*.0026f),.00646f,brass,18);
            j.screw(cap+R*(h*.0026f),R*h,.00461f,h*.63f,zinc,true);
        }else j.screw({x,.068f,.3455f+slide},F,.0041f,h*.71f,zinc);
    }
    V b={0,.055f,f+slide};
    j.rod(b-R*.045f,b+R*.045f,.0076f,zinc,12);
    j.box(b-F*.003f-U*.006f,{.090f,.0087f,.014f},bronze);
    // The little fan bends at the floor as the telescopic carriage reaches.
    int bristles=j.lod(15,26,49);
    float force=motion.force;
    float tip=motion.where;
    for(int i=0;i<bristles;i++) {
        float q=i/(bristles-1.f)*2-1,w=rand64(13243+i),t=rand64(74212+i);
        V a=b+R*(q*.039f)-U*.006f;
        V c={q*.050f,.010f,f+slide+.011f+.006f*w};
        V d={q*.055f,.0012f+.0035f*t,f+slide+.018f+.008f*w-.005f*abs(q)};
        // A succession of filaments takes the pressure as the point
        // sweeps across the fan. The root in the ferrule never moves.
        float offset=q*.042f-tip;
        float k=force*expf(-offset*offset/.000116f);
        V drag=V(tip<0?-.0014:.0019,0,-.00246)*k;
        c+=drag*1.08f;d+=drag*.86f;
        V mid=a+V(.003f*q,-.024f,.001f+.003f*t)+drag;
        j.wire({a,mid,c,d},.00166f+.00053f*w,
            Mat(fibre[(9*i+3)%12],.80f,0,0,BRUSH),j.lod(3,4,7),.50f);
        if(macro){
            // Finer horsehair lies between the bronze wires. A few worn
            // filaments lag, flex and catch the window below the ferrule.
            float r=rand64(12433+i),e=rand64(3482+i),depth=.0031f+.0022f*r;
            V x=a-F*depth+R*.0009f,
              y=mid-F*depth+R*(.00139f+.00051f*r),
              z=c-F*(depth*.886f)+R*(e*.0033f-.0015f),
              end=d-F*(depth+.003f*e)+R*(.0052f*(r-.5f));
            end.y=max(.00062f,end.y-.0011f);
            j.wire({x,y,z,end},.00084f+.00019f*r,
                Mat(fibre[(i*17)%12],.84f,0,0,BRUSH),4,.56f);
            if(i%3==1)j.wire({a+R*.00063f,mid+R*.00124f,c+R*.0015f,
                d+V(e*.008f-.004f,.00033f,r*.0026f)},.00039f,Mat(0xDCB879,.83f,.04f,0,BRUSH),3,.39f);
        }
    }
    j.s.shadow(j.at(b),.088f,.062f,.45f);
}
} // namespace officina
