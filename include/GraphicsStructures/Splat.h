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
    float normalX;          // +0x10 own, 1 files; also: __m128 v1 (used, 1 files)
    float normalY;          // +0x14 own, 1 files
    float normalZ;          // +0x18 own, 1 files
    char pad_001C[0x4];     // +0x1C unproven
    float age;              // +0x20 own, 1 files; also: ? f20 (used, 1 files)
    float inverseLife;      // +0x24 own, 1 files; also: ? f24 (used, 1 files)
    float scaleX;           // +0x28 own, 1 files; also: ? f28 (used, 1 files)
    float scaleY;           // +0x2C own, 1 files; also: ? f2c (used, 1 files)
    float flipbookPosition; // +0x30
    char pad_0034[0xC];     // +0x34 unproven
    int poolSlot;           // +0x40 own, 1 files; also: int i40 (used, 1 files)
    char pad_0044[0xC];     // +0x44 to the end, unproven
};
} // namespace GraphicsStructures
