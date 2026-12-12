#pragma once
// Preserve the original floating-point clock operations for the unchanged
// first fifty seconds. The new full duration is 102 s; this duration member
// is the equivalent length on the original 98 s source clock.
struct Picture {
 double duration=98.;
 static Picture full(double seconds){return {seconds/102.*98.};}
 double at(double seconds)const{return seconds*duration/98.;}
 double nominal(double seconds)const{return seconds*98./duration;}
};
