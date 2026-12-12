// Export our exact drill sites in a light, dependency-free form for the
// neighbouring macro unit. Regenerate with sh offshoots.sh after replanting.
#include "quarry.h"
int main(){
    puts("#pragma once\n#include \"garden.h\"");
    puts("// Younger occupants outside the shared 80 x 40 mm core. Same convention.\n// Computed by reef::satellites in quarry.h. All lengths are millimetres.");
    puts("namespace rib_garden {\ninline const std::vector<Plant>& outliers(){\n    static const std::vector<Plant> result={");
    for(auto&f:reef::satellites())printf("        {%.9ff, %.9ff, %.9ff, %.9ff, %.9ff, %.9ff, %.9ff, %d},\n",f.u,f.v,f.stem,f.diameter,f.crown,f.phase,f.tone,f.id);
    puts("    };\n    return result;\n}\n}");
}
