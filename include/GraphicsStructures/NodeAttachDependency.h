#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "Graphics/IMemoryFootprint.h"

namespace GraphicsStructures {
}

namespace GraphicsStructures {
class Object;
class Dependency : public Graphics::IMemoryFootprint {
public:
    virtual ~Dependency();
    virtual void RemoveFromFollower() = 0;
    virtual void SetTarget(void* target);
    virtual bool Update() = 0;
    virtual void vf14();
    virtual void vf18();
    virtual void OnAttached();
    virtual void OnDetached();
    Object* target;
    ObjectNode* targetNode;
    char targetNodeName[0x1c];
    bool appliedThisFrame;
    char pad29[3];
};
class NodeAttachDependency : public Dependency {
public:
    virtual ~NodeAttachDependency();
    virtual void GetMemoryFootprint(int* total, int* other);
    virtual void RemoveFromFollower();
    virtual bool Update();
    ObjectNode* followerNode;
};
}
