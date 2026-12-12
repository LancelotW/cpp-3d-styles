#pragma once
// The terminal clusters have a common crown, while the attachment point,
// height and crooked spread of the four or five structural boughs differ.
// Fine particles are grown in crossed planes in three dimensions.
inline void conifer(Stage&g,V p,V e,V green,int seed,int count,float rise){
    RNG r(key(seed,913));
    float spin=r(-PI,PI);
    for(int i=0;i<count;i++){
        float a=i*2.399963f+spin+r(-.41f,.39f),k=r(-.88f,.978f);
        V d=horizon(a)*sqrtf(max(.01f,1-k*k))+Y*k;
        V v=horizon(a+PI*.5f),n=cross(d,v);
        V center=p+d*e*r(.411f,.996f);
        V dir=un(d+Y*rise+v*r(-.42f,.56f));
        V along=e*dir*r(.347f,.674f);
        V across=e*un(v+n*r(-.91f,.914f))*r(.254f,.527f);
        V up=un(dir+Y*.281f);
        V chord=un(across),bump=un(along)*min(.064f,.124f*len(e));
        PN A{center-along,un(up*.77f-Y*.387f),.5f,0};
        PN B{center+across+bump,un(up+chord*.529f),1,.49f};
        PN C{center+along+bump,un(up+dir*.71f),.5f,1};
        PN D{center-across+bump,un(up-chord*.528f),0,.49f};
        V col=green*r(.612f,1.214f)*(.846f+.296f*sat(d.y+.37f));
        M m(col,TWIG,seed+i*109,3.f);
        g.facet(A,B,C,m);g.facet(C,D,A,m);
    }
}
inline void cypress(Stage&g,V foot,float H,int id,int lod=1){
    RNG r(key(id,13));V lean=V(r(-.048f,.037f),0,r(-.034f,.023f))*H;
    V F=foot-Y*.281f;
    M bark(timber(id),TRUNK,id);V color=rgb(52,71,43)*r(.69f,1.219f);
    g.cyl(F,F+Y*H*.77f+lean*.36f,H*.018f,bark,lod?7:4,H*.0051f,false);
    float trim=r(.77f,1.139f);
    int n=lod?18:9;
    for(int i=0;i<n;i++){
        float a=i/float(n),q=i*2.399963f;
        float f=.147f+.819f*a;
        float radius=H*trim*(.029f+.061f*powf(max(.001f,sinf(PI*a)),.671f))*(1.19f-.69f*a);
        float high=H*r(.103f,.177f)*(1-.629f*a*a);
        V p=F+Y*(H*f)+lean*a*a;
        p+=breeze(g,p,H*.0028f*a);
        p+=horizon(q)*radius*.149f;
        V green=color*r(.624f,1.063f);
        if(lod)g.oval(p,X*radius*.71f,Y*high*.91f,Z*radius*.71f,M(green*.497f,LEAF,id),5,3);
        V e(radius,high,radius);
        conifer(g,p,e,green,id*71+i,lod==2?36:lod?17:5,1.43f);
        if(lod==2&&i<17){
            for(int j=0;j<3;j++){
                V side=horizon((j+.13f)*TAU/3+q);
                V a=p+side*radius*r(.61f,1.039f)+Y*high*r(-.511f,.271f);
                conifer(g,a,e*.596f,green*.944f,id*213+131*i+j,13,1.34f);
            }
        }
    }
}
inline void pine(Stage&g,V foot,float H,int id,int lod=1){
    RNG r(key(id,75));
    V tilt=V(r(-.166f,.153f),0,r(-.113f,.135f))*H;
    M bark(rgb(99,75,53)*r(.673f,1.16f),TRUNK,id);
    V a=foot-Y*.3f,b=foot+Y*(H*.316f)+tilt*.287f,c=foot+Y*(H*.649f)+tilt*.752f;
    float spread=r(.319f,.487f);
    float wobble=h(id,37)*TAU;
    float volume=r(.872f,1.147f);
    int limbs=lod?6:4;
    auto branch=[&](V p,V q,V elbow,float r,float t){
        if(!lod){g.wire(p,q,H*(r+t),bark);return;}
        g.cyl(p,elbow,H*r,bark,6,H*mix(r,t,.621f),false);
        g.cyl(elbow,q,H*mix(r,t,.573f),bark,6,H*t,false);
    };
    branch(a,b,mix(a,b,.514f)+horizon(wobble)*H*.009f,.026f,.0171f);
    branch(b,c,mix(b,c,.479f)+horizon(wobble+.7f)*H*.017f,.0174f,.0091f);
    for(int i=0;i<limbs;i++){
        float angle=i*TAU/limbs+wobble+r(-.293f,.262f);
        V side=horizon(angle),lateral=horizon(angle+PI*.5f);
        V crotch=mix(b,c,r(.472f,.961f));
        V crown=c+side*(spread*r(.39f,.764f)*H)+Y*(H*r(.033f,.133f));
        V mid=mix(crotch,crown,.473f)+side*(H*.039f)+lateral*(H*r(-.048f,.041f))-Y*(H*r(.026f,.044f));
        branch(crotch,crown,mid,r(.0098f,.0133f),.0051f);
        int forks=lod?3:2;
        for(int k=0;k<forks;k++){
            float alpha=r(-.181f,.241f)+angle+(k-1)*.427f;
            float t=k==0?r(.063f,.547f):r(.677f,1.14f);
            V spring=k==0?mid:crown;
            V leaf=c+horizon(alpha)*(spread*t*H)+Y*(H*(.329f-.129f*t*t+r(-.063f,.067f)));
            leaf+=tilt*.296f;
            V woodtop=leaf-Y*.074f*H;
            V e=mix(spring,woodtop,.673f)-Y*(r(.039f,.097f)*H)+lateral*r(-.039f,.039f)*H;
            branch(spring,woodtop,e,.0051f,.00173f);
            V f=leaf+breeze(g,leaf,H*.0044f);
            V colour=rgb(68,87,48)*r(.724f,1.171f);
            V extent=V(r(.116f,.207f),r(.061f,.124f)*volume,r(.134f,.213f))*H;
            if(lod)g.oval(f,X*extent.x*.81f,Y*extent.y*.76f,Z*extent.z*.79f,M(colour*.547f,TWIG,id),7,4);
            conifer(g,f,extent*1.16f,colour,id*73+i*9+k,lod?61:21,.42f);
            if(lod>=2){
                for(int j=0;j<9;j++){
                    V dir=horizon(j*2.3999632f)*r(.387f,1.039f)+Y*r(-.45f,.716f);
                    V p=f+extent*dir;
                    V root=mix(woodtop,e,r(.038f,.433f));
                    if(j%3==1)g.wire(root,p-Y*extent.y*.215f,.0027f*H,bark);
                    conifer(g,p,extent*r(.269f,.443f),colour*r(.716f,1.197f),id*513+i*37+k*11+j,23,.278f);
                }
            }
        }
    }
}
