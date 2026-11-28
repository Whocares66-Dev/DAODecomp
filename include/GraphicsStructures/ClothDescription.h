#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::ClothDescription:
// verify and fix; every line is from what matched files prove. sizeof 0x110
// (push 0x110 before ctor 0x0058E460 at 0x00591930), 0 virtual slots own, 0
// overrides.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include <stddef.h>
namespace GraphicsStructures
{
class ClothAttachment;
}
template <> ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::ECDynArray(unsigned int);
template <> void std::vector<GraphicsStructures::ClothAttachment>::_Tidy();
template <> __forceinline ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::~ECDynArray()
{
}
namespace Physics
{
class MemoryStream;
}

namespace GraphicsStructures
{
class ClothDescription
{
  public:
    __forceinline void SetDefaults();
    ClothDescription();  // 0x0058E460
    ~ClothDescription(); // 0x005B3980

    float unk00;                                     // +0x0
    float unk04;                                     // +0x4
    float unk08;                                     // +0x8
    int gap0c;                                       // +0xC
    float unk10;                                     // +0x10
    float unk14;                                     // +0x14
    float unk18;                                     // +0x18
    float unk1c;                                     // +0x1C
    float unk20;                                     // +0x20
    float unk24;                                     // +0x24
    float unk28;                                     // +0x28
    float unk2c;                                     // +0x2C
    float unk30;                                     // +0x30
    float unk34;                                     // +0x34
    float unk38;                                     // +0x38
    float unk3c;                                     // +0x3C
    float unk40;                                     // +0x40
    float unk44;                                     // +0x44
    float unk48;                                     // +0x48
    volatile int unk4c;                              // +0x4C
    float unk50;                                     // +0x50
    float unk54;                                     // +0x54
    float unk58;                                     // +0x58
    int gap5c;                                       // +0x5C
    float unk60;                                     // +0x60
    float unk64;                                     // +0x64
    volatile int unk68;                              // +0x68
    volatile int unk6c;                              // +0x6C
    volatile int unk70;                              // +0x70
    volatile int unk74;                              // +0x74
    volatile unsigned char unk78;                    // +0x78
    char pad_0079[0x3];                              // +0x79 nothing proves a field here
    volatile int unk7c;                              // +0x7C
    volatile float unk80;                            // +0x80
    float unk84;                                     // +0x84
    float unk88;                                     // +0x88
    int gap8c;                                       // +0x8C
    float unk90;                                     // +0x90
    float unk94;                                     // +0x94
    float unk98;                                     // +0x98
    float unk9c;                                     // +0x9C
    float unkA0;                                     // +0xA0
    float unkA4;                                     // +0xA4
    float unkA8;                                     // +0xA8
    float unkAC;                                     // +0xAC
    float unkB0;                                     // +0xB0
    float unkB4;                                     // +0xB4
    int gapB8[2];                                    // +0xB8
    float unkC0;                                     // +0xC0
    float unkC4;                                     // +0xC4
    float unkC8;                                     // +0xC8
    int gapCC;                                       // +0xCC
    float unkD0;                                     // +0xD0
    volatile unsigned char unkD4;                    // +0xD4
    volatile unsigned char unkD5;                    // +0xD5
    volatile unsigned char unkD6;                    // +0xD6
    char pad_00D7[0x1];                              // +0xD7 nothing proves a field here
    ECBase::ECDynArray<ClothAttachment> attachments; // +0xD8
    Physics::MemoryStream *unkE8;                    // +0xE8
    ECBase::ECString unkEC;                          // +0xEC
    char pad_0108[8];                                // +0x108 no instruction in the constructor, destructor or
                                                     // the reader (0x00591850..0x00592D90) touches it; the
                                                     // allocation is 0x110 (unproven extent)
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__ClothDescription_off_unk00[offsetof(GraphicsStructures::ClothDescription, unk00) == 0x0
                                                                ? 1
                                                                : -1];
typedef char GraphicsStructures__ClothDescription_off_unk04[offsetof(GraphicsStructures::ClothDescription, unk04) == 0x4
                                                                ? 1
                                                                : -1];
typedef char GraphicsStructures__ClothDescription_off_unk08[offsetof(GraphicsStructures::ClothDescription, unk08) == 0x8
                                                                ? 1
                                                                : -1];
typedef char GraphicsStructures__ClothDescription_off_gap0c[offsetof(GraphicsStructures::ClothDescription, gap0c) == 0xC
                                                                ? 1
                                                                : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk10[offsetof(GraphicsStructures::ClothDescription, unk10) == 0x10 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk14[offsetof(GraphicsStructures::ClothDescription, unk14) == 0x14 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk18[offsetof(GraphicsStructures::ClothDescription, unk18) == 0x18 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk1c[offsetof(GraphicsStructures::ClothDescription, unk1c) == 0x1C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk20[offsetof(GraphicsStructures::ClothDescription, unk20) == 0x20 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk24[offsetof(GraphicsStructures::ClothDescription, unk24) == 0x24 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk28[offsetof(GraphicsStructures::ClothDescription, unk28) == 0x28 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk2c[offsetof(GraphicsStructures::ClothDescription, unk2c) == 0x2C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk30[offsetof(GraphicsStructures::ClothDescription, unk30) == 0x30 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk34[offsetof(GraphicsStructures::ClothDescription, unk34) == 0x34 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk38[offsetof(GraphicsStructures::ClothDescription, unk38) == 0x38 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk3c[offsetof(GraphicsStructures::ClothDescription, unk3c) == 0x3C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk40[offsetof(GraphicsStructures::ClothDescription, unk40) == 0x40 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk44[offsetof(GraphicsStructures::ClothDescription, unk44) == 0x44 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk48[offsetof(GraphicsStructures::ClothDescription, unk48) == 0x48 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk4c[offsetof(GraphicsStructures::ClothDescription, unk4c) == 0x4C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk50[offsetof(GraphicsStructures::ClothDescription, unk50) == 0x50 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk54[offsetof(GraphicsStructures::ClothDescription, unk54) == 0x54 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk58[offsetof(GraphicsStructures::ClothDescription, unk58) == 0x58 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_gap5c[offsetof(GraphicsStructures::ClothDescription, gap5c) == 0x5C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk60[offsetof(GraphicsStructures::ClothDescription, unk60) == 0x60 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk64[offsetof(GraphicsStructures::ClothDescription, unk64) == 0x64 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk68[offsetof(GraphicsStructures::ClothDescription, unk68) == 0x68 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk6c[offsetof(GraphicsStructures::ClothDescription, unk6c) == 0x6C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk70[offsetof(GraphicsStructures::ClothDescription, unk70) == 0x70 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk74[offsetof(GraphicsStructures::ClothDescription, unk74) == 0x74 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk78[offsetof(GraphicsStructures::ClothDescription, unk78) == 0x78 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk7c[offsetof(GraphicsStructures::ClothDescription, unk7c) == 0x7C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk80[offsetof(GraphicsStructures::ClothDescription, unk80) == 0x80 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk84[offsetof(GraphicsStructures::ClothDescription, unk84) == 0x84 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk88[offsetof(GraphicsStructures::ClothDescription, unk88) == 0x88 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_gap8c[offsetof(GraphicsStructures::ClothDescription, gap8c) == 0x8C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk90[offsetof(GraphicsStructures::ClothDescription, unk90) == 0x90 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk94[offsetof(GraphicsStructures::ClothDescription, unk94) == 0x94 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk98[offsetof(GraphicsStructures::ClothDescription, unk98) == 0x98 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unk9c[offsetof(GraphicsStructures::ClothDescription, unk9c) == 0x9C ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkA0[offsetof(GraphicsStructures::ClothDescription, unkA0) == 0xA0 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkA4[offsetof(GraphicsStructures::ClothDescription, unkA4) == 0xA4 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkA8[offsetof(GraphicsStructures::ClothDescription, unkA8) == 0xA8 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkAC[offsetof(GraphicsStructures::ClothDescription, unkAC) == 0xAC ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkB0[offsetof(GraphicsStructures::ClothDescription, unkB0) == 0xB0 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkB4[offsetof(GraphicsStructures::ClothDescription, unkB4) == 0xB4 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_gapB8[offsetof(GraphicsStructures::ClothDescription, gapB8) == 0xB8 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkC0[offsetof(GraphicsStructures::ClothDescription, unkC0) == 0xC0 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkC4[offsetof(GraphicsStructures::ClothDescription, unkC4) == 0xC4 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkC8[offsetof(GraphicsStructures::ClothDescription, unkC8) == 0xC8 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_gapCC[offsetof(GraphicsStructures::ClothDescription, gapCC) == 0xCC ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkD0[offsetof(GraphicsStructures::ClothDescription, unkD0) == 0xD0 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkD4[offsetof(GraphicsStructures::ClothDescription, unkD4) == 0xD4 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkD5[offsetof(GraphicsStructures::ClothDescription, unkD5) == 0xD5 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkD6[offsetof(GraphicsStructures::ClothDescription, unkD6) == 0xD6 ? 1
                                                                                                                 : -1];
typedef char GraphicsStructures__ClothDescription_off_attachments
    [offsetof(GraphicsStructures::ClothDescription, attachments) == 0xD8 ? 1 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkE8[offsetof(GraphicsStructures::ClothDescription, unkE8) == 0xE8 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__ClothDescription_off_unkEC[offsetof(GraphicsStructures::ClothDescription, unkEC) == 0xEC ? 1
                                                                                                                 : -1];
typedef char GraphicsStructures__ClothDescription_size[sizeof(GraphicsStructures::ClothDescription) == 0x110 ? 1 : -1];
