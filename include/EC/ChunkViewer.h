#pragma once
// sizeof 0x30; 0 virtual slots of its own, 0 overrides.
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"
#include <stddef.h>
class ILayoutPolicy;
class IRoomLayout;

namespace EC
{
class ChunkManager;
class ChunkViewer
{
  public:
    ChunkViewer(ILayoutPolicy *id);                                               // 0x005D3F00
    void DecideRoomState(ChunkManager *layout, IRoomLayout *room, int *outState); // 0x005D3EB0
    void Update(ChunkManager *manager);                                           // 0x00455850 (Stub::NoOp_4)

    ILayoutPolicy *decider;         // +0x0
    Pathfinding::Vector4f position; // +0x10
    bool active;                    // +0x20
};
} // namespace EC
