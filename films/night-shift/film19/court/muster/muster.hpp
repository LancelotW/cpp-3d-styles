#pragma once
#include "ghat.hpp"
namespace muster {
inline void musterAt(const View& v,Layer layer){
    if(v.calf||v.shot==Shot::tremor||v.shot==Shot::regalia||v.shot==Shot::memory)return;
    if(v.right()<1430.&&v.left()>-1390.)return;
    Company row;
    blueApproach(v,layer,row);redApproach(v,layer,row);
    atTheFord(v,layer,row);inOrder(v,row);
    if(v.shot==Shot::evening)bathing(v,layer);
}
inline void back(const View& v) { musterAt(v,Layer::behind); }
inline void mirror(const View& v) { musterAt(v,Layer::water); }
inline void front(const View& v) { musterAt(v,Layer::ahead); }
} // namespace muster
