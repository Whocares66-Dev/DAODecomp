#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
// These two declarations in ObjectNode.h describe only the data used by ObjectNode.
#define Object ObjectStorage
#define ObjectNodeBlueprint ObjectNodeBlueprintStorage
#define IMemoryFootprint ObjectNodeIMemoryFootprint
#define ISimulatableNode ObjectNodeISimulatableNode
#define IAnimatableNode ObjectNodeIAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef ObjectNodeBlueprint
#undef Object
 
// The light headers each describe a different subset of the node hierarchy.
namespace LightLayout {
namespace Graphics { using ::Graphics::IMemoryFootprint; using ::Graphics::IAnimatableNode; }
namespace Physics { using ::Physics::ISimulatableNode; }
#include "Graphics/IMemoryFootprint.h"
#include "GraphicsStructures/ObjectNodeLight.h"
}
namespace ProbeLayout {
namespace Graphics { using ::Graphics::IAnimatableNode; using ::Graphics::IMemoryFootprint; }
namespace Physics = LightLayout::Physics;
namespace FacialAnimation = LightLayout::FacialAnimation;
#include "GraphicsStructures/ObjectNodeLightProbe.h"
}

namespace GraphicsStructures {
class Object;
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    char pad0[0xF8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6) = 0;
    virtual void GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode() = 0;
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
    void InitNode(Object* owner, void* a, void* node, void* b);
};

class Object : public ObjectStorage {
public:
    void AddLightNode(void* lightInterface);
};

class ObjectNodeLightProbeBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeLightProbeBlueprint();
    virtual ObjectNode* Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6);
    static void* __cdecl ConstructNode(void* memory, Object* owner, void* blueprint);
};
}

// FUNCTION: 0x0055F910
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeLightProbeBlueprint::Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6)
{
    typedef ProbeLayout::GraphicsStructures::ObjectNodeLightProbe Probe;
    Probe* node = (Probe*)ConstructNode(*cursor, owner, this);
    *cursor = (char*)*cursor + 0x1a0;
    InitNode(owner, aux, node, arg6);
    reinterpret_cast<ObjectNode*>(node)->instantiated = 1;
    reinterpret_cast<LightLayout::GraphicsStructures::ObjectNodeLight*>(node)->useVariationTint = GetUseVariationTint();
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeBlueprint* child = children[i];
        ObjectNode* c = (ObjectNode*)child->Instantiate(cursor, aux, owner, crustTarget, objectBlueprint, arg6);
        if (c != 0) {
            _ReadWriteBarrier();
            reinterpret_cast<ObjectNode*>(node)->AddChild(c);
        }
    }
    _ReadWriteBarrier();
    Probe* result = node;
    owner->AddLightNode(&static_cast<ProbeLayout::GraphicsStructures::ILight&>(*result));
    return reinterpret_cast<ObjectNode*>(result);
}
