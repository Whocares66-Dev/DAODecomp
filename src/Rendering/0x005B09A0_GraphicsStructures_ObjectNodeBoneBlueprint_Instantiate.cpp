#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
// ObjectNode.h contains partial layouts for its owner and blueprint.
#define Object ObjectNodeOwnerLayout
#define ObjectNodeBlueprint ObjectNodeBlueprintLayout
#define IMemoryFootprint ObjectNodeIMemoryFootprint
#define ISimulatableNode ObjectNodeISimulatableNode
#define IAnimatableNode ObjectNodeIAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef ObjectNodeBlueprint
#undef Object

// Isolate the bone header's private versions of the base classes.
namespace BoneGraphics { using ::Graphics::IMemoryFootprint; using ::Graphics::IAnimatableNode; }
#define Graphics BoneGraphics
namespace BonePhysics { using ::Physics::ISimulatableNode; }
#define Physics BonePhysics
#define FacialAnimation BoneFacialAnimation
#define Math BoneMath
#define Core BoneCore
namespace GraphicsStructures { class Object; class ObjectNodeBoneBlueprint; }
#define ObjectNode ObjectNodeBoneBase
// VC8 passes this on the stack for the variadic constructor at 0x005B0920.
// Declare that overload alongside the shared bone layout.
#define unk1C0 unk1C0; ObjectNodeBone(Object*, ObjectNodeBoneBlueprint*, ...) throw()
#include "GraphicsStructures/ObjectNodeBone.h"
#undef unk1C0
#undef ObjectNode
#undef Core
#undef Math
#undef FacialAnimation
#undef Physics
#undef Graphics

namespace GraphicsStructures {
class Object : public ObjectNodeOwnerLayout {
public:
    void RegisterBoneNode(int index, ObjectNode* node);
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int*, int*);
    virtual ObjectNode* Instantiate(int* arenaCursor, unsigned a, Object* owner,
                                    void* b, int c, int* d) = 0;
    char pad4[0xf8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    void InitNode(void* owner, void* a, void* node, void* b);
};

template<class T> inline T& AtOrDefault(ECBase::ECDynArray<T>& items, unsigned i)
{
    if (!items.first || i >= items.size()) return items.s_default;
    return items.at(i);
}

class ObjectNodeBoneBlueprint : public ObjectNodeBlueprint {
public:
    int pad108[(0x130 - 0x108) / 4];
    int unk130;
    ObjectNode* Instantiate(int* arenaCursor, unsigned a, Object* owner,
                            void* b, int c, int* d);
};
}

// FUNCTION: 0x005B09A0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeBoneBlueprint::Instantiate(
    int* arenaCursor, unsigned a, Object* owner, void* b, int c, int* d)
{
    Object* own = owner;
    int* cursor = arenaCursor;
    
    ObjectNode* node = reinterpret_cast<ObjectNode*>(&((ObjectNodeBone*)*cursor)->ObjectNodeBone::ObjectNodeBone(own, this));
    *cursor += 0x200;
    InitNode(own, (void*)a, node, d);
    node->instantiated = 1;
    if (unk130 >= 0) own->RegisterBoneNode(unk130, node);
    else own->RegisterBoneNode(-1, node);

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNode* child = AtOrDefault(children, i)->Instantiate(cursor, a, own, b, c, d);
        if (child) node->AddChild(child);
    }
    return node;
}
