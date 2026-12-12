#pragma once
#include "api.hpp"
#include "giants/pose.hpp"
#include "crowns/crowns.hpp"
#include "shore/landing.hpp"
#include "muster/parade.hpp"

// Movement of the rostrum. These cuts are always on absolute film frames.
// Once the two elephants stop, give them the picture. No tracking of a
// twitch or a blink. Follow movement of the centre of mass on the road.
namespace rostrum {
using namespace ford;
inline P nearEye(double t,int side){
   // Ride the slower change of the giant head. Breathing and the small
   // vibrations beneath the eyelid are allowed to move inside the frame.
   double hit=side==RED?86.2:90.;
   double begin=side==RED?85.:88.625;
   P anchor=giants::pose(hit+.113,side).eye,smooth{};
   for(int i=-3;i<=3;i++)
       smooth+=giants::pose(t-.046+.159*i,side).eye*((4.-abs(i))/16.);
   return mix(anchor,smooth,.901*step(begin-.47,begin+1.83,t))+P{1.464*side,.147};
}
inline double glide(double a,double b,double t){return sm((t-a)/(b-a));}
inline double follow(int side,double t){return side*giants::bodyAdvance(t,side);}
inline P mass(const giants::Pose& g){return {follow(g.side,g.s),bed(follow(g.side,g.s))-298.*g.scale};}
inline void lens(View& v){
    double t=v.t;
    if(v.shot==Shot::madder||v.shot==Shot::indigo||v.shot==Shot::trumpet){muster::lens(v);return;}
    auto R=giants::pose(t,RED,v.calf),B=giants::pose(t,BLUE,v.calf);
    auto b=crowns::marks(B);
    auto A=[&](double a,double b){return glide(a,b,t);};
    auto F=[&](int n,P o,double width,double pitch=.22,double k=12300.){v.take=n;v.lens(o,width,pitch,k);};
    switch(v.shot){
    case Shot::tremor:{
        double look=A(-2.7,5.12),jump=A(5.17,7.43);
        F(-1,{mix(2.1,.74,look)+8.4*jump,mix(4.7,3.13,look)+75.-12.6*jump},47.-15.2*look+50.3*jump,.465);
        break;}
    case Shot::crowns:
        if(t<29.625){
            double u=A(25.18,29.48);
            P seat=mass(R)+P{-112,-110.};
            F(0,seat+mix(P{13,-97},P{75,-39},u),mix(127.,337.,u),.113+.042*u);
        }else{
            double u=A(29.93,35.42);
            P seat=mass(B)+P{108,-107.};
            F(1,seat+mix(P{-8.,-58.},P{-105,118},u),mix(108.,1090.,u),.131+.073*u);
        }
        break;
    case Shot::ford:{
        if(t<41.0){
            double u=A(34.19,41.95);
            F(0,{267*(1-u)+69,mix(-1540.,-550.,u)},mix(15400.,8410.,u),mix(.486,.357,u),mix(16950.,12990.,u));
        }else if(t<42.833333){
            double u=A(41.49,42.36);
            F(1,R.seat+P{mix(15.,30.,u),-80.5},197.-6.*u,.117);
        }else if(t<44.833333){
            double u=A(43.29,44.16);
            F(2,B.seat+P{mix(-12.,-31.,u),-67.},166.-12.*u,.116);
        }else{
            double u=A(44.18,47.22);
            F(3,{98.,mix(-392.,-245.,u)},mix(7210.,5830.,u),.203,13700.);
        }
        break;}
    case Shot::charge:
        if(t<49.25){
            double u=A(45.64,48.24);
            F(0,mass(R)+P{mix(14.,68.,u),mix(137.,261.,u)},mix(333.,287.,u),.37);
        }else if(t<51.125){
            double u=A(49.28,51.52);
            F(1,mass(B)+P{-57,mix(258.,195.,u)},mix(327.,420.,u),.319);
        }else if(t<53.75){
            double u=A(50.87,53.97);
            F(2,mass(R)+mix(P{-108,133},P{112,35},u),mix(311.,382.,u),.145);
        }else if(t<56.25){
            double u=A(53.34,56.65);
            F(3,mass(B)+mix(P{-67,-53},P{-134,59},u),mix(342.,249.,u),.102);
        }else{
            auto a=mass(R),b0=mass(B);
            double u=A(56.23,58.);
            F(4,{(a.x+b0.x)*.5,mix(-345.,-247.,u)},b0.x-a.x+mix(1300.,1030.,u),mix(.202,.096,u));
        }break;
    case Shot::check:{
        double u=A(58.,61.62);
        double west=follow(RED,t),east=follow(BLUE,t);
        F(-1,{(west+east)*.5,mix(-247.,-171.,u)},east-west+1030.-105.*u,.096+.014*u);
        break;}
    case Shot::orders:
        if(t<72.5){
            double u=A(69.54,71.42);
            F(0,mix(P{-389,-443},P{-287,-311},u),mix(228.,209.,u),.101+.036*u);
        }else{
            double u=A(72.69,75.44);
            F(1,mix(P{320,-299},P{282,-269},u),mix(202.,165.,u),.103);
        }break;
    case Shot::distance:
        if(t<77.75){
           double u=A(74.33,78.12);
           auto g=giants::pose(76.57,RED);
           F(0,mix(g.notch+P{-7,-1},(g.notch+g.eye)*.5,u),mix(149.,189.,u),.081);
        }else if(t<80.5){
           double u=A(77.41,80.95);
           auto g=giants::pose(79.31,BLUE);
           F(1,mix((g.crescent+g.eye)*.5,g.crescent+P{-11,6},u),mix(143.,122.,u),.082);
        }else{
           double u=A(80.11,85.03);
           F(2,{mix(14.,2.,u),mix(-132.,-134.,u)},mix(490.,217.,u),.142);
        }break;
    case Shot::question:
        if(t<88.625){F(0,nearEye(t,RED),mix(73.,27.5,A(84.21,87.92)),.084);}
        else if(t<92.375){F(1,nearEye(t,BLUE),mix(64.,24.8,A(88.12,91.79)),.084);}
        else {double u=A(92.32,93.93);F(2,{mix(367.,332.,u),-16},207.-14.*u,.289);}
        break;
    case Shot::old:{
        double knot=A(94.37,97.85),tie=A(97.56,101.5),sink=A(101.87,104.97);
        // Leave a little air under the falling bead. Catch the first
        // bright ring and its reflection before surrendering the knot.
        double breath=A(101.19,102.16)*(1.-A(102.16,103.68));
        F(-1,{1.+4.*tie-3.*sink,-126.-30.*tie+307.*sink+65.*breath},
            388.-194.*knot+196.*tie+178.*sink+31.*breath+1470.*sink*(1.-sink)*(.845-.14*sink),.286+.184*sink);
        break;}
    case Shot::below:{
        double rise=A(105.28,111.02),look=A(111.27,117.7);
        F(-1,{.96+17.*look,-55.84-34.*rise-15.*look},272.64+482.*rise+265.*look,.47-.403*rise-.022*look);
        break;}
    case Shot::little:
        if(t<124.125){
           double u=A(116.71,120.25),flow=A(120.81,123.62);
           F(0,{-55.*u+111.*flow,-69.-9.*u-24.*flow},671.-127.*u+132.*flow,.076);
        }else{
           double u=A(124.37,127.37),wave=A(126.87,130.94);
           F(1,{69.-153.*u+42.*wave,-75.-20.*u-19.*wave},529.+240.*u+139.*wave,.063+.008*u);
        }break;
    case Shot::summer:
        if(t<135.5){
            double u=A(130.06,135.21);
            F(0,{mix(37.,-39.,u),-72.-98.*u},642.+566.*u,.082-.017*u);
        }else{
            // The small yellow floret has caught, hooked by its stem.
            // Match the earring across the cut, ride the upstroke, then
            // follow it into the gulf that opens between the two trunks.
            double rise=A(135.384,136.36),carry=A(136.16,138.48);
            double sink=A(136.91,138.62),sweep=A(138.785,141.02);
            double span=216.+69.*carry+76.*sink+212.*sweep;
            F(1,{-18.-10.*rise+33.*carry-5.*sweep,-106.-9.*rise+58.*sink+87.*sweep},
                span,.079+.036*carry+.235*sweep);
        }break;
    case Shot::signal:
        if(t<142.){
            double u=A(140.78,142.61);
            F(0,{-467.+58.*u,-483.+39.*u},120.+177.*u,.118);
        }else if(t<143.375){muster::shieldLens(v);}
        else if(t<145.5){F(1,{0,-353.},1197.,.063);}
        else{
            double u=A(145.4,147.47);
            F(2,{-169.-38.*u,-36.+23.*u},252.-71.*u,.273);
        }break;
    case Shot::first:
        if(t<150.79){
            double u=A(149.07,151.27);
            F(0,mix(P{-206,-37},P{-133,-244},u),mix(311.,562.,u),.127);
        }else if(t<153.75){
            double u=A(151.41,153.89);
            F(1,{5.+28.*u,-281.-27.*u},1463.-76.*u,.143-.009*u);
        }else if(t<156.75){
            double u=A(154.09,155.66);
            F(2,mix(P{434,-443},b.shoe+P{4.,-11.},u),mix(137.,125.,u),.079);
        }else{
            double u=A(156.03,160.27);
            F(3,{249.-69.*u,-117.+67.*u},486.-152.*u,.171);
        }break;
    case Shot::second:
        if(t<162.125){
            double u=A(160.04,162.68);
            F(0,{186.-76.*u,-40.-219.*u},330.+358.*u,.127);
        }else if(t<165.125){
            double u=A(162.52,164.8);
            F(1,{-75.-90.*u,-286.-19.*u},1423.+156.*u,.084);
        }else{
            double fall=A(165.29,169.77);
            // Ease the lens out in stops as the feather approaches the
            // river, leaving the little landing and the next toss in view.
            double widen=A(168.911,171.20);
            double span=(319.-122.*fall)*exp(1.731*widen);
            auto centre=[&](double t){
                P mark=crowns::feather(t).at(.46);
                double u=glide(169.112,171.16,t);
                P q=mix(mark+P{21.,17.},P{-53,-97},u)-P{0,42.*sin(pi*u)};
                double floor=mark.y-.224*span;
                q.y=.5*(q.y+floor+sqrt(sq(q.y-floor)+43.31));
                return q;
            };
            P seat=centre(t),gentle{};
            for(int j=-4;j<=4;j++)gentle+=centre(t+j*.059)*((5.-abs(j))/25.);
            seat=mix(seat,gentle,.85*A(168.98,169.47));
            F(2,seat,span,.098+.188*fall);
        }break;
    case Shot::dignity:
        if(t<183.5){
            double u=A(179.34,182.68);
            P face=crowns::marks(giants::pose(182.43,RED)).nose;
            F(0,face+P{-.84,2.04+1.13*A(182.58,183.16)},mix(43.,32.5,u),.068);
        }else if(t<185.75){
            P face=crowns::marks(giants::pose(184.81,BLUE)).nose;
            F(1,face+P{4.8,-1.9},mix(57.,51.,A(183.43,185.99)),.078);
        }else if(t<188.5){
            P face=crowns::marks(giants::pose(187.08,RED)).nose;
            double u=A(187.39,188.83);
            F(2,face+P{4.4+33.*u,1.2-8.*u},67.+47.*u,.078);
        }else{
            P face=crowns::marks(giants::pose(189.03,BLUE)).cheek;
            F(3,face+P{-11.+8.4*A(188.41,189.57),-2.1},55.,.078);
        }break;
    case Shot::evening:
        if(t<193.67){
            // The little return salute of the bugler's bare foot.
            // Back out in stops, on the laughter rather than the kick.
            double u=A(190.06,194.04);
            double span=335.*exp(2.221*u);
            double q=(span-335.)/2751.;
            F(0,{-2029.-126.*q,-202.-221.*q},span,.424);
        }else{
            double u=A(193.11,199.94);
            F(1,{mix(-291.,0.,u),mix(-813.,-49.,u)},mix(8510.,1656.,u),mix(.371,.107,u),mix(14900.,12900.,u));
        }break;
    case Shot::regalia:{
        auto a=crowns::feather(t);
        double look=A(201.77,204.99),sail=A(205.64,209.97);
        F(-1,a.perch+P{mix(10.,.7,look)+15.*sail,-1.7+1.37*sail},87.-54.*look+53.*sail,.427);
        break;}
    default: break;
    }
}
inline View at(Shot s,int i){View v;v.set(s,i);lens(v);return v;}
inline View clock(int frame){int i=0;while(i<20&&24*seconds[i+1]<=frame)++i;return at(Shot(i),frame-24*seconds[i]);}
} // namespace rostrum
