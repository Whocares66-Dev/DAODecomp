#pragma once
// Drafted by tools/gen_headers.py for FxFaceGraph: verify and fix; every line
// is from what matched files prove. sizeof 0x20 (structs.csv / matched files),
// 0 virtual slots own, 0 overrides.
#include <stddef.h>

class FxFaceGraph
{
  public:
    char pad_0000[0x4]; // +0x0 nothing proves a field here
    char a[12];         // +0x4
    int owner;          // +0x10
    char b[12];         // +0x14
};
typedef char FxFaceGraph_off_a[offsetof(FxFaceGraph, a) == 0x4 ? 1 : -1];
typedef char FxFaceGraph_off_owner[offsetof(FxFaceGraph, owner) == 0x10 ? 1 : -1];
typedef char FxFaceGraph_off_b[offsetof(FxFaceGraph, b) == 0x14 ? 1 : -1];
typedef char FxFaceGraph_size[sizeof(FxFaceGraph) == 0x20 ? 1 : -1];
