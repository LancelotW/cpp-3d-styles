#pragma once
#include "../api.hpp"
#include "../giants/pose.hpp"

// All landmarks in world centimetres. No calls to the camera or paint engine
// in marks() or feather(), so the press can sample a dry point earlier.
namespace crowns {
using ford::P;
struct Marks {
    P eye, nose, plume, finger, shoe, driverEye, wrist, crown;
    P cheek, moustache, pin, ear, driverPalm, chin, toe;
    P cuff, sleeve, earring, band, ribbon;
};
struct Feather {
    P root,tip,perch; double angle=0;
    // Cubic spine. angle is the tangent at perch, pointing to tip.
    P lo,hi; double breadth=1,wet=0,roll=0;
    P at(double u) const { return ford::bez(root,lo,hi,tip,u); }
    P tangent(double u) const { return ford::quad(lo-root,hi-lo,tip-hi,u).unit(); }
};
inline Marks marks(const giants::Pose &g);
inline Feather feather(double seconds);
inline void riders(const giants::Pose &g);
inline void hands(const giants::Pose &g);
inline void plume(double seconds);
}
#include "movement.hpp"
#include "painting.hpp"
