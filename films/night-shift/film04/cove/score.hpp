#pragma once
#include "legacy_score.hpp"

// Keep the original sequence, pitches, rests, room and hand timings.
// Both stretches of writing use the same struck vessels. The centre
// section starts eight seconds later on the current film clock.
inline double legacyMusicWindow(double x){
 return (1.-rise(12.35,12.62,x)+rise(16.64,16.75,x))
  *(1.-rise(4.84,4.98,x)+rise(7.04,7.10,x))
  *(1.-rise(23.03,23.23,x)+rise(26.66,26.76,x))
  *(1.-rise(29.94,30.15,x)+rise(31.53,31.62,x))
  *(1.-rise(40.80,41.15,x)+rise(46.27,46.38,x))
  *(1.-rise(49.31,49.49,x)+rise(50.74,50.84,x))
  *(1.-rise(52.69,52.88,x)+rise(53.96,54.06,x))
  *(1.-rise(55.20,55.35,x)+rise(56.25,56.35,x))
  *(1.-rise(60.15,60.24,x)+rise(64.13,64.22,x))
  *(1.-rise(67.10,67.35,x)+rise(76.45,76.55,x))
  *(1.-rise(85.65,86.04,x));
}
inline void retainMiddle(Mix&m){
 if(!m.use("music"))return;
 Mix old(88.,m.metadataOnly);old.stem="music";old.phrase="retained original score (+8 seconds)";
 legacyComposition(old);
 for(auto n:old.notes)if(n.at>=8.&&n.at<67.35){n.at+=8.;m.notes.push_back(n);}
 if(m.metadataOnly)return;
 room(old.music,old.musicSend,1.21,.86);
 const int offset=samples(8.);
 for(int i=samples(8.);i<samples(67.35);i++){
  double t=i*dt,g=legacyMusicWindow(t)*rise(8.,8.04,t);
  m.music[i+offset].add(old.music[i].l*g,old.music[i].r*g);
 }
}

inline void newWriting(Mix&m){
 if(!m.use("music"))return;
 Hands p{m};Random timing{0x636f766572657475ULL};
 auto n=[&](double t,double midi,double v,double held=.66,double pan=.12){p.vessel(t,midi,v,held,pan);};
 auto bass=[&](double t,double midi,double v,double held=.86){p.vessel(t,midi,v,held,0.,true);};
 auto d=[&](double t,double midi,double v,bool mute=false){p.skin(t+timing.between(-.005,.005),midi,v,-.12,mute);};
 auto rim=[&](double t,double v,double pan=.19){p.rim(t+timing.between(-.003,.003),v,pan);};

 // Exposed, already alive. The question does not complete before the bird.
 m.phrase="naked / unfinished question";
 bass(.24,55,.11,.61);n(.44,67,.19,.48,-.10);n(1.02,74,.14,.43,.03);
 // The peck and very quick little escape have their own empty air.
 m.phrase="naked / escaped for now";
 const double dashT[]={3.36,3.68,4.03,4.29,4.75};
 const int question[]={55,62,65,64,58};
 for(int j=0;j<5;j++)n(dashT[j],question[j],j==0?.25:.21,j==4?.55:.32,-.06+.045*j);
 d(3.39,43,.16,true);rim(3.98,.11);d(4.59,50,.12,true);

 m.phrase="leaf / trying a shelter";
 bass(6.51,55,.095,.58);n(6.58,65,.18,.27,.04);n(7.08,64,.17,.42,.12);
 // Its failed grasp at 8.625 is completely unscored.
 m.phrase="leaf / another question";
 n(9.24,62,.19,.39,-.04);n(9.70,65,.18,.31,.08);
 n(10.15,64,.17,.38,.13);n(10.70,58,.17,.52,-.07);

 m.phrase="found / blue possibility";
 n(11.16,74,.14,.49,.22);n(11.68,70,.12,.38,.17);
 // The hook, vulnerable entry and full plastic clamp are unscored.
 bass(13.70,43,.15,.76);
 m.phrase="found / the cap becomes his question";
 const double capT[]={14.45,14.79,15.13,15.39,15.80};
 const double capV[]={.34,.24,.25,.22,.27};
 for(int j=0;j<5;j++)n(capT[j],question[j],capV[j],j==4?.56:.34,-.08+.04*j);

 // The original newly-housed phrase continues at 72.22–74.83. A still
 // smaller question comes out of it: the same animal, without the shelter.
 m.phrase="notice / the smaller crab";
 n(75.16,67,.20,.54,-.19);n(75.63,74,.15,.42,-.18);
 n(76.16,77,.17,.31,-.15);n(76.59,76,.14,.41,-.13);
 n(76.98,70,.12,.38,-.16);

 // He chooses to return. The old home phrase opens into a longer arc:
 // strength comes from harmony and a human hand, not a percussion swell.
 m.phrase="return / a decision";
 bass(77.80,43,.23,1.02);n(77.84,55,.34,.55,.13);
 n(78.22,62,.30,.54,.15);n(78.68,64,.32,.61,.17);
 m.phrase="heave / returning the favour";
 bass(79.10,48,.17,1.02);n(79.15,67,.33,.61,.19);
 n(79.16,60,.095,1.12,-.09);n(79.72,66,.29,.49,.18);
 n(80.28,64,.32,.51,.15);bass(80.62,50,.16,.90);
 n(80.79,62,.33,.48,.11);n(81.18,59,.29,.53,.08);
 n(81.67,62,.30,.48,.12);n(82.00,67,.25,.55,.17);
 d(78.32,43,.14,true);rim(79.02,.09);d(80.02,50,.12,true);
 // The flip, the real bill strike and the held little lid receive no
 // orchestral impact. The next note comes after the testing lever.
 m.phrase="listen / safe enough to look";
 bass(86.82,43,.15,1.05);n(86.80,62,.23,.78,.05);
 n(87.38,59,.24,.83,.04);n(87.98,55,.26,.80,.10);

 // Two versions of the old warm line answer one another. No physical
 // sound is attached to the feeler meetings at 89.625 and 90.208333.
 m.phrase="touch / the larger voice";
 const int home[]={55,62,64,59,55};
 const double hero[]={88.46,89.13,90.40,91.05,91.68};
 for(int j=0;j<5;j++)n(hero[j],home[j],j==4?.23:.22,j==4?.83:.55,.15);
 m.phrase="touch / the smaller answer";
 const double small[]={88.62,89.34,90.56,91.22,91.85};
 for(int j=0;j<5;j++)n(small[j],home[j]+12,j==4?.16:.145,j==4?.76:.48,-.17);
 bass(88.48,48,.11,.89);bass(90.43,50,.10,.84);

 // Waiting is part of the kindness. A long room-cleared rest gives the
 // little blue traveller time to catch up. Then only a shared small home.
 m.phrase="together / caught up";
 bass(95.91,43,.13,.69);n(96.00,55,.21,.73,.13);
 n(96.02,59,.10,.68,.04);n(96.40,67,.14,.70,-.16);
}

inline double newMusicWindow(double t){
 // The lifted lid, its slip and second push have to carry through the
 // rising phrase. Leave the last shared chord at its own natural level.
 double g=1.-.108*rise(71.91,72.33,t)*(1.-rise(81.94,82.38,t));
 g*=1.-.133*rise(79.46,80.09,t)*(1.-rise(81.89,82.25,t));
 for(auto q:{std::array<double,4>{1.39,1.55,3.17,3.34},
             std::array<double,4>{7.40,7.55,9.10,9.22},
             std::array<double,4>{11.94,12.07,13.60,13.69},
             std::array<double,4>{76.94,77.12,77.67,77.79},
             std::array<double,4>{82.18,82.35,86.65,86.78},
             std::array<double,4>{93.35,93.60,95.76,95.90}})
  g*=1.-rise(q[0],q[1],t)*(1.-rise(q[2],q[3],t));
 return g;
}
inline void music(Mix&m){
 newWriting(m);
 if(!m.metadataOnly&&m.use("music"))room(m.music,m.musicSend,1.21,.86);
 retainMiddle(m);
}
inline void printNotes(Mix&m){
 std::stable_sort(m.notes.begin(),m.notes.end(),[](const auto&a,const auto&b){return a.at<b.at;});
 puts("seconds,instrument,midi,velocity,held_seconds,phrase");
 for(const auto&n:m.notes)printf("%.6f,%s,%.3f,%.6f,%.6f,%s\n",n.at,n.kind.c_str(),n.midi,n.velocity,n.held,n.phrase.c_str());
}
