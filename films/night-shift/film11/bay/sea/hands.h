#pragma once
#include "garments.h"

namespace littoral {

struct Vessel:Clothes {
    using Clothes::Clothes;
    void blade(const Stroke&p,int side){
        V a=p.grip,k=p.pin,d=p.blade;
        V stem=un(d-a),tip=d-stem*.626f;
        rod(a,tip,.029f,spar,8,.047f);
        rod(a-stem*.067f,a+stem*.199f,.025f,oak,7);
        V y=un(cross(stem,Z));
        V thin=un(cross(y,stem));
        V fan=un(y*p.bite+thin*(.85f-p.bite*.736f));
        V edge=un(cross(stem,fan));
        V q=tip+stem*.27f;
        V A=tip-fan*.036f,B=tip+fan*.036f,C=q+fan*.097f;
        V D=d+fan*.071f,E=d-fan*.071f,F=q-fan*.097f;
        for(float f:{-.014f,.014f}){
            V u=edge*f;
            g.quad(P(A+u),P(B+u),P(C+u),P(F+u),spar);
            g.quad(P(F+u),P(C+u),P(D+u),P(E+u),oak);
        }
        rod(k-Y*.087f+Z*.066f,k+Y*.112f+Z*.066f,.026f,pin,7);
        rod(k-Y*.094f-Z*.065f,k+Y*.104f-Z*.065f,.028f,pin,7);
        if(quality){
            V p0=k-X*(side*.08f);
            eye(p0,Z,Y,.062f,.024f,line,10);
            V wrap=un(d-a);
            rod(k-wrap*.067f,k+wrap*.067f,.039f,line,7);
        }
    }
    void row(){
        if(b.rig!=PULLING)return;
        for(int i=0;i<3;i++){
            Stroke port(b,s,i,-1),star(b,s,i,1);
            blade(port,-1);blade(star,1);
            float ph=fr(oarBeat(s,i,0));
            float drive=cosf(TAU*ph);
            float beat=sinf(TAU*ph);
            float z=port.pin.z;
            float fatigue=.5f+.5f*sinf(2.91f*s+.78f*i);
            float size=i==0?.921f:i==1?1.044f:.886f;
            V seat(.024f*beat,.554f,z+.154f);
            V shoulder(.052f*beat+.027f*cosf(i*4.31f),.562f+size*.529f-.038f*abs(drive)+.018f*fatigue,
                       z+.147f-(.191f+.029f*i)*drive+.023f*sinf(5.51f*s+i));
            M cloth(i==0?rgb(145,95,58):i==1?rgb(177,147,101):rgb(107,83,68),LINEN,341+i);
            M hood(i==1?rgb(78,52,36):i==2?rgb(119,125,102):rgb(129,94,61),LINEN,219+i);
            smock(seat,shoulder,-.223f+.181f*beat+.136f*(i-1),i,cloth,hood,port.grip,star.grip);
        }
    }
    void master(){
        if(b.rig!=SQUARE||!quality)return;
        V till=helm();
        V hands=till+X*1.193f;
        float rock=.042f*cosf(2.14f*s+b.id);
        V seat=hands+V(-.025f, -.719f+rock,-.462f);
        V up=hands+V(.026f, -.152f-.013f*rock,-.345f+.026f*sinf(s*1.9f));
        M garment(rgb(136,77,49),LINEN,302),hood(rgb(167,137,91),LINEN,991);
        smock(seat,up,3.032f,b.id,garment,hood,hands+X*.196f,hands-X*.166f);
        if(b.id==21){
            float pull=ss(60.09f,60.64f,s),relax=ss(60.86f,61.43f,s);
            V seat(.887f,.913f,-.57f);
            V shoulders=seat+V(.078f,.487f-.087f*pull+.056f*relax,
                -.112f+.241f*pull-.083f*relax);
            V grip=shoulders+V(.188f,-.048f,.345f-.126f*pull);
            V top=V(.25f,rail*1.99f,.64f*L*.1f);
            V block=V(B*.35f,rail*.966f,-.112f*L);
            cord(top,grip,.033f,.058f,hemp,0,6);
            cord(grip,block,.028f,.126f,line,0,6);
            smock(seat,shoulders,2.72f,37,M(rgb(142,115,84),LINEN,373),M(rgb(83,58,42),LINEN,387),
                grip+X*.066f,grip-X*.075f);
        }
    }
    void make(){
        buildHull();
        cargo();
        fenders();
        tiller();
        dockLines();
        row();
        mast();
        master();
    }
};
inline void craft(Stage&g){
    Fleet fleet(g);
    for(auto&b:fleet.ships){
        Vessel dock(g,b);
        dock.make();
    }
}
}
