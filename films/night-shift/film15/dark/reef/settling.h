#pragma once

// Seconds on the deep-water unit's clock, shared with the dub. The two
// visible costal arches have different lengths and lose support in turn.
// Contact precedes final rest because the rib has a finite cross-section.
namespace settling {
struct Slip { float release, contact, rest; };
constexpr Slip forward{95.66f,96.925f,97.05f};
constexpr Slip aft{96.72f,98.16f,98.32f};
constexpr Slip nearRib(int i){return i==9?forward:aft;}
}
