#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Dependency.h"

namespace GraphicsStructures
{
// vftable 0x00AF837C, 0x30 bytes (GetMemoryFootprint 0x00568D10 counts 0x30).
class NodeAttachDependency : public Dependency
{
  public:
    // inline: AttachEmitterTargetToObjectNode 0x00543660 calls
    // Dependency::Dependency, then stores the vftable and the follower (the
    // library has no NodeAttachDependency constructor)
    __forceinline NodeAttachDependency(ObjectNode *follower) : followerNode(follower)
    {
    }
    virtual ~NodeAttachDependency()
    {
    }                                                        // slot 0, 0x00542F40 (scalar deleting)
    virtual void GetMemoryFootprint(int *total, int *other); // slot 1, 0x00568D10
    virtual void RemoveFromFollower();                       // slot 2, 0x00542F20
    virtual bool Update();                                   // slot 4, 0x00568CF0
    virtual bool IsAttachment()
    {
        return true;
    }                         // slot 5, Stub::ReturnTrue
    ObjectNode *followerNode; // +0x2C
};
} // namespace GraphicsStructures
