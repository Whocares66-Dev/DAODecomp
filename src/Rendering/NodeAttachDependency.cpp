#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/NodeAttachDependency.h"

// From
// src/Rendering/0x00542F20_GraphicsStructures_NodeAttachDependency_RemoveFromFollower.cpp
// FUNCTION: 0x00542F20
void GraphicsStructures::NodeAttachDependency::RemoveFromFollower()
{
    if (followerNode != 0)
    {
        followerNode->ClearAttachDependency();
    }
}

GraphicsStructures::NodeAttachDependency *CreateNodeAttachDependencyForVtable()
{
    return new GraphicsStructures::NodeAttachDependency(0);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool GraphicsStructures::Dependency::IsObjectAttachment()
{
    return false;
}
