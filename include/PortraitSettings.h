#pragma once
#include "SmartData/Attribute.h"
#include <stddef.h>

class PortraitSettings {
public:
  void CopyFrom(void *source); // 0x007B2730

  char pad_0000[0x58];  // +0x0 nothing proves a field here
  float unk58;          // +0x58
  float unk5C;          // +0x5C
  float unk60;          // +0x60
  float unk64;          // +0x64
  float unk68;          // +0x68
  int unk6C;            // +0x6C
  float unk70;          // +0x70
  char pad_0074[0x8];   // +0x74 nothing proves a field here
  float unk7C;          // +0x7C
  char pad_0080[0x518]; // +0x80 nothing proves a field here
  char dummy[4]; // +0x598, type SmartData::Attribute* not declarable here
};
typedef char
    PortraitSettings_off_unk58[offsetof(PortraitSettings, unk58) == 0x58 ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_unk5C[offsetof(PortraitSettings, unk5C) == 0x5C ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_unk60[offsetof(PortraitSettings, unk60) == 0x60 ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_unk64[offsetof(PortraitSettings, unk64) == 0x64 ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_unk68[offsetof(PortraitSettings, unk68) == 0x68 ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_unk6C[offsetof(PortraitSettings, unk6C) == 0x6C ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_unk70[offsetof(PortraitSettings, unk70) == 0x70 ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_unk7C[offsetof(PortraitSettings, unk7C) == 0x7C ? 1
                                                                         : -1];
typedef char
    PortraitSettings_off_dummy[offsetof(PortraitSettings, dummy) == 0x598 ? 1
                                                                          : -1];
