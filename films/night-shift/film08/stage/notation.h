// The two facing leaves carry the four-bar waltz and its final variant.
// Diatonic steps are relative to middle C. The key signature supplies F sharp.
// From the bottom up, double bass, cello, viola, first violin, harp (two lines),
// reed and flute. Each row shares the same four sets of bar lines.
template<class Point>
void engrave(Point pos,float width,float height,int page){
  const float h=.00182f; // half of the gap between staff lines
  auto pen=[&](float x,float y,float a,float b,float w=.00052f){
      line(pos(x,y),pos(a,b),w,ink);
  };
  auto arc=[&](float x,float y,float rx,float ry,float a,float b,float w=.00061f){
      float r=x+rx*cosf(a),s=y+ry*sinf(a);
      for(int i=1;i<=13;i++){
         float t=blend(a,b,i/13.f),p=x+rx*cosf(t),q=y+ry*sinf(t);
         pen(r,s,p,q,w);r=p;s=q;
      }
  };
  auto spot=[&](float x,float y,float scale=1.f,bool open=false){
      V center=pos(x,y),prev=pos(x+.00284f*scale,y+.00076f*scale);
      for(int i=1;i<=10;i++){
         float t=tau*i/10;
         V to=pos(x+.00284f*scale*cosf(t),y+(.00076f*cosf(t)+.0018f*sinf(t))*scale);
         if(open)line(prev,to,.00061f,ink);else tri(center,prev,to,ink);
         prev=to;
      }
  };
  // A shorthand table of the actual orchestration. The bass octave is
  // the written pitch, one octave above the pizzicato on the soundtrack.
  constexpr int roots[]={-10,-12,-9,-13},inner[]={-3,-3,-2,-4};
  constexpr int chordA[]={-1,-1,0,0},chordB[]={1,2,2,1};
  constexpr int melody[][4]={{4,6,8,7},{6,5,4,0},{5,7,9,8},{7,6,5,3}};
  for(int staff=0;staff<8;staff++){
      float y=-height*.5f+.046f+staff*height*.111f;
      float left=.018f,right=width-.018f;
      for(int k=-2;k<=2;k++)for(int i=0;i<16;i++){
          float a=blend(left,right,i/16.f),b=blend(left,right,(i+1)/16.f);
          pen(a,y+k*(2*h),b,y+k*(2*h),.000388f);
      }
      bool bass=(staff==0||staff==1||staff==4||staff==6),alto=staff==2;
      int centre=bass?-6:alto?0:6;
      float c=.0265f;
      if(bass){
         arc(c,y+h,.0048f,.0051f,-.21f*pi,1.04f*pi,.00083f);
         pen(c+.0043f,y-.0019f,c-.0043f,y-.0076f,.00068f);
         spot(c-.0044f,y+.0031f,.61f);spot(c+.0084f,y+h,.36f);spot(c+.0084f,y+3*h,.36f);
      }else if(alto){
         for(int j:{-1,1})arc(c+.002f,y+j*.00376f,.0038f,.00354f,-.73f*pi,.89f*pi,.00072f);
         pen(c-.0049f,y-4*h,c-.0049f,y+4*h,.00127f);
         pen(c-.0024f,y-4*h,c-.0024f,y+4*h,.00054f);
      }else{
         arc(c,y-1.54f*h,.0045f,.00394f,.16f,pi*1.84f,.00089f);
         pen(c-.0043f,y-.0023f,c+.0029f,y+.0087f);
         arc(c+.0003f,y+.0097f,.00243f,.0031f,-.43f,pi*1.06f,.00068f);
         pen(c-.0021f,y+.0098f,c+.0019f,y-.0117f,.00063f);
         arc(c-.00045f,y-.0119f,.00246f,.0022f,pi*1.04f,tau,.00068f);
         spot(c-.0026f,y-.0124f,.52f);
      }
      float sharp=.041f,sy=y+(bass?2:alto?3:4)*h;
      for(int j:{-1,1}){
         pen(sharp+j*.00142f,sy+.0044f,sharp+j*.00142f-.00081f,sy-.0044f,.00046f);
         pen(sharp-.0033f,sy-.00041f+j*.00173f,sharp+.0029f,sy+.00049f+j*.00173f,.00064f);
      }
      // Hand-cut figures for three in the bar.
      if(page<0){
          for(int j=0;j<2;j++)arc(.0525f,y+.00223f+.0033f*j,.00221f,.00167f,-.74f*pi,.79f*pi,.00068f);
          pen(.0536f,y-.0003f,.0502f,y-.0048f,.00075f);
          pen(.0502f,y-.0048f,.0556f,y-.0048f,.00058f);
          pen(.0538f,y-.0011f,.0538f,y-.00724f,.00072f);
      }
      pen(left,y-4*h,left,y+4*h,.00067f);
      if(staff<7)pen(left,y+4*h,left,y+height*.111f-4*h,.00065f);
      for(int bar=0;bar<4;bar++){
         float a=blend(page<0?.0587f:.046f,right,bar*.25f);
         float b=blend(page<0?.0587f:.046f,right,(bar+1)*.25f);
         bool shortLast=page>0&&bar==3;
         pen(b,y-4*h,b,y+4*h,shortLast?.00121f:.00063f);
         if(shortLast)pen(b-.0031f,y-4*h,b-.0031f,y+4*h,.00052f);
         if(staff==4)pen(b,y+4*h,b,y+height*.111f-4*h,.00061f);
         auto xx=[&](float beat){return blend(a,b,(beat+.45f)/3.16f);};
         auto rest=[&](float beat){
             float x=xx(beat);
             pen(x-.0012f,y+.0057f,x+.00177f,y+.0021f,.00079f);
             pen(x+.00177f,y+.0021f,x-.0013f,y-.00168f,.00104f);
             pen(x-.0013f,y-.00168f,x+.00213f,y-.00372f,.00066f);
             arc(x-.0003f,y-.00518f,.00203f,.0019f,.39f,pi*1.44f,.00079f);
         };
         auto fullRest=[&](){float x=(a+b)*.5f;pen(x-.0038f,y+.00272f,x+.0038f,y+.00272f,.00122f);};
         auto note=[&](float beat,int degree,int sign=0,bool open=false,int second=99){
             float x=xx(beat),yy=y+h*(degree-centre),hi=yy,lo=yy;
             if(second!=99){
                 float other=y+h*(second-centre);hi=max(hi,other);lo=min(lo,other);
                 spot(x,other,1,open);
             }
             if(!sign)sign=lo+hi>2*y?-1:1;
             spot(x,yy,1,open);
             for(int step=6;step<=12;step+=2){
                 if(hi-y>=(step-.07f)*h)pen(x-.0043f,y+step*h,x+.0043f,y+step*h,.00042f);
                 if(y-lo>=(step-.07f)*h)pen(x-.0043f,y-step*h,x+.0043f,y-step*h,.00042f);
             }
             float sx=x+sign*.00241f,tip=sign>0?hi+.0123f:lo-.0123f;
             pen(sx,(sign>0?lo:hi)+sign*.00046f,sx,tip,.00054f);
             return std::pair<float,float>{sx,tip};
         };
         auto pair=[&](float beat,int first,int second){
             int sign=first+second>2*centre?-1:1;
             auto [x,u]=note(beat,first,sign);auto [z,v]=note(beat+.5f,second,sign);
             pen(x,u,z,v,.00115f);
         };
         // Contrabass pizzicato and the answering lower parts on beats two and three.
         if(staff==0||staff==1){
             note(0,roots[bar]);spot(xx(0),y+h*(roots[bar]-centre)-.00419f,.347f);
             for(int j:{1,2}){
                if(staff==0||shortLast)rest(j);else note(j,inner[bar]);
             }
         }else if(staff==2){
             if(shortLast)fullRest();
             else{rest(0);for(int j:{1,2})note(j,chordA[bar],0,false,chordB[bar]);}
         }else if(staff==3){
             auto& m=melody[bar];
             if(shortLast){pair(0,5,3);rest(1);rest(2);}
             else if(bar==1){
                 note(0,m[0],-1);spot(xx(0)+.0054f,y+h,.37f);
                 auto [x,t]=note(1.5f,m[1],1);
                 pen(x,t,x+.0035f,t-.0048f,.00093f);pen(x+.0035f,t-.0048f,x+.0023f,t-.0078f,.00047f);
                 note(2,m[2]);
             }else{
                 note(0,m[0]);pair(1,m[1],m[2]);note(2,m[3]);
             }
             if(!shortLast)arc((a+b)*.5f,y+.0104f,(b-a)*.386f,.0048f,.11f,pi-.15f,.00042f);
         }else if(staff==4||staff==5){
             if(bar%2||page>0)fullRest();
             else{
                 int k=staff==4?inner[bar]:chordB[bar],z=staff==4?chordA[bar]:bar?5:4;
                 note(.3f,k,-1,true,z);
                 for(int d:{k,z})spot(xx(.3f)+.0059f,y+h*(d-centre)+.00079f,.345f);
                 int extra=staff==4?16:0;
                 for(int j=0;j<7+extra;j++){
                    float x=xx(.3f)-.0076f,p=y-.0063f+j*.002f;
                    pen(x+(j%2)*.00136f,p,x+((j+1)%2)*.00136f,p+.002f,.00059f);
                 }
             }
         }else{
             if(staff==7&&(bar==0||bar==3))fullRest();
             else{note(0,staff==7?chordB[bar]+7:inner[bar],-1,!shortLast);if(shortLast)rest(1);rest(2);}
         }
      }
  }
}
