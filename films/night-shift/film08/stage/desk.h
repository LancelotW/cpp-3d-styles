#include "notation.h"
void scorePage(V c,V r,V f,V n,int side,float w,float d){
 auto pos=[&](float x,float y,float lift=0){
    float curl=.021f*sinf(pi*x/w)+.011f*sq(x/w)+.004f*sinf(12.f*y+x*1.9f);
    return c+r*(x*side)+f*y+n*(curl+lift);
 };
 for(int i=0;i<16;i++){
    float x0=i*w/16,x1=(i+1)*w/16;
    for(int j=0;j<10;j++){
      float y=d*(j*.1f-.5f);V a=pos(x0,y),b=pos(x1,y),q=pos(x1,y+d*.1f),e=pos(x0,y+d*.1f);
      quad(a,b,q,e,pages);if(!j)quad(a,b,b-n*.015f,a-n*.015f,M{175,138,91,PAPER});
      if(i==15)quad(b,q,q-n*.015f,b-n*.015f,M{166,122,83,PAPER});
    }
 }
 // The left leaf is bound at its right edge. Clefs, slurs and stems read the
 // same way on both leaves, even though the paper curls in opposite directions.
 auto notePos=[&](float x,float y){return pos(side<0?w-x:x,y,.00155f);};
 engrave(notePos,w,d,side);

}
void platform(){
   layer=STAND;
   lathe({0,-.28f,0},Y,X,1,mahogany,{{0,.79f},{.026f,.845f},{.055f,.849f},{.08f,.804f},{.176f,.804f},{.231f,.852f},{.264f,.858f}},64);
   for(float y:{-.213f,-.101f,-.047f})rod({0,y,0},{0,y+.009f,0},y<-.15f?.829f:y<-.06f?.827f:.86f,gold,64,false);
   rod({0,-.025f,0},{0,0,0},.837f,M{87,16,32,VELVET},64);
   M braid={167,110,55,LINEN};
   rodArc({0,.0011f,0},X*.778f,Z*.778f,0,tau,.0052f,braid,112,5);
   rodArc({0,.0011f,0},X*.761f,Z*.761f,0,tau,.00266f,braid*.9f,112,5);
   for(int k=0;k<92;k++){
       V a=rad(tau*k/92),b=rad(tau*(k+.095f)/92),c=rad(tau*(k+.2f)/92);
       line(a*.762f+Y*.002f,b*.739f+Y*.002f,.00143f,braid);
       line(b*.739f+Y*.002f,c*.762f+Y*.002f,.00143f,braid);
   }
   for(int i=0;i<65;i++){
      V r=rad(tau*i/65);boss(r*.802f-Y*.149f,r,.013f,.014f,oldGold,6);
   }
   for(int i:{-1,1}){
      V p={i*.666f,0,-.341f};rod(p,p+Y*.551f,.018f,.012f,bronze,10);
      rod(p,p+Y*.067f,.041f,.029f,gold,9);
      rod(p+Y*.493f,p+Y*.565f,.028f,oldGold,10);
      for(float h:{.065f,.085f,.498f,.558f})rod(p+Y*h,p+Y*(h+.006f),h<.1f?.031f:.03f,leaf,12);
      egg(p+Y*.572f,{.033f,.031f,.033f},gold,X,Y,13);
   }
   curve({-.665f,.539f,-.34f},{-.555f,.547f,-.824f},{.555f,.547f,-.824f},{.665f,.539f,-.34f},.022f,ebony,35,8);
   for(int j:{-1,1}){
      V start={.665f*j,.539f,-.34f};V d=unit(V{-.224f*j,.012f,-1});
      for(float h:{.022f,.034f,.041f})rod(start+d*h,start+d*(h+.005f),.0236f,h<.026f?oldGold:gold,10,false);
   }
   V c={0,1.026f,.57f};
   lathe({0,0,.57f},Y,X,1,ebony,{{0,.117f},{.021f,.121f},{.04f,.077f},{.062f,.042f},{.16f,.031f},{.177f,.026f},{.665f,.022f},{.69f,.037f},{.72f,.021f},{.934f,.015f},{.977f,.048f}},12);
   for(float y:{.065f,.166f,.681f,.719f,.889f})rod({0,y,.57f},{0,y+.012f,.57f},y>.8f?.017f:.032f,oldGold,10);
   V r=X,f=unit(V{0,.61f,1}),n=cross(f,r);
   rod(c-Y*.068f-r*.054f,c-Y*.068f+r*.054f,.029f,gold,9);
   box(c,r*.387f,n*.017f,f*.238f,mahogany);
   box(c-f*.227f+n*.021f,r*.391f,n*.04f,f*.014f,walnut);
   box(c-f*.242f+n*.056f,r*.391f,n*.006f,f*.004f,oldGold);
   for(int i:{-1,1})scorePage(c+n*.033f,r,f,n,i,.339f,.422f);
   for(int i:{-1,1}){
      V p=c+r*(i*.317f)-f*.224f+n*.061f;
      rod(p,p+f*.067f,.003f,oldGold,6);
      rod(p+f*.067f,p+f*.08f,.007f,bronze,6);
   }
   layer=HALL;
}
