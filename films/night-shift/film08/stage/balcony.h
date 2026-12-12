// The two gloves never have a body, even in the reverse. They ride just proud of the padded rail.
void farSweet(V p,V r,V n){
  layer=SOLOIST;
  M glove{241,228,206,SILK},pearl{247,228,191,IVORY};
  for(int j:{-1,1}){
     V x=r*float(j);
     V wrist=p+x*.158f-Y*.152f-n*.048f;
     V knuckle=p+x*.086f-Y*.029f-n*.014f;
     rod(wrist-Y*.094f-n*.067f,wrist,.051f,.042f,glove,10);
     rod(wrist,knuckle,.037f,.048f,glove,10);
     V u=unit(knuckle-wrist);
     egg(mix(wrist,knuckle,.68f),{.057f,.076f,.045f},glove,x,u,13,8);
     if(j>0)for(int i=0;i<14;i++){
       V rad=(unit(x+Y*.68f)*cosf(tau*i/14)+n*sinf(tau*i/14));
       egg(wrist+rad*.046f,{.011f,.011f,.011f},pearl,x,Y,6,4);
     }
     for(int k=0;k<4;k++){
       V a=knuckle-Y*(.021f*k)+x*(.013f*k);
       V b=a-x*(.043f-.002f*k)+Y*.052f+n*.016f;
       V c=p+x*(.026f+.005f*k)-Y*(.018f*k-.006f)+n*.008f;
       rod(a,b,.015f,.013f,glove,7);rod(b,c,.013f,.009f,glove,7);
       egg(b,{.013f,.013f,.013f},glove,r,Y,7,5);
     }
     V a=knuckle+n*.029f-Y*.025f,b=p+x*.048f+n*.034f-Y*.031f;
     rod(a,b,.021f,.017f,glove,8);
     rod(b,p+x*.031f+n*.021f-Y*.007f,.017f,.012f,glove,7);
  }
  // Creased tube with flared fluted ends in a single, clear green.
  V ax=unit(r+Y*.171f);
  M glass={0,151,89,GLASS};
  egg(p+n*.028f,{.029f,.021f,.021f},glass,ax,Y,12,6);
  for(int j:{-1,1})for(int k=0;k<14;k++){
     auto edge=[&](int i,bool pinch){
        float t=tau*i/14,flute=i%2==0?1.f:.627f;
        V dir=Y*sinf(t)+n*cosf(t);
        return p+n*.029f+ax*((pinch?.019f:.056f)*j)+dir*((pinch?.0068f:.023f)*flute);
     };
     M m=k%2?M{3,143,83,SILK}:M{37,206,123,GLASS};
     quad(edge(k,false),edge(k+1,false),edge(k+1,true),edge(k,true),m);
  }
  layer=HALL;
}
void balconette(V p,V r,V n,float w,int index,bool top){
   bool hero=top&&index==0;
   int seed=321+index*332+(top?9:179);
   M backing=hero?plum*.48f:garnet*.49f;
   // Recessed loge, silk side dressings, curved parapet with a rolling velvet cap.
   box(p-n*1.914f+Y*.666f,r*(w*.681f),Y*2.08f,n*.105f,backing);
   box(p-n*1.03f-Y*.994f,r*(w*.607f),Y*.079f,n*1.27f,walnut);
   if(hero) {
      drape(p-n*1.741f-Y*.36f,r,n,w*1.27f,3.37f,.063f,11,seed,backing);
      for(int j:{-1,1})drape(p+r*(j*1.172f)-n*.33f-Y*.06f,r,n,.61f,2.42f,.094f,4,seed+j,wine*.81f,j);
   }else{
      drape(p-n*1.778f-Y*.36f,r,n,w*1.19f,3.12f,.052f,8,seed,garnet*.59f);
      for(int j:{-1,1})box(p+r*(j*w*.493f)+Y*.676f-n*1.147f,n*1.045f,Y*1.73f,r*.037f,darkOak);
   }
   auto point=[&](float x,float y,float extra=0){
       return p+r*(w*x)+Y*(y+.026f*(1-cosf(pi*x)))+n*(.068f*cosf(pi*1.75f*x)-.057f+extra);
   };
   // A single upholstered tube follows the ogee. Shared rings keep its pile
   // continuous at the exact height where the wrists disappear behind it.
   auto rail=[&](float s,float t){
      float x=s-.5f,k=tau*t;
      V tangent=unit(point(x+.001f,-.056f)-point(x-.001f,-.056f));
      V crossRail=unit(cross(Y,tangent));
      float compression=(hero?.0017f:.001f)*cosf(tau*s*31.f);
      return point(x,-.056f)+(Y*sinf(k)+crossRail*cosf(k))*(.096f+compression);
   };
   clothMesh(124,18,rail,[&](float s,float t){
       return wine*((hero?1.23f:.81f)*(.977f+.043f*grain(s*75,t*6)));
   });
   int steps=32;
   for(int i=0;i<steps;i++){
     float x=i/float(steps)-.5f,u=(i+1)/float(steps)-.5f;
     quad(point(x,-.038f),point(u,-.038f),point(u,-.975f),point(x,-.975f),index%2==0?mahogany:walnut);
     quad(point(x,-.228f,.011f),point(u,-.228f,.011f),point(u,-.801f,.011f),point(x,-.801f,.011f),garnet*.97f);
     for(float y:{-.15f,-.209f,-.799f,-.899f,-.988f})rod(point(x,y,.038f),point(u,y,.038f),y==-.15f||y==-.899f?.041f:.016f,y==-.988f?oldGold:gold,7,false);

     boss(point(x,-.109f,.087f),n,.013f,.013f,gold,6);
   }
   for(int k:{-1,0,1}){
      V c=point(k*.302f,-.51f,.036f);V arc=unit(r-n*(.114f*k));
      border(c,arc,Y,n,w*.274f,.466f,.012f,oldGold);
      if(k==0||hero)ornament(c+n*.018f,arc,Y,w*.244f,.321f,hero);
      else flower(c+n*.016f,arc,Y,n,.164f,9);
   }
   V post=point(-.50f,-.971f)+n*.079f;
   column(post,3.404f,.111f);
   sconce(post+Y*1.35f+n*.09f,r,n,.746f,3);
   if(top){
     curve(point(-.488f,1.53f),point(-.33f,2.104f),point(.33f,2.104f),point(.488f,1.53f),.054f,oldGold,27,6);
     for(int side:{-1,1}){
        V root=point(side*.461f,1.61f,.073f);
        flower(root,r,Y,n,.108f,8);
        V stem=point(side*.475f,1.46f,.025f);
        curve(stem,stem-r*(side*.063f)+Y*.14f,root+Y*.148f,root-r*(side*.233f)+Y*.153f,.012f,gold,8,5);
     }
     swag(p+Y*2.239f+n*.13f,r,n,w*1.021f,hero?.832f:.729f,seed,wine*.88f);
     for(int i=-1;i<=1;i++){
        V cap=point(i*.446f,2.254f,.18f);flower(cap,r,Y,n,.13f,9);
     }
   }
   layer=FACES;
   int count=hero?0:5;
   for(int j=0;j<count;j++){
      float x=(j-2)*.177f+.071f*(random(j,seed+111)-.5f);
      if(top&&index==1){float offsets[]={-.358f,-.244f,-.044f,.128f,.331f};x=offsets[j];}
      if(!top&&index==0){float offsets[]={-.355f,-.217f,-.023f,.181f,.339f};x=offsets[j];}
      V head=point(x,.243f+.193f*random(j,seed),-.302f-.293f*random(j,seed+51));
      audiencePatron(head,n,seed+588*j,true,top);
   }
   layer=HALL;
   if(hero)farSweet(p+Y*.198f+n*.029f,r,n);
}
void balconies(){
   float radius=sqrtf(sq(6.6f)+sq(8.25f)),base=atan2f(6.6f,8.25f),delta=.288f;
   float width=2*radius*tanf(delta*.5f);
   for(int i=-3;i<=3;i++){
      float a=base+i*delta;
      V outward={sinf(a),0,-cosf(a)},p=outward*radius;
      V r=unit(cross(Y,outward)),n=-outward;
      if(!sphereInView(p+Y*3.16f,3.79f))continue;
      for(int j=0;j<2;j++){
        float y=j?4.171f:1.48f;
        balconette(p+Y*y+n*(j?0:.148f),r,n,width,i,j==1);
      }
      box(p+Y*7.472f-n*.257f,r*(width*.57f),Y*1.26f,n*.132f,mahogany);
      box(p+Y*6.439f+n*.031f,r*(width*.505f),Y*.096f,n*.146f,darkOak);
      for(float y:{6.356f,6.46f,6.585f})box(p+Y*y+n*.181f,r*(width*.505f),Y*.027f,n*.056f,gold);
   }
   if(cam.house)stalls();
}
