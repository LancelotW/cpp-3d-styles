#pragma once
#include "lobby.h"

void autumn(Scene &s,float t);
// World-space centres. The camera can pick up either of the two principals.
V autumnVisitor(float t);
V autumnPassenger(float t);
