#pragma once
// Drafted by tools/gen_headers.py for Lod: verify and fix; every line is from
// what matched files prove. sizeof 0x74 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>
class LodModelSub;

class Lod
{
  public:
    char pad_0000[0x70]; // +0x0 nothing proves a field here
    char model[4];       // +0x70, type LodModelSub has no real header yet: bytes
};
typedef char Lod_off_model[offsetof(Lod, model) == 0x70 ? 1 : -1];
typedef char Lod_size[sizeof(Lod) == 0x74 ? 1 : -1];
