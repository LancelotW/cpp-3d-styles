#pragma once
// The last beads of the wave in MP4. Use the same gravity and clock across
// the cut, measuring in the actor's own shoulder heights.
#include <vector>
#include <algorithm>
#include <cmath>
namespace spray {
struct Drop { dog::P centre, velocity; double radius; };
inline std::vector<Drop> beads(const dog::Pose& p,double globalSeconds){
 const auto& c=p.c;
 const double g=c.g;
 using P=dog::P;
 std::vector<Drop> r;
 if(globalSeconds>88.45||globalSeconds<80.)return r;
 r.reserve(57);
 auto lane=[&](P a,int k,double diameter,double dribble){
    double freq=1.83+.61*std::sin(k*1.71)+dribble;
    double clock=(globalSeconds-86)*freq+.38576*k+.142*std::cos(37.34*k);
    for(int i=0;i<3;++i){
      double lap=std::floor(clock)-i;
      double age=(clock-lap)/freq;
      double birth=globalSeconds-age;
      if(birth>=87.947)continue;
      double phase=7.193*k+15.3771*lap;
      double rnd=.5+.5*std::sin(phase);
      double rad=.5*g*diameter*(.58+.55*rnd)*std::min(1.,.28+age*17.);
      double free=std::max(0.,age-.064);
      double vx=.023*std::cos(phase*3.23), vy=.071+.26*rnd;
      P pos=a+P{(.007*std::sin(phase*1.73)+free*vx)*g,
                 (free*(vy+3.109*free)+.122*std::min(.064,age))*g};
      if(pos.y+rad>c.y)continue;
      r.push_back({pos,P{g*vx,free>0?g*(vy+6.218*free):.122*g},rad});
    }
 };
 auto at=[&](P q,double dx,double dy){return q+P{c.face*dx*g,dy*g};};
 lane(at(p.ball,-.024,.103),0,.0235,.61);
 lane(at(p.jaw,-.105,.044),1,.025,.19);
 lane(at(p.ear[0],-.012,.014),2,.021,.04);
 lane(at(p.ear[1],-.015,.008),3,.016,.21);
 lane(at(p.collar,.025,.085),4,.015,.42);
 lane(at(p.shoulder,.083,.324),5,.019,.9);
 lane(at(p.shoulder,.003,.309),6,.027,.84);
 lane(at(p.shoulder,-.071,.294),7,.018,.24);
 for(int i=0;i<6;i++){
  double f=.14+i*.119;
  lane(at(p.shoulder*(1.-f)+p.hip*f,.011*std::sin(4.12*i),.31-.127*f),8+i,.014+.006*(i%3),.34);
 }
 lane(at(p.tailTip,0,.005),14,.013,.07);
 lane(at(p.elbow[0],0,.044),15,.014,.32);
 lane(at(p.elbow[2],-.024,.043),16,.014,.24);
 return r;
}
} // namespace spray
