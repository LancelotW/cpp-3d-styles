#pragma once
#include "faces.h"
#include "strings.h"
namespace orchestra { namespace shop {

inline void chair(const Member& a){
    auto r=a.seat;if(a.stand)return;
    for(float s:{-1.f,1.f}){
        for(float f:{-1.f,1.f}){
            V leg=r(s*.213f,.012f,f*.189f),seal=r(s*.193f,.409f,f*.158f);
            rod(leg,seal,.017f,.026f,walnut,7);
            rod(leg,leg+Y*.023f,.0205f,brassDark,7);
            if(f<0)rod(seal,r(s*.193f,.881f,-.244f),.023f,.018f,nut,7);
        }
        rod(r(s*.202f,.214f,-.177f),r(s*.202f,.214f,.173f),.0126f,mahog,6);
    }
    r.block(0,.409f,0,.229f,.029f,.198f,nut);
    r.block(0,.451f,.002f,.219f,.020f,.185f,red);
    r.oval(0,.473f,0,.218f,.033f,.188f,red,14,5);
    auto crest=r.shift(0,.82f,-.239f).tilt(.16f);
    crest.block(0,.016f,0,.218f,.066f,.027f,nut);
    crest.block(0,.012f,.025f,.178f,.047f,.013f,red);
    for(int j=-3;j<=3;++j){
        float x=j*.0602f;
        if(a.near||j==-3||j==3) {
            r.oval(x,.438f,.20f,.0056f,.0051f,.004f,brass,6,3);
            crest.oval(x,.061f,-.028f,.005f,.006f,.0031f,brass,6,3);
        }
    }
    ribbon(crest(-.218f,.068f,0),crest(0,.126f,-.016f),crest(.218f,.068f,0),.013f,.013f,walnut,7,6);
}

// The gown lies over the knees, then breaks into pleats all the way to
// the shoe tops. Its side panels matter in the aisle camera at the opening.
inline void skirt(const Member& a) {
    Basis r=a.seat;
    struct Flounce{float y,w,z,rz,ripple;};
    static constexpr Flounce hem[]={
        {.629f,.161f,.012f,.128f,.003f},{.58f,.207f,.115f,.245f,.006f},
        {.539f,.222f,.149f,.281f,.007f},{.485f,.217f,.183f,.274f,.009f},
        {.436f,.218f,.191f,.274f,.012f},{.311f,.233f,.218f,.241f,.018f},
        {.177f,.254f,.213f,.258f,.022f},{.103f,.264f,.211f,.262f,.023f}
    };
    int sides=a.front?38:26;
    auto drape=[&](int j,float az) {
        Flounce f=hem[j];
        float c=cosf(az),x=sinf(az);
        float gather=f.ripple*(.828f*sinf(12*az+.13f*j)+.174f*sinf(5*az+.31f*j));
        float w=(f.w+gather)*x;
        float y=f.y+.012f*x*.5f+.009f*cosf(3*az+.24f)*sm(.19f,.09f,f.y);
        float z=f.z+(f.rz+gather)*c-.027f*x;
        return r(w,y,z);
    };
    for(int k=0;k<sides;++k) {
        float az=tau*k/sides,bz=tau*(k+1)/sides;
        V a0=drape(0,az),b0=drape(0,bz);
        for(int j=1;j<8;++j) {
            V a1=drape(j,az),b1=drape(j,bz);
            M fabric=a.wool*(1.f+.051f*rs(k,a.i+715));
            quad(a0,b0,b1,a1,fabric);
            if(j==7){
                V pointA=mix(a0,a1,.82f),pointB=mix(b0,b1,.82f);
                line(pointA,pointB,.0023f,a.coat*.86f);
                line(a1,b1,.0029f,a.wool*.81f);
            }
            a0=a1;b0=b1;
        }
    }
}
inline void legs(const Member& a,const Player& p) {
    Basis r=a.seat;float breadth=(a.job==Cello?.241f:a.stand?.169f:.122f);
    bool gown=a.woman&&!a.stand&&a.job!=Cello;
    if(gown)skirt(a);
    for(int j=0;j<2;++j){
        float s=j?1.f:-1.f;
        V top=p.hip+r.vec(s*.098f,-.023f,0);
        V knee=r(breadth*s,.447f,a.stand?.034f:.329f+.024f*s);
        float x=breadth*s+(a.stand?s*.037f:.014f*s);
        float z=(a.stand?.045f+.089f*s:.349f-.061f*s)+.024f*rs(a.i,j+199);
        V ankle=r(x,.087f,z);
        M dye=a.wool*(j?.87f:.94f);
        if(gown) {
            rod(knee,ankle,.041f,.038f,dye,8);
        }else {
            rod(top,knee,.097f,.076f,dye,10);
            egg(knee,{.075f,.076f,.078f},dye,r.l,Y,9,5);
            rod(knee,ankle,.074f,.047f,dye,9);
            rod(ankle+Y*.033f,ankle+Y*.01f,.052f,a.coat*.66f,8);
            line(knee+r.f*.074f,ankle+r.f*.048f,.0018f,a.coat);
        }
        auto foot=r.shift(x,.047f,z).turn(s*(a.stand?.183f:.111f));
        foot.oval(0,-.024f,.063f,.059f,.018f,.135f,pitch,10,4);
        foot.oval(0,.002f,.066f,.057f,.039f,.126f,shoe,10,5);
        foot.oval(0,.021f,.014f,.052f,.05f,.075f,shoe,9,4);
        if(a.near)for(int i=0;i<3;++i)
            line(foot(-.027f,.051f-i*.007f,.04f+i*.013f),foot(.023f,.047f-i*.007f,.046f+i*.013f),.002f,walnut);
    }
}

inline void jacket(const Member& a,const Beat& b,const Player& p){
    auto h=p.chest;
    float x=p.wide,y=len(p.chest.o-p.hip),d=p.deep;
    float cut=a.woman?.845f:.94f;
    Section form[]={
        {-y-.074f,x*.87f,d*.94f,-.006f},{-y+.012f,x*.94f,d,.0f},
        {-y+.11f,x*.87f*cut,d*cut,.004f},{-y+.195f,x*.84f*cut,d*.93f,.0f},
        {-.172f,x*.98f,d*1.038f,.0f},{-.092f,x*1.076f,d*1.017f,.0f},
        {-.046f,x*1.104f,d*.96f,-.009f},{.003f,x*.93f,d*.84f,-.006f},
        {.032f,x*.545f,d*.633f,.006f}
    };
    loft(h,form,9,a.near?18:12,a.wool,1,a.i, .024f);
    rod(p.neck-h.u*.09f,p.neck+h.u*.092f,.069f,.06f,a.face,11);
    M tie=a.woman?M{89,29,40,SILK}:onyx;
    M satin=a.woman?M{67,36,50,VELVET}:a.coat;
    if(!a.woman){
        quad(h(-.081f,.03f,.083f),h(.081f,.03f,.083f),h(.055f,-.097f,d*1.064f),h(-.055f,-.097f,d*1.064f),shirt);
        quad(h(-.055f,-.097f,d*1.064f),h(.055f,-.097f,d*1.064f),
                  h(.017f,-.292f,d*1.068f),h(-.017f,-.292f,d*1.068f),shirt);
        for(int j=0;j<3;++j)h.oval(.0f,-.097f-j*.05f,d*1.083f,.0064f,.0064f,.0045f,onyx,6,3);
    } else {
        quad(h(-.087f,.022f,.079f),h(.087f,.022f,.079f),h(.091f,-.049f,d),h(-.09f,-.049f,d),satin);
        V last={};
        for(int j=0;j<=12;++j) {
            float f=(j-6)/6.f;
            V pearl=h(.079f*f,.021f+.026f*f*f,.114f-.063f*f*f);
            if(j)line(last,pearl,.0019f,brass);
            egg(pearl,{.0054f,.0056f,.0055f},gut,h.l,h.u,6,3);
            last=pearl;
        }
    }
    rod(p.neck-h.u*.048f,p.neck-h.u*.012f,.087f,.081f,a.woman?satin:shirt,11);
    for(float sign:{-1.f,1.f}){
        V A=h(.068f*sign,.03f,.081f),B=h(.151f*sign,-.047f,d*.722f);
        V notch=h(.115f*sign,-.061f,d*.946f),lapel=h(.142f*sign,-.088f,d*.832f);
        V button=h(-.003f*sign,a.woman?-.164f:-.314f,d*1.060f);
        V fold=h(.049f*sign,-.106f,d*1.081f);
        tri(A,B,notch,satin*1.15f);quad(A,notch,lapel,fold,satin);
        tri(fold,lapel,button,satin*.86f);
        stitch({A,fold,button},.00191f,satin*1.55f);
        if(!a.woman){
            V end=h(.059f*sign,-.012f,.12f);
            rod(h(0,-.015f,.127f),end,.009f,.026f,tie,8);
            h.oval(.055f*sign,-.012f,.12f,.017f,.026f,.018f,tie,7,4);
            tri(h(.078f*sign,.039f,.067f),h(.05f*sign,-.037f,.13f),h(0,.008f,.131f),shirt*1.12f);
        }
        if(a.near)for(int k=0;k<9;++k){
            V s=mix(fold,button,.09f*k+.08f);
            line(s+h.f*.0028f,s+h.f*.003f-h.u*.008f,.00087f,satin*1.32f);
        }
    }
    if(!a.woman)h.oval(0,-.016f,.133f,.018f,.017f,.016f,tie*1.19f,8,4);
    for(int j=0;j<2;++j){
        h.oval(.008f,-.328f-.061f*j,d*.995f,.0091f,.0099f,.006f,onyx,7,3);
        h.oval(.006f,-.323f-.061f*j,d*1.039f,.0022f,.0021f,.0015f,seam,5,3);
    }
    if(a.near){
        V p0=h(.073f,-.118f,d*.931f),p1=h(.153f,-.103f,d*.687f);
        line(p0,p1,.0043f,satin*1.14f);
        if(!a.woman)tri(p0+h.u*.005f,mix(p0,p1,.71f)+h.u*.026f,p1+h.u*.004f,shirt);
    }
    (void)b;
}

struct Hand {
    V hand,dir,across;
    float curl;
};
inline V knuckle(V origin,V target,V hint,float a,float b) {
    float d=len(target-origin);
    V along=unit(target-origin),normal=orth(hint,along);
    float u=std::clamp((a*a-b*b+d*d)/(2.f*std::max(.001f,d)),0.f,d);
    float h=sqrtf(std::max(.0011f,a*a-u*u));
    return origin+along*u+normal*h;
}
// Sleeve blanks are creased, pressed and gathered on the wire joint.
// The two rows of folds tuck into one another when the elbow flexes.
struct Seam { float t,r,wrinkle; };
template<int N>inline void sewnTube(V a,V b,V side,float width,M thread,const Seam (&rings)[N],int n) {
    V axial=unit(b-a),outside=orth(side,axial),front=unit(cross(axial,outside));
    auto at=[&](int i,float az) {
        float c=cosf(az),s=sinf(az),pleat=sinf(3*az-.322f)*.46f+sinf(4*az+.72f)*.54f;
        Seam m=rings[i];
        float gather=m.wrinkle*(.65f+.32f*c+.17f*pleat);
        return mix(a,b,m.t)+axial*(m.wrinkle*(s-.42f*c))+
            (outside*(c*.971f)+front*s)*((m.r+.0021f*pleat+gather)*width);
    };
    auto normal=[&](int i,float az) {
        V r=outside*cosf(az)+front*sinf(az);
        V tangent=at(std::min(i+1,N-1),az)-at(std::max(0,i-1),az);
        return unit(r-axial*(dot(tangent,r)/std::max(.004f,dot(tangent,axial))));
    };
    for(int j=0;j<n;++j) {
        float p=tau*j/n,q=tau*(j+1)/n;
        V A=at(0,p),B=at(0,q),na=normal(0,p),nb=normal(0,q);
        for(int i=1;i<N;++i){
            V D=at(i,p),C=at(i,q),nd=normal(i,p),nc=normal(i,q);
            M fabric=thread*(1+.017f*rs(j+39,i));
            smooth(A,B,C,na,nb,nc,fabric);smooth(A,C,D,na,nc,nd,fabric);
            if(j==0)line(A+outside*.0007f,D+outside*.0007f,.00126f,thread*1.37f);
            if(i==N-1)tri(D,C,b,thread*.82f);
            A=D;B=C;na=nd;nb=nc;
        }
    }
}
inline void sleeve(const Member& a,const Player& p,int arm,V wrist,float drive=0.f) {
    float side=arm?1.f:-1.f;
    V shoulder=p.shoulder[arm];
    V pole=a.seat.vec(side*(.66f+.11f*drive),-1.f+.09f*drive,-.31f);
    // The taller players in the low strings and brass have longer arm
    // wires. Keep a natural bend at the elbow even at full slide extension.
    float reach=(a.job==Bass||a.job==Trombone)?1.112f:
                (a.job==Cello||a.job==Horn||a.job==Harp?1.067f:
                (a.job>=Flute&&a.job<=Bassoon?1.044f:1.f));
    V elbow=knuckle(shoulder,wrist,pole,.292f*a.size*reach,.268f*a.size*reach);
    V f=unit(wrist-elbow);
    V seamAxis=orth(a.seat.l*side,f);
    float width=(a.woman?.92f:1.f)*(.92f+.079f*a.mass);
    M cloth=a.wool*(1.03f+.03f*side);
    egg(shoulder,{.078f*width,.079f*width,.077f*width},cloth,a.seat.l,Y,a.i==4?20:a.near?14:10,a.i==4?10:a.near?7:5);
    V fore=wrist-f*.034f;
    if(a.near) {
        constexpr Seam coat[]={ {-.08f,.057f,.001f},{.012f,.075f,.001f},{.076f,.080f,.001f},{.26f,.076f,.0015f},
            {.68f,.068f,.0018f},{.826f,.065f,.0037f},{.912f,.062f,-.001f},{1.f,.064f,.0009f} };
        constexpr Seam arm[]={ {-.057f,.050f,.001f},{.021f,.063f,.001f},{.082f,.066f,.0027f},{.126f,.063f,-.0016f},
            {.172f,.065f,.0033f},{.216f,.062f,-.0011f},{.254f,.063f,.0028f},{.448f,.058f,.0018f},
            {.797f,.051f,.001f},{.945f,.049f,.0007f},{1,.047f,.0007f} };
        sewnTube(shoulder,elbow,a.seat.l*side,width,cloth,coat,a.i==4?18:12);
        sewnTube(elbow,fore,seamAxis,width,cloth,arm,a.i==4?18:12);
    } else{
        rod(shoulder,elbow,.079f*width,.062f*width,cloth,10,false);
        rod(elbow,fore,.065f*width,.047f*width,cloth,10,false);
    }
    egg(elbow,{.065f*width,.069f*width,.063f*width},cloth,a.seat.l,Y,9,5);
    rod(fore-f*.0094f,fore+f*.0017f,.049f*width,a.coat*.897f,9);
    rod(wrist-f*.04f,wrist+f*.003f,.039f*width,.036f*width,cuff,9);
    V button=wrist-f*.017f+seamAxis*(.038f*width);
    egg(button,{.0068f,.0068f,.0068f},brass,X,Y,6,3);
    if(a.near){
        V cuffSide=unit(cross(seamAxis,f));
        for(int j=0;j<12;++j){
            float phi=tau*j/12.f;
            V r=seamAxis*cosf(phi)+cuffSide*sinf(phi);
            V q=seamAxis*cosf(phi+.22f)+cuffSide*sinf(phi+.22f);
            V end=wrist-f*.0027f;
            line(end+r*.03684f*width,end+q*.03684f*width,.00061f,cuff*.82f);
        }
        loop(button+seamAxis*.0029f,f*.0058f,cuffSide*.0058f,.00093f,foil,9);
        egg(button+seamAxis*.0052f,{.0036f,.0036f,.0024f},a.woman?red:onyx,f,cuffSide,7,3);
        for(int j=0;j<3;++j){
            V button=fore-f*(.021f+j*.017f)+seamAxis*(.048f*width+j*.0014f);
            egg(button,{.0058f,.0057f,.006f},onyx,X,Y,7,3);
        }
        if(a.front){
            // Barely lighter dots where the back seam was worked by hand.
            for(int j=0;j<17;++j) {
                float z=.33f+j*.032f;
                V on=mix(elbow,fore,z)+seamAxis*(width*(.0657f-.017f*z));
                line(on,on+f*.0043f,.00083f,a.coat*1.134f);
            }
        }
    }
}
inline void digit(V a,V m,V e,float size,M flesh,bool fine){
    rod(a,m,.0087f*size,.0077f*size,flesh,6,false);
    rod(m,e,.0079f*size,.0065f*size,flesh,6,false);
    if(fine)egg(m,{.0079f*size,.0079f*size,.0084f*size},flesh,X,Y,6,3);
    egg(e,{.0068f*size,.0067f*size,.0071f*size},flesh,X,Y,6,3);
}
inline void glove(const Member& a,const Player& p,int arm,Hand g) {
    float k=a.woman?.93f:1.f;
    V d=unit(g.dir),q=orth(g.across,d),u=unit(cross(d,q));
    float side=arm?1.f:-1.f;
    V wrist=g.hand-d*.033f;
    sleeve(a,p,arm,wrist);
    egg(g.hand,{.037f*k,.044f*k,.0242f*k},a.face,q,d,9,5);
    for(int j=0;j<4;++j){
        float w=(j-1.5f)*.015f*k,l=.056f-.0046f*std::abs(j-1.41f);
        V m=g.hand+q*w+d*(l*.96f)-u*(g.curl*.011f);
        V e=g.hand+q*w+d*(l*(1.37f-.52f*g.curl))-u*(g.curl*.039f);
        digit(g.hand+q*w+d*.024f,m,e,k,a.face,a.near);
    }
    digit(g.hand+q*(.026f*side),g.hand+q*(.043f*side)+d*.021f,
          g.hand+q*(.023f*side)+d*.043f-u*.019f,k*1.12f,a.face,a.near);
}
// The three little wooden phalanges are turned on a finer spindle than
// the palm. A rounded cap is fitted over each wire hinge. The last joint
// carries a dull thumbnail-sized fleck of old shellac.
inline void finger(const Member& a,V root,V low,V high,V pad,float radius,V across) {
    float r=radius;
    M skin=a.face;
    if(!a.near) {
        rod(root,low,r*1.091f,r*.987f,skin,7,false);
        rod(low,high,r*.988f,r*.88f,skin,7,false);
        rod(high,pad,r*.886f,r*.786f,skin,7,false);
    } else {
        // A continuous skin between the carved knuckles. The local frame is
        // transported so that the small oval of the nail stays on the back.
        V path[]={root,mix(root,low,.74f),mix(mix(root,low,.87f),mix(low,high,.11f),.51f),
                  mix(low,high,.227f),mix(low,high,.724f),
                  mix(mix(low,high,.896f),mix(high,pad,.157f),.456f),mix(high,pad,.33f),pad};
        constexpr float diameter[]={1.14f,1.063f,1.051f,.946f,.876f,.918f,.836f,.784f};
        V prev[7],lastNormals[7],side=across;
        for(int i=0;i<8;++i) {
            V tangent=unit(path[std::min(i+1,7)]-path[std::max(i-1,0)]);
            if(std::abs(dot(side,tangent))>.97f)side=std::abs(tangent.x)<.86f?X:Y;
            side=orth(side,tangent);
            V through=unit(cross(tangent,side)),ring[7],normals[7];
            for(int j=0;j<7;++j) {
                V normal=side*cosf(tau*j/7)+through*sinf(tau*j/7);
                normals[j]=normal;
                ring[j]=path[i]+normal*(r*diameter[i]);
            }
            if(i)for(int j=0;j<7;++j) {
                int k=(j+1)%7;M colour=skin*(i==2||i==5?.977f:1.f);
                smooth(prev[j],prev[k],ring[k],lastNormals[j],lastNormals[k],normals[k],colour);
                smooth(prev[j],ring[k],ring[j],lastNormals[j],normals[k],normals[j],colour);
            }
            for(int j=0;j<7;++j){prev[j]=ring[j];lastNormals[j]=normals[j];}
        }
    }
    egg(pad,{r*.794f,r*.779f,r*.838f},skin,X,Y,7,4);
    if(a.i==0||a.i==4||a.i==5) {
        V d=unit(pad-high),n=orth(across,d);
        egg(mix(high,pad,.71f)+n*(r*.782f),{r*.525f,r*.611f,r*.146f},
            color(skin,cuff,.275f),cross(d,n),d,7,3);
    }
}
struct Grasp {
    V palm,wrist,side;
};
inline Grasp frogHand(const Member&,const Fiddle& q) {
    if(q.bass) {
        V point=q.pluck+q.form.u*(.042f+.056f*q.snap)-q.form.l*(.059f+.026f*q.snap);
        return {point,point-q.form.l*.036f+q.form.f*.009f,q.form.u};
    }
    V D=q.horse,Up=q.stick,Side=unit(cross(D,Up));
    // The brass eye of the frog is on the public side of the bow.
    if(dot(Side,q.form.f)<0)Side=-Side;
    V palm=q.grip+Up*.022f-Side*.013f-D*.004f;
    return {palm,palm-D*.041f-Up*.006f-Side*.015f,Side};
}
inline Grasp neckHand(const Member&,const Fiddle& q) {
    V l=q.form.l,n=q.form.u,d=q.form.f;
    float width=.018f+q.scale*.048f;
    V base=q.at(0,.105f,q.station);
    V palm=base+l*width-n*(q.bass?.046f:.041f);
    V wrist=palm-n*(q.upright?.039f:.032f)-d*.033f-l*.009f;
    return {palm,wrist,l};
}
inline void pizzicato(const Member& a,const Player& p,const Fiddle& q) {
    Grasp hand=frogHand(a,q);
    V l=q.form.l,n=q.form.u,d=q.form.f;
    sleeve(a,p,0,hand.wrist,q.snap);
    V palm=hand.palm;
    rod(hand.wrist,palm,.026f,.031f,a.face,8,false);
    egg(palm,{.044f,.024f,.037f},a.face,l,n,10,5);
    for(int j=0;j<4;++j){
        V root=palm+l*.021f+d*(.021f-.013f*j);
        V end=q.pluck+n*(.0067f+.052f*q.snap)+l*(.002f-.033f*q.snap);
        if(j)end=palm+l*(.049f-.0031f*j)+d*(.018f-.016f*j)-n*.021f;
        V high=mix(root,end,.61f)+n*.008f+l*.012f;
        V mid=mix(root,high,.57f)+n*.004f;
        finger(a,root,mid,high,end,.009f,n);
    }
    finger(a,palm+d*.017f,palm+d*.039f+l*.013f,palm+d*.052f+l*.039f-n*.019f,
           q.pluck+d*.057f-l*.031f+n*.011f,.0103f,n);
}
inline void fiddleHands(const Member& a,const Player& p,const Fiddle& q,const Beat& b) {
    float k=a.woman?.93f:1.f;
    if(q.bass)pizzicato(a,p,q);
    else{
        V D=q.horse,Up=q.stick;
        Grasp frog=frogHand(a,q);
        V palm=frog.palm,Side=frog.side,wrist=frog.wrist;
        sleeve(a,p,0,wrist,b.pressure);
        rod(wrist,palm,.025f*k,.029f*k,a.face,9,false);
        egg(palm,{.043f*k,.0212f*k,.0313f*k},a.face,D,Up,11,6);
        // The little finger balances the butt. The index inclines down the
        // stick, and the two middle fingers fall on the face of the frog.
        constexpr float x0[]={-.025f,-.0074f,.0105f,.026f};
        constexpr float x1[]={-.030f,-.009f,.0094f,.034f};
        constexpr float x2[]={-.032f,-.013f,.0073f,.041f};
        constexpr float depth[]={.005f,-.009f,-.012f,-.002f};
        for(int j=0;j<4;++j) {
            float scale=(j==0?.84f:j==3?.96f:1.f)*k;
            float h0=(j==0?.0107f:.002f)-.0014f*j;
            V root=palm+D*(x0[j]*k)+Side*.009f;
            V p1=palm+D*(x1[j]*k)+Side*(.024f-.0018f*j)+Up*h0;
            V p2=q.grip+D*(x2[j]*k)+Side*(.0127f+.0038f*std::min(j,2))+Up*(.015f+h0*.45f);
            V tip=q.grip+D*(x2[j]*k+.0016f)+Up*depth[j]+Side*(j==0?.006f:.0093f);
            finger(a,root,p1,p2,tip,.0088f*scale,Side);
        }
        finger(a,palm-D*.016f-Side*.01f,palm-D*.022f-Side*.019f-Up*.018f,
                q.grip-D*.027f-Side*.019f-Up*.009f,q.grip-D*.011f-Side*.009f-Up*.01f,.0091f*k,-Side);

    }
    V l=q.form.l,n=q.form.u,d=q.form.f;
    Grasp neck=neckHand(a,q);
    V grip=neck.palm;
    sleeve(a,p,1,neck.wrist);
    rod(neck.wrist,grip,.025f*k,.03f*k,a.face,9,false);
    egg(grip,{.025f*k,.0295f*k,.042f*k},a.face,l,n,11,6);
    if(a.near)egg(grip+l*.002f+n*.0125f,{.0203f*k,.0207f*k,.0385f*k},a.face,l,n,10,5);
    // Keep the index nearest the scroll. A stopped finger comes down
    // perpendicular to the string, its neighbours are gently arched clear.
    int pressed=q.finger;
    for(int j=0;j<4;++j) {
        float span=(q.upright?.0228f:.0185f)*(1.5f-j);
        float s=span+(.0029f*sinf(2.14f*j+.68f));
        float raise=(j==pressed)?0.f:(.005f+.004f*std::abs(j-pressed)+.003f*sinf(b.note*3.14159f+.89f*j));
        float fingerScale=(j==3?.822f:j==0?.958f:1.f)*k;
        V end=q.strand(q.played,q.station+s/q.scale)+n*(.0066f*16.f/17.f+raise);
        V root=grip+d*(span*.804f)+n*.006f;
        V p1=grip+d*(span*1.084f)+l*(.009f-.0017f*j)+n*(.031f+.006f*sinf(j*1.48f));
        V p2=end+n*(.014f+.003f*sinf(j*1.22f))+l*(.013f+.0018f*j)+d*(.004f-.003f*j);
        finger(a,root,p1,p2,end,.00886f*fingerScale,n+l*.67f);
    }
    float reach=.022f+.038f*q.scale;
    V thumb=grip-l*reach;
    finger(a,grip-d*.017f,thumb-n*.007f-d*.015f,thumb-l*.019f+n*.006f+d*.006f,
           thumb-l*.024f+n*.023f+d*.017f,.0098f*k,-l);
}
} }
