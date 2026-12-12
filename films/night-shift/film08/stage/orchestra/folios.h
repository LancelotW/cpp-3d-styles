#pragma once
#include "stock.h"
namespace orchestra { namespace shop {

inline void music(const Member& a,const Basis& leaf,int side) {
    // The pages turn up at the fore-edge. Leave a bare margin round the score
    // and a frayed, foxed line by the binding.
    auto page=[&](float x,float y,float h=0.f){
        float curl=.0084f*sinf(3.14159f*x)+.009f*x*x+.0016f*cosf(y*5.f+x*3.f);
        return leaf(.200f*side*x,.299f*y,curl+h);
    };
    M tone=paper*(.918f+.079f*rnd(a.i,14+side));
    auto corner=[&](float x,float y,float rise=0.f){return page(x,y,rise);};
    constexpr int slices=8;
    for(int j=0;j<slices;++j){
        float u=.016f+j*.1218f,v=u+.1218f;
        quad(page(u,0),page(u,1),page(v,1),page(v,0),tone*(1.f+.02f*rs(a.i,63+j)));
        line(page(u,.015f,.001f),page(v,.015f,.001f),.0009f,ink);
    }
    line(page(.016f,0),page(.016f,1),.00141f,walnut);
    if(a.near&&side==1) {
        V top=page(.98f,.999f),crease=page(.85f,.895f);
        tri(page(.986f,.887f,.0002f),page(.84f,1,.0017f),crease-leaf.f*.013f,tone*1.14f);
        line(crease,top,.00067f,nut);
    }
    auto score=[&](float x,float y,float h=.0017f){
        return page(side>0?x:1-x,y,h);
    };
    float rest=.0132f;
    int systems=a.near?6:5;
    for(int row=0;row<systems;++row) {
        float height=.863f-row*(.793f/systems);
        for(int k=0;k<5;++k) {
            float y=height+k*rest;
            for(int j=0;j<4;++j){
                float l=.074f+j*.212f,h=l+.213f;
                line(score(l,y),score(h,y),.00051f,notes);
            }
        }
        for(int j=0;j<=3;++j){
            float x=.162f+.25f*j;
            line(score(x,height),score(x,height+rest*4),.00074f,notes);
        }
        // A miniature G clef, including its stem and the little hook.
        V base=score(.115f,height+.022f,.0023f);
        V r=leaf.l*.0045f;
        V u=leaf.u*.0054f;
        loop(base,r,u,.00089f,notes,8,-.61f,5.29f);
        line(base-u*1.48f,base+u*2.1f,.00084f,notes);
        line(base+u*2.1f,base+u*1.72f+r*.64f,.00077f,notes);
        int marks=a.near?13:9;
        V last={};
        for(int j=0;j<marks;++j) {
            float x=.185f+.703f*(j/float(marks)+.012f*rs(a.i,row*11+j));
            float y=height+(int(rnd(row*17+j,a.i+31)*10)-1)*.0066f;
            V head=score(x,y,.0024f);
            V dx=leaf.l*.0035f+leaf.u*.0007f,dy=leaf.u*.00237f;
            quad(head-dx,head+dy,head+dx,head-dy,notes);
            V stem=head+dx*.78f;
            V tip=stem+leaf.u*.0134f;
            line(stem,tip,.00062f,notes);
            if((j%4)==3||(row%3==1&&j%4==2))line(last,tip,.00174f,notes);
            last=tip;
        }
    }
    V cornerClip=corner(.87f,.931f,.003f);
    line(cornerClip,corner(.9f,1.01f,.0027f),.0016f,brass);
}

inline void musicStand(const Member& a) {
    static constexpr int skip[]={1,3,6,9,11,14,17,19,21,24,27,29,32,34,37,38,39,41};
    for(int v:skip)if(v==a.i)return;
    auto r=a.seat;
    float sideways=.15f+.14f*rnd(a.i,44);
    if(a.i==0)sideways=-.29f;
    if(a.i==4)sideways=.15f;
    if(a.i==5)sideways=-.29f;
    if(a.i==12||a.i==13)sideways=(a.i==12?-.45f:.45f);
    if(a.i==22||a.i==23)sideways=(a.i==22?-.38f:.38f);
    if(a.job==Cello||a.job==Bass)sideways=-.38f;
    float forward=a.i<8?.794f:a.job==Bass?.69f:.728f;
    // Keep the three central riser desks off the maestro's silhouette.
    if(a.i==31||a.i==33)sideways=(a.i==31?-.445f:.445f);
    V foot=r(sideways,.0f,forward);
    if(a.seat.o.z>=3.35f) {
        float minimum=a.seat.o.z>=6.65f?6.79f:a.seat.o.z>=5.f?5.14f:3.49f;
        foot.z=std::max(foot.z,minimum);
    }
    if(std::abs(foot.x)<.79f)foot.x=std::copysign(.79f,foot.x);
    float height=(a.stand?1.209f:.718f)+.037f*rs(a.i,114);
    if(a.i==0||a.i==4)height-=.064f;
    V hinge=foot+Y*(height+.042f);
    rod(foot+Y*.09f,hinge,.0118f,.0077f,onyx,7);
    rod(foot+Y*.244f,foot+Y*.472f,.0159f,blackWood,7);
    rod(foot+Y*.453f,foot+Y*.484f,.019f,brass,7);
    for(int j=0;j<3;++j){
        float ang=tau*(j/3.f+.022f);
        V edge=foot+V{.217f*cosf(ang),.0084f,.217f*sinf(ang)};
        rod(foot+Y*.18f,edge,.012f,.008f,blackWood,6);
        egg(edge,{.012f,.009f,.013f},shoe,X,Y,6,3);
    }
    V U=unit(r.f*.726f+Y*.691f);
    V outer=unit(r.f*.691f-Y*.726f);
    Basis back={hinge-r.f*.015f,r.l,U,outer};
    back.block(0,.062f,.0f,.226f,.172f,.010f,blackWood);
    back.block(0,.056f,.009f,.210f,.150f,.006f,nut*.72f);
    for(float k:{-1.f,1.f}) {
        back.block(.219f*k,.062f,.0104f,.0034f,.161f,.003f,brassDark);
        back.block(0,.062f+.158f*k,.0104f,.219f,.0033f,.0032f,brass);
        back.oval(k*.193f,.172f,.016f,.0051f,.005f,.0029f,foil,6,3);
    }
    back.block(0,-.108f,-.029f,.229f,.010f,.042f,nut);
    back.block(0,-.097f,-.064f,.227f,.0024f,.0041f,brass);
    // A folio rests on the back of the inclined support. The spine and
    // lower corners are visibly thicker than the individual loose leaves.
    Basis leaf=back.shift(0,-.094f,-.018f);
    leaf.f=-leaf.f;
    leaf.block(0,.149f,0,.205f,.153f,.006f,notes);
    leaf.block(0,.151f,.006f,.201f,.15f,.0045f,paper*.83f);
    leaf.o+=leaf.f*.0121f;
    for(int side:{-1,1})music(a,leaf,side);
    rod(hinge-r.l*.043f,hinge+r.l*.043f,.022f,brassDark,7);
    egg(hinge+outer*.025f,{.024f,.023f,.0091f},brass,r.l,U,7,4);
}
} }
