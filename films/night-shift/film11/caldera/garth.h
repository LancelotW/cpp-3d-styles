#pragma once
namespace capua {
inline void clayPot(Stage&g,V p,int seed,float H,float R){
    M rim(rgb(174,103,64),POTTERY,seed);
    M belly(rgb(184,112,71),POTTERY,seed+1);
    M earth(rgb(71,55,37),SOIL,seed);
    V pattern[]={{0,.58f,0},{.067f,.631f,0},{.134f,.611f,0},{.413f,.839f,0},{.738f,.956f,0},
        {.81f,.928f,0},{.843f,1.027f,0},{.942f,1.049f,0},{1,.991f,0},{1,.941f,0},{.763f,.86f,0}};
    for(int j=1;j<int(std::size(pattern));j++){
        V a=pattern[j-1],b=pattern[j];
        g.cyl(p+Y*(a.x*H),p+Y*(b.x*H),R*a.y,j>=6?rim:belly,31,R*b.y,false);
    }
    g.cyl(p+Y*H*.754f,p+Y*H*.837f,R*.883f,earth,23);
    g.foot(p,R*.86f,.818f,H*.231f);
    V root=p+Y*H*.842f;
    for(int n=0;n<37;n++){
        RNG r(key(seed,n,57));float a=n*2.399963f;
        V out=horizon(a),side=horizon(a+PI*.5f);
        float extent=r(.69f,1.57f);
        V b=root+out*R*r(.171f,.673f),a0=b;
        V tip=b+Y*H*r(.378f,1.314f)+out*(R*extent);
        V bend=Y*H*r(.038f,.146f)+side*(R*r(-.19f,.271f));
        auto point=[&](float u){return mix(a0,tip,u)+bend*(4*u*(1-u))+breeze(g,tip,.0174f*u*u);};
        M leaf0((n%3==0?rgb(91,112,49):rgb(83,97,46))*r(.748f,1.22f),LEAF,seed+n);
        M herb(rgb(87,94,41),TRUNK,seed+n);
        float phase=r(-1,1);
        for(int k=1;k<=10;k++){
            float u=k*.1f;
            V end=point(u);
            g.wire(b,end,.0031f,herb);
            V axis=un(end-b);
            V e=ortho(axis),v=cross(e,axis);
            for(int sign:{-1,1}){
                float phi=phase+1.521f*k;
                V away=(e*cosf(phi)+v*sinf(phi))*sign;
                float span=r(.033f,.071f)*(1-.29f*u);
                V pole=b+un(away+axis*r(.41f,1.41f))*span;
                V pad=un(cross(pole-b,axis))*span*r(.218f,.342f);
                V middle=mix(pole,b,.518f)+Y*.0067f;
                g.tri(b,middle-pad,pole,leaf0);
                leaf0.c*=.841f;g.tri(b,middle+pad,pole,leaf0);leaf0.c*=1/.841f;
            }
            b=end;
        }
        if(r.test(.179f)){
            V bud=point(1.036f);
            for(int k=0;k<5;k++){
                V flower=bud+horizon(k*2.33f)*.009f-Y*(k*.004f);
                g.ell(flower,V(.006f,.009f,.006f),M(rgb(190,164,137)*r(.87f,1.19f),LEAF,k),5);
            }
        }
    }
}
inline void coping(Stage&g,const Plane&court){
    RNG r(19715);M m(rgb(184,161,126),MARBLE,173);
    M worn(rgb(144,116,84),ROCK,881);
    float w=8.837f,h=.147f,left=-5.834f;
    float height=1.286f;
    for(int i=0;i<8;i++){
        float width=i==7?w:r(.886f,1.217f);
        width=max(.172f,min(width,w-.023f*(7-i)));
        float x=left+width*.5f;
        float y=height+r(-.0031f,.0037f);
        m.c=rgb(199,183,150)*r(.938f,1.061f);m.seed=174+i;
        court.block(g,x,y,2.017f,width-.0041f,h,.458f,m);
        court.block(g,x,y-.033f,1.791f,width+.001f,.041f,.036f,m);
        for(int j=0;j<9;j++){
            float offset=r(-.49f,.49f)*width,s=r(.008f,.037f);
            V p=court.at(x+offset,y+h*.492f,1.786f);
            g.tri(p-X*(s*.76f),p+X*(s*.87f),p-Y*r(.0061f,.018f),worn);
        }
        left+=width;w-=width;
    }
    V foot=court.at(2.511f,1.361f,2.007f);
    clayPot(g,foot,1443,.267f,.187f);
    M clay(rgb(173,106,61),POTTERY,3461);
    M stalk(rgb(139,116,62),TRUNK,317);
    for(int i=0;i<82;i++){
        V p=foot+X*r(-1.76f,.241f)+Z*r(-.211f,.19f)+Y*r(-.0036f,.003f);
        float rad=r(.0018f,.0094f);
        g.tri(p-X*rad,p+Z*rad,p+X*rad+Y*rad*.759f,i%7==0?clay:worn);
    }
    for(int i=0;i<4;i++){
        V a=foot-X*(.271f+i*.06f)+Z*r(-.091f,.119f);
        V q=a-X*r(.068f,.287f)+Z*r(-.034f,.062f);
        g.cyl(a,q,.0024f,stalk,5);
        for(int j=0;j<5;j++){
            V p=mix(a,q,(j+.16f)/5.f),end=p-X*r(.024f,.071f)+Z*((j%2?1:-1)*.034f)+Y*.008f;
            V side=un(cross(end-p,Y))*.011f;
            g.quad(p,mix(p,end,.538f)+side,end,mix(p,end,.36f)-side,M(rgb(93,103,54),LEAF,i));
        }
    }
}
}
