#pragma once
#include "autumn.h"
#include "autumn_leaf.h"
#include "polisher_motion.h"

namespace october {
inline V crown(float t){
    auto m=automatic64::pose(t);
    double h=.492-.061*sin(m.incline-.036),ne=.082*cos(m.incline-.036);
    if(t>=63.5f){
        // Crown and peg follow the metal hood in both axes. Even when
        // the head bows, the passenger keeps the same point of support.
        ne=.025+m.overhang+.055*std::cos(m.incline)+.0692*std::sin(m.incline);
        h=.4247+m.jack-.055*std::sin(m.incline)+.0692*std::cos(m.incline);
    }
    auto p=automatic64::mount(m,-.045+ne*sin(m.turret),h,.035+ne*cos(m.turret));
    return V(p.x,p.y,p.z);
}
inline V visitor(float t){
    // Admission, a downstroke, one updraught on the hot floor, two light taps.
    if(t<20.50f)return spline(t,{
        {6.80,{-2.92,2.87,-3.62}},{7.38,{-1.82,2.46,-2.43}},{7.90,{-.856,1.58,-1.18}},
        {8.20,{-.184,1.40,-.515}},{8.50,{.286,1.29,0}},{8.88,{.646,.831,.325}},
        {9.10,{.593,.715,.424}},{9.55,{.066,.853,.531}},{10.08,{-.154,.492,.663}},
        {10.39,{-.033,.296,.607}},{10.80,{.201,.006,.656}},{10.94,{.288,.071,.714}},
        {11.14,{.318,.007,.763}},{11.265,{.298,.018,.754}},{11.4,{.28,.006,.73}}});
    // The whisker reaches the stem. The air gets there first.
    return spline(t,{{20.57,{.28,.006,.73}},{20.724,{.337,.146,.616}},
        {20.936,{.389,.102,.471}},{21.18,{.301,.008,.447}},
        {21.255,{.273,.032,.462}},{21.395,{.28,.006,.475}}});
}
inline V passenger(float t){
    if(t<=55.2f)return spline(t,{
        {51.035,{1.78,1.20,-3.82}},{51.77,{.954,1.481,0}},
        {52.29,{.172,1.855,1.41}},{52.83,{-.665,2.143,2.22}},
        {53.349,{-.81,1.659,2.925}},{53.94,{.213,1.265,3.581}},
        {54.251,{.511,1.146,3.639}},{54.681,{.143,.713,3.63}},
        {54.927,{-.038,.655,3.509}},{55.20,crown(55.20)}});
    if(t<73.49f)return crown(t)+Y*(.021f*bell((t-55.269f)/.037f)+.006f*bell((t-55.393f)/.03f));
    return spline(t,{
        {65.49,crown(65.49)},{65.587,{.077,.571,9.111}},{65.694,{-.091,.484,8.97}},
        {65.85,{-.202,.338,8.778}},
        {66.115,{-.405,.192,8.634}},{66.31,{-.374,.009,8.543}},{66.405,{-.343,.041,8.54}},
        {66.58,{-.31,.008,8.507}},{67.72,{-.31,.008,8.507}},{68.005,{-.297,.022,8.523}},
        {68.345,{-.247,.158,8.60}},{68.658,{-.052,.382,8.496}},
        {68.86,{.111,.498,8.56}},{69.028,{.017,.575,8.76}},
        {69.15,{0,.556,9.00}},{69.265,{.002,.482,9.236}},
        {69.528,{-.15,.401,9.464}},{69.79,{-.098,.365,9.497}},
        {70.05,{.026,.321,9.445}},{70.32,{.243,.219,9.493}},
        {70.58,{.332,.199,9.462}},{70.924,{.175,.131,9.503}},
        {71.118,{.149,.082,9.461}},{71.3,{.216,.006,9.45}},
        {71.397,{.231,.032,9.434}},{71.553,{.216,.006,9.45}}});
}

inline V triplet(float t,int n){
    if(n==0)return spline(t,{
        {21.43,{1.054,2.215,-3.5}},{21.895,{.363,1.761,-1.71}},
        {22.48,{-.475,.872,0}},{22.796,{-.89,.678,.893}},
        {23.105,{-.72,.405,1.394}},{23.338,{-.503,.367,1.746}},
        {23.62,{-.414,.006,1.961}},{23.782,{-.52,.099,2.027}},
        {24.019,{-.63,.007,2.089}},{24.265,{-.59,.007,2.08}}});
    if(n==1)return spline(t,{
        {21.80,{-1.89,1.397,-4.216}},{22.39,{.23,1.375,-1.477}},
        {22.78,{.951,1.201,0}},{23.12,{1.203,.837,1.07}},
        {23.375,{1.052,.665,1.845}},{23.71,{.544,.521,2.367}},
        {24.08,{.315,.008,2.571}},{24.227,{.363,.15,2.625}},
        {24.379,{.46,.006,2.699}},{24.56,{.441,.033,2.673}},
        {24.729,{.422,.007,2.676}}});
    return spline(t,{
        {22.19,{-.53,2.454,-4.04}},{22.714,{.352,2.008,-1.664}},
        {23.10,{.314,1.538,0}},{23.402,{-.181,1.313,1.122}},
        {23.884,{.119,.913,2.342}},{24.19,{.657,.463,3.081}},
        {24.42,{.844,.009,3.257}},{24.586,{.867,.104,3.314}},
        {24.844,{.825,.006,3.306}},{25.05,{.825,.006,3.306}},
        {25.23,{.57,.134,3.42}},{25.431,{.099,.068,3.612}},
        {25.589,{-.061,.006,3.58}},{25.793,{-.06,.006,3.58}}});
}
inline V overlooked(float t){
    // A fragment rides on the final breath of the second closing door.
    return spline(t,{
        {28.146,{-.974,.312,-1.737}},{29.115,{-.537,.114,-.17}},
        {29.406,{-.395,.157,0}},{29.852,{-.091,.048,.509}},
        {30.232,{.072,.039,.819}},{30.594,{.012,.005,.885}},
        {31.028,{0,.004,.90}},{41.588,{0,.004,.90}},
        {41.777,{-.006,.006,.898}},{41.924,{0,.004,.90}},
        {42.986,{0,.004,.90}},{43.17,{.006,.006,.896}},{43.34,{0,.004,.90}},
        {44.359,{0,.004,.90}},{44.535,{.009,.012,.884}},{44.792,{.005,.004,.889}},
        {45.53,{.005,.004,.889}},{45.797,{-.017,.026,.855}},{46.107,{-.02,.008,.78}},
        {46.409,{-.02,.006,.786}},{46.62,{-.048,.065,.803}},
        {46.788,{-.249,.242,.914}},{47.19,{-.651,.338,1.638}},
        {47.585,{-.91,.783,2.467}},{48.105,{.168,.341,3.767}},
        {48.395,{.587,.009,4.085}},{48.575,{.628,.092,4.227}},{48.916,{.816,.009,4.305}}});
}

inline void grit(Scene &s,float t){
    if(t>4.704f)return;
    float u=ease(t,4.583,4.698);
    auto impact=automatic64::pose(4.65);
    impact.pitch=impact.heave=impact.roll=0;
    auto mark=automatic64::mount(impact,.170,.0044,.365);
    V p(mark.x,mark.y,mark.z);
    p+=horiz(.610726f)*(-.097f*u)+Y*(.011f*std::sin(pi*u));
    Rng rng(1074);
    for(int i=0;i<7;++i){
        V q=p+V(.014*rng.pm(),.003*rng.f(),.009*rng.pm())*(1-.48f*u);
        V h(.007f*rng.f(.43,1),.006f*rng.f(.3,1),.009f*rng.f(.41,1));
        s.ball(q,h,Mat(tint(i<4?0x744125:0xc69652,rng.f(.78,1.12)),.74f,0,0,BARK),6,4);
    }
    s.shadow(p,.039f,.024f,.64f);
}

inline void intoBrush(Scene&s,float t,float hit,V p,float r,float spin,float pitch,float roll,float curl,int colour,int id,V movement){
    if(t>hit+.096f)return;
    auto m=automatic64::pose(t);
    float pull=ease(t,hit-.062f,hit+.094f),k=std::sin(pull*pi);
    // The near edge folds under the two rotating heads. Hide the blade by
    // feeding it underneath, keeping the bright stem attached to the fold.
    if(t>hit-.236f){
        float j=window(t,hit-.226f,hit-.155f,hit-.02f,hit+.014f);
        p+=horiz(m.yaw)*(-.152f*pull)+side(m.yaw)*(.012f*std::sin(6.28f*pull));
        p.y+=.008f*k+.003f*j;
        spin+=.48f*pull+.025f*j*std::sin(90*t);
        pitch=lerp(pitch,.15f*k,pull)+.057f*j;
        roll=lerp(roll,.08f*k,pull)+.044f*j*std::sin(75*t);
        curl+=.29f*k;
        float q=unit(t,hit-.062f,hit+.094f);
        movement+=horiz(m.yaw)*(-.152f*6*q*(1-q)/.156f);
    }
    auto mark=s.faces.size();
    Blade(s,p,r,spin,pitch,roll,curl,colour,id,3).draw();
    shutter(s,mark,movement);
}
inline void actors(Scene&s,float t){
    grit(s,t);
    if(t>6.8f&&t<22.50f){
        float a=t-8.5f;
        float floaty=1-ease(t,10.63,10.831),rock=window(t,10.74,10.92,10.938,11.37);
        float hop=window(t,20.55,20.731,21.02,21.394);
        float yaw=-.72f+floaty*(-.69f+1.19f*(t-10.8f)+.34f*std::sin(4.96f*a))
                           +.289f*rock+1.19f*ease(t,20.57,21.333);
        float pitch=floaty*(.51f+.61f*std::sin(a*5.43f+.4f)+.114f*std::sin(a*13.23f))
                     +rock*.273f*std::cos(19.3f*a)+hop*.627f*std::sin((t-20.57f)*7.99f);
        float roll=floaty*(.83f*std::sin(5.866f*a+1.69f)+.168f*std::sin(a*13.22f))
                   +tau*(ease(t,8.835,9.641)-1)+.38f*rock*std::sin(14.2f*a)
                   +tau*(ease(t,20.57,21.171)-1);
        float poised=window(t,10.91f,11.411f,20.56f,20.745f);
        pitch+=.235f*poised-.068f*ease(t,21.21f,21.44f);
        roll+=.149f*poised-.201f*ease(t,21.21f,21.44f);
        float curl=.26f+floaty*.24f*std::sin(a*9.7f)+hop*.17f;
        intoBrush(s,t,22.4,visitor(t),.122f,yaw,pitch,roll,curl,0xe43210,395,velocity(t,visitor));
    }
    for(int i=0;i<3;i++){
        constexpr float hit[]={28.20f,30.15f,32.25f}, begin[]={21.43f,21.8f,22.19f};
        constexpr float taps[]={23.62f,24.08f,24.42f}, radius[]={.111f,.124f,.115f};
        constexpr int palette[]={0xe8530c,0xc92612,0xf07210};
        if(t<begin[i]||t>hit[i]+.1f)continue;
        float age=t-begin[i],b=age*5.29f+3.337f*i,air=1-ease(t,taps[i]-.135f,taps[i]+.069f);
        float hop=window(t,taps[i]-.024f,taps[i]+.12f,taps[i]+.173f,taps[i]+.492f);
        float skit=i==2?window(t,25.06,25.181,25.429,25.59):0;
        float yaw=(i-1)*1.483f+.41f+air*(age-taps[i]+begin[i])*(i==1?-1.9f:1.34f)+.34f*hop;
        float pitch=air*(.46f+.563f*std::sin(b))+.32f*hop+.63f*skit;
        float roll=air*.637f*std::sin(b*1.315f+1.7f)+tau*(ease(age,.651f+i*.123f,1.53f+i*.174f)-1)
                    +hop*.42f*std::sin(b*3.15f);
        if(i==2){yaw+=1.93f*ease(t,25.05,25.617);roll+=tau*(ease(t,25.081,25.539)-1);}
        intoBrush(s,t,hit[i],triplet(t,i),radius[i],yaw,pitch,roll,.124f+.24f*air*std::sin(2.06f*b)+.21f*skit,palette[i],31+i*103,velocity(t,[&](float u){return triplet(u,i);}));
    }
    if(t>=28.146f){
        float a=t-29.1f,rise=ease(t,46.447f,46.779f),act=rise*(1-ease(t,48.419f,48.896f));
        float air=1-ease(t,29.739,30.695);
        float stir=bell((t-41.70f)/.096f)+bell((t-43.079f)/.105f)+1.56f*bell((t-44.445f)/.123f)
                  +1.97f*bell((t-45.786f)/.274f);
        float yaw=.63f+.26f*stir+.578f*air*std::sin(a*3.698f)+act*4.34f*(t-48.87f);
        float pitch=-.183f+.218f*stir+air*.416f*std::sin(a*6.84f)+act*(.43f+.684f*std::sin(a*5.984f));
        float roll=-.306f+.081f*stir+air*.241f*std::sin(a*10.145f)+act*(.9f*std::sin(8.33f*a))
                   +tau*ease(t,46.762,47.61);
        auto mark=s.faces.size();
        Blade(s,overlooked(t),.099f,yaw,pitch,roll,.439f+.092f*stir,0xe6350c,117,t<47.2f?3:1).draw();
        shutter(s,mark,velocity(t,overlooked));
    }
    if(t>=51.035f){
        V p=passenger(t);
        float soaring=1-ease(t,55.017,55.223);
        float drop=0;
        float lift=0;
        float seat=1;
        float flick=bell((t-55.246f)/.075f)+.68f*bell((t-55.388f)/.066f)
                  +.44f*bell((t-57.729f)/.165f)+.51f*bell((t-60.803f)/.128f)
                  +bell((t-66.372f)/.08f)+.78f*bell((t-71.354f)/.084f);
        float q=t-53.64f, u=t-69.15f;
        float air=soaring+drop+lift;
        auto m=automatic64::pose(t);
        float yaw=-.644f+soaring*((t-55.2f)*.953f+.45f*std::sin(q*3.68f))
                   +seat*(m.yaw+.84*m.turret)
                   +lift*(.471f+1.02f*std::sin(u*4.334f))+.086f*flick;
        float pitch=.139f*flick+soaring*(.38f+.613f*std::sin(q*5.64f))
                    -.454f*drop*std::cos(7.42f*q)+lift*(.59f+.65f*std::sin(5.54f*u+.09f));
        float roll=.166f*flick+soaring*.786f*std::cos(q*7.43f)
                   +tau*(ease(t,52.33,53.1)+ease(t,53.95,54.839)-2)
                   +0.f+lift*(.73f*std::cos(5.05f*u+1.58f));
        float curl=.167f+air*.213f*std::sin(q*8.33f)+.096f*flick;
        // The last visitor balances on the nickel lip of the amber visor.
        // A folded edge hangs down each side. It slips on the sill bump.
        float draught=window(t,60.19f,60.754f,61.361f,62.023f)+window(t,69.44f,70.18f,73.411f,73.681f);
        pitch+=m.pitch-(m.incline-.036f)+.573f*window(t,55.166f,55.322f,55.437f,55.921f)+seat*(-.477f+.026f*draught*std::sin(16.97f*t));
        roll+=seat*(.081f+.058f*draught*std::sin(12.564f*t));
        curl=lerp(curl,-.646f+.091f*std::sin(14.91f*t)*draught,seat);
        float pad=.001f;
        auto mark=s.faces.size();
        if(t<63.5f){
            Blade(s,p,.104f,yaw,pitch,roll,curl,0xf1330a,519,3,0,pad).draw(seat<.01f);
        }else{
            // Local axes avoid the extra turn from the old elevator edit.
            // The dry tips lag the head; the vein stays on the visor.
            auto local=[&](V q){
                auto c=automatic64::mount(m,q.x,q.y,q.z);
                return V(c.x,c.y,c.z);
            };
            const V origin=local({}),right=local(X)-origin,up=local(Y)-origin,front=local(Z)-origin;
            const V x=right*cosf(m.turret)-front*sinf(m.turret),n=right*sinf(m.turret)+front*cosf(m.turret);
            const V y=up*cosf(m.incline)+n*sinf(m.incline),z=n*cosf(m.incline)-up*sinf(m.incline);
            auto carry=[&](V q){return x*q.x+y*q.y-z*q.z;};
            using automatic64::timing::kick;
            float lag=.041*kick(t,63.814,.24,3.66)-.067*kick(t,64.544,.19,3.76)
                     +.058*kick(t,65.945,.179,3.4)+.079*kick(t,66.405,.167,3.26)
                     +.106*kick(t,66.772,.254,3.42)+.091*kick(t,68.724,.259,2.94);
            float sweep=window(t,67.509f,67.994f,68.30f,68.824f);
            Blade leaf(s,p,.104f,-.644f-.141f*sweep+.18f*lag,
                -.441f+lag+.026f*draught*std::sin(16.97f*t),
                .081f+.37f*lag+.058f*draught*std::sin(12.564f*t),curl+lag,0xf1330a,519,3,0,pad);
            leaf.across=carry(leaf.across);leaf.along=carry(leaf.along);
            leaf.normal=cross(leaf.across,leaf.along);
            Blade::Visor support{x,y,z};
            leaf.visor=&support;
            leaf.draw(false);
        }
        shutter(s,mark,velocity(t,passenger));
    }
}
}
