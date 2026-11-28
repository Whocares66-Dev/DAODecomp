#pragma once
// GraphicsStructures::EmitterParameters: the 0xE0-byte block at
// ObjectNodeEmitter+0x330, the emitter's live copy of its blueprint parameters
// (LoadLiveParametersFromBlueprint 0x0053EEB0 fills it; GetExportValue
// 0x0053DAD0 exports the addresses of its dwords). Constructor 0x0053E280
// zeroes it (memset 0xE0) and stores -1.0 at +0x64. Dwords nothing types are
// `unkNN` floats; the three 16-byte vectors at +0x90, +0xC0 and +0xD0 are
// copied whole.
#include "Math/Vector4f.h"
namespace GraphicsStructures
{
class EmitterParameters
{
  public:
    EmitterParameters();  // 0x0053E280
    unsigned char flags0; // +0x0 (the first three are the blueprint's flags130..132)
    unsigned char flags1; // +0x1
    unsigned char flags2; // +0x2
    unsigned char flags3; // +0x3
    int unk04;            // +0x4
    int unk08;            // +0x8
    float unk0C;          // +0xC
    float unk10;          // +0x10
    float unk14;          // +0x14
    float unk18;          // +0x18
    float unk1C;          // +0x1C
    float unk20;          // +0x20
    float unk24;          // +0x24
    float unk28;          // +0x28
    float unk2C;          // +0x2C
    float unk30;          // +0x30
    float unk34;          // +0x34
    float unk38;          // +0x38
    float unk3C;          // +0x3C
    float unk40;          // +0x40
    float unk44;          // +0x44
    float unk48;          // +0x48
    float unk4C;          // +0x4C
    Math::Vector4f v50;   // +0x50
    float unk60;          // +0x60
    float unk64;          // +0x64
    float unk68;          // +0x68
    float unk6C;          // +0x6C
    float unk70;          // +0x70
    float unk74;          // +0x74
    float unk78;          // +0x78
    float unk7C;          // +0x7C
    float unk80;          // +0x80
    float unk84;          // +0x84
    float unk88;          // +0x88
    float unk8C;          // +0x8C
    Math::Vector4f v90;   // +0x90
    float unkA0;          // +0xA0
    float unkA4;          // +0xA4
    float unkA8;          // +0xA8
    float unkAC;          // +0xAC
    float unkB0;          // +0xB0
    float unkB4;          // +0xB4
    float unkB8;          // +0xB8
    float unkBC;          // +0xBC
    Math::Vector4f vC0;   // +0xC0
    Math::Vector4f vD0;   // +0xD0
};
} // namespace GraphicsStructures
typedef char EmitterParameters_size_0xE0[sizeof(GraphicsStructures::EmitterParameters) == 0xE0 ? 1 : -1];
