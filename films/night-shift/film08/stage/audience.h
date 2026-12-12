// The cheap seats. A patron is built from the nape, as a puppeteer would dress it.
// Head swivels, back pitch, a separate jaw silhouette and cuffs at the end of each sleeve.
bool sphereInView(V c,float margin){
  V v=c-cam.o;float z=dot(v,cam.d)+margin;
  return z>.04f&&abs(dot(v,cam.r))<margin+z*.5f*cam.w/cam.lens&&abs(dot(v,cam.u))<margin+z*.5f*cam.h/cam.lens;
}
void audiencePatron(V p,V facing,int seed,bool loge,bool above){
  Dice g(seed);
  bool lady=g.p(.468f),bald=!lady&&g.p(.34f),beard=!lady&&g.p(.41f);
  float scale=g.f(.90f,1.105f);
  M skin=M{199,121,87,SKIN}*g.f(.78f,1.13f),ivory=M{226,206,166,LINEN};
  M coats[]={M{26,20,32,WOOL},M{33,28,39,WOOL},M{42,28,34,WOOL},M{30,25,35,WOOL}};
  M dress[]={M{74,20,40,VELVET},M{58,36,51,SILK},M{38,30,48,SILK},M{31,20,36,VELVET},M{125,65,35,VELVET},M{70,36,45,WOOL}};
  M hairColors[]={M{148,126,112,HAIR},M{200,184,152,HAIR},M{99,61,43,HAIR},M{58,36,32,HAIR},M{29,18,26,HAIR},M{44,24,21,HAIR},M{130,69,41,HAIR}};
  M cloth=lady?dress[g.i(0,5)]:coats[g.i(0,3)];
  M hair=hairColors[g.i(0,6)];
  bool pearls=lady&&g.p(.6f);
  float eyeLift=loge?g.f(-.279f,-.079f):g.f(.03f,.32f);
  float recentre=g.f(-.23f,.23f);
  float start=20.83f+g.f(.01f,.44f);
  float shush=cam.house&&random(seed,9)<(above?.68f:.33f)?step(start,start+g.f(.24f,.45f),cam.t):0;
  V toward=unit(V{6.6f,4.35f,-8.25f}-p);
  float clapStart=56.16f+g.f(.15f,.87f),end=60.89f-g.f(.02f,.31f);
  float applaud=step(clapStart,clapStart+.47f,cam.t)*(1-step(end-.33f,end+.18f,cam.t));
  float rate=g.f(2.06f,3.66f),phase=tau*((cam.t-clapStart)*rate+g.f());
  float pulse=.5f-.5f*cosf(phase);
  float turnWeight=cam.key==CURTAIN?g.f(.05f,.36f)*applaud:shush*g.f(.72f,.91f);
  V b=unit(V{facing.x,0,facing.z}),a=unit(cross(Y,b));
  float yaw=blend(recentre,std::clamp(atan2f(dot(toward,a),dot(toward,b)),-1.41f,1.41f),turnWeight);
  float pitch=blend(eyeLift,std::clamp(toward.y,-.34f,.44f),turnWeight);
  V front=unit(b*cosf(yaw)+a*sinf(yaw)+Y*pitch),right=unit(cross(Y,front)),up=cross(front,right);
  p+=Y*(.016f*sinf(cam.t*1.8f+seed)+.012f*applaud*cosf(phase))+
     b*(g.f(-.031f,.052f)+.026f*shush)+a*(.031f*turnWeight);
  V neck=p-Y*(.154f*scale),shoulders=neck-Y*.074f-b*.022f;
  int n=loge?13:8;
  V ct=shoulders-Y*.176f;
  egg(ct,V{.24f,.29f,.138f}*scale,cloth,a,Y,n,6);
  rod(neck-Y*.092f,p-Y*.085f,.067f,.064f,skin,8,false);
  if(!lady){
    rod(neck-Y*.033f,neck+Y*.009f,.096f,.076f,ivory,n);
    V tie=neck+b*.102f-Y*.043f;
    tri(tie-a*.089f,tie+a*.089f,tie-Y*.166f+b*.036f,ivory);
    for(int j:{-1,1}){
      V d=a*float(j);
      tri(tie+b*.022f,tie+d*.061f+Y*.027f+b*.029f,tie+d*.06f-Y*.028f+b*.025f,ebony);
      tri(tie+d*.078f,tie+d*.171f-Y*.049f,tie-Y*.227f+b*.045f,cloth*1.58f);
    }
    if(loge){
       M lapel=cloth*1.32f;lapel.kind=SILK;
       V centre=tie+b*.023f;
       for(int j:{-1,1}){
          V r=a*float(j);
          V collar=centre+r*.062f+Y*.063f;
          V joint=centre+r*.147f-Y*.044f-b*.026f;
          V notch=centre+r*.111f-Y*.054f;
          V peak=centre+r*.161f-Y*.066f-b*.021f;
          V base=centre-Y*.208f+b*.017f;
          tri(collar,joint,notch,lapel);tri(collar,notch,centre+r*.061f-Y*.013f,lapel);
          tri(base,notch,peak,lapel);tri(base,notch,centre+r*.062f-Y*.061f,lapel*.82f);
          line(notch,peak,.0024f,lapel*.71f);line(notch,base,.0023f,lapel*1.39f);
          tri(collar,centre+r*.06f-Y*.009f,centre+r*.029f+Y*.005f,ivory*.87f);
       }
       for(int k=0;k<3;k++)egg(centre+b*.009f-Y*(.054f+.047f*k),{.0057f,.0063f,.0042f},oldGold,a,Y,6,3);
       if(seed%4==2){
          V breast=centre-a*.134f-Y*.093f;
          tri(breast-a*.039f,breast+a*.027f,breast-Y*.019f+a*.032f,M{134,110,91,LINEN});
       }
    }
  }else{
    egg(neck-Y*.054f,V{.143f,.066f,.118f}*scale,skin,a,Y,9,4);
    if(loge){
       // A pressed flower at the neckline, without another bright highlight.
       V brooch=neck+b*.105f-a*.103f-Y*.091f;
       for(int k=0;k<7;k++){
          float t=k*tau/7;V r=a*cosf(t)+Y*sinf(t);
          egg(brooch+r*.019f,{.012f,.021f,.009f},M{107,40,44,VELVET}*(.85f+.35f*random(seed,k+802)),cross(b,r),r,6,3);
       }
       egg(brooch+b*.011f,{.011f,.011f,.009f},bronze,a,Y,7,4);
    }
    if(pearls){
      for(int j=0;j<13;j++){
        float t=tau*j/13;
        V pt=neck+(a*cosf(t)+b*sinf(t))*.116f-Y*(.034f+.025f*sinf(t));
        egg(pt,{.011f,.012f,.011f},ivory,a,Y,5,3);
      }
    }
  }
  float w=.114f*scale,h=.151f*scale,d=.127f*scale;
  if(loge){float ss=random(seed,17);w*=.917f+.174f*ss;h*=1.125f-.224f*ss;}
  if(!loge){w*=1.035f;h*=1.037f;}
  egg(p,{w,h,d},skin,right,up,n,7);
  V crown=p+up*(bald?.007f:.065f)-front*(bald?.058f:.021f);
  if(!bald)egg(crown,{w*1.088f,h*.759f,d*1.04f},hair,right,up,n,5);
  egg(p-front*.068f+up*.004f,{w*1.014f,h*(bald?.51f:.76f),d*.626f},hair,right,up,n,5);
  for(int j:{-1,1}){
    V r=right*float(j);
    V ear=p+r*(.964f*w)-up*.02f;
    egg(ear,{.021f,.04f,.026f},skin,right,up,6,4);
    if(pearls)egg(ear-up*.038f,{.01f,.014f,.011f},ivory,right,up,5,3);
    V temple=p+r*(w*.907f)+up*.045f-front*.02f;
    egg(temple,{.023f,h*(bald?.29f:.44f),.065f},hair,right,up,7,4);
    if(!bald){
       float side=seed%2?-j:j;
       V curl=p+r*((.434f+.147f*side)*w)+up*(h*(.735f+.163f*random(seed,154+j)))+front*(.394f*d);
       egg(curl,{w*(.69f-.155f*side),h*(.298f-.055f*side),d*.578f},hair*(j>0?.96f:1.12f),right+up*(.217f*j),up,9,5);
       if(loge){
          for(int k=0;k<5;k++){
             float t=k/4.f;
             V a=temple+up*(.014f+.037f*t)+r*.006f+front*.013f;
             V end=p+r*(w*.23f)+up*(h*(.83f+.227f*t))+front*(d*(.72f-.36f*t));
             curve(a,a+front*.052f+up*.049f,end+r*.045f+up*.03f,end,.009f+.001f*k,hair*(.811f+.274f*t),7,5);
          }
       }
    }
  }
  if(lady){
      V bun=p-front*g.f(.075f,.102f)+up*g.f(.10f,.154f);
      egg(bun,{.094f,.082f,.087f},hair*1.09f,right,up,n,5);
      rod(bun-right*.079f-up*.044f,bun+right*.111f+up*.041f,.004f,bronze,5);
      egg(bun+right*.108f+up*.04f,{.015f,.014f,.014f},pearls?ivory:gold,X,Y,5,4);
  }
  if(lady&&loge&&random(seed,44)>.45f){
     V stem=p+right*(w*.83f)+up*(h*.69f);
     V angle=unit(up+right*(.13f+.24f*random(seed,45)));
     for(int i=0;i<3;i++){
        V plume=unit(angle+right*((i-1)*.27f));
        V endpoint=stem+plume*(.105f+.061f*random(seed,50+i));
        rod(stem,endpoint,.006f,.002f,oldGold,5,false);
        V dir=unit(cross(front,plume));
        egg(mix(stem,endpoint,.68f),{.026f,.062f,.021f},i==1?plum:wine*.83f,dir,plume,7,5);
     }
     egg(stem+front*.014f,{.025f,.023f,.022f},gold,right,up,7,4);
  }
  if(loge||cam.house){
    V nose=p+front*(d*1.15f)-up*.027f;
    V cheek=p+front*(d*.898f);
    tri(cheek+up*.047f,cheek-right*.028f-up*.036f,nose,skin);
    tri(cheek+up*.047f,cheek+right*.028f-up*.036f,nose,skin*.94f);
    tri(cheek-right*.028f-up*.036f,cheek+right*.028f-up*.036f,nose,skin*.65f);
    bool glasses=loge&&g.p(.36f);
    for(int j:{-1,1}){
       V r=right*float(j);V eye=cheek+r*(.395f*w)+up*.012f;
       egg(eye,{.022f,.009f,.011f},ivory,right,up,6,3);
       egg(eye+front*.0099f,{.009f,.01f,.006f},ebony,right,up,6,3);
       rod(eye-r*.019f+up*.019f,eye+r*.028f+up*.024f,.006f,hair,5,false);
       if(glasses)rodArc(eye+front*.022f,right*.036f,up*.03f,0,tau,.003f,oldGold,11,0);
       if(beard)egg(cheek+r*.022f-up*.051f,{.036f,.017f,.02f},hair,right-up*(j*.28f),up,7,4);
    }
    if(!beard)line(cheek-right*.028f-up*.06f,cheek+right*.028f-up*.06f,.005f,M{82,30,26,SKIN});
    if(glasses)line(cheek-right*.02f+up*.016f+front*.026f,cheek+right*.02f+up*.016f+front*.026f,.003f,oldGold);
    if(beard&&g.p(.5f))egg(p+front*.067f-up*.126f,{.064f,.064f,.048f},hair,right,up,8,5);
  }
  if(loge&&seed==1250){
    V centre=neck+b*.218f-Y*.021f+a*.014f;
    rod(centre-a*.063f,centre+a*.063f,.008f,gold,6);
    for(int j:{-1,1}){
       V k=centre+a*(j*.043f);
       rod(k-b*.028f,k+b*.043f,.026f,.038f,ebony,8);
       rod(k+b*.039f,k+b*.052f,.041f,gold,9);
       rod(k+b*.051f,k+b*.055f,.032f,M{40,31,37,GLASS},9);
    }
    V h=centre+a*.082f-Y*.061f;
    rod(centre+a*.059f,h-Y*.061f,.007f,gold,6);
    egg(h,{.035f,.044f,.036f},skin,a,Y,7,5);
    for(int k=0;k<3;k++){
       V v=h+b*.024f+a*(.013f-.005f*k)+Y*(.024f-.016f*k);
       rod(v,v-a*.036f-Y*.005f,.0074f,skin,6,false);
    }
  }
  float lift=g.f(.045f,.204f)+.016f*sinf(phase)*applaud,side=g.f(-.13f,.13f);
  for(int j:{-1,1}){
     V r=a*float(j),joint=shoulders+r*(.195f*scale);
     V elbow=joint-Y*(.249f-.104f*applaud)+b*(.115f+.095f*applaud)+r*(.028f+.032f*pulse*applaud);
     V hands=mix(shoulders-Y*.365f+b*(loge?.227f:.311f)+r*.076f,
           shoulders+Y*(lift+j*.024f)+a*side+b*.345f+r*(.023f+.102f*pulse),applaud);
     bool spectacles=loge&&seed==1250&&j>0;
     if(spectacles){
        hands=neck+b*.218f-Y*.082f+a*.096f;
        elbow=joint-Y*.209f+b*.167f;
     }
     V dir=unit(hands-elbow);V wrist=hands-dir*(spectacles?.035f:.063f);
     M mitts=lady&&seed%3?ivory:skin;
     if(loge){
        if(lady){
           egg(joint-a*(.007f*j),{.076f,.071f,.076f},cloth,a,Y,9,6);
           egg(joint-Y*.038f,{.081f,.067f,.093f},cloth*1.12f,a,Y,9,5);
        }else{
           V roll=shoulders+(r*.127f-Y*.027f)*scale;
           egg(roll,V{.141f,.092f,.115f}*scale,cloth,unit(r-Y*.34f),Y,11,6);
        }
     }
     rod(joint,elbow,.069f,.052f,cloth,7);
     rod(elbow,wrist,.056f,.038f,cloth,7);
     rod(wrist-dir*.014f,wrist+dir*.016f,.041f,ivory,6);
     if(spectacles)continue;
     egg(hands,{.026f,.083f,.041f},mitts,r,unit(dir+Y*.33f),7,4);
     rod(hands-b*.011f-dir*.035f,hands+Y*.016f-b*.046f,.014f,mitts,5);
  }
}
void stalls(){
   layer=FACES;
   cuboid({0,-1.36f,-6.69f},20,.19f,10.9f,garnet*.45f);
   for(int row=0;row<10;row++){
     float z=-2.53f-row*.884f,rise=row*.098f;
     cuboid({0,-1.376f+rise,z},15.7f,.24f,.89f,darkOak);
     for(int i=-11;i<=11;i++){
       float x=i*.617f+(row%2?.3f:0);
       if(abs(x)>6.64f||(abs(x)>3.11f&&abs(x)<3.85f))continue;
       int seed=row*197+i*145+6943;
       V c={x,.014f+rise+.097f*(random(seed,5)-.5f),z+.012f*x*x};
       if(!sphereInView(c-Y*.277f,.91f))continue;
       V forward=unit(V{-x*.043f,0,1}),r=cross(Y,forward);
       V back=c-forward*.204f-Y*.527f;
       box(back,r*.273f,Y*.331f,forward*.039f,mahogany);
       egg(back+Y*.071f,{.252f,.316f,.058f},wine*.79f,r,Y,8,5);
       for(int j:{-1,1}){
          V edge=back+r*(.236f*j);rod(edge-Y*.368f,edge+Y*.295f,.018f,oldGold,5,false);
          egg(edge+Y*.285f,{.026f,.033f,.026f},bronze,r,Y,6,3);
       }
       if(random(seed,4)<.037f)continue;
       audiencePatron(c,forward,seed,false,false);
     }
   }
   layer=HALL;
}
