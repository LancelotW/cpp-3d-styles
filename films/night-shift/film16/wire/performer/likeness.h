#pragma once
#include "grip.h"

namespace wire::artist {
// A young man who has been awake on a roof all night. No photograph, no
// model: the profile starts with these stations in millimetres from the
// auditory canal. The two sides of the mouth do not smile at once.
inline constexpr double skullSections[][5]={
// from ear     half jaw    occiput     plane of face   nasal bone
 {-89.,  1.,    51.,    59., 0.},
 {-86.,  17.,    27.,    77., 0.},
 {-82.,  27.,    14.,    82., 0.},
 {-76.,  34.,     4.,    83., 0.},
 {-69.,  41.,    -9.,    81., 0.},
 {-63.,  46.,   -19.,    82., 0.},
 {-56.,  50.,   -33.,    84., 0.},
 {-49.,  53.,   -44.,    85., 0.},
 {-43.,  56.,   -55.,    86., 0.},
 {-36.,  58.,   -65.,    86., 0.},
 {-30.,  59.,   -73.,    85., 1.},
 {-26.,  60.,   -78.,    85., 4.},
 {-23.,  61.,   -82.,    85.,13.},
 {-20.,  62.,   -85.,    85.,22.},
 {-17.,  64.,   -87.,    86.,25.7},
 {-13.,  65.,   -89.,    87.,25.8},
 { -8.,  66.,   -91.,    88.,22.1},
 {  0.,  67.,   -92.,    89.,16.3},
 {  8.,  67.,   -93.,    88.,12.1},
 { 14.,  67.,   -93.,    85.,10.7},
 { 19.,  67.,   -93.,    84., 6.3},
 { 24.,  67.,   -93.,    86., 3.6},
 { 29.,  68.,   -92.,    88., 2.4},
 { 36.,  69.,   -90.,    87., 0.},
 { 47.,  70.,   -88.,    85., 0.},
 { 59.,  70.,   -84.,    82., 0.},
 { 70.,  68.,   -79.,    77., 0.},
 { 79.,  65.,   -73.,    71., 0.},
 { 91.,  59.,   -64.,    62., 0.},
 {102.,  50.,   -54.,    52., 0.},
 {111.,  38.,   -43.,    39., 0.},
 {117.,  27.,   -31.,    24., 0.},
 {121.,  16.,   -23.,    12., 0.},
 {123.,   1.,    -7.,    -6., 0.}
};
struct Expression {
 double t,breath,laugh,brow,shy,lookX,lookY,open,lower;
 Expression(const Actor& a){
   t=a.t;
   breath=sat(a.breath*.46+.32);
   shy=push(106.42,109.828,112.201,114.733,t);
   laugh=.053+.29*push(12.106,16.532,23.929,27.337,t)
      +.369*push(54.186,56.021,60.725,61.993,t)
      +.496*push(69.531,71.331,74.467,77.697,t)
      +.513*push(79.381,80.663,83.941,88.11,t)
      +.657*push(112.589,113.851,115.435,118.159,t)
      +.441*push(119.714,121.153,127.961,133.2,t);
   brow=.68*push(53.631,54.443,56.98,58.294,t)+.28*push(59.103,60.69,61.4,62.32,t)
            +.72*beat(80.141,.708,t)+.36*push(108.501,110.33,112.736,113.826,t)
            +.76*push(113.21,113.657,114.037,115.823,t);
   lookX=.027*sin(2.46*t)+.064*drift(.92*t);
   lookY=-.122-.122*push(8.217,9.761,11.68,16.4,t);
   double watch=std::min(1.,push(53.297,54.556,66.212,67.167,t)+push(69.83,70.911,74.761,76.31,t)
                          +push(77.608,79.059,81.6,82.324,t));
   if(watch>0.){
     V eye=a.ear+a.skull.at(.083,.0146,0.);
     V head=a.skull.local(norm(birdAt(t-.051)-eye));
     lookX=mix(lookX,clamp(head.z,-.619,.673),watch);
     lookY=mix(lookY,clamp(head.y,-.474,.432),watch);
   }
   double cap=push(109.03,110.664,114.423,115.991,t);
   lookX=mix(lookX,-.236,cap)+.085*beat(112.566,.186,t);
   lookY=mix(lookY,-.042,cap)+.102*brow;
   open=1.;
   auto blink=[&](double when,double duration=.197,double weight0=1.){
      double close=push(when-.46*duration,when-.064*duration,when+.147*duration,when+.621*duration,t);
      open*=1.-close*weight0;
   };
   for(double q:{9.678,13.747,16.78,45.68,52.411,58.741,63.251,72.133,77.381,81.654,
                 86.742,95.82,102.481,109.377,112.729,115.465,120.212,124.87}) blink(q);
   blink(55.146,.157,.53);blink(61.761,.31,.76);
   open*=1.-.929*push(66.919,67.615,69.411,70.074,t);
   open*=1.-.24*watch-.19*laugh-.181*shy;
   lower=.11+.027*breath+.261*push(52.894,54.03,56.737,58.46,t)
          +.318*push(79.893,80.441,81.385,82.406,t)+.075*laugh;
 }
 double lip(double z)const{
    double h=std::abs(z)/(.0233+.0031*laugh);
    return -.04674+.00053*press(.41,.41,h)+(.0064*laugh-.00051)*sq(sat(h))+
        .00123*sat(z/.025)*laugh-.00027*press(.0,.18,h);
 }
};
struct FaceRing {
    double y,w,back,front,nose;
    FaceRing(double m):y(m){
       double h=y*1000.;
       w=.001*spline(skullSections,h,1);
       back=.001*spline(skullSections,h,2);
       front=.001*spline(skullSections,h,3);
       nose=.001*spline(skullSections,h,4);
    }
};
struct Likeness {
  Brush& b;
  const Actor& a;
  const Basis& ax;
  const V centre;
  Expression expr;
  double size,detail,fully;
  Likeness(Brush& p):b(p),a(p.a),ax(a.skull),centre(a.ear),expr(a){
     size=b.scale(a.ear);
     detail=smooth(66.,201.,size);fully=smooth(197.,656.,size);
  }
  V world(V h)const{return centre+ax.rot(h);}
  V world(double x,double y,double z)const{return centre+ax.at(x,y,z);}
  V local(V p)const{return ax.local(p-centre);}
  static double breadth(double q){return q*(1.081-.081*q*q);}
  V shell(const FaceRing& f,double co,double sn0,double add=0.)const{
     double f0=co>.0?co*(1.228-.228*co*co):co;
     double z=f.w*breadth(sn0),h=f.y;
     double x=.5*(f.front+f.back+(f.front-f.back)*f0);
     if(co>.0){
       double y=h*1000.,d=std::abs(z)*1000.,s=sn(z),l=expr.laugh;
       double mask=smooth(0.,.43,co);
       double edges=(d/41.)*(d/41.);
       double amount=0.;
       // A high, narrow bridge, the left alar cartilage slightly higher.
       double shelf=9.45+1.53*press(-.12,11.9,y)+2.62*press(-12.,8.8,y);
       amount+=1000.*f.nose*bell(d/shelf);
       amount+=10.07*press(11.82,6.87,d)*press(-17.26+.41*s,6.47,y);
       amount-=1.9*press(19.38,3.7,d)*press(-16.14,9.27,y);
       amount+=.69*press(4.11,2.36,d)*press(-32.18,7.31,y);
       amount+=2.1*press(14.,17.,d)*press(-33.,11.,y);
       // Forehead, socket, orbital rim, zygoma. Keep the bridge independent
       // of the lids: his entire face should not wobble when he blinks.
       double orbit=press(31.9,16.32,d);
       amount-=4.71*orbit*press(14.74,10.63,y);
       amount-=1.9*press(55.,11.,d)*press(26.,15.,y);
       amount+=2.29*press(37.4,20.,d)*press(26.71+3.25*expr.brow+.58*s,6.13,y);
       amount+=5.21*press(39.14,17.51,d)*press(-1.7+4.1*l,15.6,y);
       amount+=2.71*l*press(29.8,11.54,d)*press(-19.7+5.7*l,17.4,y);
       amount-=2.03*press(14.6+(.303*(-18.9-y)),4.81,d)*press(-33.,14.21,y);
       amount-=3.29*press(44.,12.,d)*press(-31.3,15.4,y);
       amount-=1.43*press(35.,14.,d)*press(-47.6+7.44*l,17.76,y);
       // The upper lip turns out, the lower lip carries the sky.
       double line=expr.lip(z)*1000.;
       amount+=4.78*press(.0,20.24,d)*press(line+3.1,3.11,y);
       amount+=4.13*press(.0,17.9,d)*press(line-4.99,4.13,y);
       amount+=1.5*press(.0,15.24,d)*press(-75.7,5.73,y);
       amount-=1.1*press(.0,2.38,d)*press(-74.7,6.14,y);
       amount+=.45*s*orbit*press(-6.,13.6,y);
       x+=.001*amount*mask+add;
       h+=.0011*l*smooth(.121,.86,co)*press(31.,13.,d)*press(-24.,34.,y);
       h-=.0039*expr.lower*smooth(-.029,-.071,h);
       z+=clamp(z*178.,-1.,1.)*.00154*press(-.026,.039,h)*sat(1.-edges*.243);
     }
     return {x,h,z};
  }
  V at(double height,double angle,double start=0.)const{
    FaceRing g(height);return world(shell(g,cos(angle),sin(angle),start));
  }
  V plate(double height,double z,double over=.0)const{
      FaceRing r(height);double raw=clamp(z/r.w,-.992,.992),v=raw;
      for(int j=0;j<3;++j)v=clamp(v+(raw-breadth(v))/(1.081-.243*v*v),-.999,.999);
      return world(shell(r,ellipse(v),v,over));
  }
  C skin(double /*u*/,double /*v*/,V p,V n)const{
     V r=local(p)*1000.;
     double y=r.y,d=std::abs(r.z),x=r.x;
     double side=sn(r.z);
     double socket=press(31.,18.,d)*press(16.,12.81,y)*smooth(42.,68.,x);
     double flush=press(38.,16.,d)*press(-6.98+6.*expr.laugh,18.32,y);
     double pigment=.076+.151*flush+.126*press(-13.,10.,y)*press(5.,26.,d);
     double sun=dot(b.sun,n);
     double shadow=.237*socket+.319*smooth(-48.,-87.,y)*smooth(76.,44.,x);
     shadow+=.112*press(-28.,9.,y)*press(11.,13.,d);
     double h=grain(d*.183+side*2.133,y*.14);
     C g=b.bare(p,n,pigment,shadow);
     g=mix(g,C(0x8d5145),.143*press(-54.,28.,y)*smooth(31.,61.,x));
     g=mix(g,C(0x612b2a),.24*socket);
     g=mix(g,C(0xb74b37),.156*flush);
     g=mix(g,C(0x72464a),.21*smooth(.0,-.54,n.y));
     g=mix(g,C(0xffdb96),.32*smooth(.11,.98,sun)*smooth(68.,83.,r.x));
     double fill=smooth(.58,-.23,sun)*sat(.78+.25*n.y)*.61;
     double ambient=.45+.36*n.y+.18*sat(n.x);
     g=mix(g,mix(C(0x6c3f36),C(0xc88561),sat(ambient)),fill);
     return g*(1.+.048*h);
  }
  void eyes(int side){
    double s=side;
    double lift=.0018*expr.brow-.00087*s-.00071*expr.shy;
    double c=.03133+.0005*s;
    double irisZ=.0119*expr.lookX;
    double irisY=.0111*expr.lookY;
    double y0=.01325+.00042*s;
    auto eyePoint=[&](double q,double v,double over=.0){
       double h=ellipse(q);
       double height=y0+.00083*q+( .00093-.00229*(1.-expr.open))*h;
       double blink=.00423*expr.open*h;
       double u=height+v*blink+(.000028+.000582*smooth(-.25,.52,v))*h;
       return plate(u,s*(c+.01376*q),over+.00213*h*(1.-.1*v*v));
    };
    b.cloth(14,7,[&](double u,double v){
       return eyePoint(2.*u-1.,2.*v-1.,.00067);
    },[&](double u,double v,V p,V n){
       C white=mix(C(0x8a5b4b),C(0xf6dbb3),.26+.41*sat(dot(n,b.sun))+.31*v);
       double d=std::hypot((u-.5)*.02752-irisZ*s,local(p).y-y0-irisY);
       return mix(white,C(0x302023),1.-smooth(.0041,.00603,d));
    },-side,false,.12);
    double q=s*irisZ/.01376;
    V pupil=eyePoint(q,clamp(irisY/.0045,-.75,.75),.0011);
    if(expr.open>.25){
      b.c.dot(pupil,.00327*expr.open,ink,.243);
      b.c.dot(pupil+ax.at(.0004,.0014,.00103),.00103*expr.open,paper.alpha(.971),.4);
    }
    auto lash=[&](double q,double top){
       return eyePoint(q*2.-1.,top,.00111);
    };
    b.brush([&](double u){return lash(u,1.);},9,.00341,C(0x331f23),.37,.74);
    b.brush([&](double u){return lash(u,-1.)-ax.u*.00127;},9,.00164,C(0x854135,.86),.37,.97);
    auto socket=[&](double u,double above,double over=.00069){
       double z=.014+u*.0361;
       return plate(y0+.0047+above+.0031*sin(.31+pi*u)+.00153*expr.open,s*z,over);
    };
    b.brush([&](double u){return socket(u,.00041);},11,.00165,C(0x784335,.826),.27,.94);
    auto brow=[&](double u,double y){
       double z=.0141+u*.0372;
       double arch=.00316*sin(u*pi)-.0012*smooth(.722,1.,u);
       double high=y0+.01262+arch+.0014*u+lift+.00273*expr.brow*u;
       return plate(high+y,s*z,.00081);
    };
    b.brush([&](double u){return brow(u,0.);},10,.0058,C(0x68321f),.39,.65);
    b.brush([&](double u){return brow(u,-.0017);},11,.00272,C(0x3c2423,.91),.41,.72);
    b.brush([&](double u){return brow(u,.0027);},11,.00173,C(0xd1783e,.93),.44,.965);
    b.brush([&](double u){
       return plate(.0069-.00223*sin(pi*u),s*(.019+.026*u),.00061);
    },10,.00137,C(0x864733,.77),.29,.976);
    // Crow's feather, a little sunk into the flank of the nose.
    b.brush([&](double u){return plate(-.0194+.00153*sin(u*pi),s*(.00668+.00981*u),.00114);},
       10,.00336,C(0x492025,.94),.34,.56);
    b.brush([&](double u){return plate(-.02123+.0087*u,s*(.0155+.00287*sin(u*pi)),.00062);},
       8,.00147,C(0x93402f,.87),.29,.92);
    b.brush([&](double u){return plate(-.0251-.0174*u,s*(.0164+.0104*u),.00041);},
       8,.00145,C(0x74302a,.62*expr.laugh),.24,.948);
  }
  void mouth(){
    double span=.0237+.00418*expr.laugh;
    auto at=[&](double q,double fraction,double over){
       double z=span*q;
       double lip=expr.lip(z);
       double height=ellipse(q)*(.0011+.00531*expr.lower);
       return plate(lip+fraction*height,z,over);
    };
    auto stroke=[&](double shift,double width,C co,double over,double taper=.78){
      b.brush([&](double u){return at(u*2.-1.,shift,over);},14,width,co,.34,taper);
    };
    stroke(1.147,.00427,C(0x85422f),.00066,.96);
    stroke(-1.11,.00491,C(0xaa5e4c),.00081,.93);
    stroke(-1.761,.00171,C(0xc88260),.00094,.975);
    stroke(.013,.00227+.00313*expr.lower,C(0x3e2124),.00127,.67);
    for(int s:{-1,1}){
      auto p=at(s,.01,.0013);
      b.c.dot(p,.00157,C(0x552326),.27);
    }
  }
  void ear(int side){
    auto earAt=[&](double u,double v,double extra=0.){
      double phi=tau*v;
      double h=sin(phi),c=cos(phi);
      double x=-.0026+c*u*(.01342+.00436*h)-h*.0046;
      double y=-.0034+h*.0291*u+.0012*c*u;
      double r=press(.821,.171,u)*.0043;
      double z=.0671+.0053*(1.-c)*u+.0072*h*u+r+.0016*press(.2,.24,u)+extra;
      return world(x,y,z*side);
    };
    b.cloth(7,17,[&](double u,double v){return earAt(u,v);},
      [&](double u,double v,V p,V n){
         C color=b.bare(p,n,.27,.14);
         return mix(color,C(0x9e3828),.69*press(.47,.312,u)+.17*sat(sin(tau*v)));
      },side,true);
    b.brush([&](double u){return earAt(.812,.014+u*.833,.00067);},17,.00297,C(0xe39968),.26,.71);
    b.brush([&](double u){return earAt(.516,.172+u*.569,.00081);},12,.00268,C(0x763c2d),.32,.94);
    b.brush([&](double u){return earAt(.333,.743+u*.267,.00106);},10,.00312,C(0x743326),.31,.91);
  }
  void face(){
     FaceRing row(0.);double prev=-1.;
     b.cloth(68,73,[&](double u,double v){
       if(u!=prev)row=FaceRing(mix(-.089,.123,u)),prev=u;
       // Concentrate vertices on the planes of the mouth and eyes.
       double theta=tau*(v-.50)+.456*sin(tau*v);
       return world(shell(row,cos(theta),sin(theta)));
     },[&](double u,double v,V p,V n){return skin(u,v,p,n);},1.,true);
     for(int s:{-1,1}){
        eyes(s);ear(s);
        // The plane of the jaw, warmer than the nape, held down to three
        // dry marks instead of a single hard line across the cheek.
        for(int k=0;k<3;k++){
          b.brush([&](double u){
              double v=(k+.86*u)/3.;
              return at(-.085+.053*v,s*(1.29+.826*v),.00073);
          },5,.00161,C(0x592f29,.48*detail),.22,.957);
        }
     }
     mouth();
     if(detail>.01){
       Seed seed{77144};
       for(int i=0;i<89;i++){
          double h=seed(-.078,-.0427),v=seed(-1.87,1.96);
          double drift=seed(-.25,.26);
          C c=i%5?C(0x5b3129):C(0xffc483);
          b.brush([&](double u){return at(h+.00561*u,v+u*drift*.421,.00064);},3,
                   seed(.0006,.00128),c.alpha(detail*seed(.12,.42)),.24,.921);
       }
       for(int i=0;i<27;i++){
          double h=seed(-.012,.001),v=seed(-.72,.72);
          b.c.dot(at(h,v,.00086),seed(.00044,.00091),C(0x76372b,seed(.18,.5)*fully),.29);
       }
       b.brush([&](double u){return plate(.0212-.031*u,.0031+.00125*sin(pi*u),.000684);},
               12,.00102,C(0xffdba0,.57),.47,.89);
       b.brush([&](double u){return plate(-.0111-.001*u,.0033-.0072*u,.00079);},
               8,.00178,C(0xffca85,.62),.41,.81);
     }
  }
};
}
