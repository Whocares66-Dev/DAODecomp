#pragma once
// Drafted by tools/gen_headers.py for
// GraphicsStructures::EmitterSplatParameters: verify and fix; every line is
// from what matched files prove. sizeof 0x64 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/EmitterFlipbook.h"
#include <stddef.h>
class Vector4;

namespace GraphicsStructures {
class EmitterSplatParameters {
public:
  EmitterSplatParameters(); // 0x00541AE0

  unsigned char unk00; // +0x0
  char pad01[3];
  float unk04;                     // +0x4
  float unk08;                     // +0x8
  int unk0c;                       // +0xC
  int unk10;                       // +0x10
  float unk14;                     // +0x14
  float unk18;                     // +0x18
  EmitterFlipbook flip;            // +0x1C
  ECBase::ECString name;           // +0x28
  ECBase::ECDynArray<void *> list; // +0x44
  char unk54[16]; // +0x54, type Vector4 has no real header yet: bytes
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__EmitterSplatParameters_off_unk00
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk00) == 0x0 ? 1
                                                                        : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_unk04
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk04) == 0x4 ? 1
                                                                        : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_unk08
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk08) == 0x8 ? 1
                                                                        : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_unk0c
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk0c) == 0xC ? 1
                                                                        : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_unk10
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk10) == 0x10 ? 1
                                                                         : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_unk14
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk14) == 0x14 ? 1
                                                                         : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_unk18
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk18) == 0x18 ? 1
                                                                         : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_flip
    [offsetof(GraphicsStructures::EmitterSplatParameters, flip) == 0x1C ? 1
                                                                        : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_name
    [offsetof(GraphicsStructures::EmitterSplatParameters, name) == 0x28 ? 1
                                                                        : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_list
    [offsetof(GraphicsStructures::EmitterSplatParameters, list) == 0x44 ? 1
                                                                        : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_unk54
    [offsetof(GraphicsStructures::EmitterSplatParameters, unk54) == 0x54 ? 1
                                                                         : -1];
typedef char GraphicsStructures__EmitterSplatParameters_size
    [sizeof(GraphicsStructures::EmitterSplatParameters) == 0x64 ? 1 : -1];
