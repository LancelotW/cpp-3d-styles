// Hand-turned profiles and pressed mouldings. All lengths are the full-size equivalents.
constexpr M mahogany{102,43,26,VARNISH},oak{143,80,46,WOOD},walnut{76,34,23,WOOD},darkOak{57,25,23,VARNISH};
constexpr M wine{115,24,49,VELVET},scarlet{144,29,40,VELVET},garnet{76,10,27,VELVET},plum{47,11,26,VELVET};
constexpr M gold{189,124,48,BRASS},oldGold{139,83,32,BRASS},leaf{218,160,73,BRASS},ebony{24,16,17,LACQUER};
constexpr M yellowBulb{255,178,80,LIGHT},ivoryBulb{255,211,140,LIGHT},bronze{101,63,31,BRASS};
constexpr M pages{231,210,170,PAPER},ink{42,22,21,MATTE};
void cuboid(V p,float w,float h,float d,M m){box(p,X*(w*.5f),Y*(h*.5f),Z*(d*.5f),m);}
void rodArc(V c,V r,V u,float a,float b,float w,M m,int n=18,int sides=5){
   V p=c+r*cosf(a)+u*sinf(a);
   for(int i=1;i<=n;i++){float t=blend(a,b,i/(float)n);V q=c+r*cosf(t)+u*sinf(t);
      if(sides<3)line(p,q,w,m);else rod(p,q,w,m,sides,false);p=q;}
}
void curve(V a,V b,V c,V d,float w,M m,int n=14,int sides=5){
   V prev=a;for(int i=1;i<=n;i++){float t=i/float(n),k=1-t;V next=a*(k*k*k)+b*(3*k*k*t)+c*(3*k*t*t)+d*(t*t*t);
   if(sides<3)line(prev,next,w,m);else rod(prev,next,w,m,sides,false);prev=next;}
}
void boss(V p,V normal,float r,float len,M m,int sides=10){
   rod(p,p+normal*(len*.32f),r,r*.94f,m,sides,false);
   rod(p+normal*(len*.32f),p+normal*len,r*.94f,r*.47f,m,sides,true);
}
void flower(V p,V x,V y,V front,float size,int n=8){
   for(int j=0;j<n;j++){
      float a=tau*j/n;V d=x*cosf(a)+y*sinf(a),u=y*cosf(a)-x*sinf(a);
      V base=p+d*(size*.18f),tip=p+d*size+front*(size*.08f),c=p+d*(size*.53f)+front*(size*.28f);
      float width=size*.255f;
      V l=p+d*(size*.68f)+u*width,r=p+d*(size*.68f)-u*width;
      tri(base,l,c,gold);tri(c,l,tip,leaf);tri(base,r,c,oldGold);tri(c,r,tip,gold);
   }
   boss(p,front,.238f*size,size*.29f,leaf,8);
}
void ornament(V p,V x,V y,float w,float h,bool intricate=false){
   V front=unit(cross(y,x));flower(p,x,y,front,h*.49f,9);
   for(int j:{-1,1}){
      V r=x*(j*w),u=y*h;
      curve(p+r*.048f,p+r*.224f+u*.081f,p+r*.31f+u*.45f,p+r*.46f+u*.32f,.016f,oldGold,12,4);
      curve(p+r*.46f+u*.32f,p+r*.57f+u*.22f,p+r*.38f-u*.02f,p+r*.372f+u*.19f,.012f,gold,10,4);
      curve(p+r*.105f,p+r*.207f-u*.49f,p+r*.372f-u*.48f,p+r*.389f-u*.17f,.014f,gold,11,4);
      if(intricate){
       for(int i=0;i<5;i++){
          V a=p+r*(.13f+.046f*i)+u*(.14f*sinf(i*.74f)-.03f);
          V l=a+u*(.23f-.032f*i)+r*.046f;V side=r*.019f;
          tri(a,l,a+side+u*.11f,gold);tri(a,l,a-side+u*.11f,oldGold);
       }
       flower(p+r*.36f-u*.19f,x,y,front,h*.158f,6);
      }
   }
}
void border(V p,V r,V u,V n,float w,float h,float thick,M m){
   for(int j:{-1,1}){
      box(p+r*(w*.5f*j),r*thick,u*(h*.5f),n*(thick*.7f),m);
      box(p+u*(h*.5f*j),r*(w*.5f+thick),u*thick,n*(thick*.7f),m);
   }
}
void mould(V p,V r,V u,V n,float w,float h,int detail=1){
   border(p,r,u,n,w,h,.063f,mahogany);
   border(p+n*.055f,r,u,n,w-.097f,h-.095f,.018f,gold);
   border(p+n*.039f,r,u,n,w-.198f,h-.20f,.021f,oldGold);
   if(detail)for(int i:{-1,1})for(int j:{-1,1})flower(p+r*(i*(w*.5f-.23f))+u*(j*(h*.5f-.23f))+n*.058f,r,u,n,.127f,7);
}
void lathe(V p,V up,V right,float scale,M m,std::initializer_list<std::pair<float,float>> profile,int sides=18){
   V a=p;float prevR=0;bool first=true;for(auto k:profile){
     V b=p+up*(k.first*scale);float r=k.second*scale;
     if(!first)rod(a,b,prevR,r,m,sides,false);
     a=b;prevR=r;first=false;
   }
   (void)right;
}
void lamp(V p,float s,bool bright=true){
   rod(p-Y*(.09f*s),p+Y*(.006f*s),.084f*s,.048f*s,oldGold,9);
   rod(p-Y*(.064f*s),p-Y*(.047f*s),.086f*s,leaf,9);
   rod(p-Y*(.018f*s),p+Y*(.024f*s),.048f*s,ebony,8);
   egg(p+Y*(.115f*s),V{.071f,.127f,.071f}*s,bright?ivoryBulb:yellowBulb,X,Y,10,7);
   egg(p+Y*(.177f*s),V{.046f,.07f,.044f}*s,M{255,225,155,LIGHT},X,Y,7,4);
}
void sconce(V p,V r,V n,float s,int arms=3){
   rod(p,p+n*(.133f*s),.171f*s,.093f*s,oldGold,12);
   V root=p+n*(.178f*s);
   for(int i=0;i<arms;i++){
       float x=(i-(arms-1)*.5f)*.291f;
       V a=root+r*(x*s)+n*((.24f-.16f*abs(x))*s)+Y*(s*(.43f-.41f*abs(x)));
       curve(root,root-Y*(.17f*s)+r*(x*s),a-Y*(.39f*s),a,.023f*s,gold,11,6);
       lamp(a,s*.81f,i%2==0);
   }
   egg(root-Y*(.174f*s),V{.061f,.118f,.062f}*s,gold,X,Y,8);
}
void crystal(V p,float l,float s){
    // Eight plates, their alternate faces silvered. The chips of direct lamp light in
    // the pendants scatter into tiny clear disks as the lens passes under the fixture.
    V a=p-Y*(l*.33f),b=p-Y*l;float rotation=p.z*3.7f+p.x*2.1f;
    rod(p,p-Y*(l*.132f),s*.177f,oldGold,5,false);
    V pr=p-Y*(.103f*l);
    for(int i=0;i<8;i++){
        float r=rotation+i*pi*.25f;
        V d=rad(r),e=rad(r+pi*.25f);
        V q=a+d*s,z=a+e*s;
        M c=(i%4==0)?M{217,163,105,LIGHT}:(i%4==1)?M{139,112,116,GLASS}:(i%4==2)?M{236,187,136,GLASS}:M{102,77,49,BRASS};
        tri(pr,z,q,c*.83f);tri(q,z,b,c);
        if(i==3||i==6)line(z,b,.0019f,ivoryBulb);
    }
}
void lustre(V p,float s,int n){
    rod(p+Y*(.37f*s),p+Y*5,.013f*s,bronze,7);
    for(int j=0;j<16;j++){
       V h=p+Y*(1.128f*s+.124f*j);
       rodArc(h,j%2?Z*.033f:X*.033f,Y*.081f,0,tau,.009f,oldGold,10,5);
    }
    lathe(p,Y,X,s,oldGold,{{-.26f,.03f},{-.17f,.103f},{-.09f,.096f},{0,.31f},{.077f,.373f},{.115f,.253f},{.24f,.075f},{.81f,.048f},{.89f,.216f},{.96f,.099f},{1.1f,.028f}},16);
    for(float h:{.022f,.083f,.889f})rod(p+Y*(h*s),p+Y*((h+.021f)*s),(h>.5f?.23f:.367f)*s,leaf,20,false);
    crystal(p-Y*(.233f*s),.299f*s,.051f*s);
    for(int i=0;i<n;i++){
       float t=tau*i/n+.19f;
       V r=rad(t),r2=rad(t+tau/n);
       V a=p+Y*(.47f*s)+r*(.793f*s),next=p+Y*(.47f*s)+r2*(.793f*s);
       curve(p+Y*(.06f*s),p+r*(1.15f*s)-Y*(.42f*s),a-r*(.173f*s)-Y*(.11f*s),a,.024f*s,gold,15,6);
       curve(p+Y*(.067f*s),p+r*(.84f*s)-Y*(.57f*s),p+r*(.67f*s)+Y*(.41f*s),a-Y*(.122f*s),.011f*s,leaf,16,5);
       lamp(a,s*1.04f,i%2==0);
       rod(a-Y*(.099f*s),a-Y*(.083f*s),.071f*s,.139f*s,gold,12);
       rodArc(a-Y*(.081f*s),X*(.137f*s),Z*(.137f*s),0,tau,.009f*s,leaf,20,6);
       V prev;
       for(int j=0;j<=16;j++){
          float q=j/16.f;
          V b=mix(p+Y*(.93f*s)+r*(.13f*s),a-Y*(.104f*s),q)-Y*(.225f*s*sinf(pi*q));
          if(j)line(prev,b,.006f*s,gold);
          if(j%2==1)egg(b,V{.018f,.024f,.019f}*s,j==3||j==13?M{144,100,52,LIGHT}:M{189,145,93,GLASS},X,Y,6,4);prev=b;
       }
       for(int j=0;j<=12;j++){
          float q=j/12.f;V b=mix(a,next,q)-Y*((.081f+.196f*sinf(pi*q))*s);
          if(j)rod(prev,b,.005f*s,gold,5,false);
          egg(b,V{.013f,.017f,.016f}*s,(j%4?M{197,156,118,GLASS}:M{179,128,66,LIGHT}),X,Y,6,4);
          if(j==3||j==6||j==9)crystal(b,.121f*s*(j==6?1.66f:1.f),.022f*s);
          prev=b;
       }
       V h=p+r*(.605f*s)-Y*(.102f*s);
       rod(h+Y*(.091f*s),h,.006f*s,gold,5);
       crystal(h,s*(.118f+.043f*(i%3)),.023f*s);
       crystal(a-Y*(.074f*s)+r*(.118f*s),.198f*s,.024f*s);
       if(i%2==0){
          rod(p+r*(.30f*s),p+r*(.345f*s)-Y*(.121f*s),.006f*s,oldGold,5);
          crystal(p+r*(.345f*s)-Y*(.121f*s),.241f*s,.03f*s);
       }
    }
}
