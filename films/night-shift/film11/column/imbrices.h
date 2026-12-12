#pragma once
// These are laid from the eave upwards. Each fired cover is a tapered,
// open half-pipe. Its wider lower end slips over the narrow end below.
// Height, diameter and overlap wander slightly along each line.
inline void rolls(Stage&g,V p,V along,V across,V up,float length,float radius,int seed,V tint,int detail,bool hollow){
    if(length<.062f)return;
    int sides=detail>=3?6:detail==2?4:3;
    int courses=std::max(1,int(length/.524f+.44f));
    float width=length/courses;
    V d=p;
    float bend=0.f;
    for(int j=0;j<courses;j++){
        float tone=h(seed,j,21),pitch=h(seed,j,91),wear=h(seed,j,41);
        float large=radius*(1.002f+.067f*wear),small=large*(.769f+.078f*pitch);
        float last=j+1==courses?0:(h(seed,j,281)-.5f)*.036f;
        float span=width+last-bend;
        float overlap=j==0?0:.029f+.037f*tone;
        V x=d-along*overlap+up*(.0023f+.005f*wear);
        V y=p+along*(width*(j+1)+last)+across*((h(seed,j,47)-.5f)*.019f);
        y+=up*(.004f+.003f*pitch);
        V base=tint*V(1.101f-.126f*wear,1.f+.164f*(wear-.5f),1.f+.259f*(wear-.5f));
        base*=.718f+.391f*tone+.121f*pitch;
        M cover(base,TILE,seed+j,1.f,span);
        M lip(base*(1.29f+.16f*pitch),TILE,seed+507+j,2.f);
        M dark(base*.157f,INTERIOR,seed,.77f);
        PN A{x-across*large,-across,0,0},B{y-across*small,-across,0,span};
        V t=x-across*(large*.698f)+along*.002f;
        for(int k=1;k<=sides;k++){
            float q=k/float(sides),phi=PI*q;V n=up*sinf(phi)-across*cosf(phi);
            V local=n+along*((large-small)/max(.024f,span));
            PN C{x+n*(large*(.963f+.067f*h(seed+k,j,37))),local,q,0};
            PN D{y+n*small,local,q,span};
            g.facet(A,B,C,cover);g.facet(C,B,D,cover);
            if(j==0&&hollow){
                V z=x+n*(large*.698f)+along*.002f;
                g.quad(A.p,C.p,z,t,lip);g.tri(x+along*.062f,t,z,dark);t=z;
            }else if(detail>=3||j==0){
                V a=A.p+(x-A.p)*.236f,b=C.p+(x-C.p)*.236f;
                g.quad(A.p,C.p,b,a,lip);
            }
            A=C;B=D;
        }
        d=y-up*(.004f+.003f*pitch);bend=last;
    }
}
inline void eaveStrip(Stage&g,V a,V b,V top,V up,int seed,float eave){
    V across=un(b-a);float w=len(b-a);
    int boards=max(1,int(w/1.98f));
    for(int k=0;k<boards;k++){
        float l=w/boards;
        V first=a+across*(l*k+.008f);
        V last=first+across*(l-.011f);
        M m(timber(seed+k)*(.82f+.32f*h(k,seed)),WOOD,seed+k);
        float h0=eave*(.923f+.101f*h(k,seed,729));
        g.quad(first-Y*.039f,last-Y*.039f,last-Y*h0,first-Y*h0,m);
        g.quad(first-Y*h0,last-Y*h0,last+top*.71f-Y*h0,first+top*.71f-Y*h0,m);
        if(k){
            V board=first-Y*.123f;
            g.block(board,across*.071f,Y*.169f,top*.113f,M(timber(seed+3),WOOD,seed));
        }
    }
    int pans=max(2,int(w/.356f));
    for(int k=0;k<pans;k++){
        float dx=w/pans;
        V start=a+across*(dx*k+.003f)-top*(.009f+.039f*h(k,seed,192));
        V end=start+across*(dx-.004f)-top*((h(k,seed,16)-.5f)*.022f);
        float thick=.031f+.013f*h(k,seed,44);
        V t=top*.133f-up*.003f;
        M earthen(slip(seed)*(.793f+.381f*h(k,seed,12)),TILE,k+seed);
        g.quad(start,end,end+t,start+t,earthen);
        earthen.c*=.714f;
        g.quad(start,end,end-up*thick,start-up*thick,earthen);
    }
}
