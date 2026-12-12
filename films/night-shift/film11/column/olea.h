#pragma once
// Twisted field olives with one and two year growth. A pair of leaves
// opens on opposite sides of the twig. A turn exposes the pale reverse.
inline void silver(Texel&t){
    float a=noise(t.p.x*266.11f+t.p.z*163.77f,t.p.y*244.6f,t.m.seed);
    float dry=ss(.61f,.894f,a+.083f*h(t.m.seed,174));
    float rim=ss(.711f,.071f,abs(t.u-.5f)*2);
    t.c=mix(t.c,rgb(143,132,76),dry*.281f);
    t.c*=.914f+.196f*rim+.19f*(a-.5f);
    t.rough=.484f;t.thin=.312f;
}
inline void oliveBark(Texel&t){
    float a=fb(t.u*25.41f,t.v*2.83f,t.m.seed);
    float grain=fb(t.u*71.119f+a*1.823f,t.v*7.719f,t.m.seed+127);
    float moss=ss(.658f,.816f,grain+.069f*a);
    t.c=mix(t.c,rgb(147,141,94),moss*.636f);
    t.c*=.621f+.444f*grain+.32f*a;
    t.n+=V(a-.5f,grain-.5f,grain-.5f)*.157f;
}
inline void bough(Stage&g,V a,V b,V curve,float R,float tip,M m,int rings,int sides){
    V axis=un(b-a),side=ortho(axis),up=cross(side,axis);
    auto center=[&](float u){return mix(a,b,u)+curve*(u*(1-u)*4);};
    auto ring=[&](float u,float t){
        float angle=t*TAU;
        V out=side*cosf(angle)+up*sinf(angle);
        float growth=1.f+.059f*cosf(4.f*angle+3.41f*u)+.091f*sinf(angle*3.1f+2.87f*u);
        V n0=un((side*-sinf(angle)+up*cosf(angle)));
        V n=un(cross(n0,center(u+.003f)-center(u-.003f)));
        return PN{center(u)+out*(growth*mix(R,tip,u)),n,t,u};
    };
    for(int k=0;k<rings;k++){
        float a=k/float(rings),b=(k+1.f)/rings;
        PN p=ring(a,0),q=ring(b,0);
        for(int j=1;j<=sides;j++){
            float t=j/float(sides);
            PN P=ring(a,t),Q=ring(b,t);
            g.facet(p,q,P,m);g.facet(q,Q,P,m);
            p=P;q=Q;
        }
    }
}
inline void knifeLeaf(Stage&g,V p,V d,V side,float size,V pigment,int id,bool near){
    V right=un(side-d*dot(side,d));V up=un(cross(right,d));
    V air=breeze(g,p,.0071f);
    V tip=p+d*size+air+Y*(size*(-.029f-.123f*h(id,9)));
    float camber=(.063f+.118f*h(id,3))*size;
    float width=(.094f+.069f*h(id,62))*size;
    V mid=mix(p,tip,.471f)+up*camber;
    V p0=mid-right*width-up*.021f*size,p1=mid+right*width-up*.024f*size;
    M m(pigment,LEAF,id,0,0,near?silver:nullptr);
    PN root{p,un(up-d*.124f),.5f,0},end{tip,un(up+d*.271f),.5f,1};
    PN L{p0,un(up-right*.356f),0,.47f},R{p1,un(up+right*.356f),1,.47f};
    if(near){
        PN K{mid+up*.015f*size,up,.5f,.47f};
        g.facet(root,L,K,m);g.facet(root,K,R,m);g.facet(end,K,L,m);g.facet(end,R,K,m);
    }else{g.facet(root,L,R,m);g.facet(end,R,L,m);}
}
inline void oliveSpray(Stage&g,V root,V to,V side,int id,int count,bool heavy){
    RNG r(key(id,13347));
    V D=un(to-root);
    V bend=side*r(-.096f,.079f)+Y*r(-.091f,.034f);
    V s=ortho(D),t=cross(s,D);
    auto branch=[&](float u){return mix(root,to,u)+bend*(u*(1-u)*4);};
    M bark(rgb(112,94,55),TRUNK,id);
    for(int k=0;k<4;k++){
        float a=k*.25f,b=a+.25f;
        V p=branch(a),q=branch(b);
        g.wire(p,q,mix(.0081f,.0021f,a),bark);
    }
    float angle=r(-PI,PI);
    for(int i=0;i<count;i++){
        float u=(i+.61f)/count;
        float azim=angle+PI*.489f*i+r(-.193f,.17f);
        V axis=un(branch(u+.007f)-branch(u-.007f));
        V across=s*cosf(azim)+t*sinf(azim);
        float length=r(.066f,.132f)*(1-.41f*ss(.691f,1.f,u));
        for(float sign:{-1.f,1.f}){
            float v=u+sign*.0091f;
            V p=branch(v);
            V dir=un(across*sign+axis*r(.67f,1.731f)+V(.083f*sinf(2.761f*g.s+p.x),r(-.56f,.13f),r(-.14f,.26f)));
            V edge=un(cross(dir,axis)+Y*r(-.219f,.161f));
            float reverse=sat(.29f+r(-.349f,.591f)+.23f*dir.y);
            V green=mix(rgb(69,93,45),rgb(167,175,132),sq(reverse))*r(.741f,1.197f);
            knifeLeaf(g,p,dir,edge,length*r(.83f,1.16f),green,id+179*i+int(sign),heavy);
        }
        if(i==3&&r.test(.24f)){
            V p=branch(u),q=p+across*.013f-Y*.032f;
            g.wire(p,q,.0018f,bark);
            V colour=r.test(.36f)?rgb(59,48,48):rgb(91,99,41);
            g.oval(q,X*.011f,Y*.015f,Z*.01f,M(colour,POTTERY,id),6,4);
        }
    }
}
inline void detailedOlive(Stage&g,V root,V split,float H,int id){
    M trunk(rgb(119,101,82),TRUNK,id,0,0,oliveBark);
    V lean=horizon(5.48f*h(id,36))*H*.034f;
    bough(g,root-Y*.271f,split,lean,.0374f*H,.0248f*H,trunk,6,9);
    for(int i=0;i<9;i++){
        RNG r(key(i,id,136));
        float a=i*2.399963f+r(-.491f,.388f);
        V right=horizon(a),side=horizon(a+PI*.5f);
        V end=root+right*(r(.213f,.463f)*H)+Y*(r(.648f,1.017f)*H);
        V elbow=mix(split,end,r(.376f,.674f))+side*(r(-.116f,.148f)*H);
        V crook=side*(r(-.043f,.051f)*H)+right*(r(-.039f,.03f)*H);
        V upper=end+breeze(g,end,H*.0041f);
        bough(g,split,elbow,crook,.021f*H,.0124f*H,trunk,4,7);
        V outer=right*(r(-.043f,.027f)*H)-Y*(r(-.013f,.049f)*H);
        bough(g,elbow,upper,outer,.0128f*H,.00128f*H,trunk,5,6);
        auto fork=[&](float t){return mix(elbow,upper,t)+outer*(t*(1-t)*4);};
        for(int j=0;j<10;j++){
            RNG b(key(i*59+j,id,7644));
            float u=(j+.4981f)/10.f;
            V start=fork(.152f+.842f*u);
            V grow=horizon(j*2.399963f+a+b(-.58f,.37f));
            V shoot=start+grow*(b(.128f,.288f)*H)+Y*(b(-.059f,.209f)*H)+right*(H*.077f);
            shoot+=breeze(g,shoot,H*.013f);
            V bend=Y*H*b(-.093f,.037f)+side*(b(-.039f,.046f)*H);
            bough(g,start,shoot,bend,H*.00421f,H*.000379f,trunk,4,5);
            for(int k=0;k<6;k++){
                float v=.17f+.82f*(k+b(.13f,.747f))/6.f;
                V p=mix(start,shoot,v)+bend*(4*v*(1-v));
                V tangent=un(shoot-start+bend*(4-8*v));
                V axis=un(tangent+side*b(-1.49f,1.584f)+Y*b(-.97f,.938f));
                V q=p+axis*b(.316f,.611f)+Y*.08f;
                q+=breeze(g,q,.044f);
                bool hero=H<5.66f&&g.shot==TREE;
                int leaves=7+b.i(4);
                if(g.visible(p,.891f)||hero)oliveSpray(g,p,q,side,id*11773+1031*i+47*j+k,leaves,hero);
            }
        }
    }
}
