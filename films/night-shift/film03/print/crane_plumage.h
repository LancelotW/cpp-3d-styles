#pragma once
namespace cranes { namespace relief {
// A feather is a curved rachis with two separately cut vanes. The tip
// splits are anchored to the barb that carries them through a wing stroke.
struct Quill {
    Pt root,bow,tip,across;
    double width,broad;
    Quill(Pt a,Pt b,Pt d,double w,double q=.42)
        :root(a),bow(b),tip(d),across((d-a).unit().perp()),width(w),broad(q){}
    Pt stem(double t)const{return quad(root,bow,tip,t);}
    double span(double t)const{
        return width*std::pow(std::max(.0,t*(1.-t)*4.),broad)*(.73+.37*t);
    }
    Pt edge(double t,double side) const{
        Pt along=lerp(bow-root,tip-bow,t).unit();
        return stem(t)+along.perp()*(span(t)*side);
    }
    void path(Ctx c, uint32_t key, double lift=0.)const{
        M(c,root);
        double v=.66+.26*(stir(key)*2.328306436538696e-10);
        for(int i=0;i<2;i++){
            double side=i?-.97:.83;
            auto a=[&](double t,double q=1.){return edge(i?1-t:t,side*q);};
            if(!i){
                Q(c,a(.18,1.16),a(.41));Q(c,a((.41+v)*.5,1.08),a(v));
                if((key%3)!=0){L(c,a(v-.086,.61));L(c,a(v+.026,.99));}
                Q(c,a((.965+v)*.5,1.18),a(.965));Q(c,a(.99,1.24),tip);
            }else{
                Q(c,a(.008,1.3),a(.065));Q(c,a(.132,1.11),a(.22));
                if(key%4==1){L(c,a(.286,.68));L(c,a(.241));}
                Q(c,a(.37,1.06),a(.59));Q(c,a(.87,1.17),a(1));
            }
        }
    }
    void cut(Ctx c, Ink plate, Ink line, uint32_t key,int strokes, double contrast=1., bool dark=false)const{
        Dice r(key);path(c,key);fill(c,plate);solid(c);
        // A slender split instead of a continuous boundary around the feather.
        if(strokes){
            const double t=r(.21,.46);
            Pt a=edge(t,-.94),b=edge((.97+t)*.5,-1.),d=edge(.974,-.95);
            brush(c,a,b*2-(a+d)*.5,d,r(.73,1.81),line,contrast*r(.38,.78));
            a=stem(r(.19,.39));b=stem(.64);d=stem(r(.9,.975));
            brush(c,a,b*2-(a+d)*.5,d,r(.66,1.44),line,r(.18,.45)*contrast);
            if(strokes>6){
                fill(c,line,contrast*r(.23,.48));
                for(int k=0;k<strokes;k++){
                    double y=r(.31,.906),side=k%2?.82:-.96;
                    Pt q=edge(y,r(.03,.42)*side),z=edge(y+r(.039,.085),side);
                    nick(c,q,lerp(q,z,.6)+(tip-root).unit()*r(.26,1.96),z,r(.31,1.06));
                }solid(c);
            }
        }
    }
};
inline void bustle(Ctx c,const Pose&p){
    // The "tail" of a resting crane is, in fact, long folded secondaries.
    // They fall in separate rhythms over the shorter white rectrices.
    double folded=1-sm(.13,.73,p.wingOpen);
    if(folded<.015)return;
    push(c);shift(c,-65,-15);scale(c,.18+.82*folded,.18+.82*folded);
    CGContextRotateCTM(c,(1.-folded)*.32);shift(c,65,15);
    Dice r(904);
    M(c,-26,-51);C(c,-128,-88,-206,-8,-203,62);
    Q(c,-179,85,-128,96);Q(c,-74,60,-10,13);
    tone(c,0x24394b,0x0b141e,-46,92);
    for(int k=0;k<19;k++){
        double t=k/18.,n=std::sin(pi*t);
        Pt a={-45.-60*t,-37.-16*t},z={-74.-139.*t+r(-7,6),57.+44*n+16*t+r(-12,13)};
        z=z+Pt{(3+7*t)*p.wind,(5+6*t)*p.wind+4*p.ruffle*(2*t-1)};
        Pt g={z.x-5+9*t,-19-35*t+r(-10,7)};
        double w=r(16,25);Quill q(a,g,z,w,.44+.16*t);
        q.cut(c,blend(0x0d1721,0x263d4f,r(.03,.78)),0x9aafb0,954+k*13,22,1.43,true);
        brush(c,q.edge(.38,.49),q.edge(.74,.79),q.tip,r(1.,3.),0x030e18,.59);
    }
    // Ink thins into individual filaments beyond the last two vanes.
    fill(c,0x122435);
    for(int k=0;k<14;k++){
        double a=r(-18,8),b=r(-9,9),w=r(.63,1.97);
        stripe(c,{-120.+a,-42},{-171.+a,-35},{-203.+a,15},{-205.+a+p.wind*10.,75.+b+p.wind*14.},w);
    }solid(c);pop(c);
}
inline void breast(Ctx c,const Pose&p){
    bustle(c,p);
    M(c,93,-86);C(c,126,-71,146,-35,135,1);
    C(c,122,43,82,74,41,80);Q(c,-12,91,-68,66);
    C(c,-108,42,-139,23,-171,13);Q(c,-195,10,-210,15);
    Q(c,-175,-21,-143,-42);C(c,-112,-64,22,-112,93,-86);
    tone(c,0xfffbe8,0x9ab2b8,-12,85);
    // A low horizontal band of pale blue ink at the leg roots.
    Dice r(772);for(int i=0;i<122;i++){
        double u=r(.04,.94),v=r(0,1);
        Pt a={111-13*v,23-32*v},b={77,99-34*v},d={-21,83-35*v},g={-115,35-12*v};
        double q=r(.043,.21);
        Pt x=bez(a,b,d,g,u),z=bez(a,b,d,g,u+q),y=bez(a,b,d,g,u+q*.5);
        brush(c,x,y*2-(x+z)*.5+Pt{0,r(.26,2.7)},z,r(.54,2.4),i%4?0xf6efda:0x526e7f,r(.13,.51));
    }
    // A much lighter second printing down the curve of the breast.
    fill(c,0xfcf8e7);M(c,101,-81);C(c,130,-58,142,-18,126,8);
    C(c,109,39,73,58,40,63);Q(c,-15,57,-57,3);
    Q(c,-53,-79,101,-81);solid(c);
    for(int i=0;i<43;i++){
        double u=r(.05,.77),dv=r(.09,.21),inset=r(3,31);Pt a={110-inset,-73},b={157-inset,-15},end={82-inset,49};
        Pt x=quad(a,b,end,u),z=quad(a,b,end,u+dv),y=quad(a,b,end,u+dv*.5);
        brush(c,x,y*2-(x+z)*.5+Pt{r(.3,2.5),1},z,r(.64,2.7),i%3?0x7c979b:0xfffee9,r(.09,.36));
    }
}
inline void folded(Ctx c,const Pose&p){
    double cover=1-sm(.24,.88,p.wingOpen);
    if(cover<.01)return;
    push(c);shift(c,54,-33);CGContextRotateCTM(c,.35*(1-cover));
    scale(c,.29+.71*cover,.39+.61*cover);shift(c,-54,33);
    M(c,93,-77);C(c,74,-103,-46,-109,-137,-52);
    Q(c,-189,-26,-213,20);C(c,-165,6,-118,51,-30,57);
    C(c,21,64,71,30,90,-10);Q(c,109,-52,93,-77);
    tone(c,0xfffce9,0xc7d1c8,-58,65);
    Dice r(57937);
    // Three orders of coverts, each shingled over the one beneath.
    for(int row=0;row<3;row++){
        int n=14+4*row;
        for(int j=0;j<n;++j){
            double t=j/double(n-1),s=std::sin(t*pi),q=row*.5;
            Pt a={32+56*t+17*q,-68+16*t+12*q};
            Pt z={-215+160*t+q*(105-34*t)+r(-7,5),18.+39.*s+23.*t-55.*q+r(-4,4)};
            z.y-=p.ruffle*(9*q+3)*s*(.92+.26*std::cos(16*t));
            z.x+=p.wind*(1-t)*r(1,6);
            Pt mid={mix(a.x,z.x,.61)-8.-19*(1-t),mix(a.y,z.y,.53)+mix(-42.,32.,t)+q*13};
            Quill f(a,mid,z,r(12,20)-1.6*q,.43+.14*q);
            Ink plate=blend(0xd4dfd9,0xfffbe9,r(.52,.84)+q*.13);
            f.cut(c,plate,0x557684,3280+row*119+17*j,row?13:22,1.18-.25*q);
        }
    }
    // Crown of the mantle and its longer broken white whiskers, lifted by wind.
    fill(c,0xfffbe9);M(c,51,-88);C(c,-28,-99,-102,-74,-159,-36);
    C(c,-68,-65,-29,14,34,-9);Q(c,71,-13,93,-52);
    Q(c,90,-82,51,-88);solid(c);
    for(int i=0;i<83;i++){
        double u=r(.05,.91),v=r(0,.97),end=u+r(.05,.19);
        Pt a={60+23*v,-77+18*v},b={-5,-109+119*v},g={-84,-72+40*v},d={-154,-36+29*v-6*p.ruffle};
        Pt x=bez(a,b,g,d,u),z=bez(a,b,g,d,end),y=bez(a,b,g,d,(u+end)*.5);
        brush(c,x,y*2-(x+z)*.5+Pt{-1,r(.6,3.5)},z,r(.6,2.1),i%4?0x7897a0:0xf8f5df,r(.14,.45));
    }
    pop(c);
}
} } // relief
