#pragma once
// Drafted by tools/gen_headers.py for Umbra::Frustum: verify and fix; every
// line is from what matched files prove. sizeof 0x1C (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Umbra {
class Frustum {
public:
  int left;      // +0x0
  int right;     // +0x4
  int top;       // +0x8
  int bottom;    // +0xC
  int nearPlane; // +0x10
  int farPlane;  // +0x14
  int ortho;     // +0x18
};
} // namespace Umbra
typedef char
    Umbra__Frustum_off_left[offsetof(Umbra::Frustum, left) == 0x0 ? 1 : -1];
typedef char
    Umbra__Frustum_off_right[offsetof(Umbra::Frustum, right) == 0x4 ? 1 : -1];
typedef char
    Umbra__Frustum_off_top[offsetof(Umbra::Frustum, top) == 0x8 ? 1 : -1];
typedef char
    Umbra__Frustum_off_bottom[offsetof(Umbra::Frustum, bottom) == 0xC ? 1 : -1];
typedef char Umbra__Frustum_off_nearPlane
    [offsetof(Umbra::Frustum, nearPlane) == 0x10 ? 1 : -1];
typedef char Umbra__Frustum_off_farPlane
    [offsetof(Umbra::Frustum, farPlane) == 0x14 ? 1 : -1];
typedef char
    Umbra__Frustum_off_ortho[offsetof(Umbra::Frustum, ortho) == 0x18 ? 1 : -1];
typedef char Umbra__Frustum_size[sizeof(Umbra::Frustum) == 0x1C ? 1 : -1];
