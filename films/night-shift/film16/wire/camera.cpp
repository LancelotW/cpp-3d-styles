#include "api.h"

namespace wire {
namespace {
// Signed monotone Hermite interpolation. No phase restart at reel boundaries.
template<size_t N,size_t D>
double curve(const double (&track)[N][D],double time,int col){
    if(time<=track[0][0])return track[0][col];
    if(time>=track[N-1][0])return track[N-1][col];
    int i=0;
    while(i+1<int(N)&&time>track[i+1][0])++i;
    auto dt=[&](int j){return track[j+1][0]-track[j][0];};
    auto slope=[&](int j){return (track[j+1][col]-track[j][col])/dt(j);};
    auto derivative=[&](int j){
        if(j==0)return slope(0);
        if(j==int(N)-1)return slope(j-1);
        double a=slope(j-1),b=slope(j);
        if(a*b<=0)return 0.;
        double l=dt(j-1),r=dt(j);
        return 3*(l+r)/((2*r+l)/a+(r+2*l)/b);
    };
    double w=dt(i),u=(time-track[i][0])/w,v=1.-u;
    return track[i][col]*v*v*(1+2*u)+track[i+1][col]*u*u*(1+2*v)+
        w*u*v*(v*derivative(i)-u*derivative(i+1));
}
constexpr double walk[][2]={
    {-3,-.385},{0,-.357},{2.4,-.310},{3.77,-.181},{4.6,0.},
    {6.3,.605},{12,3.25},{24,8.36},{36,13.56},{46.,18.17},{50,19.95},
    {51.9,20.44},{54.,20.60},{77.5,20.60},{79.6,21.092},{83,22.566},
    {88,24.96},{96,30.268},{102,34.25},{108,37.924},{110.4,39.035},
    {112.1,39.5},{122,39.5},{124.8,38.36},{130,35.303},{139,30.093},
    {152,22.40},{155,20.61}
};
// The eye travels on one side of the line. Its height advances the story.
// Zero yaw looks from the plaza toward the harbour. Positive elevation is
// above the artist. The two principal point coordinates place his mark in
// the composition without breaking the smooth path of the eye.
// t    distance  yaw   elevation  bank  focal  aimY    aimX   px    py    iris
constexpr double lens[][11]={
   {-3,     .428, -28,   11.9, -3.9, 1978,.066, .128,  1052,548,.0220},
   {0,      .491, -26,   11.1, -3.6, 1927,.067, .137, 1019, 543,.0160},
   {2.3,    .555, -21,   12.2, -1.5, 1975,.074, .097,  973, 552,.0150},
   {4.6,    .709, -15.4, 13.7,  1.6, 2075,.079, .016,  866, 548,.0120},
   {5.86,  1.067, -15.7, 15.4,  2.2, 2082,.121, .102,  861, 552,.0102},
   {7.83,  2.482, -21.5, 11.3,  1.5, 1960,.292, .112,  907, 567,.0058},
   {9.18,  4.023, -24.8,  5.3,  -.7, 1974,.576, .075,  916, 556,.0038},
   {12,    7.666, -22.1,  1.7, -3.3, 2057,.888, .042,  854, 535,.0031},
   {14,      9.1, -18.9,  4.8, -4.7, 2032,.897, .070,  873, 520,.0025},
   {18,     12.6, -11.8, 28.6, -8.3, 1760,.736, .186, 1032, 444,.0016},
   {22,     16.3,  -8.9, 56.8,-11.1, 1540,.641, .081, 1134, 406,.0005},
   {25,     20.9, -11.6, 74.5, -8.2, 1560,.436,-.048, 1027, 366,.0000},
   {28.3,   30.7, -17.8, 83.6, -3.5, 1665,.454,-.122,  824, 396,.0000},
   {31.6,  42.53, -22.5, 85.7,   .2, 1986,.432, .072,  728, 451,.0000},
   {35,    39.48, -25.3, 80.6,  2.3, 1789,.549, .260,  716, 470,.0000},
   {39.3, 27.084,   -31, 60.4,  4.8, 1561,.672, .123,  845, 494,.0000},
   {43.5, 16.094,   -39, 34.7,  3.4, 1574,.742, .085,  872, 508,.0010},
   {48.7, 10.997, -48.2, 13.3,  1.7, 1830,.845, .062,  783, 565,.0025},
   {52.1, 10.236, -46.2,  5.7,  1.2, 1853,.959, .075,  789, 600,.0028},
   {55.7,  9.391, -31.5, -3.5,  1.6, 1848,1.08, .100,  811, 652,.0031},
   {59.5,  8.509,  -1.2, -9.2,  2.6, 1926,1.04, .085,  835, 667,.0036},
   {63.5,  7.864,  18.1, -8.1,   .8, 2062,.858, .065,  883, 620,.0047},
   {68.1,  7.507,  27.4,-5.06,  -.7, 2191,.608, .042,  962, 574,.0065},
   {71.9,  7.586,  28.7,-4.95, -1.4, 2233,.646, .038,  989, 557,.0062},
   {75.4,  7.808,  28.4, -4.2,  -.8, 2064,.930, .028,  917, 575,.0047},
   {77,    8.310,  33.8,  2.1,  1.8, 1827,1.16, .033,  820, 589,.0043},
   {79,    9.764,  47.2, 13.6,  6.3, 1575,1.86, .051,  759, 614,.0042},
   {80.5,  8.600,  18.2, 17.4,  5.2, 1567,2.19, .011,  833, 583,.0041},
   {81.3,  7.972, -17.6, 18.7,  1.1, 1563,2.16,-.025, 1014, 572,.0042},
   {82.9, 11.633, -54.2, 10.4, -5.9, 1547,1.43,-.039, 1165, 590,.0040},
   {85.4, 14.029, -63.7,  3.2, -4.8, 1675,.926, .041,  904, 570,.0028},
   {88.5, 12.476, -67.5, -5.0, -2.2, 1862,.860, .076,  751, 550,.0023},
   {93.8,  9.546, -72.5, -7.5,   .4, 2158,.785, .065,  756, 540,.0021},
   {98,    7.263, -66.1, -6.5,  1.7, 2336,.697, .092,  777, 556,.0025},
   {102.7, 5.897, -51.5,  3.4,  1.1, 2067,.828, .144,  707, 565,.0018},
   {107.4, 6.386, -34.1,  9.5,   .1, 1837,.912, .227,  672, 574,.0013},
   {112.1, 7.495, -19.8, 12.9, -1.1, 1769,.942, .196,  671, 574,.0010},
   {115.3, 7.378, -11.2, 10.5, -1.5, 1801,.913, .105,  653, 579,.0010},
   {118.2, 7.773,  -2.9,  8.1,   .6, 1808,.954, .056,  736, 564,.0010},
   {121,   7.737,   7.2,  5.9,  1.2, 1886,.899, .038,  873, 540,.0017},
   {123,   8.352,  13.6,  6.4,  1.7, 1894,.893,-.013,  986, 537,.0023},
   {126,  11.857,  20.3, 13.2,  2.7, 1710,.900,-.143, 1093, 523,.0016},
   {129.6,22.572,  23.2, 24.6,  3.5, 1448,.853,-.554, 1137, 487,.0003},
   {133.8,48.532,  19.5, 22.8,  1.5, 1376,.841,-2.54, 1103, 467,0.},
   {137.1,81.117,  13.2, 12.8,   .6, 1489,.809,-5.73, 1052, 521,0.},
   {140, 105.754,   8.7,  6.9,   .1, 1609,.732,-6.84, 1011, 594,0.},
   {145.5,132.78,   4.8,  5.4,  -.3, 1721,.680,-4.95,  993, 607,0.},
   {152,  155.38,   1.7,  4.8,  -.1, 1773,.570,-1.38,  992, 602,0.},
   {158,  173.15,   -.9,  4.4,   .1, 1790,.537, 1.47,  993, 598,0.}
};
// For a few seconds the eye takes on the gull's speed. The coupling is at
// the camera position, not its image, and the body remains our sight line.
constexpr double fly[][4]={
    {74.2,23.91,.04,6.70},{76.4,25.25,.68,6.82},{78,27,2.4,7.0},
    {79.29,29.29,3.457,6.865},{79.62,29.040,3.590,6.616},
    {80.50,24.30,3.828,6.15},{80.92,21.04,3.968,6.10},
    {81.25,18.40,4.010,6.1},{82.25,11.64,3.68,6.80},
    {83.5,8.92,3.0,7.90},{84.8,9.70,2.84,7.09},{86.3,11.4,2.48,5.61},{88,13.2,2.10,4.23}
};
}

double crossing(double t){return curve(walk,t,1);}
V cable(double x,double t,Load load){
    if(x<=0)return {x,0,0};
    if(x>=span)return {x,northRise,0};
    double u=x/span,a=sat(load.x/span),v=1-u;
    // Taut string with distributed dead weight and a concentrated moving
    // mass. Reflections of each small disturbance die at the two saddles.
    double tent=4*std::min(u,a)*(1.-std::max(u,a));
    double wave=std::sin(pi*u);
    double bow=1.052*u*v+.891*tent*std::clamp(load.force,.4,1.65);
    double heave=.0036*std::sin(8.56*t+2.3*u)+.0016*std::sin(24.78*t-21.4*u);
    double wind=(.007+.005*std::sin(1.414*t))*std::sin(2.43*t+1.11*u)
        +.0017*std::sin(8.715*t-4.51*u);
    for(double hit:{1.801,2.219,5.080,52.781,63.70,66.657,71.476,75.761,
                    78.10,112.10,115.70,120.80,122.13}){
        double h=t-hit-std::abs(load.x-x)/117.;
        if(h>0&&h<2.4){
            double amp=std::exp(-3.08*h)*(hit<4?.34:1.);
            heave+=(hit==5.08?.014:.0067)*amp*std::sin(43.7*h);
            wind+=.0064*amp*std::sin(24.9*h);
        }
    }
    return {x,u*northRise-bow+heave*wave,wind*wave+tent*load.side};
}
Camera cameraAt(double t){
    auto k=[&](int j){return curve(lens,t,j);};
    constexpr double rad=pi/180.;
    double r=k(1),az=k(2)*rad,el=k(3)*rad,roll=k(4)*rad;
    double x=crossing(t);
    // Take the track from the equilibrium line. The quick ringing of a
    // footfall and the side wind remain on the wire, clear of the lens.
    double target=x+k(7);
    // The camera floats over the little corners in the equilibrium curve.
    // Its optical centre travels through the saddle without borrowing the
    // sharp angular change that the real cable keeps under a slipper.
    auto positive=[](double v,double reach){
        if(v<=-reach)return 0.;
        if(v>=reach)return v;
        double q=.5+.5*v/reach;
        return reach*q*q*q*(2.-q);
    };
    auto bearing=[&](double v){
        return (positive(v,.035)-positive(v-span,.035))/span;
    };
    double u=bearing(target),a=bearing(x);
    double loaded=bearing(x-positive(x-target,.013));
    double sag=1.052*u*(1.-u)+3.564*(loaded-u*a);
    V aim{target,northRise*u-sag+k(6),0.};
    double ride=smooth(75.7,78.1,t)*smooth(87.46,84.06,t);
    V eye=aim+V{std::sin(az)*std::cos(el),std::sin(el),std::cos(az)*std::cos(el)}*r;
    if(ride>0.)eye=mix(eye,V{curve(fly,t,1),curve(fly,t,2),curve(fly,t,3)},ride);
    double wing=smooth(79.22,80.61,t)*smooth(82.60,81.47,t);
    // Average along the flight direction for a steady moment of exchange.
    // The camera has caught up by the time her red ring turns towards us.
    double coupling=smooth(79.64,80.22,t)*smooth(82.22,81.66,t);
    if(coupling>0.){
        double sum=0,weight=0;
        for(int j=-10;j<=10;++j){
            double w=std::exp(-.045*j*j);
            sum+=w*curve(fly,t+.06*j,1);
            weight+=w;
        }
        eye.x=mix(eye.x,sum/weight,coupling);
    }
    eye+=V{0,.355,-.446}*wing;
    // Dive under the line on leaving the gull. The roof elements rise up
    // around Philippe as he resumes his walk, then pass behind his heels.
    if(t>82.34&&t<95.65){
        constexpr double fall[][2]={
            {82.10,3.932},{82.42,3.595},{83.13,1.31},{83.85,.109},
            {84.79,-.638},{86.7,-1.214},{89.4,-1.352},{91.75,-.941},
            {93.8,-.362},{95.15,-.084},{97.,.22}
        };
        double q=smooth(82.34,82.84,t)*smooth(95.65,93.30,t);
        eye.y=mix(eye.y,curve(fall,t,1),q);
    }
    Camera c;
    c.eye=eye;c.forward=norm(aim-eye);
    if(ride>0.){
        // Borrow her direction for a breath. The man passes behind her
        // while the small red eye moves almost with us.
        double hold=smooth(77.94,80.32,t)*smooth(84.72,81.70,t);
        double d=t-80.92;
        V tangent=norm(V{-.093+.054*d,-.203-.024*d-.267*wing,-1.});
        c.forward=norm(mix(c.forward,tangent,hold));
    }
    V right=norm(cross(c.forward,Y)),up=cross(right,c.forward);
    c.right=right*std::cos(roll)+up*std::sin(roll);
    c.up=up*std::cos(roll)-right*std::sin(roll);
    c.focal=k(5);c.cx=k(8);c.cy=k(9);
    if(ride>0.){
        double z=smooth(78.59,80.1,t)*smooth(83.9,81.71,t);
        c.cx=mix(c.cx,1024.-39*(t-80.92),z);
        c.cy=mix(c.cy,586.,z);
    }
    c.focal*=1+.112*wing;
    c.focus=mix(len(eye-aim),2.19-.60*wing,smooth(79.62,80.52,t)*smooth(82.70,81.44,t));
    c.focus+=(-.034+.006*smooth(.0,1.82,t)+.001*smooth(2.34,3.5,t)
        +.045*smooth(3.81,4.63,t)-.025*smooth(4.73,5.11,t))*smooth(6.18,5.2,t);
    c.aperture=k(10)+.0055*wing;
    return c;
}
}
