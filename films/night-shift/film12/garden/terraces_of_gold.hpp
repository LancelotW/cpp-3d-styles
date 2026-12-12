#pragma once
#include "vapour.hpp"
namespace album {
inline double goldLevel(double s){
   double v=-9.32+2.11*sin(s*.028+timeL*1.74)-1.82*cos(s*.034-timeL*.53);
   return mix(v,-7.13,step(10335.,11325.,s));
}
inline double breezeTrain(double s){
   // The lower scrolls travel out with the air displaced by the gallop.
   double v=cam.s-s;
   return step(-14.,48.,v)*step(461.,107.,v);
}
inline void scrollOfGold(P p,P dx,P dy,int mode,VapourPaint pigment){
   if(!visible(p,1.78*max(length(dx),length(dy))))return;
   Place at(p,dx,dy);
   auto penA=[&](const Stroke& path,double width,double weight=.0){
       pointLine(path,width*1.35,pigment.rim,weight,.04);
       pointLine(path,width,pigment.fold,weight,.02);
       Stroke hi;
       for(auto o:path.p)hi.L(o+P{.002,-.018});
       pointLine(hi,.204*width,pigment.lit,weight,0);
   };
   auto fine=[&](const Stroke& path,double w=1.){
       pen(path,pigment.eye,.019*w);
       Stroke p;for(auto a:path.p)p.L(a+P{-.002,-.026*w});
       pen(p,pigment.lit,.0116*w);
   };
   if(mode==0||mode==3){
      Stroke f({-1.13,-.61});
      f.B({-.99,-.21},{-.607,-.71},{-.55,-.06},13)
       .B({-.497,.751},{.38,.922},{.68,.317},18)
       .B({.97,-.22},{.24,-.729},{-.096,-.221},17)
       .B({-.371,.197},{.294,.579},{.35,.152},14)
       .Q({.37,-.038},{.13,.014},9);
      penA(f,.123,.006);
      Stroke u({-.792,-.48});
      u.B({-.56,-.35},{-.522,-1.19},{.074,-.875},18).B({.505,-.64},{.256,-.351},{-.064,-.545},12)
       .Q({-.247,-.693},{-.034,-.712},9);
      penA(u,.081,.073);
      Stroke e({-.68,-.083});e.B({-.91,.554},{-.171,1.263},{.547,.705},15)
        .B({.843,.47},{.913,.213},{.859,-.07},11);
      fine(e,1.31);
      if(mode==3){
         Stroke g({.507,-.75});g.B({1.14,-.63},{.719,.294},{1.235,.206},16)
           .B({1.46,.155},{1.326,-.15},{1.202,-.016},9);
         penA(g,.076);
      }else{
         Stroke g({-.514,-.242});g.B({-.27,-.166},{-.51,.462},{.33,.485});
         pointLine(g,.047,pigment.lit);
      }
   }else if(mode==1){
       Stroke f({-1.34,.056});
       f.B({-.582,-.829},{-.186,.828},{.542,.483},19)
        .B({1.281,.12},{.643,-.931},{.063,-.474},21)
        .B({-.289,-.206},{.036,.402},{.395,.116},13)
        .Q({.593,-.054},{.331,-.186},9);
       penA(f,.146);
       Stroke q({-.93,-.342});
       q.B({-.62,-.641},{-.44,-.636},{-.41,-.19})
        .B({-.401,.274},{-.179,.86},{.46,.688},16)
        .Q({.72,.613},{.87,.352},8);fine(q,1.2);
       Stroke t({-.736,-.194});
       t.B({-.208,-.486},{-.327,-1.234},{.33,-.806},14)
        .B({.74,-.51},{1.09,-.835},{1.13,-.571},9);
       pointLine(t,.058,pigment.lit);
       Stroke j({-.57,.461});j.B({-.82,.651},{-1.04,.26},{-.777,.205}).Q({-.64,.17},{-.602,.347});
       penA(j,.071);
   }else{
       Stroke f({-1.12,-.436});
       f.B({-.425,-.15},{-.896,.689},{-.094,.699},17)
        .B({.447,.699},{.444,.11},{.056,.04},14)
        .B({-.492,-.097},{-.319,.601},{.064,.39},13);
       penA(f,.12);
       Stroke nerve({-.51,-.055});
       nerve.B({-.19,-.47},{-.67,-.839},{-.14,-.798})
        .B({.231,-.755},{-.29,-.179},{.262,-.253},14)
        .B({.586,-.293},{.286,-.75},{.657,-.67},10)
        .B({1.266,-.479},{.882,.389},{.502,.499},15);
       penA(nerve,.113);
       Stroke e({-.893,-.28});e.B({-.198,-.413},{-.51,.05},{.046,-.082}).B({.739,-.25},{.679,.634},{.086,.863});
       fine(e,1.27);
       Stroke q({-.37,.591});q.Q({-.25,.76},{-.02,.56});
       pointLine(q,.05,pigment.lit);
    }
}
inline void pressureWave(P p,double radius,int id,VapourPaint c){
    if(!visible(p,radius*1.5))return;
    Place cast(p,radius,.16*sin(id*39.1+timeL),id%2);
    Stroke knot({-.327,-.09});
    knot.B({.08,-.005},{.164,-.647},{.54,-.479}).B({.855,-.367},{.602,-.072},{.411,-.156})
          .B({.262,-.247},{.428,-.323},{.483,-.281});
    silkCloudThread(knot,.18,c,.04);
    Stroke e({-.507,-.04});
    e.B({-.18,.027},{-.241,-.209},{-.08,-.153}).Q({.024,-.109},{.103,-.148});
    silkCloudThread(e,.081,c,.10);
}
inline void island(double sa,double sb,double rise,int which){
    double x=crest.x+sa-roofS;double y=crest.y+rise,w=sb-sa;
    if(!bounds(x-328,y-121,x+w+246,y+327))return;
    Place at(P{x,y});
    VapourPaint colour=which==1?saffron:aureate;
    C rim=0x855326,background=which==0?0xffdfa844:(which==1?0xfff2ca65:0xffebbf55);
    auto route=[&](double x){return goldLevel(sa+x);};
    auto shimmer=[&](double x){
        double k=sa+x;
        return 71.+14.*sin(.0223*k)+8.4*cos(.017*k+.96*timeL)+6.8*sin(.037*k+timeL*.8)
            +24.*step(10120.,10800.,k)+11.52*breezeTrain(k)*sin(k*.064-timeL*3.11);
    };
    // Thin, receding filaments are pulled out under the opaque launch edge.
    for(int i=0;i<3;i++){
        double t=timeL*2.16+i*.62+which,u=10.*i;
        double a=14.*sin(t);
        Stroke stream({97.,35.+u});
        stream.B({31.,8.+u},{-9.,114.+u},{-99.,95.+a+u},19)
           .B({-139.,87.+a+u},{-153.,75.+u},{-200.,144.+u+a*.9},21)
           .Q({-236.,190.+u+a},{-319.+31.*i,180.+u},12);
        silkCloudThread(stream,9.9-2.42*i,colour,.64);
    }
    int n=std::max(3,int(round(w/151.)));
    vector<double> cut;
    for(int i=0;i<=n;i++)cut.push_back((i==0?0:i==n?w:(i+mix(-.174,.174,rnd(i,62,which)))*w/n));
    int m=int(w/8.)+1;
    Stroke cloud({-4.,route(0)});
    for(int j=1;j<m;j++){double xx=w*j/m;cloud.L({xx,route(xx)});}
    cloud.L({w,route(w)}).B({w+48.,route(w)-11.5},{w+86.,19.4},{w+63.,47.},17)
         .B({w+87.,87.},{w+21.,125.},{w,shimmer(w)},17);
    for(int i=n-1;i>=0;i--){
        double a=cut[i],b=cut[i+1],l=b-a;
        double ya=shimmer(a),yb=shimmer(b),h=shimmer(.5*(a+b));
        double d=.53+.15*sin(i*34.5+1.9*which),xk=a+d*l;
        if((i+which)%3==0){
            cloud.B({b+l*.064,yb+59.},{xk+.12*l,h+67.},{xk,h+33.},13)
              .B({xk-.29*l,h+87.},{a-.042*l,ya+37.},{a,ya},17);
        }else if((i+which)%3==1){
            cloud.B({b-.11*l,yb+45.},{xk+.19*l,h+75.},{xk-.04*l,h+65.},16)
              .B({xk-.34*l,h+63.},{a+.09*l,ya+28.},{a,ya},14);
        }else{
            cloud.B({b+.054*l,yb+18.},{b-.14*l,h+42.},{b-.221*l,h+32.},11)
              .B({xk+.214*l,h+71.},{xk-.32*l,h+112.},{a,ya},19);
        }
    }
    cloud.B({-29.,shimmer(0.)+58},{-104.,74.},{-64.,32.},15)
       .B({-73.,6.},{-39.,-14.},{-4.,route(0)},18);
    paint(cloud,background,rim,2.36);
    {
       Clip crop(cloud);
       // A second wash held back from the gilded ridge.
       Stroke shadow({-129.,60.});
       for(int j=0;j<=m;j++){
          double u=w*j/m;
          shadow.L({u,shimmer(u)*.72+9.21*cos(u*.041+timeL)});
       }
       shadow.L({w+106.,40.}).L({w+162.,239.}).L({-172.,271.});
       paint(shadow,tint(background,old,.32),old,.68);
       for(int i=0;i<n;i++){
          double a=cut[i],b=cut[i+1],l=b-a;
          if(!bounds(a-141,-21,b+141,298))continue;
          double k=i+which;
          double u=a+l*(.51+.161*sin(k*3.66));
          double v=shimmer(u)+8.;
          double beat=breezeTrain(sa+u);
          double t=sin(1.031*timeL+i*2.718+which)+beat;
          double r=39.+17.*rnd(i,71,which);
          auto brush=colour;
          double ph=.217*sin(k*9.814)+.077*t;
          P x=vec(ph);
          double mellow=step(10270.,10959.,sa+u);
          brush.rim=tint(brush.rim,old,.56*mellow);
          brush.fold=tint(brush.fold,background,.37*mellow);
          brush.eye=tint(brush.eye,gilt,.70*mellow);
          scrollOfGold({u+4.*t,v-3.*t},x*(.485*l),x.perp()*(r*.97+5.1*beat),(i+which)%4,brush);
          if(i%3!=0){
              double dy=shimmer(a)-12.+6.9*t;
              auto q=vec(.313+.47*sin(5.69*i)-.12*t);
              scrollOfGold({a+5.*t,dy},q*(-r*.61),q.perp()*(r*.524),2+(i%2),brush);
          }else{
              Stroke knot({a-43.,shimmer(a)-29.});
              knot.B({a-21.,shimmer(a)-54.},{a+17.,shimmer(a)-8.},{a+18.,shimmer(a)+19.},16)
                 .B({a+24.,shimmer(a)+51.},{a-38.,shimmer(a)+41.},{a-23.,shimmer(a)+8.},12)
                 .Q({a-10.,shimmer(a)-2.},{a-9.,shimmer(a)+12.},9);
              silkCloudThread(knot,4.33,brush);
          }
          if((i+which)%2){
             Stroke wash({a-25.,v-37.});
             wash.B({a+l*.26,v-37.},{u-29.,v-60.},{u+15.,v-48.},15)
                 .B({b-8.,v-31.},{b+20.,shimmer(b)-33.},{b+46.,shimmer(b)-45.},14);
             silkCloudThread(wash,1.63,brush);
          }
       }
       for(int i=-1;i<w/49.+1;i++){
           if(!bounds(i*49.-21.,-36.,i*49.+138.,98.))continue;
           Dice g(138+i*199+98*which);
           for(int j=0;j<14;j++){
              double px=i*49.+g.f(.0,49.),z=g.f(-6.4,48.);
              double l=g.f(4.,58.);
              C c=g.p(.59)?shade(background,.91):tint(leaf,glint,.66);
              pointLine(Stroke({px,z}).Q({px+l*.46,z+g.f(-1.4,1.3)},{px+l,z+g.f(-.69,.5)},6),g.f(.27,1.28),c);
           }
       }
       for(int k=0;k<3;k++){
          Stroke ridge;
          for(int i=0;i<=m;i++){double xx=i*w/m;ridge.L({xx,route(xx)+1.94+2.84*k});}
          pen(ridge,k==0?glint:(k==1?old:leaf),k==0?1.13:.76);
       }
       // Pool the gold against each rising curl.
       for(int i=0;i<=n;i++){
           double a=cut[i];
           if(!visible({a,101},121.))continue;
           double v=shimmer(a);C c=tint(background,goldink,.29);
           for(int j=0;j<15;j++){
              double u=rnd(i,j,4);
              P p={a-29.+56.*u,v+24.+13.*sin(u*pi)+rnd(i,j)*13};
              line(p,p+P{.6+rnd(i,j,5)*2.2,-1.41*u},j%2?c:glint,.48);
           }
       }
    }
    for(int sign:{-1,1}){
       Place end({sign<0?0.:w,0.},1,0,sign>0);
       double d=sin(1.96*timeL+sign+which);
       Stroke curl({-63.,31.});
       curl.B({-47.,-31.-3.*d},{-21.,12.},{.47,-17.},12)
          .B({18.,-43.+4.*d},{-41.,-48.-d},{-32.,-22.4},12)
          .Q({-27.,-15.3},{-18.,-22.3},9);
       silkCloudThread(curl,6.2,colour,.12,.05);
       scrollOfGold({-28.,47.2},{32.,-6.},{5.,36.8},1,colour);
       Stroke tail({-.6,78.});tail.B({-22.,144.},{-89.,84.},{-99.,125.4},19)
           .B({-104.,154.3},{-58.,159.},{-70.,134.},13).Q({-79.,124.},{-84.,134.},9);
       silkCloudThread(tail,4.86,colour,.68);
    }
}
inline void kickedGold(){
    if(cam.s<8072)return;
    // Brief curls and leaf fragments follow individual contacts on the gilding.
    auto spatter=[&](P p,double dt,int id,bool rubber){
        if(dt<0||dt>.46||!visible(p,168.))return;
        double age=dt/.46;
        double size=(rubber?27.:18.)*(.81+.22*sin(id));
        if(rubber){
           auto h=std::clamp(1.-2.4*age,0.,1.);
           if(h>.04){
               arc(p,{44*age+8,0},{0,3.8*age+1.31},.21,2.97,glint,h*1.34,17);
               arc(p,{64*age+9,0},{0,5.2*age+2.61},.06,2.67,old,h*.87,15);
           }
        }
        if(!rubber&&age>.04&&age<.694){
            P o=p+P{-19.*age,-23.*age};
            pressureWave(o,size*sin((age-.04)*pi/.654),id,saffron);
        }
        for(int j=0;j<(rubber?10:5);j++){
           double d=rnd(j,id,881);
           double u=age*(.86+.51*rnd(j,id,331));
           if(u>1.)continue;
           double x=rubber?mix(-41.,44.,d):-mix(7.,71.,d);
           P a=p+P{x*u,-4.*u*(1-u)*mix(7.,26.,rnd(id,j,11))};
           double s=(rubber?1.49:1.18)*sin(pi*u);
           if(j%2)star(a,1.7*s,5,.47,leaf,old,.23,11*u+id);
           else diamond(a,s,1.43*s,gold,glint,.22);
        }
    };
    for(int i=0;i+1<int(std::size(hops));i++){
        double q=hops[i].t;
        if(q<11.||q>timeL||timeL-q>.46)continue;
        auto m=marble(q);spatter({m.x,m.y+rball},timeL-q,131+4*i,true);
    }
    for(int k=19;k<=28;k++)for(int f=0;f<2;f++){
       double s=k*425.+(f?.525:.205)*425.;
       if(s>cam.s||s<cam.s-496.||s<cloud1||s>=11900)continue;
       bool mid=false;for(auto& j:leaps)if(s>=j.a&&s<=j.b)mid=true;
       if(mid)continue;
       P at=course(s+(f?-24.1:46.5));spatter(at,timeL-timeAt(s),k*7+f,false);
    }
}
}
