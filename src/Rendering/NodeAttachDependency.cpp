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

// From
// src/Rendering/0x00568CF0_GraphicsStructures_NodeAttachDependency_Update.cpp
// FUNCTION: 0x00568CF0
bool GraphicsStructures::NodeAttachDependency::Update()
{
    targetNode->EnsureTransformsUpdated();
    followerNode->CopyLocalTransformFrom(targetNode);
    return true;
}

// From
// src/Rendering/0x00568D10_GraphicsStructures_NodeAttachDependency_GetMemoryFootprint.cpp
// FUNCTION: 0x00568D10
void GraphicsStructures::NodeAttachDependency::GetMemoryFootprint(int *total, int *other)
{
    *total = 0;
    *other = 0;
    *total += 0x30;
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

void GraphicsStructures::Dependency::OnAttached()
{

}

void GraphicsStructures::Dependency::OnDetached()
{

}
