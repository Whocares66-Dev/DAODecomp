#pragma once
// Drafted by tools/gen_headers.py for Physics::ShapeUserRecord: verify and fix;
// every line is from what matched files prove. sizeof 0xC (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Physics {
class ShapeUserRecord {
public:
  void ResetOwner(); // 0x0081C8D0
  ShapeUserRecord(); // 0x0081C750
  // user-declared and empty: PhysicsScene's new[]/delete[] of them (0x0082B990,
  // 0x0082D410) go through
  // __ehvec_ctor/__ehvec_dtor with the folded empty destructor 0x005BDCF0
  ~ShapeUserRecord() {}

  int unk0;   // +0x0
  float unk4; // +0x4
  unsigned char
      unk8; // +0x8: allow emitter spawn (Physics::SetShapeAllowEmitterSpawn
            // 0x0081C830 stores the byte as passed)
  char pad_0009[0x3]; // +0x9 to the end, nothing proves a field
};
} // namespace Physics
typedef char Physics__ShapeUserRecord_off_unk0
    [offsetof(Physics::ShapeUserRecord, unk0) == 0x0 ? 1 : -1];
typedef char Physics__ShapeUserRecord_off_unk4
    [offsetof(Physics::ShapeUserRecord, unk4) == 0x4 ? 1 : -1];
typedef char Physics__ShapeUserRecord_off_unk8
    [offsetof(Physics::ShapeUserRecord, unk8) == 0x8 ? 1 : -1];
typedef char
    Physics__ShapeUserRecord_size[sizeof(Physics::ShapeUserRecord) == 0xC ? 1
                                                                          : -1];
