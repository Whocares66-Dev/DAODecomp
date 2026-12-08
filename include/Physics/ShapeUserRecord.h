#pragma once
// Drafted by tools/gen_headers.py for Physics::ShapeUserRecord: verify and fix;
// every line is from what matched files prove. sizeof 0xC (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Physics
{
class IPhysicsActor;
class ShapeUserRecord
{
  public:
    void ResetOwner(); // 0x0081C8D0
    ShapeUserRecord(); // 0x0081C750
    // user-declared and empty: PhysicsScene's new[]/delete[] of them (0x0082B990,
    // 0x0082D410) go through
    // __ehvec_ctor/__ehvec_dtor with the folded empty destructor 0x005BDCF0
    ~ShapeUserRecord(); // out of line: the vector cleanup calls the folded empty body 0x005BDCF0

    IPhysicsActor *owner;            // +0x0
    float volume;                    // +0x4
    unsigned char allowEmitterSpawn; // +0x8 (SetShapeAllowEmitterSpawn stores the byte as passed)
};
} // namespace Physics
typedef char Physics__ShapeUserRecord_off_owner[offsetof(Physics::ShapeUserRecord, owner) == 0x0 ? 1 : -1];
typedef char Physics__ShapeUserRecord_off_volume[offsetof(Physics::ShapeUserRecord, volume) == 0x4 ? 1 : -1];
typedef char Physics__ShapeUserRecord_off_allowEmitterSpawn[offsetof(Physics::ShapeUserRecord, allowEmitterSpawn) == 0x8
                                                                ? 1
                                                                : -1];
typedef char Physics__ShapeUserRecord_size[sizeof(Physics::ShapeUserRecord) == 0xC ? 1 : -1];
