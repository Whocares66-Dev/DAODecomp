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
    float unk0;         // +0x0 own, 1 files [type?]; also: __m128 v0 (used, 1 files)
    float unk4;         // +0x4 own, 1 files
    float unk8;         // +0x8 own, 1 files
    char pad_000C[0x4]; // +0xC unproven
    float unk10;        // +0x10 own, 1 files; also: __m128 v1 (used, 1 files)
    float unk14;        // +0x14 own, 1 files
    float unk18;        // +0x18 own, 1 files
    char pad_001C[0x4]; // +0x1C unproven
    float age;          // +0x20 own, 1 files; also: ? f20 (used, 1 files)
    float inverseLife;  // +0x24 own, 1 files; also: ? f24 (used, 1 files)
    float unk28;        // +0x28 own, 1 files; also: ? f28 (used, 1 files)
    float unk2C;        // +0x2C own, 1 files; also: ? f2c (used, 1 files)
    float unk30;        // +0x30 own, 1 files; also: float f20, f24, f28, f2c, f30 (used,
                        // 1 files)
    char pad_0034[0xC]; // +0x34 unproven
    int poolSlot;       // +0x40 own, 1 files; also: int i40 (used, 1 files)
    char pad_0044[0xC]; // +0x44 to the end, unproven
};
} // namespace GraphicsStructures
