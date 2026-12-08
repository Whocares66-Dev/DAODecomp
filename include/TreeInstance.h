#pragma once
// sizeof 0x50 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include <xmmintrin.h>
#include "Math/Vector3f.h"
#include "Math/Color4f.h"
#include "Quaternion.h"

class __declspec(align(16)) TreeInstance
{
  public:
    TreeInstance();  // 0x00A28620
    ~TreeInstance(); // 0x005BDCF0

    int id; // +0x0 (copied by TreeInstanceArray::Resize 0x00A289C0)
    // +0x4..+0xF: natural alignment padding to 16-byte position
    // The constructor 0x00A28620 zeroes position's x, y, z (Vector3f's constructor), sets the orientation to
    // (0, 0, 0, 1) and zeroes the tint (Color4f's constructor), member by member in this order; Resize copies the
    // position with one movaps (Vector3f's assignment) and the tint as four dwords (Color4f's implicit assignment).
    Vector3f position;          // +0x10
    Quaternion orientation;     // +0x20 (multiplied with the room rotation by CExteriorChunk::BuildTreeForests)
    float scale;                // +0x30 (copied by TreeInstanceArray::Resize 0x00A289C0)
    Math::Color4f tint;         // +0x34
    unsigned char drawDistance; // +0x44 (copied by TreeInstanceArray::Resize 0x00A289C0)
    char pad_0045[0xB];         // +0x45 to the end, nothing proves a field
};
