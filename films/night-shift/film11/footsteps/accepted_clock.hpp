#pragma once
#include "accepted_audio.hpp"
struct FilmCue{double t;const char*name;};
inline void cueList(double duration=144.){
 const FilmCue original[]={
 {.06,"linen close to the pressed dough"},{2.20,"bronze torque"},{2.28,"first wet separation"},{2.64,"second small tug"},{3.03,"stamp clears the bread"},{4.65,"stamp out of frame; no impact"},
 {7.58,"rope begins through wooden block"},{8.16,"sail foot first pop"},{8.66,"rope release ends"},{8.91,"sail foot second pop"},{9.22,"sail settles"},
 {15.,"inside the hot oven"},{24.58,"shutter first faint knock"},{24.82,"shutter second faint knock"},{25.71,"awning catches air"},{26.90,"small awning ring touches"},{26.92,"close doves begin"},{28.03,"close flock clears"},{29.68,"last distant wing fleck"},
 {31.90,"peel enters"},{32.75,"wooden peel scrape begins"},{34.12,"scrape ends"},{34.15,"loaf and peel jolt"},{34.27,"hot flour shower"},{34.68,"loaf lifts"},{39.22,"last score resonance has left"},{39.50,"first distant boom"},
 {43.25,"wine ripples; small table strain"},{44.81,"single fly crosses"},{45.86,"one distant dog"},{47.34,"olive leaves"},{47.42,"summit ash visible"},{48.87,"overhead linen flap"},{49.53,"distant flock rises"},{51.91,"distant flock clears"},
 {54.458,"high discharge, visual only; no close crack"},{54.583,"small optical echo"},{57.43,"first close oar enters"},{58.68,"second oar enters"},{59.93,"third oar enters"},{60.60,"merchant sheet snaps taut"},{60.94,"second canvas thud"},
 {67.65,"wine breaks over rim"},{69.28,"potsherd strikes nearby"},{69.46,"grit begins"},{70.33,"grit ends"},
 {71.,"ground-hugging front"},{72.542,"pale optical discharge"},{73.10,"front clears back of town"},{76.208,"harder distant flash"},{76.375,"second distant flash"},{76.60,"front crosses roofs"},{78.30,"arcades and last lights disappear"},{79.80,"front enters sea"},
 {80.,"cut inside; exterior pressure muffles"},{81.61,"cup begins sliding"},{82.05,"oil lamp extinguishes"},{83.40,"complete obscurity"},{85.,"carbonised surface resolves in ash"},{90.,"optical reflection; room perspective changes without impact"},
 {94.62,"modern footsteps begin"},{96.76,"child's shoe contacts marble"},{96.80,"one rubber-sole squeak / passing glass reflection"},{104.,"group has fallen quiet"},
 {106.50,"caption: a loaf survived"},{111.20,"caption: name of an enslaved man"},{118.,"real silence begins with the name close-up"},{123.45,"Celer appears in silence"},{128.40,"the same first separation is remembered alone"},{128.76,"remembered smaller tug"},{129.15,"remembered stamp clears"},{132.,"exclusive end"}};
 vector<FilmCue> list;
 for(auto q:original){if(q.t==69.28)q.t=69.29;if(q.t>=85.)q.t+=12.;list.push_back(q);}
 const FilmCue additions[]={
 {57.00,"mother and child at landing, about 24 metres"},
 {57.50,"mother looks back"},{57.515,"one brief distant wordless human call"},
 {57.75,"child stumbles and catches itself"},{58.00,"basket strikes the timber"},
 {58.50,"mother catches the child"},{58.79,"child clears the footboards"},{59.33,"child settles at shoulder"},
 {59.538,"loaded running step 1"},{59.817,"loaded running step 2"},{60.131,"loaded running step 3"},
 {60.435,"loaded running step 4"},{60.749,"loaded running step 5"},{61.056,"loaded running step 6"},
 {60.83,"one-armed reach after the departing skiff"},{61.335,"right sandal plants on the end boards"},{61.536,"left foot arrests the remaining momentum"},{62.22,"pair reach the left frame edge"},{62.42,"pair vanish; passing opening closes"},
 {65.17,"shadow runner foot 1"},{65.47,"shadow runner foot 2"},{65.79,"shadow runner foot 3"},
 {66.10,"shadow runner foot 4"},{66.43,"shadow runner foot 5"},{66.77,"shadow runner foot 6"},
 {69.339,"tiny wooden wheel tick as the clay horse rolls"},{69.648,"clay horse lands on its side"},{69.762,"clay horse rocks back down"},
 {80.74,"hard plaster tick"},{81.28,"inflow through left opening"},{81.72,"airborne grit gains weight"},
 {85.00,"centuries insert begins close inside the buried room"},{85.80,"camera leaves the table through earth"},
 {88.00,"cross section opens to changing daylight and seasons"},{88.03,"first compressed rain"},
 {89.22,"dry summer texture"},{90.55,"autumn leaves"},{91.97,"winter air"},{93.17,"another wet season on a new roof"},
 {94.00,"return down through rock"},{95.25,"small chisel ting"},{95.62,"scratch begins"},{96.25,"scratch ends"},
 {96.33,"first grains fall as light finds the table"},{97.00,"cut to original coal shot"}
 };
 list.insert(list.end(),std::begin(additions),std::end(additions));
 std::stable_sort(list.begin(),list.end(),[](const FilmCue&a,const FilmCue&b){return a.t<b.t;});
 std::puts("seconds       sample  cue");
 for(const auto&q:list){double t=q.t*duration/144.;std::printf("%10.6f %10d  %s\n",t,samples(t),q.name);}
}
