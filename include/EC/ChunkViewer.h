#pragma once
// Drafted by tools/gen_headers.py for EC::ChunkViewer: verify and fix; every
// line is from what matched files prove. sizeof 0x30 (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include "Math/Vector4f.h"
#include <stddef.h>

namespace EC {
class ChunkManager;
class ChunkViewer {
public:
  ChunkViewer(unsigned int id);                                   // 0x005D3F00
  void DecideRoomState(void *layout, void *room, void *outState); // 0x005D3EB0
  void Update(ChunkManager *manager); // 0x00455850 (Stub::NoOp_4)

  void *decider;           // +0x0
  char pad_0004[0xC];      // +0x4 nothing proves a field here
  Math::Vector4f position; // +0x10 structs.csv
  bool active;             // +0x20
  char pad_0021[0xF];      // +0x21 to the end, nothing proves a field
};
} // namespace EC
typedef char
    EC__ChunkViewer_off_decider[offsetof(EC::ChunkViewer, decider) == 0x0 ? 1
                                                                          : -1];
typedef char EC__ChunkViewer_off_position
    [offsetof(EC::ChunkViewer, position) == 0x10 ? 1 : -1];
typedef char
    EC__ChunkViewer_off_active[offsetof(EC::ChunkViewer, active) == 0x20 ? 1
                                                                         : -1];
typedef char EC__ChunkViewer_size[sizeof(EC::ChunkViewer) == 0x30 ? 1 : -1];
