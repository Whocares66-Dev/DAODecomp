#pragma once

namespace GraphicsStructures
{
class __declspec(align(16)) Splat
{
  public:
    ~Splat()
    {
    }
    Splat();
    float positionX;        // +0x0
    float positionY;        // +0x4
    float positionZ;        // +0x8
    char pad_000C[0x4];     // +0xC unproven
    float normalX;          // +0x10
    float normalY;          // +0x14
    float normalZ;          // +0x18
    char pad_001C[0x4];     // +0x1C unproven
    float age;              // +0x20
    float inverseLife;      // +0x24
    float scaleX;           // +0x28
    float scaleY;           // +0x2C
    float flipbookPosition; // +0x30
    char pad_0034[0xC];     // +0x34 unproven
    int poolSlot;           // +0x40
    char pad_0044[0xC];     // +0x44 to the end, unproven
};
} // namespace GraphicsStructures
