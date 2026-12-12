// Geometric checks only. No shot sequence is rendered by this program.
#include "../proof.hpp"
#include "proboscis.hpp"
#include "limbs.hpp"
#include <cstdio>
#include <cmath>
using namespace giants;

namespace {
int failures=0;
void expect(bool ok,const char* why){
    if(!ok){std::fprintf(stderr,"%s\n",why);++failures;}
}
struct High {
    double value=0,time=0;
    int side=0,index=0;
    void check(double x,const Pose&g,int j){
        if(x>value){value=x;time=g.s;side=g.side;index=j;}
    }
    void print(const char* label) const {
        std::printf("%s %.8f",label,value);
        if(side)std::printf(" at %.6f %s [%d]",time,side>0?"red":"blue",index);
        std::puts("");
    }
};

bool crossEdges(P p,P end,P q,P other){
    if(std::max(p.x,end.x)<std::min(q.x,other.x)||std::max(q.x,other.x)<std::min(p.x,end.x)||
       std::max(p.y,end.y)<std::min(q.y,other.y)||std::max(q.y,other.y)<std::min(p.y,end.y))return false;
    P a=end-p,b=other-q;
    double k=cross(a,b);
    if(abs(k)<1.e-8)return false;
    double u=cross(q-p,b)/k,v=cross(q-p,a)/k;
    return u>=0.&&u<=1.&&v>=0.&&v<=1.;
}
struct Sample {
    int poses=0,single=0,travel=0,loops=0,submerged=0;
    High slip,reverse,crossing,reach,jerk,unloaded;
    void note(const Pose&g,const Pose&prev,const Pose&first){
        ++poses;
        int supported=0;
        for(int i=0;i<4;i++){
            const auto& a=g.gait[i];
            if(a.lift<.13)++supported;
            if(g.s+1.e-6<a.up&&prev.s>=a.down+.000001){
                slip.check(length(g.foot[i]-prev.foot[i]),g,i);++travel;
            }
            if(a.lift<=1.e-11&&prev.gait[i].lift<=1.e-11)
                unloaded.check(length(g.foot[i]-prev.foot[i]),g,i);
            Limb l(g,i);
            reach.check(abs(l.sole.x-l.high.x),g,i);
        }
        if(supported<2)++single;
        for(int j=0;j<=Pose::rings;j++){
            P a=g.chain[j];
            expect(std::isfinite(a.x)&&std::isfinite(a.y),"Non-finite trunk station");
            if(a.y+.46*g.width(j/double(Pose::rings))>bed(a.x))++submerged;
            jerk.check(length(a+first.chain[j]-2.*prev.chain[j]),g,j);
        }
        Inks m(g);Tube tube{g,m};
        constexpr int n=Tube::sections;
        P outline[2][n+1]{},mid;
        bool folded=false;
        for(int i=0;i<=n;i++){
            auto ring=tube.hoop(i/double(n));
            P d=norm(ring.c-mid);mid=ring.c;
            for(int k:{0,1}){
                auto* p=outline[k];p[i]=ring(k?-1.:1.);
                if(!i)continue;
                reverse.check(-dot(d,p[i]-p[i-1]),g,i);
                if(folded)continue;
                for(int j=0;j<i-2;j++){
                    if(crossEdges(p[j],p[j+1],p[i-1],p[i])){
                        folded=true;crossing.check(i-j,g,i);break;
                    }
                }
            }
        }
        if(folded)++loops;
    }
    void run(int start,int end,bool young){
        for(int side:{RED,BLUE}){
            Pose last=pose(start-1./24.,side,young),old=pose(start-2./24.,side,young);
            for(int f=start*24;f<end*24;f++){
                Pose g=pose(f/24.,side,young);note(g,last,old);old=last;last=g;
            }
        }
    }
};

// Measure separation of the actual inked contours in the camera plane.
// Positive is open air. A negative number measures overlapping pigment.
double apart(double t){
    auto r=pose(t,RED),b=pose(t,BLUE);
    View view;view.set(Shot::old,60);
    view.lens(mix(r.tip,b.tip,.5),20.);
    begin(view,1216,860,1,0);
    auto draw=[](const Pose&g){
        Inks m(g);Place at(g.shoulder,g.scale,0,g.side<0);Tube{g,m}.end();
    };
    draw(r);
    int first[860]{};
    for(int y=0;y<page.h;y++){
        int at=page.w-1;
        while(at>=0&&!page.raster[y*page.w+at])at--;
        first[y]=at;
    }
    page.flood(0);draw(b);
    int gap=page.w;
    for(int y=0;y<page.h;y++){
        int at=0;
        while(at<page.w&&!page.raster[y*page.w+at])at++;
        gap=min(gap,at-first[y]-1);
    }
    return gap/(page.w/view.span);
}
P young(P p){return {.48*p.x,32.+.48*(p.y-32.)};}
void cues(){
    double before=apart(97.50),contact=apart(97.55),after=apart(2342./24.);
    printf("Drawn fingertip gap at 97.50 / 97.55 / 97.5833 = %.5f / %.5f / %.5f cm\n",before,contact,after);
    expect(before>.10&&abs(contact)<.033&&after<-.066,"Fingertip cue drift");
    for(int side:{RED,BLUE}){
        auto g=pose(entry(side),side);
        expect(abs(g.foot[0].y-bed(g.foot[0].x))<1.e-5,"First pad missed entry cue");
        auto adult=pose(105.,side),calf=pose(105.,side,true);
        for(int i=11;i<=Pose::rings;i++)
            expect(length(young(adult.chain[i])-calf.chain[i])<.001,"Discontinuity at the age change");
        auto recall=pose(200.65,side,true),title=pose(132.4155625,side,true);
        for(int i=0;i<=Pose::rings;i++)
            expect(length(recall.chain[i]-title.chain[i])<.001,"Summer reprise diverged from the title");
        for(int i=0;i<4;i++)expect(length(recall.foot[i]-title.foot[i])<.03,"Summer reprise pad missed its mark");
    }
    expect(abs(pose(93.5,BLUE).foot[1].x-305.)<.001,"Half step missed its mark");
    for(auto& play:game){
        auto g=pose(play.send,play.side);
        expect(length(g.tip-play.spout)<.001,"Spurt tip missed its mark");
        expect(pose(play.sip,play.side).tip.y>0.,"Spurt was released without sipping");
    }
    for(int f=97*24;f<145*24;f++){
        double t=f/24.;bool calf=t>=105.&&t<141.;
        auto r=pose(t,RED,calf),b=pose(t,BLUE,calf);
        if(r.knot<=0.)continue;
        double ob=overpass(r,b);
        if(ob<1.0){
            double margin=1.e4;
            for(int i=170;i<=280;i++){
                double u=i/280.;
                margin=min(margin,length(r.trunk(ob)-b.trunk(u))-.5*(b.width(u)+r.width(ob)));
            }
            expect(margin>.0,"Overpass paint joint is visible");
        }
    }
}
}
int main(){
    Sample survey;
    survey.run(0,105,false);
    survey.run(105,141,true);
    survey.run(141,209,false);
    survey.run(190,209,true);
    printf("%d poses, %d planted intervals, %d with under two supports, %d folded outlines, %d riverbed intrusions\n",
        survey.poses,survey.travel,survey.single,survey.loops,survey.submerged);
    survey.slip.print("Maximum displacement while planted (cm)");
    survey.unloaded.print("Maximum displacement with both sampled lifts zero (cm)");
    survey.reach.print("Maximum fore-aft splay (shoulder-relative cm)");
    survey.reverse.print("Most negative contour advance (cm)");
    survey.crossing.print("Longest folded arc (stations)");
    survey.jerk.print("Largest 24 Hz second difference (cm per frame squared)");
    expect(survey.single==0,"At least two feet must carry the load");
    expect(survey.loops==0,"Folded trunk outline");
    expect(survey.slip.value<1.e-6,"Planted pad slipped");
    expect(survey.unloaded.value<.0001,"Pad travelled without lifting");
    expect(!survey.submerged,"Trunk struck the riverbed");
    cues();
    if(!failures)puts("All geometric checks passed.");
    return failures?1:0;
}
