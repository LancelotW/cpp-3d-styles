#pragma once
#include "cast.h"
#include "face.h"
#include "summer.h"
#include "handset.h"
#include "strides.h"
namespace gazette::beat {
inline void player(const Studio& s,const Officer& o,const Page& p,int id){
    Litho d(s,o,p,id);
    Blues(d,0).draw();
    Blues(d,1).draw();
    Shirt(d).draw();
    Arm(d,0).draw();
    Arm(d,1).draw();
    if(id==1)Radio(d).receiver();
    Palm(d,0).draw();
    Palm(d,1).draw();
    Head(d).print();
}
}
