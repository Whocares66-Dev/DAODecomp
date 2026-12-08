#pragma once
// sizeof 0x65C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
namespace EC
{
class ChunkManager;
}

class CreatureArea
{
  public:
    char pad_0000[0x578];           // +0x0 nothing proves a field here
    float f578;                     // +0x578
    float f57c;                     // +0x57C
    char pad_0580[0xD8];            // +0x580 nothing proves a field here
    EC::ChunkManager *chunkManager; // +0x658
};
