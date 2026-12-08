#pragma once
#include "Math/Vector4f.h"

namespace GraphicsStructures
{
class __declspec(align(16)) Splat
{
  public:
    ~Splat()
    {
    }
    Splat();
    // +0x0, +0x10: x, y, z written by the constructor (0x0053E310), both copied as one 16-byte
    // load and store by Array<Splat>::SetCapacity 0x0053FD90; w is not written
    Math::Vector4f position; // +0x0
    Math::Vector4f normal;   // +0x10
    float age;               // +0x20
    float inverseLife;       // +0x24
    float scaleX;            // +0x28
    float scaleY;            // +0x2C
    float flipbookPosition;  // +0x30
    char pad_0034[0xC];      // +0x34 unproven
    int poolSlot;            // +0x40
    char pad_0044[0xC];      // +0x44 to the end, unproven
};
} // namespace GraphicsStructures
