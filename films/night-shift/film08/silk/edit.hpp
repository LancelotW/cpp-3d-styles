#pragma once
#include "audio.hpp"

namespace Reprise {
constexpr double duration=57.5;
struct Splice {const char*shot;double start,end,original;};
// Picture EDL at 24 fps. Ear includes the actual preparatory lift, old 12–14.
// A source interval is copied after the old performance has been synthesized;
// this preserves the attack, player state and pitch of the original waltz.
inline constexpr Splice edits[]={
    {"overture",0,6,0},{"offence",6,8.25,6},
    {"ear",8.25,10.25,12},{"chance",10.25,13.75,14},
    {"volte",13.75,16.25,18},{"decision",16.25,20.5,27.75},
    {"who",20.5,24,32},{"upbeat",24,28,36},
    {"solo",28,34,40},{"brio",34,38,46},
    {"release",38,43,50},{"curtain",43,46.75,55},
    {"encore",46.75,50.5,61.25},{"defeat",50.5,53.5,65},
    {"title",53.5,57.5,68}
};
inline Track cut(const Track&source,double seconds){
    const double scale=seconds/duration;
    Track out(samples(seconds));
    for(const auto&e:edits){
        int a=samples(e.start*scale),b=samples(e.end*scale),old=samples(e.original*scale);
        for(int i=a;i<b&&i<int(out.size());i++){
            int j=old+i-a;
            if(j>=0&&j<int(source.size()))out[i]=source[j];
        }
    }
    // These two picture cuts skip the very last, inaudible room decay of a
    // fold. Six milliseconds protects the splice without moving an attack.
    for(double at:{8.25,13.75}){
        int end=samples(at*scale),first=end-samples(.006*scale);
        for(int i=first;i<end;i++){
            double w=1.-smooth(double(i-first)/max(1,end-first));
            out[i].l*=w;out[i].r*=w;
        }
    }
    return out;
}
struct Cue{double at;const char*text;};
inline void cues(double seconds){
    vector<Cue> c={
        {0,"G-major waltz, 120 bpm; original printed performance"},
        {6,"orchestra and its hall stop dead"},
        {6.58-SugarPaper::firstGrip,"glove slides into the pleat"},
        {6.48,"glove begins first twist"},{6.58,"first involuntary KRRIP"},
        {7.13,"second crack"},{8.25,"cut to ear; old 12–14"},
        {9.75,"maestro preparatory lift; old 13.5"},
        {10.25,"same waltz restarts on the cut"},
        {10.77,"first attempted quiet fold"},{11.25,"second attempted fold"},
        {11.75,"third attempted fold"},{12.75,"absolute second orchestra stop"},
        {12.92,"one guilty last slip"},{13.23,"loose creases settle"},
        {14.23,"small coat movement with the maestro's turn"},
        {16.25,"decision; removed dictate remains absent"},
        {17.08,"quiet stage-foot pivot"},{18.08,"second pivot settles"},
        {19.3,"baton points toward the box; unscored"},
        {20.5,"sweet held motionless"},{20.875,"distant followspot shutter opens"},
        {21.057083333,"manual followspot pan begins"},
        {21.791666667,"beam arrives on the green sweet; no musical accent"},
        {22.291666667,"gloves collect the still-held sweet"},
        {22.458333333,"sleeves rise into playing position"},
        {23.75,"lift settled"},{24.4,"maestro's solemn nod"},
        {27.829,"final preparatory upbeat"},
        {28,"unaccompanied wrapper cadenza, 120 bpm"},
        {34,"orchestra joins at 180 bpm"},
        {39.208333333,"primary wrapper trill begins"},
        {40.375,"last primary trill accent"},
        {40.666666667,"final sheet SNAP, release frame 64"},
        {41.333333333,"sweet lands; orchestra clears the glass tap"},
        {41.6,"last glassy tap"},{42,"huge concluding G chord"},
        {42.72,"bowing ends, resonant tail"},{44.3,"first audience palms"},
        {45.1,"maestro bows; ovation gathers"},
        {46.75,"hard cut to encore; ovation is gone"},
        {ConcertoScore::bagCrinkle-14.5-SugarPaper::liftLead,"crisps settle as the packet rises"},
        {48.9,"large fresh bag revealed"},{49.24,"bag creases once"},
        {51.7,"wrist gives up; no musical comment"},
        {52.666666667,"offscreen large CRUMP"},
        {53.5,"hard cut to title"},{55.75,"small offbeat fold and original pizzicato"},
        {57.5,"exclusive end"}
    };
    c.erase(std::remove_if(c.begin(),c.end(),[](const Cue&q){return !*q.text;}),c.end());
    for(double t:ConcertoScore::wrapperSolo)c.push_back({t-12,"solo wrapper attack"});
    for(double t:ConcertoScore::releaseAttacks)c.push_back({t-12,"release quarter-note attack"});
    for(double t:ConcertoScore::trillAccents)c.push_back({t-12,"primary trill accent"});
    std::stable_sort(c.begin(),c.end(),[](const Cue&a,const Cue&b){return a.at<b.at;});
    puts("seconds       sample  cue");
    for(const auto&q:c){double t=q.at*seconds/duration;printf("%10.6f %10d  %s\n",t,samples(t),q.text);}
}
}
