#pragma once
// Drafted by tools/gen_headers.py for ClampedUnitFloat: verify and fix; every
// line is from what matched files prove.
#include <stddef.h>
class FloatSink;

class ClampedUnitFloat {
public:
  void SetValue(float value); // 0x0069F8D0

  int unk0;            // +0x0
  char sink[4];        // +0x4, type FloatSink has no real header yet: bytes
  char pad_0008[0xC];  // +0x8 nothing proves a field here
  unsigned char unk14; // +0x14
};
typedef char
    ClampedUnitFloat_off_unk0[offsetof(ClampedUnitFloat, unk0) == 0x0 ? 1 : -1];
typedef char
    ClampedUnitFloat_off_sink[offsetof(ClampedUnitFloat, sink) == 0x4 ? 1 : -1];
typedef char
    ClampedUnitFloat_off_unk14[offsetof(ClampedUnitFloat, unk14) == 0x14 ? 1
                                                                         : -1];
