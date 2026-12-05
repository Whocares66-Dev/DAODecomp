// The original translation unit of the object 0x005D3EB0..0x005D3F70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "EC/ChunkViewer.h"
#include "EC/ChunkManager.h"
#include "ILayoutPolicy.h"
#include "EC/IndoorStreamPolicy.h"
#include "CClientExoApp.h"
#include "GameModeController.h"

// FUNCTION: 0x005D3EB0
void EC::ChunkViewer::DecideRoomState(void *layout, void *room, void *outState)
{
    ILayoutPolicy *d = static_cast<ILayoutPolicy *>(decider);
    if (d == 0)
    {
        d = static_cast<ChunkManager *>(layout)->listener4E4;
    }
    if (room != 0 && d != 0 && active)
    {
        d->Decide(static_cast<Layout *>(layout), this, static_cast<Chunk *>(room), static_cast<int *>(outState));
        return;
    }
    *static_cast<int *>(outState) = 0;
}

// FUNCTION: 0x005D3F00
EC::ChunkViewer::ChunkViewer(unsigned int id) : decider((void *)id), position(0.0f, 0.0f, 0.0f)
{
    active = false;
}

// From src/World/0x005D3F20_EC_IndoorStreamPolicy_IndoorStreamPolicy.cpp
// FUNCTION: 0x005D3F20
EC::IndoorStreamPolicy::IndoorStreamPolicy(float nearDistance, float farDistance) : ILayoutPolicy(4)
{
    nearSq = nearDistance * nearDistance;
    nearDistance = farDistance - 4.0;
    farInnerSq = nearDistance * nearDistance;
    nearDistance = farDistance + 4.0;
    farOuterSq = nearDistance * nearDistance;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EC::ChunkViewer::Update(EC::ChunkManager *)
{
}
