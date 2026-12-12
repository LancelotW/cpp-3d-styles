#pragma once
// Seconds on the 24 fps release clock. The lens, sleeve, leaf and edit
// all refer to the same events as the sound effects.
namespace last_try {
constexpr double up=63.+15./24., down=64.+3./24., land=64.+15./24.;
constexpr double feel=64.+19./24., give=65.+5./24., catchAgain=65.+17./24.;
constexpr double lose=66.+6./24., slip=66.+14./24., bottom=66.+20./24.;
constexpr double dark=67.+1./24., turn=67.+6./24., follow=67.+15./24.;
constexpr double release=68.+10./24., coast=69.+7./24.;
}
