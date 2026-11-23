#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
namespace ObjectNodeGraphics { using Graphics::IMemoryFootprint; using Graphics::IAnimatableNode; }
// ObjectNode.h also supplies private dependency layouts. Keep those names
// local to its declarations when the canonical headers are present.
#define std ObjectNodeContainers
#define ECBase ObjectNodeECBase
#define Graphics ObjectNodeGraphics
#define Physics ObjectNodePhysics
#define FacialAnimation ObjectNodeFacialAnimation
#define General ObjectNodeGeneral
#define Math ObjectNodeMath
#define Vector3 ObjectNodeVector3
#define Quaternion ObjectNodeQuaternion
#define ObjectNodeBlueprint ObjectNodeBlueprintLayout
#define IMemoryFootprint ObjectNodeIMemoryFootprint
#define ISimulatableNode ObjectNodeISimulatableNode
#define IAnimatableNode ObjectNodeIAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef ObjectNodeBlueprint
#undef Quaternion
#undef Vector3
#undef Math
#undef General
#undef FacialAnimation
#undef Physics
#undef Graphics
#undef ECBase
#undef std

// ObjectNode.h supplies the scalar placement new used by the VC8 STL.
#define __PLACEMENT_NEW_INLINE
inline void operator delete(void*, void*) throw() {}
#define NOMINMAX
#define _interlockedbittestandset _sdk_interlockedbittestandset
#define _interlockedbittestandreset _sdk_interlockedbittestandreset
#include "ECBase/ECString.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Graphics/IMemoryFootprint.h"
#include "General/Token.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "Graphics/IAnimatableNode.h"
#include "Quaternion.h"

#define Vector4f SphereVector4f
#include "Math/Sphere.h"
#undef Vector4f

#define Token BatchTokenLayout
#include "Graphics/Batch.h"
#undef Token

#define Quaternion PhysicsQuaternionLayout
#define ECString PhysicsStringLayout
#define Vector PhysicsVectorLayout
#define IMemoryFootprint PhysicsMemoryFootprintLayout
#include "Physics/PhysicsObject.h"
#undef IMemoryFootprint
#undef Vector
#undef ECString
#undef Quaternion

namespace GraphicsStructures {
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void* a, int* b, void* c, int d, void* e, void* f);
    virtual void GetNodeSize();
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void* collector);
    virtual unsigned char vf30();
    virtual bool vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();

    int pad0[(0xf8 - 4)/4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    int pad1[(0x11c - 0x108)/4];
    void* physicsDescription;

    ECBase::ECString* GetAddress_0xC0();
    bool UpdateNodeTree(ObjectNode* node, void* a, void* b, void* c, void* d);
};

static __forceinline ObjectNodeBlueprint* blueprintOf(ObjectNode* node)
{
    return reinterpret_cast<ObjectNodeBlueprint*>(node->blueprint);
}
}

// FUNCTION: 0x00571670
bool GraphicsStructures::ObjectNodeBlueprint::UpdateNodeTree(ObjectNode* node, void* a, void* b, void* c, void* d)
{
    bool result = *GetAddress_0xC0() == *blueprintOf(node)->GetAddress_0xC0();
    unsigned ni = 0;
    unsigned bi = 0;
    unsigned nodeCount = node->children.size();
    ObjectNodeBlueprint** first = children._Myfirst;
    unsigned bpCount;
    if (!first) bpCount = 0;
    else {
        ObjectNodeBlueprint** last = children._Mylast;
        __assume(first <= last);
        bpCount = unsigned(last - first);
    }
    if (physicsDescription) node->blueprint = reinterpret_cast<ObjectNodeBlueprintLayout*>(this);
    while (bi < bpCount) {
        if (ni >= nodeCount) break;
        if (!children[bi]->vf34()) { ++bi; continue; }
        {
            if (blueprintOf(node->children[ni])->vf34()) {
                result &= children[bi]->UpdateNodeTree(node->children[ni], a, b, c, d);
                ++bi;
            }
            ++ni;
        }
    }
    for (unsigned i = 0; i < bpCount; ++i) {
        if (!children[i]->vf34()) {
            int count = 0;
            node->AddChild(children[i]->Instantiate(a, &count, b, 0, c, d));
        }
    }
    return result;
}
