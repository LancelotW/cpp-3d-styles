#pragma once
#include <vector>
namespace wetsteps {
struct Step {float time,x,z,scale;int number,index;bool lift;};
struct Cast {
    std::vector<Step> contacts;
    int inFocus=-1;
    float finalX=0,finalZ=0;
};
Cast crossing();
}
