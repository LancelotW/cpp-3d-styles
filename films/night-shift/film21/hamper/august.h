#pragma once
inline float glint(V n,V s,float power){return powf(sat(n.dot(s)),power);}
V World::textiles(V n,const Fragment&g,V light,float direct,float rim,float fill)const{
 float d=g.uv.x,l=g.uv.y;
 int k=int(g.mat)-int(ROSSO);
 V dye=hex(spugna::dyes[k]),purl=hex(spugna::ivory);
 float fine=ss(.56f,2.89f,cam.f/g.dep);
 // Cotton loops spill a little way across the colour boundary.
 float tuft=noise(l*1.27f+18.26f,d*1.17f);
 float c=d+tuft*.71f+.15f*cosf(l*1.22f);
 float ivory=band(96,192,.36f,c)+ss(287.61f,288.39f,c);
 ivory+=band(19.5f,24.5f,.38f,c)+band(32.75f,35.25f,.36f,c);
 float selvage=ss(.903f,.972f,g.uv.z+tuft*.059f+.04f*noise(l*.055f,d*.21f));
 ivory=max(ivory,selvage*(.17f+.32f*ss(16,691,l)+.14f*noise(l*.061f,d*.12f)));
 float rib=ss(43.1f,40.f,c);
 V albedo=mix(dye,purl,sat(ivory));
 float tow=noise(.113f*l+17.3f,.187f*d);
 float nap=noise(.82f*l+.12f*d,.74f*d+.28f*tuft);
 // Each loop casts a short crescent into the one behind it.
 float a=frac(l*1.19f+nap*.49f+.28f*tow+.21f*sinf(d*2.41f))-.5f;
 float b=frac(d*.993f+.27f*tuft+.32f*nap+.1f*cosf(l*2.63f))-.5f;
 float pile=gauss((sqrtf(a*a+1.29f*b*b)-.315f)*9.2f);
 float loop=pile*(.33f-.83f*b);
 float comb=cosf(d*3.63f+.057f*l+1.31f*tow);
 float micro=.86f+.31f*nap+.195f*tuft+.28f*fine*(loop-.04f)+.138f*tow;
 micro=mix(micro,.886f+.073f*comb+.149f*nap+.12f*tuft,rib*.86f);
 float channel=1.f-.22f*gauss((c-10.8f)*.91f)-.17f*gauss((c-40.41f)*1.31f);
 float sewn=gauss((l-733.72f)*.72f)+.76f*gauss((l-727.1f)*.75f);
 float hemShade=gauss((l-739.67f)/4.9f);
 float daylight=ss(.36f,.94f,g.uv.z);
 float film=micro*channel*(1.f-.12f*sewn+.08f*hemShade+.03f*daylight);
 light+=V(.151f,.169f,.213f)*daylight*(.77f+.23f*fill);
 light+=V(.13f,.13f,.17f)*ss(.14f,.81f,n.y);
 float glancing=(.053f+.037f*fine*tuft)*rim*(.2f+.69f*direct+.23f*fill);
 V bloom=V(1.f,.94f,.81f)*glancing;
 V fiber=V(1.f,.83f,.62f)*(max(0.f,tuft*.46f+nap*.5f+.27f*loop)*.052f*direct);
 return (albedo*light*film+bloom+fiber)*g.ao;
}
V World::paperStock(V p,V n,const Fragment&g,V light,float direct)const{
 float u=g.uv.x,v=g.uv.y;
 float x=u*paper::width,y=v*paper::height;
 float edge=min(min(x,y),min(paper::width-x,paper::height-y));
 float tooth=noise(x*2.03f+.2f,y*1.86f);
 float fibers=noise(.23f*x+.23f*y,2.08f*y)+.53f*noise(x*3.5f,y*.42f-.19f*x);
 float oxide=noise(.059f*x,.077f*y);
 float a=x+.099f*tooth+.086f*noise(x*2.8f,y*.74f);
 float b=y+.091f*fibers+.046f*noise(x*1.36f,y*2.22f);
 float footprint=(float(stella::Press::W)/paper::width)*g.dep/cam.f;
 float lod=clamp(log2f(max(1.f,footprint*.72f)),0.f,float(stella::Press::levels-1)-.001f);
 int l=int(lod);V c=print.sample(a/paper::width,b/paper::height,l);
 if(!draft)c=mix(c,print.sample(a/paper::width,b/paper::height,l+1),lod-l);
 float ink=ss(.98f,.42f,c.x*.34f+c.y*.42f+c.z*.24f);
 float screen=cosf(x*8.82f+y*3.24f)*cosf(y*9.37f-x*2.6f);
 float fleck=ss(.396f,.54f,tooth+.15f*fibers+.061f*oxide);
 c=mix(c,hex(stella::linen),ink*fleck*.32f);
 float fray=.989f+.084f*tooth+.051f*fibers+.046f*oxide+ink*.04f*screen;
 float bruise=.17f*ss(2.03f,-.13f,edge)*(.6f+.7f*tooth);
 float glancing=pow5(1.f-sat(n.dot((cam.eye-p).unit())));
 V color=c*light*fray*(1.f-bruise)+V(1.f,.93f,.81f)*((.31f+.52f*ink)*glancing*.104f+.0015f*direct);
 if(fine){
   // The small reflected source catches the binder of the print. A
   // first flicker at the top of the fold dies away on its way to the
   // type. A little of it runs along the unprinted edge of the sheet.
   float travel=ss(0.f,61.f,f);
   float strip=gauss((p.x-.53f*p.y+248.f-492.f*travel)/111.f);
   float gleam=ss(1.45f,5.4f,glimmer(p,.79f));
   float intensity=strip*(.014f+.081f*gleam)*(.18f+.82f*ss(.74f,.44f,v));
   color+=V(.76f,1.f,.96f)*intensity*(.39f+.78f*ink);
 }
 return color;
}
V World::shade(const Fragment&g,int x,int y)const{
 if(g.mat==UNUSED)return hex(0x1d9da9);
 V p=g.p,v=(cam.eye-p).unit(),n=g.n.unit();
 if(n.dot(v)<0)n=-n;
 V c=g.col;
 float nv=sat(n.dot(v));
 V R=n*(2*nv)-v;
 if(g.mat==WATER){
   float ca=glimmer(p,.69f);
   float broad=sin(.034f*p.x+.017f*p.y+1.64f*t);
   float k=.32f+.41f*ss(-.73f,.16f,broad);
   V deep=mix(hex(0x068d9c),hex(0x31c7c3),k);
   float glint=::glint(R,sun,172.f)*3.7f;
   float reflection=gauss((R.y-.57f+.05f*sinf(.08f*p.x+3.34f*t))*7.32f);
   return deep*(.72f+.23f*ca)+V(.73f,1.f,.94f)*(.14f*reflection+.093f*max(0.f,ca-1.68f)+glint);
 }
 bool terry=(g.mat>=ROSSO&&g.mat<=BLU);
 bool reed=(g.mat>=REED&&g.mat<=RIM)||g.mat==STITCH;
 bool ink=(g.mat==COVER||g.mat==SHEET);
 float nl=n.dot(sun),nf=n.dot(fill),ne=ss(-.83f,.82f,n.z);
 float edge=powf(max(.0001f,1-nv),2.31f);
 float bias=ink?.74f:reed?.55f:.67f;
 float lit=nl>-.28f?key.visible(p+n*.31f,n,bias,ink?1.46f:reed?.89f:1.31f):0.f;
 float open=nf>-.4f?sky.visible(p+n*.9f,n,1.47f,3.13f):0.f;
 float ao=ink?.995f:contact(x,y,p,n);
 float far=ss(-171.f,253.f,p.y);
 float ca=glimmer(p,.65f);
 float full=shadePass(p);
 // Sun seen through an occasional field of moving water-light. The sun
 // itself stays on the same side in all three shots.
 float active=ss(-.55f,.51f,n.y*.52f+n.z*.36f-n.x*.43f);
 float pool=(.33f+.67f*active)*(.26f+.54f*(1.f-far)+.31f*(1-lit));
 float pass=0.f;
 if(fine){
    float slash=gauss((p.x-.56f*p.y+394.f-548.f*ss(-7.f,64.f,f))/126.f);
    pass=slash*(.13f+.18f*ss(.25f,3.3f,ca));
    pool+=.18f*slash;
 }
 float skybox=(.58f+.42f*open)*(.81f+.19f*ne);
 float soft=(terry?.15f:.048f);
 float cosine=sat((soft+nl)/(1+soft));
 float level=lit*cosine*full;
 V keyColor(1.08f,.958f,.77f);
 V poolblue(.21f,.88f,1.08f);
 V bounce=mix(V(.31f,.42f,.74f),V(.611f,.866f,1.039f),ne);
 V light=keyColor*((1.14f+pass)*level)+
   bounce*(.337f*skybox+.029f)*ao+V(1.f,.67f,.38f)*(.091f*ao*(.74f+.26f*sat(-n.z)))+
   poolblue*(pool*(.024f+.051f*ca));
 light*=.77f+.23f*ao;
 if(terry)return textiles(n,g,light,level,edge,open);
 if(g.mat==COVER){
   if(g.n.dot(v)>=0)return paperStock(p,n,g,light,level);
   float x=g.uv.x,y=g.uv.y;
   float back=.84f+.06f*noise(495*x,608*y);
   V paper=mix(hex(0xf6ddb4),hex(0x99c5ab),band(.025f,.034f,.002f,y));
   return paper*(light+V(.23f,.19f,.12f))*back;
 }
 if(g.mat==SHEET&&g.uv.z<1.5f){
    float y=g.uv.y;
    V paper=mix(hex(0xf5da9a),hex(0x178a90),band(.038f,.052f,.0017f,y));
    paper=mix(paper,hex(0xe8502b),band(.061f,.067f,.0017f,y));
    return paper*light;
 }
 if(g.mat==PILE)return c*light*(.92f*g.ao)+V(.054f,.047f,.04f)*level;
 if(reed){
   float u=g.uv.x,v=g.uv.y,w=g.uv.z;
   float t=noise(u*.147f,v*.086f+w);
   float streak=noise(.049f*u,w+v*2.22f+.33f*t);
   float spot=noise(.953f*u,w+.53f*v);
   float pore=gauss((v*1.23f+.77f*t+.14f*spot))*ss(.287f,.482f,streak+.26f*spot);
   float varnish=.93f+.19f*t+.23f*streak+.064f*spot-.36f*pore;
   float spec=glint(R,sun,24.f)*.39f+glint(R,fill,15.f)*.08f;
   V sunray=keyColor*(spec*lit*full*(.29f+.31f*streak));
   V reflected=V(.87f,.66f,.45f)*(.126f*edge*open);
   V cane=c*light*varnish+(sunray+reflected)*ao;
   return cane*g.ao;
 }
 if(g.mat==BRASS){
   float bloom=glint(R,sun,102.f)*4.1f+glint(R,sun,17.f)*.62f;
   float strip=gauss((R.z+.14f)/.15f);
   return (c*light*.77f+(c+V(.85f,.72f,.42f))*(bloom*lit+.26f*strip+.17f*edge))*g.ao;
 }
 if(g.mat==LEATHER){
   return (c*light*(.97f+.23f*noise(1.53f*p.x+.68f*p.y,1.12f*p.z))+
           V(.375f,.29f,.27f)*lit*glint(R,sun,22.f))*ao;
 }
 if(g.mat==ENAMEL||g.mat==TEAK||g.mat==RIBBON){
   V a=p.rot(5.7f*deg);
   float gr=fb(a.x*.017f,a.y*.37f+.71f*sinf(a.x*.034f));
   float nd=noise(a.x*.35f,a.y*1.21f);
   float crack=ss(.27f,.455f,gr+.21f*nd);
   c=mix(c,hex(0xc99a61),crack*.59f);
   return c*light*(.91f+.17f*gr+.092f*nd)+V(.932f,.87f,.76f)*(.14f*lit*glint(R,sun,39.f));
 }
 if(g.mat==PENNANT||g.mat==CORD){
   float weave=.88f+.18f*noise(g.uv.x*2.15f,g.uv.y*1.93f);
   return c*(light+keyColor*(.23f+.2f*abs(nl)))*weave;
 }
 return c*light*g.ao;
}
