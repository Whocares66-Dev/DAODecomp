#include "../../include/GraphicsStructures/NodeAttachDependency.h"

// From src/Rendering/0x00542F20_GraphicsStructures_NodeAttachDependency_RemoveFromFollower.cpp
// FUNCTION: 0x00542F20
void GraphicsStructures::NodeAttachDependency::RemoveFromFollower()
{
    if (followerNode != 0) {
        followerNode->vf26();
    }
}

// From src/Rendering/0x00568CF0_GraphicsStructures_NodeAttachDependency_Update.cpp
// FUNCTION: 0x00568CF0
bool GraphicsStructures::NodeAttachDependency::Update()
{
    targetNode->vf6();
    followerNode->CopyLocalTransformFrom(targetNode);
    return true;
}

// From src/Rendering/0x00568D10_GraphicsStructures_NodeAttachDependency_GetMemoryFootprint.cpp
// FUNCTION: 0x00568D10
void GraphicsStructures::NodeAttachDependency::GetMemoryFootprint(unsigned int* total, unsigned int* other)
{
    *total = 0;
    *other = 0;
    *total += 0x30;
}

GraphicsStructures::NodeAttachDependency* CreateNodeAttachDependencyForVtable()
{
    return new GraphicsStructures::NodeAttachDependency;
}
