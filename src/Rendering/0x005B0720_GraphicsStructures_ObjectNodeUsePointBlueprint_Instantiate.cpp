#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
// ObjectNode.h omits the nonvirtual blueprint initializer.
#define GetRestRotation() GetRestRotation(); void InitNode(void*, void*, void*, void*)
#define IMemoryFootprint ObjectNodeIMemoryFootprint
#define ISimulatableNode ObjectNodeISimulatableNode
#define IAnimatableNode ObjectNodeIAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef GetRestRotation

// The use-point header carries older declarations of the node interfaces.
#define __PLACEMENT_NEW_INLINE
namespace UsePointGraphics { using ::Graphics::IMemoryFootprint; using ::Graphics::IAnimatableNode; }
#define Graphics UsePointGraphics
namespace UsePointPhysics { using ::Physics::ISimulatableNode; }
#define Physics UsePointPhysics
#define FacialAnimation UsePointFacialAnimation
#define ObjectNode UsePointNodeBase
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#undef ObjectNode
#undef FacialAnimation
#undef Physics
#undef Graphics
#undef __PLACEMENT_NEW_INLINE

namespace GraphicsStructures {
template<class T>
__forceinline T& AtOrDefault(ECBase::ECDynArray<T>& children, unsigned i) {
    if (!children.first || i >= children.size()) return children.s_default;
    return children.at(i);
}

class ObjectNodeUsePointBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeUsePointBlueprint();
    virtual void GetMemoryFootprint(int*, int*);
    virtual ObjectNode* Instantiate(char**, void*, void*, void*, int, int*);

};
}
// FUNCTION: 0x005B0720
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeUsePointBlueprint::Instantiate(char** arenaCursor, void* a, void* owner, void* b, int c, int* d)
{
    ObjectNode* node = static_cast<ObjectNode*>(ObjectNodeUsePoint::Create(*arenaCursor, owner, this));
    *arenaCursor += 0x180;
    reinterpret_cast<ObjectNodeBlueprint*>(this)->InitNode(owner, a, node, d);
    node->instantiated = 1;
    ECBase::ECDynArray<ObjectNodeBlueprint*>& children = *reinterpret_cast<ECBase::ECDynArray<ObjectNodeBlueprint*>*>(reinterpret_cast<char*>(this) + 0xf8);
    unsigned count = children.size();
    unsigned i = 0;
    if (count > 0) {
        do {
            ObjectNodeBlueprint* child = AtOrDefault(children, i);
            ObjectNode* sub = reinterpret_cast<ObjectNodeUsePointBlueprint*>(child)->Instantiate(arenaCursor, a, owner, b, c, d);
            if (sub != 0) {
                node->AddChild(sub);
            }
            ++i;
        } while (i < count);
    }
    return node;
}
