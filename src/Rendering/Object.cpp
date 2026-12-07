// The original translation unit of the object 0x00542610..0x00559D60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/GraphicsDriver.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/KeyTrack.h"
#include "GraphicsStructures/ExportValue.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include <math.h>
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "GraphicsStructures/RemoteMaterial.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>
#include "GraphicsStructures/NodeAttachDependency.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/TriggerSubObject.h"
#include "GraphicsStructures/Morph.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/IMemoryFootprint.h"
#include <new>
#include "Math/VectorUA4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Math/AABB.h"
#include "Math/Sphere.h"
#include "Math/Vector3.h"
#include "Animation/ModelAnimation.h"
#include "Animation/ModelAnimationTree.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Animation/ProceduralController.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
namespace GraphicsStructures
{
class ObjectNodeCrust;
}
// External std::_Tree COMDAT owned by CrustHookMap.cpp.
template <> std::map<unsigned int, ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust *> *>::_Mybase::~_Tree();
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "Quaternion.h"
#include "GraphicsStructures/Dependency.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Animation/AnimationTask.h"
#include "Animation/AnimationTree.h"
#include <vector>
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Physics/ShapePrototype.h"
#include "Physics/IPhysicsScene.h"
#include "Core/ListQueue.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "dao_vc8_intrin.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Animation/AnimationManager.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Umbra/ReferenceCount.h"
#include "GraphicsStructures/LightmapRecord.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "MaterialObjectRef.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "GraphicsStructures/PhysicsNodeFunctor.h"
#include <wchar.h>
#include <intrin.h>
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArrayOps.h"
#include <string.h>
#include "OutTrack.h"
#include "Animation/ModelAnimationNode.h"
#include "Math/Float4.h"
#include "Math/PointUA4f.h"
#include "Gff4/FlatFile.h"
#include <stdlib.h>

template <>
GraphicsStructures::ObjectBlueprint *Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>::Get();
template <> Animation::AnimationTree *Multithreading::SynchSafePointer<Animation::AnimationTree>::Get();
// External std::vector COMDAT owned by AgeMapKey.cpp.
template <>
void std::vector<GraphicsStructures::EmitterAttachmentShape>::resize(size_type,
                                                                     GraphicsStructures::EmitterAttachmentShape);

ECBase::ECString GraphicsStructures::Object::s_rootBoneName(L"Root");

// FUNCTION: 0x00ACF720 `dynamic initializer for 'GraphicsStructures::Object::s_rootBoneName''
// FUNCTION: 0x00AD5DD0 `dynamic atexit destructor for 'GraphicsStructures::Object::s_rootBoneName''
// FUNCTION: 0x00ACF740 `dynamic initializer for 'ECBase::ECDynArray<Animation::ModelAnimationTree::Entry>::s_default''
// FUNCTION: 0x00AD5DE0 `dynamic atexit destructor for 'ECBase::ECDynArray<Animation::ModelAnimationTree::Entry>::s_default''
// FUNCTION: 0x00ACF760 `dynamic initializer for 'ECBase::ECDynArray<Animation::TrackCursor>::s_default''
// FUNCTION: 0x00AD5E00 `dynamic atexit destructor for 'ECBase::ECDynArray<Animation::TrackCursor>::s_default''
// FUNCTION: 0x00ACF770 `dynamic initializer for 'ECBase::ECDynArray<GraphicsStructures::ExportValue>::s_default''
// FUNCTION: 0x00AD5DF0 `dynamic atexit destructor for 'ECBase::ECDynArray<GraphicsStructures::ExportValue>::s_default''
// FUNCTION: 0x00ACF780 `dynamic initializer for 'ECBase::ECDynArray<Animation::BlendNode>::s_default''
template <> Animation::BlendNode ECBase::ECDynArray<Animation::BlendNode>::s_default = Animation::BlendNode();

typedef Animation::Animation AnimationController;

namespace
{
__forceinline void ScaleXYZ(Math::Vector4f &result, const Math::Vector4f &value, float scalar)
{
    result.x = value.x * scalar;
    result.y = value.y * scalar;
    result.z = value.z * scalar;
}

struct SampleWork
{
    Math::Float4 b;
    Math::Float4 a;
    Math::Float4 tmp;
};

__forceinline void CopyRotation(Math::Float4 &dest, const float *src)
{
    dest.x = src[0];
    dest.y = src[1];
    dest.z = src[2];
    dest.w = src[3];
}

__forceinline void CopyRotation(float *dest, const float *src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}

__forceinline void CopyRotation(float *dest, const Math::Float4 &src)
{
    dest[0] = src.x;
    dest[1] = src.y;
    dest[2] = src.z;
    dest[3] = src.w;
}

} // namespace
namespace Animation
{
class ModelAnimationTree;

} // namespace Animation
template <>
inline __declspec(noinline) void ECBase::ECDynArray<Animation::ModelAnimationTree *>::GetRange(
    Animation::ModelAnimationTree ***first, Animation::ModelAnimationTree ***last)
{
    if (this->InlineSize() != 0)
    {
        *first = &*this->begin();
        *last = &*(this->end() - 1) + 1;
    }
    else
    {
        *first = 0;
        *last = 0;
    }
}

using namespace GraphicsStructures;

template <> __forceinline ECBase::ECList<GraphicsStructures::ObjectNode *>::~ECList()
{
}

template <> inline __declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::resize(size_type _Newsize)
{
    resize(_Newsize, 0);
}

// From
// src/Physics/0x00542610_GraphicsStructures_PhysicsNodeFunctor_operator.cpp
// FUNCTION: 0x00542610
bool GraphicsStructures::PhysicsNodeFunctor::operator()(void *node)
{
    ObjectNode *n = static_cast<ObjectNode *>(node);
    return n->GetPhysicsActor() != 0;
}

// From
// src/Rendering/0x00542630_GraphicsStructures_RemoteMaterial_GetChannelField.cpp
// FUNCTION: 0x00542630
void *GraphicsStructures::RemoteMaterial::GetChannelField(int id)
{
    void *result = 0;
    switch (id)
    {
    case 0x21:
        return this;
    case 0x22:
        return &this->fresnelFalloff;
    case 0x23:
        result = &this->alpha;
        break;
    }
    return result;
}

// FUNCTION: 0x00542660
void GraphicsStructures::Object::FindMaterialInstanceFromRoot(void *argument)
{
    FindMaterialInstanceByNodeName(rootNode, *static_cast<const ECBase::ECString *>(argument));
}

// From src/Rendering/0x00542680_GraphicsStructures_Object_SetAnimationScale.cpp
// FUNCTION: 0x00542680
void GraphicsStructures::Object::SetAnimationScale(float scale)
{
    animationScale.x = scale;
    animationScale.y = scale;
    animationScale.z = scale;
}

// From src/Rendering/0x005426A0_GraphicsStructures_Object_FindNodeByName.cpp
// FUNCTION: 0x005426A0
GraphicsStructures::ObjectNode *GraphicsStructures::Object::FindNodeByName(const ECBase::ECString *name)
{
    if (rootNode != 0)
        return rootNode->FindDescendant(name);
    return 0;
}

// From
// src/Rendering/0x005426C0_GraphicsStructures_Object_FindSimulatableNodeByName.cpp
// FUNCTION: 0x005426C0
Physics::ISimulatableNode *GraphicsStructures::Object::FindSimulatableNodeByName(const ECBase::ECString *name)
{
    if (rootNode != 0)
    {
        return static_cast<Physics::ISimulatableNode *>(rootNode->FindSimulatableNodeByName(name));
    }
    return 0;
}

// From
// src/Rendering/0x005426E0_GraphicsStructures_Object_FindRootNodeByName.cpp
// FUNCTION: 0x005426E0
GraphicsStructures::ObjectNode *GraphicsStructures::Object::FindRootNodeByName(const ECBase::ECString *name)
{
    if (rootNode != 0)
    {
        return rootNode->FindNodeByName(name);
    }
    return 0;
}

// The callees take the name by address; the exe passes a temporary bound to a
// reference, whose address is taken again at the call (lea), not the
// constructor's returned this.
static __forceinline const ECBase::ECString *NameArgument(const ECBase::ECString &name)
{
    return &name;
}

#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)

namespace GraphicsStructures
{
class TriggerSubObject;

} // namespace GraphicsStructures
extern ECBase::ECString g_emptyString;

static __forceinline void Homog(const float *v, float *out)
{
    float inv = (v[3] != 0.0f) ? 1.0f / v[3] : 1.0f;
    out[0] = inv * v[0];
    out[1] = v[1] * inv;
    out[2] = inv * v[2];
}

namespace Geometry
{
int __cdecl SegmentIntersectsPolygon(const Math::Vector4f *verts, int count, const Math::Vector4f *a,
                                     const Math::Vector4f *b, Math::Vector4f *outPoint, Math::Vector4f *outNormal);

} // namespace Geometry
extern ECBase::ECString g_headBaseNodeName;

extern ECBase::ECString g_mouthBaseNodeName;

extern ECBase::ECString g_neckNodeName;

namespace Math
{
float __cdecl FastSqrt(float);

} // namespace Math
__forceinline float LengthSquared(Math::Matrix4x4f::Row v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void SetPoint(Math::Vector4f &v, float a, float b, float c, float d)
{
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
}

__forceinline float Midpoint(float a, float b)
{
    return a + (b / 2.0);
}

namespace GraphicsStructures
{
void *CreateBoxPrimitive(const Math::Vector4f *corner, const Math::Vector4f *size, bool physics, int ownerId,
                         bool flagA, bool flagB, float lifetime);

} // namespace GraphicsStructures
// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.

namespace
{
enum InPlace
{
    inPlace
};

} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

namespace GraphicsStructures
{
void SetPrimitiveColor(const void *colour);

void SetPrimitiveMaterialFlags(bool wireframe, bool flagB);

} // namespace GraphicsStructures
extern Eclipse::IGraphicsInternal *g_graphics;

__forceinline void SetVec3(float *out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

namespace Geometry
{
bool ClipSegmentToAABB(const Math::Vector4f *, const Math::Vector4f *, const Math::Vector4f *, const Math::Vector4f *,
                       Math::Vector4f *, Math::Vector4f *);

} // namespace Geometry
extern "C" void *memcpy(void *dst, const void *src, unsigned int count);

namespace GraphicsStructures
{
typedef ECBase::ECDynArray<ObjectNodeCrust *> CrustNodes;

} // namespace GraphicsStructures
extern "C" void _ReadBarrier();

extern "C" void _WriteBarrier();

extern "C" void _ReadWriteBarrier();

namespace GraphicsStructures
{
__forceinline void GetExportFootprint(ExportValue &value, unsigned *system, unsigned *other)
{
    Graphics::MaterialArtVector4f *material = reinterpret_cast<Graphics::MaterialArtVector4f *>(&value);
    switch (value.valueType)
    {
    case 0:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        _ReadBarrier();
        break;
    case 1:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        _WriteBarrier();
        break;
    case 2:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        _ReadWriteBarrier();
        break;
    case 3:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        break;
    }
}

} // namespace GraphicsStructures
template __declspec(noinline) void std::vector<Animation::TrackCursor>::resize(size_type newSize);

template __declspec(noinline) void std::vector<int>::resize(size_type newSize);

template __declspec(noinline) void std::vector<GraphicsStructures::ExportValue>::resize(size_type newSize);

template __declspec(noinline) void std::vector<Animation::BlendNode>::resize(size_type newSize);

template __declspec(noinline) void std::vector<Animation::ClipContribution>::resize(size_type newSize);

static __forceinline bool HasAnimationTree(GraphicsStructures::Object *object, const wchar_t *name)
{
    return object->FindAnimationTree(name) != 0;
}

namespace GraphicsStructures
{
class ILight;

} // namespace GraphicsStructures

static __forceinline GraphicsStructures::ObjectNode *&AtOrDefault(
    ECBase::ECDynArray<GraphicsStructures::ObjectNode *> &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return ECBase::ECDynArray<GraphicsStructures::ObjectNode *>::s_default;
}

static __forceinline Animation::ModelAnimationTree *&AtOrDefault(ECBase::ECDynArray<Animation::ModelAnimationTree *> &a,
                                                                 unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return ECBase::ECDynArray<Animation::ModelAnimationTree *>::s_default;
}

static __forceinline Animation::ModelAnimationTree::Entry &AtOrDefault(
    ECBase::ECDynArray<Animation::ModelAnimationTree::Entry> &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return ECBase::ECDynArray<Animation::ModelAnimationTree::Entry>::s_default;
}

// This instantiation also has callers that use the out-of-line vector::size().
static __forceinline Animation::ModelAnimationTree **AnimationTreeAt(
    ECBase::ECDynArray<Animation::ModelAnimationTree *> &trees, unsigned int index)
{
    if (trees.RawFirst() != 0 && index < trees.InlineSize())
        return &trees.CheckedAt(index);
    return &ECBase::ECDynArray<Animation::ModelAnimationTree *>::s_default;
}

static __forceinline GraphicsStructures::ObjectNode **RangeBegin(
    ECBase::ECDynArray<GraphicsStructures::ObjectNode *> &v)
{
    return v.size() != 0 ? &*v.begin() : 0;
}

static __forceinline GraphicsStructures::ObjectNode **RangeEnd(ECBase::ECDynArray<GraphicsStructures::ObjectNode *> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}

namespace std
{
template __declspec(noinline) void list<GraphicsStructures::ObjectNode *>::push_back(
    GraphicsStructures::ObjectNode *const &value);

} // namespace std

namespace
{
// the children's element range through the vector's own checked iterators
static __forceinline GraphicsStructures::ObjectNode **ChildrenBegin(
    ECBase::ECDynArray<GraphicsStructures::ObjectNode *> &children)
{
    if (children.size())
        return &*children.begin();
    return 0;
}

static __forceinline GraphicsStructures::ObjectNode **ChildrenEnd(
    ECBase::ECDynArray<GraphicsStructures::ObjectNode *> &children)
{
    if (children.size())
        return &*(children.end() - 1) + 1;
    return 0;
}

} // namespace
#pragma inline_depth(0)
static __forceinline void ClearObjectNodeQueue(Core::ListQueue<GraphicsStructures::ObjectNode *> &q)
{
    q.clear();
}

namespace Graphics
{
#pragma inline_depth()
class ISceneInstance;

} // namespace Graphics
static __forceinline Graphics::IRenderableNode **NodePtrAt(ECBase::ECDynArray<Graphics::IRenderableNode *> &nodes,
                                                           unsigned int i)
{
    if (i < nodes.InlineSize())
        return &nodes.CheckedAt(i);
    return &ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
}

__forceinline Graphics::IRenderableNode *&NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode *> &nodes, unsigned int i)
{
    if (i < nodes.InlineSize())
        return nodes.CheckedAt(i);
    return ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
}

template __declspec(noinline) bool std::vector<GraphicsStructures::LightmapRecord>::empty()
    const; // out of line (0x00543F80)

static __forceinline void CopyRenderableNodeFlags(Graphics::IRenderableNode *dst, const Graphics::IRenderableNode *src)
{
    unsigned old = dst->flags;
    unsigned value = src->flags;
    dst->flags = value;
    if (value != old)
    {
        dst->SyncUmbraProperties(old);
    }
}

namespace std
{
template __declspec(noinline) void vector<Animation::ModelAnimationTree *>::resize(size_type);

} // namespace std

namespace
{
struct ObjectUmbraProxy
{
    union {
        Umbra::Object *primaryObject;
        Umbra::ReferenceCount *primaryRef;
    };
    union {
        Umbra::Object *secondaryObject;
        Umbra::ReferenceCount *secondaryRef;
    };
    Umbra::ReferenceCount *model;
    bool castsShadow;
};

} // namespace
__forceinline bool IsTarget(const GraphicsStructures::ExportValue &value, const void *target)
{
    if (value.valueType > 3)
        return false;

    switch (value.valueType)
    {
    case 0:
        return target == value.target;
    case 1:
        return target == value.target;
    case 2:
        return target == value.target;
    case 3:
        return target == value.intTarget;
    default:
        _invalid_parameter_noinfo();
    }
    return false;
}

static __forceinline ECBase::ECDynArray<Animation::ModelAnimationTree::Entry> &TreeEntries(
    Animation::ModelAnimationTree *t)
{
    std::vector<Animation::ModelAnimationTree::Entry> &vec = t->entries;
    return static_cast<ECBase::ECDynArray<Animation::ModelAnimationTree::Entry> &>(vec);
}

static __forceinline GraphicsStructures::GraphicsStructuresManager *Identity(
    GraphicsStructures::GraphicsStructuresManager *manager)
{
    return manager;
}

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

// From
// src/Rendering/0x00542700_GraphicsStructures_Object_EnsureTransformsUpdated.cpp
// FUNCTION: 0x00542700
void GraphicsStructures::Object::EnsureTransformsUpdated()
{
    UpdateTransforms(0);
    placeChanged = true;
    transformsPending = true;
}

// From src/Rendering/0x00542720_GraphicsStructures_Object_SetPhysicsObject.cpp
// FUNCTION: 0x00542720
void GraphicsStructures::Object::SetPhysicsObject(Physics::PhysicsObject *physicsObject)
{
    if (this->physicsObject != physicsObject)
    {
        if (this->physicsObject)
        {
            delete this->physicsObject;
        }
        this->physicsObject = physicsObject;
        physicsObject->SetOwner((char *)this + 0xC);
        if (rootNode)
        {
            rootNode->AttachPhysicsActors(this->physicsObject);
        }
    }
}

// From
// src/Rendering/0x00542770_GraphicsStructures_Object_DetachPhysicsObject.cpp
// FUNCTION: 0x00542770
void *GraphicsStructures::Object::DetachPhysicsObject()
{
    if (physicsObject == 0)
    {
        return 0;
    }
    if (rootNode != 0)
    {
        rootNode->DetachPhysicsActors(physicsObject);
    }
    Physics::PhysicsObject *p = physicsObject;
    physicsObject = 0;
    p->SetOwner(0);
    return p;
}

// FUNCTION: 0x005427B0
bool GraphicsStructures::Object::AttachToObjectNodeByHandle(unsigned int handle, const ECBase::ECString *nodeName)
{
    Object *object = static_cast<Object *>(GraphicsStructuresManager::Get()->GetObject(handle));
    if (object == 0)
    {
        return false;
    }
    ObjectNode *target = object->FindNodeByName(nodeName);
    if (target == 0)
    {
        return false;
    }
    return AttachToObjectNode(object, target, nodeName, 0, 0);
}

// From
// src/Rendering/0x00542810_GraphicsStructures_Object_DetachFromObjectNodeByHandle.cpp
// FUNCTION: 0x00542810
bool GraphicsStructures::Object::DetachFromObjectNodeByHandle(unsigned int handle, const void *nodeName)
{
    GraphicsStructuresManager *manager = GraphicsStructuresManager::Get();
    Object *target = static_cast<Object *>(manager->GetObject(handle));
    if (target == 0)
        return false;
    ObjectNode *node = target->FindNodeByName(static_cast<const ECBase::ECString *>(nodeName));
    if (node == 0)
        return false;
    return DetachFromNode(node);
}

// FUNCTION: 0x00542860
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(const ECBase::ECString *emitterNodeName,
                                                                 unsigned int targetHandle,
                                                                 const ECBase::ECString *targetNodeName)
{
    GraphicsStructuresManager *manager = GraphicsStructuresManager::Get();
    Object *target = static_cast<Object *>(manager->GetObject(targetHandle));
    if (target == 0)
    {
        return false;
    }
    ObjectNode *targetNode = target->FindNodeByName(targetNodeName);
    if (targetNode == 0)
    {
        return false;
    }
    return AttachEmitterTargetToObjectNode(emitterNodeName, target, targetNode);
}

// From src/Rendering/0x005428B0_GraphicsStructures_Object_SetKinematic.cpp
// FUNCTION: 0x005428B0
void GraphicsStructures::Object::SetKinematic()
{
    if (physicsObject != 0)
        physicsObject->SetKinematic();
}

// From src/Rendering/0x005428D0_GraphicsStructures_Object_SetDynamic.cpp
// FUNCTION: 0x005428D0
void GraphicsStructures::Object::SetDynamic()
{
    if (physicsObject != 0)
        physicsObject->SetDynamic();
}

// From src/Rendering/0x005428F0_GraphicsStructures_Object_AddGroupsMaskBits.cpp
// FUNCTION: 0x005428F0
void GraphicsStructures::Object::AddGroupsMaskBits(unsigned int bits)
{
    Physics::PhysicsObject *p = physicsObject;
    groupsMask = groupsMask | bits;
    if (p != 0)
    {
        p->AddGroupsMaskBits(bits);
        groupsMaskPending = false;
        return;
    }
    groupsMaskPending = true;
}

// From src/Rendering/0x00542920_GraphicsStructures_Object_SetGroupsMask.cpp
// FUNCTION: 0x00542920
void GraphicsStructures::Object::SetGroupsMask(unsigned int mask)
{
    Physics::PhysicsObject *p = physicsObject;
    groupsMask = mask;
    if (p != 0)
    {
        p->SetGroupsMask(mask);
        groupsMaskPending = false;
        return;
    }
    groupsMaskPending = true;
}

// From
// src/Rendering/0x00542950_GraphicsStructures_Object_HasTriggerSubObject.cpp
// FUNCTION: 0x00542950
bool GraphicsStructures::Object::HasTriggerSubObject()
{
    return triggerSubObject != 0;
}

// Nearby callers depend on the register information VC8 derives from this
// definition.
// FUNCTION: 0x00542960
__declspec(noinline) void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}

unsigned char g_objectDefaultVisibleFlag = 1;

// The setter IGraphicsInternal::SetFlag_BF7B74 calls.
// FUNCTION: 0x00542970
void __cdecl FUN_00542970(bool value)
{
    g_objectDefaultVisibleFlag = value;
}

// From src/Rendering/0x00542980_GraphicsStructures_Object_MarkDirtyIfShown.cpp
// FUNCTION: 0x00542980
bool GraphicsStructures::Object::MarkDirtyIfShown()
{
    if (GetFlags() & 1)
    {
        if ((GetFlags() & 2) == 0)
        {
            placeChanged = true;
            transformsPending = true;
            return true;
        }
    }
    return false;
}

// From src/Rendering/0x005429C0_GraphicsStructures_Object_GetSoundMaterial.cpp
// FUNCTION: 0x005429C0
bool GraphicsStructures::Object::GetSoundMaterial(int *outMaterial)
{
    if (soundMaterial < 0)
        return false;
    *outMaterial = soundMaterial;
    return true;
}

// From
// src/Rendering/0x005429E0_GraphicsStructures_Object_SetClothSimulationInTree.cpp
// FUNCTION: 0x005429E0
void GraphicsStructures::Object::SetClothSimulationInTree(bool enable, void *node)
{
    ObjectNode *n = static_cast<ObjectNode *>(node);
    if (n->GetKind() == 10)
    {
        if (enable)
        {
            static_cast<ObjectNodeCloth *>(node)->EnableSimulation();
        }
        else
        {
            static_cast<ObjectNodeCloth *>(node)->DisableSimulation();
        }
    }
    unsigned int count = n->GetChildCount();
    unsigned int index = 0;
    if (count > 0)
    {
        do
        {
            void *child = n->GetChild(index);
            SetClothSimulationInTree(enable, child);
            ++index;
        } while (index < count);
    }
}

// From
// src/Rendering/0x00542A50_GraphicsStructures_Object_GetRemoteMaterialField.cpp
// FUNCTION: 0x00542A50
void *GraphicsStructures::Object::GetRemoteMaterialField(int channel, bool *unused)
{
    void *result = 0;
    if (remoteMaterial != 0)
        result = remoteMaterial->GetChannelField(channel);
    return result;
}

// From
// src/Rendering/0x00542A70_GraphicsStructures_Object_TakeNewOrSwappedFlag.cpp
// FUNCTION: 0x00542A70
bool GraphicsStructures::Object::TakeNewOrSwappedFlag()
{
    if (GetFlags() & 0x80000)
    {
        flags = flags & 0xfff7ffff;
        return true;
    }
    return false;
}

// From src/Rendering/0x00542AA0_GraphicsStructures_Object_SetLightState.cpp
// FUNCTION: 0x00542AA0
void GraphicsStructures::Object::SetLightState(void *lightState)
{
    this->lightState = lightState;
}

// FUNCTION: 0x00542C30 Graphics::IAnimatable::~IAnimatable

// FUNCTION: 0x00542C60 Graphics::IRenderable::~IRenderable

// FUNCTION: 0x00542C90 FacialAnimation::IFaceAnimatable::~IFaceAnimatable

// From src/Rendering/0x00542CE0_GraphicsStructures_Dependency_Dependency.cpp
// FUNCTION: 0x00542CE0
GraphicsStructures::Dependency::Dependency() : target(0), targetNode(0)
{
    this->appliedThisFrame = false;
}

// From src/Rendering/0x00542D40_GraphicsStructures_Dependency_Dependency.cpp
// FUNCTION: 0x00542D40
GraphicsStructures::Dependency::~Dependency()
{
    if (this->target)
        this->target->RemoveDependent(this);
}

// From src/Rendering/0x00542DD0_GraphicsStructures_ObjectAttachDependency_ObjectAttachDependency.cpp
// FUNCTION: 0x00542DD0
GraphicsStructures::ObjectAttachDependency::ObjectAttachDependency(Object *childObject)
{
    follower = childObject;
    const Math::Vector4f &t = *Math::Vector4f::UnitW();
    offsetTranslation[0] = t.x;
    offsetTranslation[1] = t.y;
    offsetTranslation[2] = t.z;
    offsetTranslation[3] = t.w;
    const Math::VectorUA4f *p = Math::VectorUA4f::UnitW();
    offsetRotation[0] = p->x;
    offsetRotation[1] = p->y;
    offsetRotation[2] = p->z;
    offsetRotation[3] = p->w;
}

// FUNCTION: 0x00542EA0
void GraphicsStructures::ObjectAttachDependency::SetOffsetTranslation(const Math::VectorUA4f *translation)
{
    if (static_cast<const void *>(offsetTranslation) != translation)
    {
        memcpy(offsetTranslation, translation, sizeof(offsetTranslation));
    }
}

// FUNCTION: 0x00542ED0
void GraphicsStructures::ObjectAttachDependency::SetOffsetRotation(Math::VectorUA4f rotation)
{
    offsetRotation[0] = rotation.x;
    offsetRotation[1] = rotation.y;
    offsetRotation[2] = rotation.z;
    offsetRotation[3] = rotation.w;
}

// FUNCTION: 0x00542EF0 GraphicsStructures::ObjectAttachDependency::`scalar deleting destructor'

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

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool GraphicsStructures::Dependency::IsObjectAttachment()
{
    return false;
}

// From
// src/Rendering/0x00542F70_GraphicsStructures_RemoteMaterial_RemoteMaterial.cpp
// FUNCTION: 0x00542F70
GraphicsStructures::RemoteMaterial::RemoteMaterial(GraphicsStructures::Object *ownerObject,
                                                   const ECBase::ECString &decalName, const Math::Vector4f &tint,
                                                   float fresnelFalloff, bool invertFresnel, float alpha)
    : tint(tint), decalName(decalName)
{
    this->fresnelFalloff = fresnelFalloff;
    this->alpha = alpha;
    this->invertFresnel = invertFresnel;
    this->owner = ownerObject;
}

// From src/Rendering/0x00542FC0_GraphicsStructures_Object_GetModelName.cpp
// FUNCTION: 0x00542FC0
const void *GraphicsStructures::Object::GetModelName()
{
    if (blueprint.target != 0)
    {
        return &blueprint.Get()->name;
    }
    return &g_emptyString;
}

// From src/Rendering/0x00542FE0_GraphicsStructures_Object_SetRootNodeScale.cpp
// FUNCTION: 0x00542FE0
void GraphicsStructures::Object::SetRootNodeScale(const void *scale)
{
    if (rootNode != 0)
    {
        placeChanged = true;
        transformsPending = true;
        _mm_store_ps(&rootNode->localScale.x, *static_cast<const __m128 *>(scale));
    }
}

// From
// src/Rendering/0x00543010_GraphicsStructures_Object_GetWorldBoundingBoxCorners.cpp
// FUNCTION: 0x00543010
void GraphicsStructures::Object::GetWorldBoundingBoxCorners(Math::Vector4f *c0, Math::Vector4f *c1, Math::Vector4f *c2,
                                                            Math::Vector4f *c3, Math::Vector4f *c4, Math::Vector4f *c5,
                                                            Math::Vector4f *c6, Math::Vector4f *c7)
{
    Math::Matrix4x4f mat;
    Math::Vector4f t(place.x, place.y, place.z);
    Math::Matrix4x4f::FromQuaternionTranslationScale(&mat, (const float *)&orientation, &t.x,
                                                     (const float *)&Math::Vector4f(scale, scale, scale));

    Math::Vector4f v;
    v.x = boundsMax.x;
    v.y = boundsMin.y;
    v.z = boundsMax.z;
    v.w = 1.0f;
    *c1 = v;
    *c1 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&v.x, (float *)&mat, (float *)c1);

    v.x = boundsMin.x;
    v.y = boundsMin.y;
    v.z = boundsMax.z;
    v.w = 1.0f;
    *c2 = v;
    *c2 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&v.x, (float *)&mat, (float *)c2);

    v.x = boundsMin.x;
    v.y = boundsMax.y;
    v.z = boundsMax.z;
    v.w = 1.0f;
    *c3 = v;
    *c3 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&v.x, (float *)&mat, (float *)c3);

    v.x = boundsMax.x;
    v.y = boundsMax.y;
    v.z = boundsMin.z;
    v.w = 1.0f;
    *c4 = v;
    *c4 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&v.x, (float *)&mat, (float *)c4);

    v.x = boundsMax.x;
    v.y = boundsMin.y;
    v.z = boundsMin.z;
    v.w = 1.0f;
    *c5 = v;
    *c5 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&v.x, (float *)&mat, (float *)c5);

    v.x = boundsMin.x;
    v.y = boundsMax.y;
    v.z = boundsMin.z;
    v.w = 1.0f;
    *c7 = v;
    *c7 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&v.x, (float *)&mat, (float *)c7);

    Math::Vector4f tmp2;
    v.x = boundsMax.x;
    v.y = boundsMax.y;
    v.z = boundsMax.z;
    v.w = 1.0f;
    *c0 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&tmp2.x, (float *)&mat, (float *)&v);
    v.x = boundsMin.x;
    v.y = boundsMin.y;
    v.z = boundsMin.z;
    v.w = 1.0f;
    *c6 = *(Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4(&tmp2.x, (float *)&mat, (float *)&v);
}

// FUNCTION: 0x00543400 GraphicsStructures::IObjectNodeFunctor::~IObjectNodeFunctor

// From
// src/Rendering/0x00543410_GraphicsStructures_Object_ResetHeadBaseNodeToRest.cpp
// FUNCTION: 0x00543410
void GraphicsStructures::Object::ResetHeadBaseNodeToRest()
{
    const void *name = GetHeadBaseNodeName();
    ObjectNode *node = FindRootNodeByName(static_cast<const ECBase::ECString *>(name));
    if (node != 0)
    {
        node->ResetToRestPose();
    }
}

// From src/Rendering/0x00543440_GraphicsStructures_Object_GetModelNameCopy.cpp
// FUNCTION: 0x00543440
void *GraphicsStructures::Object::GetModelNameCopy(void *outName)
{
    volatile int tmp = 0;
    ECBase::ECString *src = &blueprint.Get()->name;
    static_cast<ECBase::ECString *>(outName)->ECBase::ECString::ECString(*src);
    return outName;
}

// From src/Rendering/0x00543470_GraphicsStructures_Object_SetPlace.cpp
// FUNCTION: 0x00543470
void GraphicsStructures::Object::SetPlace(const Math::Vector4f *src)
{
    place = *src;
    placeChanged = true;
    transformsPending = true;
    if (physicsObject != 0)
    {
        __declspec(align(16)) float t[3];
        Homog(&lastPlace.x, t);
        __declspec(align(16)) float u[3];
        Homog(&src->x, u);
        _mm_store_ps(t, _mm_sub_ps(_mm_load_ps(u), _mm_load_ps(t)));
        Physics::PhysicsObject *phys = physicsObject;
        phys->SetPosition(t);
    }
    lastPlace = place;
}

// From src/Rendering/0x00543590_GraphicsStructures_Object_SetPlaceXYZ.cpp
// FUNCTION: 0x00543590
void GraphicsStructures::Object::SetPlaceXYZ(const float *xyz)
{
    __declspec(align(16)) Math::Vector4f place;
    place.x = xyz[0];
    place.y = xyz[1];
    place.z = xyz[2];
    place.w = 1.0f;
    SetPlace(&place);
}

// From src/Rendering/0x005435D0_GraphicsStructures_Object_SetOrientation.cpp
// FUNCTION: 0x005435D0
void GraphicsStructures::Object::SetOrientation(const Quaternion *orientation)
{
    float *dst = &this->orientation.x;
    dst[0] = orientation->x;
    dst[1] = orientation->y;
    dst[2] = orientation->z;
    dst[3] = orientation->w;
    placeChanged = true;
    transformsPending = true;
    Physics::PhysicsObject *po = physicsObject;
    if (po != 0)
    {
        po->SetOrientation((Quaternion *)orientation, (Quaternion *)&lastOrientation);
    }
    lastOrientation.x = this->orientation.x;
    lastOrientation.y = this->orientation.y;
    lastOrientation.z = this->orientation.z;
    lastOrientation.w = this->orientation.w;
}

// From
// src/Rendering/0x00543660_GraphicsStructures_Object_AttachEmitterTargetToObjectNode.cpp
// FUNCTION: 0x00543660
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(const ECBase::ECString *emitterNodeName,
                                                                 Object *targetObject, ObjectNode *targetNode)
{
    bool result = false;
    ObjectNode *node = FindRootNodeByName(emitterNodeName);
    if (node != 0)
    {
        if (node->GetKind() == 6 || node->GetKind() == 0x13)
        {
            ObjectNodeEmitterTarget *target =
                static_cast<ObjectNodeEmitterTarget *>(static_cast<ObjectNodeEmitter *>(node)->targetNode);
            if (target != 0)
            {
                target->DeleteAttachDependency();
                if (targetObject != 0)
                {
                    NodeAttachDependency *dep = new NodeAttachDependency(target);
                    dep->Initialize(targetObject, targetNode,
                                    static_cast<const ECBase::ECString *>(targetNode->GetName()));
                    target->SetFollowObject(dep);
                }
                result = true;
            }
        }
    }
    return result;
}

static __forceinline Math::Vector4f TriggerSegmentDelta(const Math::Vector4f &end, __m128 start)
{
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(end.v, start);
    return delta;
}

static __forceinline Vector3f TriggerSegmentDirection(const Math::Vector4f &delta, float &length)
{
    Math::Vector4f v;
    v.v = delta.v;
    length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    Vector3f input(delta.v);
    return Vector3::Normalized(input);
}

__forceinline void LoadVector3(Math::Vector4f &v, const void *p)
{
    if (!p)
        memset((void *)&v, 0, 12);
    else
        memcpy((void *)&v, p, 12);
}

// From
// src/Rendering/0x00543750_GraphicsStructures_TriggerSubObject_TriggerSubObject.cpp
// FUNCTION: 0x00543750
GraphicsStructures::TriggerSubObject::TriggerSubObject(const void *srcPoints, const void *srcCorners,
                                                       unsigned int pointCount, unsigned int cornerCount)
    : triangleCorners(0), points(0)
{
    triangleCorners.SetSize(cornerCount);
    points.SetSize(pointCount);
    for (int i = 0; i < (int)cornerCount; ++i)
    {
        Math::Vector4f v;
        LoadVector3(v, &((const Math::Vector4f *)srcCorners)[i]);
        *reinterpret_cast<__m128 *>(&triangleCorners[i]) = *reinterpret_cast<const __m128 *>(&v);
    }
    for (int i = 0; i < (int)pointCount; ++i)
    {
        Math::Vector4f v;
        LoadVector3(v, &((const Math::Vector4f *)srcPoints)[i]);
        *reinterpret_cast<__m128 *>(&points[i]) = *reinterpret_cast<const __m128 *>(&v);
    }
    collision.SetFromPoints(const_cast<void *>(srcPoints), 0x10, pointCount);
}

// From
// src/Rendering/0x005438E0_GraphicsStructures_TriggerSubObject_TriggerSubObject.cpp
// FUNCTION: 0x005438E0
GraphicsStructures::TriggerSubObject::~TriggerSubObject() throw()
{
    _ReadWriteBarrier();
}

// FUNCTION: 0x00543910
unsigned char GraphicsStructures::Object::FindTriggerVertexNearSegment(void *startPtr, void *endPtr,
                                                                       int *outVertexIndex, void *outHit)
{
    const Math::Vector4f *start = static_cast<const Math::Vector4f *>(startPtr);
    const Math::Vector4f *end = static_cast<const Math::Vector4f *>(endPtr);
    *outVertexIndex = -1;
    float length;
    Vector3f direction = TriggerSegmentDirection(TriggerSegmentDelta(*end, start->v), length);
    unsigned int index = 0;
    TriggerSubObject *trigger = triggerSubObject;
    unsigned int count = trigger->points.size;
    const Math::Vector4f *__restrict loopStart = start;
    for (; index < count; ++index)
    {
        Array<Math::Vector4f> *points = &trigger->points;
        Math::Vector4f startCopy;
        startCopy.v = loopStart->v;
        Math::Vector4f *vertex = &(*points)[index];
        Math::Vector4f relative;
        relative.v = _mm_sub_ps(vertex->v, startCopy.v);
        float t = (direction.x * relative.x + relative.y * direction.y) + relative.z * direction.z;
        if (!(t < 0.0f) && !(length < t))
        {
            Math::Vector4f projectedOffset;
            projectedOffset.x = t * direction.x;
            projectedOffset.y = t * direction.y;
            projectedOffset.z = t * direction.z;
            Math::Vector4f *candidateVertex = &(*points)[index];
            Math::Vector4f separation;
            separation.v = _mm_sub_ps(candidateVertex->v, _mm_add_ps(_mm_load_ps(&startCopy.x), projectedOffset.v));
            float distance =
                sqrtf((separation.x * separation.x + separation.y * separation.y) + separation.z * separation.z);
            if (distance < 0.5f)
            {
                *outVertexIndex = static_cast<int>(index);
                return 1;
            }
        }
    }
    return 0;
}

// From
// src/Rendering/0x00543AD0_GraphicsStructures_Object_IntersectTriggerPolygonSegment.cpp
// FUNCTION: 0x00543AD0
int GraphicsStructures::Object::IntersectTriggerPolygonSegment(void *start, void *endInOut, void *outHit, float unused,
                                                               void *outNormal)
{
    unsigned int index = 0;
    if (triggerSubObject->triangleCorners.size > 0)
    {
        do
        {
            int hit = Geometry::SegmentIntersectsPolygon(
                &triggerSubObject->triangleCorners[index], 3, static_cast<const Math::Vector4f *>(start),
                static_cast<const Math::Vector4f *>(endInOut), static_cast<Math::Vector4f *>(endInOut),
                static_cast<Math::Vector4f *>(outNormal));
            if (hit)
            {
                *(__m128 *)outHit = *(__m128 *)endInOut;
                return hit;
            }
            index += 3;
        } while (index < triggerSubObject->triangleCorners.size);
    }
    return 0;
}

// FUNCTION: 0x00543B40
void GraphicsStructures::Object::SyncUmbraProxyVisibility()
{
    ObjectUmbraProxy *p = static_cast<ObjectUmbraProxy *>(umbraProxy);
    if (p == 0)
    {
        return;
    }
    bool visible = (flags & 1) != 0 && (flags & 2) == 0;
    bool shadow = (flags & 0x4000) == 0x4000;
    p->primaryObject->set(0, visible);
    if (p->castsShadow != 0)
    {
        p->primaryObject->set(8, shadow);
    }
    if (p->secondaryObject != 0)
    {
        bool both = visible && shadow;
        p->secondaryObject->set(0, both);
    }
}

// From
// src/Rendering/0x00543BD0_GraphicsStructures_Object_AttachEffectObject.cpp
// FUNCTION: 0x00543BD0
bool GraphicsStructures::Object::AttachEffectObject(void *effectObject)
{
    if (crustMap != 0)
    {
        Object *other = effectObject ? (Object *)((char *)effectObject - 8) : 0;
        CrustHookMap *cm = other->crustMap;
        if (cm != 0)
        {
            other->SetForceUpdate(true);
            cm->AttachObject(this);
        }
    }
    ObjectNode *node;
    {
        node = FindNodeByName(NameArgument(L"GOB"));
    }
    ((Graphics::IBaseObject *)effectObject)->AttachToObjectNode(this, node, NameArgument(L"GOB"), 0, 0);
    return true;
}

// FUNCTION: 0x00543CC0
void GraphicsStructures::Object::DetachEffectObject(void *effectObject)
{
    ObjectNode *node;
    {
        node = FindNodeByName(NameArgument(L"GOB"));
    }
    ((Graphics::IBaseObject *)effectObject)->DetachFromNode(node);
    if (crustMap != 0)
    {
        Object *other = (Object *)((char *)effectObject - 8);
        CrustHookMap *cm = other->crustMap;
        other->SetForceUpdate(false);
        if (cm != 0)
        {
            cm->DetachObject(this);
        }
    }
}

// FUNCTION: 0x00543D70
void GraphicsStructures::Object::SetCrustFollowedObject(void *target)
{
    if (crustMap != 0 && target != 0)
        crustMap->followedObject = static_cast<Object *>(target);
}

// From
// src/Rendering/0x00543D90_GraphicsStructures_TriggerSubObject_GetMemoryFootprint.cpp
// FUNCTION: 0x00543D90
void GraphicsStructures::TriggerSubObject::GetMemoryFootprint(int *systemBytes, int *otherBytes)
{
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += 0x160;
    *systemBytes = (points.size + triangleCorners.size) * 0x10 + *systemBytes;
}

// From src/Rendering/0x00543DC0_GraphicsStructures_Object_GetFaceFXActor.cpp
// FUNCTION: 0x00543DC0
void *GraphicsStructures::Object::GetFaceFXActor()
{
    return slot43()->Get()->faceFxActor;
}

// From
// src/Rendering/0x00543DE0_GraphicsStructures_Object_GetHeadBaseNodeName.cpp
// FUNCTION: 0x00543DE0
const void *GraphicsStructures::Object::GetHeadBaseNodeName()
{
    slot43();
    return &g_headBaseNodeName;
}

// From
// src/Rendering/0x00543DF0_GraphicsStructures_Object_GetMouthBaseNodeName.cpp
// FUNCTION: 0x00543DF0
const void *GraphicsStructures::Object::GetMouthBaseNodeName()
{
    slot43();
    return &g_mouthBaseNodeName;
}

// From src/Rendering/0x00543E00_GraphicsStructures_Object_GetNeckNodeName.cpp
// FUNCTION: 0x00543E00
const void *GraphicsStructures::Object::GetNeckNodeName()
{
    slot43();
    return &g_neckNodeName;
}

// From
// src/Rendering/0x00543E10_GraphicsStructures_Object_SetClothSimulationEnabled.cpp
// FUNCTION: 0x00543E10
void GraphicsStructures::Object::SetClothSimulationEnabled(bool enabled)
{
    SetClothSimulationInTree(enabled, rootNode);
}

// From
// src/Rendering/0x00543E30_GraphicsStructures_Object_CollectResourceFootprint.cpp
// FUNCTION: 0x00543E30
void GraphicsStructures::Object::CollectResourceFootprint(void *visitor)
{
    if (rootNode)
    {
        rootNode->CollectResourceFootprint(visitor);
    }
    Multithreading::SynchSafePointer<Morph> &morph = morphRef;
    if (morph.target != 0)
    {
        morph.Get()->VisitResources(visitor);
    }
}

static __forceinline GraphicsStructures::ObjectNode *GetRootNode(GraphicsStructures::ObjectNode *node)
{
    while (node->parent)
        node = node->parent;
    return node;
}

// FUNCTION: 0x00543E70
void GraphicsStructures::Object::CacheSoundMaterial()
{
    unsigned char material = 0;
    ObjectNode *node = rootNode;
    if (node != 0)
    {
        node = GetRootNode(node);
        if (node->blueprint != 0)
            material = node->blueprint->soundMaterial;
        soundMaterial = material;
    }
}

// From
// src/Rendering/0x00543EB0_GraphicsStructures_Object_ResetRemoteMaterial.cpp
// FUNCTION: 0x00543EB0
void GraphicsStructures::Object::ResetRemoteMaterial()
{
    RemoteMaterial *m = remoteMaterial;
    if (m == 0)
    {
        return;
    }
    // the blueprint's remote-material defaults (ObjectBlueprint has no header
    // yet): enabled +0x90, fresnel falloff +0x94, tint +0xA0, alpha +0xCC
    if (((char *)blueprint.Get())[0x90] == 0)
    {
        return;
    }
    Math::Vector4f v(0.0f, 0.0f, 0.0f, 1.0f);
    v = *(const Math::Vector4f *)((char *)blueprint.Get() + 0xa0);
    m->tint = v;
    remoteMaterial->fresnelFalloff = *(float *)((char *)blueprint.Get() + 0x94);
    remoteMaterial->alpha = *(float *)((char *)blueprint.Get() + 0xcc);
}

// folded in the exe with Stub::GetAddress_0xC (0x00403C70)
void *GraphicsStructures::Object::slot02()
{
    return &modelName;
}

// folded in the exe with Stub::GetDword_0x28 (0x0055CBD0)
int GraphicsStructures::Object::slot15()
{
    return static_cast<int>(unk30);
}

// folded in the exe with Stub::GetAddress_0x40 (0x00571500)
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> *GraphicsStructures::Object::slot43()
{
    return &blueprint;
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::Object::slot70(int)
{
}

// folded in the exe with Stub::GetDword_0x28 (0x0055CBD0)
unsigned int GraphicsStructures::Object::vf20()
{
    return unk34;
}

// FUNCTION: 0x00543F80 std::vector<GraphicsStructures::LightmapRecord>::empty

namespace
{
// Local views of the controller arrays the blend routines walk.
struct PlainVec4
{
    float x, y, z, w;
};

struct ZeroPlainVec4
{
    float x, y, z, w;
    ZeroPlainVec4() : x(0), y(0), z(0), w(0)
    {
    }
};

__declspec(align(16)) struct RawVec
{
    float x, y, z, w;
};

__declspec(align(16)) struct ZeroVec4
{
    float x, y, z, w;
    ZeroVec4() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
};

struct AlignedVec4
{
    __declspec(align(16)) float v[4];
};

struct TrackEntry
{
    float value[3];
    float scale;
    unsigned short track;
    unsigned short time;
};

struct TrackSlot
{
    AnimationController *keys;
    unsigned short cache[2];
};

struct VecBlendNode
{
    RawVec value;
    int scale[3];
    unsigned int firstChild;
    unsigned int childCount;
    float weight;
    unsigned short track;
    unsigned short time;
    int pad2C;
};

struct Vec4BlendNode
{
    PlainVec4 value;
    int scale[3];
    unsigned int firstChild, childCount;
    float weight;
    unsigned short track, time;
    int pad2C;
};

struct FloatBlendNode
{
    float value;
    int pad04[3];
    int scale[3];
    unsigned int firstChild;
    unsigned int childCount;
    float weight;
    unsigned short track;
    unsigned short time;
    int pad2C;
};

} // namespace

// From src/Animation/0x00543FC0_Animation_AccumulateOverrideVector3.cpp
// FUNCTION: 0x00543FC0
float AnimationController::AccumulateOverrideVector3(void *out, void *entries, unsigned int count, void *tracks,
                                                     unsigned int base)
{
    PlainVec4 sample;
    float total;
    PlainVec4 scratch;
    float *n = GetNeutralVector3();
    sample.x = n[0];
    sample.y = n[1];
    sample.z = n[2];
    total = 0.0f;
    *(__m128 *)out = *(__m128 *)GetNeutralVector3();
    if (count > 0)
    {
        float *p = (float *)((char *)entries + 0xc);
        unsigned int remaining = count;
        do
        {
            float weight = *p;
            int idx = *(unsigned short *)(p + 1);
            if (idx != -1 && weight > 0.0f)
            {
                unsigned int *track = (unsigned int *)((char *)tracks + (idx + base) * 8);
                AnimationController *keys = (AnimationController *)track[0];
                if (keys != 0)
                {
                    *(__m128 *)&sample = *(__m128 *)keys->SampleVector3Track(&scratch, ((TrackEntry *)(p - 3))->time,
                                                                             (unsigned short *)(track + 1), p - 3);
                    AccumulateWeightedVector3(out, &sample, &total, weight);
                }
            }
            p += 5;
            remaining--;
        } while (remaining != 0);
    }
    return total;
}

// From src/Animation/0x00544090_Animation_ApplyAdditiveVector3.cpp
// FUNCTION: 0x00544090
void AnimationController::ApplyAdditiveVector3(void *out, void *entries, unsigned int count, void *tracks,
                                               unsigned int base)
{
    AlignedVec4 tmp;
    AlignedVec4 cur;
    float *nv = GetNeutralVector3();
    cur.v[0] = nv[0];
    cur.v[1] = nv[1];
    cur.v[2] = nv[2];
    TrackEntry *e = (TrackEntry *)entries;
    for (unsigned int i = 0; i < count; i++)
    {
        float scale = e[i].scale;
        if (scale > 0.0f)
        {
            AnimationController **track = (AnimationController **)((char *)tracks + (e[i].track + base) * 8);
            AnimationController *k = *track;
            if (k != 0)
            {
                *(__m128 *)cur.v =
                    *(__m128 *)k->SampleVector3Track(&tmp, e[i].time, (unsigned short *)(track + 1), &e[i]);
                AddScaledVector3(out, &cur, scale);
            }
        }
    }
}

// From src/Animation/0x00544140_Animation_BlendTreeVector3.cpp
// FUNCTION: 0x00544140
void AnimationController::BlendTreeVector3(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base)
{
    VecBlendNode *n = (VecBlendNode *)nodes;
    ZeroVec4 accum;
    ZeroVec4 v;
    float total = 0.0f;
    *(__m128 *)out = *(__m128 *)neutral;
    for (unsigned int i = 0; i < count; i++)
    {
        VecBlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            TrackSlot *t = &((TrackSlot *)tracks)[node->track + base];
            RawVec tmp;
            if (t->keys != 0)
                *(__m128 *)&node->value =
                    *(__m128 *)t->keys->SampleVector3Track(&tmp, node->time, t->cache, node->scale);
            else
                *(__m128 *)&node->value = *(__m128 *)neutral;
        }
        else
        {
            *(__m128 *)&accum = *(__m128 *)&n[node->firstChild].value;
            total = n[node->firstChild].weight;
            for (unsigned int k = 1; k < node->childCount; k++)
            {
                *(__m128 *)&v = *(__m128 *)&n[node->firstChild + k].value;
                AccumulateWeightedVector3(&accum, &v, &total, n[node->firstChild + k].weight);
            }
            *(__m128 *)&node->value = *(__m128 *)&accum;
        }
    }
    if (count > 0)
        *(__m128 *)out = *(__m128 *)&n[count - 1].value;
}

// FUNCTION: 0x00544270
bool AnimationController::AnyTrackHasKey(void *base, unsigned int count, int stride, int start)
{
    bool result = false;
    unsigned int i = 0;
    if (0 < count)
    {
        int step = stride * 8;
        char *p = (char *)base + start * 8;
        do
        {
            if (*(int *)p != 0)
            {
                result = true;
                break;
            }
            ++i;
            p += step;
        } while (i < count);
    }
    return result;
}

// From src/Animation/0x005442B0_Animation_AccumulateOverrideFloat.cpp
// FUNCTION: 0x005442B0
float AnimationController::AccumulateOverrideFloat(float *out, void *entries, unsigned int count, void *tracks,
                                                   unsigned int trackBase)
{
    float sample = *GetNeutralFloat();
    float total = 0.0f;
    *out = *GetNeutralFloat();
    if (count > 0)
    {
        float *p = (float *)((char *)entries + 0xc);
        entries = (void *)count;
        do
        {
            float weight = *p;
            unsigned int idx = *(unsigned short *)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f)
            {
                unsigned int *track = (unsigned int *)((char *)tracks + (idx + trackBase) * 8);
                AnimationController *keys = (AnimationController *)track[0];
                if (keys != 0)
                {
                    sample =
                        keys->SampleFloatTrack(((TrackEntry *)(p - 3))->time, (unsigned short *)(track + 1), p - 3);
                    AccumulateWeightedFloat(out, &sample, &total, weight);
                }
            }
            p += 5;
            entries = (void *)((char *)entries - 1);
        } while (entries != 0);
    }
    return total;
}

// From src/Animation/0x00544370_Animation_ApplyAdditiveFloat.cpp
// FUNCTION: 0x00544370
void AnimationController::ApplyAdditiveFloat(void *out, void *entries, unsigned int count, void *tracks,
                                             unsigned int base)
{
    float value = *GetNeutralFloat();
    if (count > 0)
    {
        unsigned short *e = (unsigned short *)((char *)entries + 0x10);
        entries = (void *)count;
        do
        {
            float scale = *(float *)(e - 2);
            if (scale > 0.0f)
            {
                unsigned int idx = (unsigned int)e[0] + base;
                unsigned int *slot = (unsigned int *)((char *)tracks + idx * 8);
                AnimationController *track = (AnimationController *)*slot;
                if (track != 0)
                {
                    value = track->SampleFloatTrack(e[1], (unsigned short *)((char *)slot + 4), (char *)e - 0x10);
                    this->AddScaledFloat((float *)out, &value, scale);
                }
            }
            e += 10;
            entries = (void *)((int)entries - 1);
        } while (entries != 0);
    }
}

// From src/Animation/0x00544410_Animation_BlendTreeFloat.cpp
// FUNCTION: 0x00544410
void AnimationController::BlendTreeFloat(float *out, void *nodes, unsigned int count, void *tracks,
                                         unsigned int trackBase)
{
    FloatBlendNode *n = (FloatBlendNode *)nodes;
    *out = neutral[0];
    float total = 0.0f;
    for (unsigned int i = 0; i < count; i++)
    {
        FloatBlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            TrackSlot *t = &((TrackSlot *)tracks)[node->track + trackBase];
            if (t->keys != 0)
                node->value = t->keys->SampleFloatTrack(node->time, t->cache, node->scale);
            else
                node->value = neutral[0];
        }
        else
        {
            float accum = n[node->firstChild].value;
            total = n[node->firstChild].weight;
            for (unsigned int k = 1; k < node->childCount; k++)
            {
                float v = n[node->firstChild + k].value;
                AccumulateWeightedFloat(&accum, &v, &total, n[node->firstChild + k].weight);
            }
            node->value = accum;
        }
    }
    if (count > 0)
        *out = n[count - 1].value;
}

// FUNCTION: 0x00544510
float AnimationController::BlendRotations(void *outValue, void *entries, unsigned int count, void *tracks,
                                          unsigned int trackBase)
{
    float *out = (float *)outValue;
    float total;
    PlainVec4 sample;
    PlainVec4 buf;
    float *n = GetNeutralRotation();
    sample.x = n[0];
    sample.y = n[1];
    sample.z = n[2];
    sample.w = n[3];
    total = 0.0f;
    n = GetNeutralRotation();
    out[0] = n[0];
    out[1] = n[1];
    out[2] = n[2];
    out[3] = n[3];
    if (count > 0)
    {
        float *p = (float *)((char *)entries + 0xc);
        unsigned int remaining = count;
        do
        {
            float weight = *p;
            unsigned int idx = *(unsigned short *)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f)
            {
                unsigned int *track = (unsigned int *)((char *)tracks + (idx + trackBase) * 8);
                ::Animation::ModelAnimationNode *keys = (::Animation::ModelAnimationNode *)track[0];
                if (keys != 0)
                {
                    float *s = (float *)keys->SampleRotation((void *)&buf, ((TrackEntry *)(p - 3))->time,
                                                             (unsigned short *)(track + 1), (const void *)(p - 3));
                    sample.x = s[0];
                    sample.y = s[1];
                    sample.z = s[2];
                    sample.w = s[3];
                    AccumulateWeightedRotation(out, &sample, &total, weight);
                }
            }
            p += 5;
            remaining = remaining - 1;
        } while (remaining != 0);
    }
    return total;
}

// FUNCTION: 0x00544620
void AnimationController::ApplyAdditiveRotation(void *output, void *entries, unsigned int count, void *tracks,
                                                unsigned int base)
{
    float *n = GetNeutralRotation();
    PlainVec4 sample;
    PlainVec4 buf;
    sample.x = n[0];
    sample.y = n[1];
    sample.z = n[2];
    sample.w = n[3];
    if (count > 0)
    {
        unsigned short *e = (unsigned short *)((char *)entries + 0x10);
        entries = (void *)count;
        do
        {
            float weight = *(float *)(e - 2);
            if (weight > 0.0f)
            {
                unsigned int idx = e[0] + base;
                unsigned int *track = (unsigned int *)((char *)tracks + idx * 8);
                ::Animation::ModelAnimationNode *node = (::Animation::ModelAnimationNode *)track[0];
                if (node)
                {
                    n = (float *)node->SampleRotation(&buf, e[1], (unsigned short *)(track + 1), (const void *)(e - 8));
                    sample.x = n[0];
                    sample.y = n[1];
                    sample.z = n[2];
                    sample.w = n[3];
                    ComposeAdditiveRotation(output, &sample, weight);
                }
            }
            e = e + 10;
            entries = (void *)((char *)entries - 1);
        } while (entries != 0);
    }
}

// FUNCTION: 0x00544700
void AnimationController::BlendTreeRotation(void *output, void *entries, unsigned int count, void *tracks,
                                            unsigned int base)
{
    Math::Float4 sample;
    Math::Float4 accum;
    float total;
    Math::Float4 &out = *static_cast<Math::Float4 *>(output);
    CopyRotation(out, neutral);
    accum.x = 0.0f;
    accum.y = 0.0f;
    accum.z = 0.0f;
    accum.w = 1.0f;
    sample.x = 0.0f;
    sample.y = 0.0f;
    sample.z = 0.0f;
    sample.w = 1.0f;
    *static_cast<volatile float *>(&total) = 0.0f;
    ::Animation::BlendNode *nodes = static_cast< ::Animation::BlendNode *>(entries);
    {
        ::Animation::BlendNode *node = nodes;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (node->childCount == 0)
            {
                OutTrack *track = &static_cast<OutTrack *>(tracks)[node->track + base];
                if (track->keys != 0)
                {
                    Math::Float4 buffer;
                    const Math::Float4 *rotation = static_cast<const Math::Float4 *>(
                        track->keys->SampleRotation(&buffer, node->time, &track->cache, node->sample));
                    CopyRotation(node->rotation, *rotation);
                }
                else
                {
                    CopyRotation(node->rotation, neutral);
                }
            }
            else
            {
                ::Animation::BlendNode *first = &nodes[node->firstChild];
                CopyRotation(accum, first->rotation);
                total = first->weight;
                unsigned int j = 1;
                if (1 < static_cast<unsigned int>(node->childCount))
                {
                    do
                    {
                        CopyRotation(sample, nodes[node->firstChild + j].rotation);
                        AccumulateWeightedRotation(&accum, &sample, &total, nodes[node->firstChild + j].weight);
                        ++j;
                    } while (j < static_cast<unsigned int>(node->childCount));
                }
                CopyRotation(node->rotation, accum);
            }
            ++node;
        }
    }
    if (count > 0)
        CopyRotation(out, nodes[count - 1].rotation);
}

// From src/Animation/0x005448C0_Animation_AccumulateOverrideVector4.cpp
// FUNCTION: 0x005448C0
float AnimationController::AccumulateOverrideVector4(void *outQuat, void *layers, unsigned int count, void *tracks,
                                                     unsigned int base)
{
    PlainVec4 tmp;
    PlainVec4 sample = *(PlainVec4 *)GetNeutralVector4();
    float total = 0.0f;
    *(PlainVec4 *)outQuat = *(PlainVec4 *)GetNeutralVector4();
    if (count > 0)
    {
        float *p = (float *)((char *)layers + 0xc);
        unsigned int n = count;
        do
        {
            float weight = *p;
            unsigned int idx = *(unsigned short *)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f)
            {
                TrackSlot *track = (TrackSlot *)tracks + idx + base;
                if (track->keys != 0)
                {
                    PlainVec4 *pv = (PlainVec4 *)track->keys->SampleVector4Track(&tmp, ((TrackEntry *)(p - 3))->time,
                                                                                 track->cache, p - 3);
                    sample = *pv;
                    AccumulateWeightedVector4(outQuat, &sample, &total, weight);
                }
            }
            p += 5;
            n = n - 1;
        } while (n != 0);
    }
    return total;
}

// From src/Animation/0x005449D0_Animation_ApplyAdditiveVector4.cpp
// FUNCTION: 0x005449D0
void AnimationController::ApplyAdditiveVector4(void *out, void *entries, unsigned int count, void *tracks,
                                               unsigned int base)
{
    PlainVec4 value = *(PlainVec4 *)GetNeutralVector4();
    int temp[4];
    if (count > 0)
    {
        unsigned short *e = (unsigned short *)((char *)entries + 0x10);
        entries = (void *)count;
        do
        {
            float scale = *(float *)(e - 2);
            if (scale > 0.0f)
            {
                unsigned int idx = (unsigned int)e[0] + base;
                unsigned int *slot = (unsigned int *)((char *)tracks + idx * 8);
                AnimationController *track = (AnimationController *)*slot;
                if (track != 0)
                {
                    value = *(PlainVec4 *)track->SampleVector4Track(temp, e[1], (unsigned short *)((char *)slot + 4),
                                                                    (char *)e - 0x10);
                    this->AddScaledVector4(out, &value, scale);
                }
            }
            e += 10;
            entries = (void *)((int)entries - 1);
        } while (entries != 0);
    }
}

// From src/Animation/0x00544AB0_Animation_BlendTreeVector4.cpp
// FUNCTION: 0x00544AB0
void AnimationController::BlendTreeVector4(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base)
{
    Vec4BlendNode *n = (Vec4BlendNode *)nodes;
    ZeroPlainVec4 accum;
    ZeroPlainVec4 v;
    float total = 0.0f;
    *(PlainVec4 *)out = *(PlainVec4 *)neutral;
    for (unsigned int i = 0; i < count; i++)
    {
        Vec4BlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            TrackSlot *t = &((TrackSlot *)tracks)[node->track + base];
            PlainVec4 tmp;
            if (t->keys != 0)
                node->value = *(PlainVec4 *)t->keys->SampleVector4Track(&tmp, node->time, t->cache, node->scale);
            else
                node->value = *(PlainVec4 *)neutral;
        }
        else
        {
            *(PlainVec4 *)&accum = n[node->firstChild].value;
            total = n[node->firstChild].weight;
            for (unsigned int k = 1; k < node->childCount; k++)
            {
                *(PlainVec4 *)&v = n[node->firstChild + k].value;
                AccumulateWeightedVector4(&accum, &v, &total, n[node->firstChild + k].weight);
            }
            node->value = *(PlainVec4 *)&accum;
        }
    }
    if (count > 0)
        *(PlainVec4 *)out = n[count - 1].value;
}

// FUNCTION: 0x00544C60 ECBase::ECDynArray<Animation::BlendNode>::operator[]

// FUNCTION: 0x00544CB0 ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust* >::At

// From src/Animation/0x00544E20_Animation_UpdateVectorController.cpp
// FUNCTION: 0x00544E20
void AnimationController::UpdateVectorController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                 unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                 unsigned int p11)
{
    RawVec a;
    RawVec b;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        float *n = GetNeutralVector3();
        a.x = n[0];
        a.y = n[1];
        a.z = n[2];
        n = GetNeutralVector3();
        b.x = n[0];
        b.y = n[1];
        b.z = n[2];
        float w = AccumulateOverrideVector3(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeVector3(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedVector3(&b, &a, &total, weight);
            }
        }
        else
        {
            *(__m128 *)&b = *(__m128 *)&a;
        }
        ApplyAdditiveVector3(&b, p5, p6, p7, p11);
        *(__m128 *)output = *(__m128 *)&b;
    }
}

// From src/Animation/0x00544F30_Animation_UpdateFloatController.cpp
// FUNCTION: 0x00544F30
void AnimationController::UpdateFloatController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                unsigned int p11)
{
    float a;
    float b;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        a = *GetNeutralFloat();
        b = *GetNeutralFloat();
        float w = AccumulateOverrideFloat(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeFloat(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedFloat(&b, &a, &total, weight);
            }
        }
        else
        {
            b = a;
        }
        ApplyAdditiveFloat(&b, p5, p6, p7, p11);
        *(float *)output = b;
    }
}

// FUNCTION: 0x00545020
void AnimationController::UpdateRotationController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                   unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                   unsigned int p11)
{
    float a[4];
    float b[4];
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        float *n = GetNeutralRotation();
        a[0] = n[0];
        a[1] = n[1];
        a[2] = n[2];
        a[3] = n[3];
        n = GetNeutralRotation();
        b[0] = n[0];
        b[1] = n[1];
        b[2] = n[2];
        b[3] = n[3];
        float w = BlendRotations(a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeRotation(b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedRotation(b, a, &total, weight);
            }
        }
        else
        {
            b[0] = a[0];
            b[1] = a[1];
            b[2] = a[2];
            b[3] = a[3];
        }
        ApplyAdditiveRotation(b, p5, p6, p7, p11);
        float *o = static_cast<float *>(output);
        o[0] = b[0];
        o[1] = b[1];
        o[2] = b[2];
        o[3] = b[3];
    }
}

// FUNCTION: 0x00545170
void AnimationController::UpdateVector4Controller(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                  unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                  unsigned int p11)
{
    unsigned int b[4];
    unsigned int a[4];
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        unsigned int *n = reinterpret_cast<unsigned int *>(GetNeutralVector4());
        a[0] = n[0];
        a[1] = n[1];
        a[2] = n[2];
        a[3] = n[3];
        n = reinterpret_cast<unsigned int *>(GetNeutralVector4());
        b[0] = n[0];
        b[1] = n[1];
        b[2] = n[2];
        b[3] = n[3];
        float w = AccumulateOverrideVector4(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeVector4(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedVector4(&b, &a, &total, weight);
            }
        }
        else
        {
            b[0] = a[0];
            b[1] = a[1];
            b[2] = a[2];
            b[3] = a[3];
        }
        ApplyAdditiveVector4(&b, p5, p6, p7, p11);
        unsigned int *o = static_cast<unsigned int *>(output);
        o[0] = b[0];
        o[1] = b[1];
        o[2] = b[2];
        o[3] = b[3];
    }
}

// From src/Rendering/0x005452C0_GraphicsStructures_Object_ApplyTintColor.cpp
// FUNCTION: 0x005452C0
void GraphicsStructures::Object::ApplyTintColor(const void *tint)
{
    unsigned count = renderableNodes.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        NodeAt(renderableNodes, i)->SetTintColor(const_cast<void *>(tint));
    }
    tintColor.Math::VectorUA4f::VectorUA4f(tint);
}

static inline void RefreshBoundsBox(GraphicsStructures::Object *self, Graphics::ISceneInstance *scene);
static inline void ReadTrackedWorldTranslation(GraphicsStructures::ObjectNode *node, float *out);

// From src/Rendering/0x00545330_GraphicsStructures_Object_SetUniformScale.cpp
// FUNCTION: 0x00545330
void GraphicsStructures::Object::SetUniformScale(float scale)
{
    if (this->scale != scale)
    {
        this->scale = scale;
        // ObjectBlueprint (no header yet): bounds min +0xE0, max +0xF0
        Math::Vector4f *__restrict p = (Math::Vector4f *)((char *)blueprint.Get() + 0xf0);
        __declspec(align(16)) Math::Vector4f v, t;
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.w = p->w;
        t.x = v.x;
        t.y = v.y;
        t.z = v.z;
        t.w = v.w;
        v.x = scale;
        v.y = scale;
        v.z = scale;
        v.w = 1.0f;
        *(__m128 *)&t = _mm_mul_ps(*(__m128 *)&t, *(__m128 *)&v);
        v.x = t.x;
        v.y = t.y;
        v.z = t.z;
        v.w = t.w;
        v.NormalizeW();
        *(__m128 *)&boundsMax = *(__m128 *)&v;
        p = (Math::Vector4f *)((char *)blueprint.Get() + 0xe0);
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.w = p->w;
        t.x = v.x;
        t.y = v.y;
        t.z = v.z;
        t.w = v.w;
        v.x = scale;
        v.y = scale;
        v.z = scale;
        v.w = 1.0f;
        *(__m128 *)&t = _mm_mul_ps(*(__m128 *)&t, *(__m128 *)&v);
        v.x = t.x;
        v.y = t.y;
        v.z = t.z;
        v.w = t.w;
        v.NormalizeW();
        _mm_store_ps((float *)&boundsMin, *(__m128 *)&v);

        if (boundsBox != 0)
        {
            Graphics::ISceneInstance *scene = boundsBox->GetScene();
            boundsBox->DetachFromNode(rootNode);
            Graphics::IBaseObject *ib = (Graphics::IBaseObject *)boundsBox;
            scene->RemoveObject(ib, false);
            if (boundsBox != 0)
            {
                delete boundsBox;
            }
            Object *__restrict self = this;
            boundsBox = 0;
            RefreshBoundsBox(self, scene);
        }
        placeChanged = true;
        transformsPending = true;
    }
}

// From
// src/Rendering/0x00545540_GraphicsStructures_Object_GetWorldBoundingSphere.cpp
// FUNCTION: 0x00545540
bool GraphicsStructures::Object::GetWorldBoundingSphere(Math::Vector4f *outCenter, float *outRadius)
{
    __declspec(align(16)) Math::Vector4f diff;
    float *radius = outRadius;
    unsigned flags = GetFlags();
    if (!(flags & 0x40) && (flags & 0x30000) != 0x30000)
    {
        Math::Matrix4x4f::Row pos;
        *(__m128 *)&diff = _mm_sub_ps(_mm_load_ps(&boundsMax.x), _mm_load_ps(&boundsMin.x));
        float len2 = LengthSquared(*(const Math::Matrix4x4f::Row *)&diff);
        if (len2 <= (double)0.0001f)
            return false;
        unsigned tracked = flags & 0x100;
        pos.x = 0.0;
        pos.y = 0.0;
        pos.z = 0.0;
        if (tracked && trackedNode)
            ReadTrackedWorldTranslation(trackedNode, &pos.x);
        else
        {
            pos.x = place.x;
            pos.y = place.y;
            pos.z = place.z;
        }
        Math::Matrix4x4f::Row sc;
        sc.x = scale;
        sc.y = scale;
        sc.z = scale;
        // Raw output storage avoids the header's nontrivial default constructor.
        int matrixStorage[16];
        Math::Matrix4x4f &matrix = *(Math::Matrix4x4f *)matrixStorage;
        Math::Matrix4x4f::FromQuaternionTranslationScale(&matrix, &orientation.x, &pos.x, &sc.x);
        Math::Matrix4x4f::Row mid = {Midpoint(boundsMin.x, diff.x), Midpoint(boundsMin.y, diff.y),
                                     Midpoint(boundsMin.z, diff.z), 1.0f};
        outCenter->NormalizedW(Math::Matrix4x4f::MultiplyVector4(&diff.x, matrix.m, &mid.x));
        if (tracked && trackedNode)
        {
            diff.x = place.x;
            diff.y = place.y;
            diff.z = place.z;
            float d2 = Math::Vector4f::DistanceSquared(&diff, outCenter);
            float quarter = (float)(len2 * 0.25);
            if (d2 > quarter)
                *radius = Math::FastSqrt(d2);
            else
                *radius = Math::FastSqrt(len2) * 0.5;
        }
        else
            *radius = Math::FastSqrt(len2) * 0.5;
        if (flags & 0x10000)
        {
            SetPoint(boundingSphereCenter, outCenter->x, outCenter->y, outCenter->z, 1.0f);
            boundingSphereRadius = *radius;
            SetFlagBits(0x20000);
        }
        return true;
    }
    diff.x = boundingSphereCenter.x;
    diff.y = boundingSphereCenter.y;
    diff.z = boundingSphereCenter.z;
    diff.w = boundingSphereCenter.w;
    diff.NormalizeW();
    *(__m128 *)outCenter = *(__m128 *)&diff;
    *radius = boundingSphereRadius;
    return true;
}

// From src/Rendering/0x00545830_GraphicsStructures_Object_ShowBoundsBox.cpp
// FUNCTION: 0x00545830
void GraphicsStructures::Object::ShowBoundsBox(bool show, Graphics::ISceneInstance *scene)
{
    if (scene == 0)
    {
        scene = g_graphics->GetCurrentScene();
    }
    if (show)
    {
        if (boundsBox == 0)
        {
            struct
            {
                Math::Vector4f size, corner;
            } bounds;
            SetPrimitiveColor(::new (&bounds.corner, inPlace) Math::VectorUA4f(1.0f, 1.0f, 0.0f, 1.0f));
            SetPrimitiveMaterialFlags(true, true);
            bounds.size.x = boundsMax.x;
            bounds.size.y = boundsMax.y;
            bounds.size.z = boundsMax.z;

            bounds.corner.x = boundsMin.x;
            bounds.corner.y = boundsMin.y;
            bounds.corner.z = boundsMin.z;
            Object *box = static_cast<Object *>(static_cast<Graphics::IBaseObject *>(
                CreateBoxPrimitive(&bounds.corner, &bounds.size, false, -1, false, false, 10.0f)));
            GraphicsStructures::ObjectNode *node = rootNode;
            boundsBox = box;
            boundsBox->AttachToObjectNode(this, node, static_cast<const ECBase::ECString *>(node->GetName()), 0, 0);
            if (renderableNodes.size() == 0)
            {
                boundsBox->SetFlagBits(0x1000);
            }
            scene->AddObject(static_cast<Graphics::IBaseObject *>(boundsBox), true);
        }
    }
    else if (boundsBox != 0)
    {
        scene->RemoveObject(static_cast<Graphics::IBaseObject *>(boundsBox), false);
        Object *box = boundsBox;
        if (box != 0)
        {
            delete box;
        }
        boundsBox = 0;
    }
}

// From src/Rendering/0x005459E0_GraphicsStructures_Object_SetTextureVariant.cpp
// FUNCTION: 0x005459E0
void GraphicsStructures::Object::SetTextureVariant(ECBase::ECString *variantName)
{
    if (textureVariant.operator!=(variantName))
    {
        textureVariant = *variantName;
        int count;
        if (renderableNodes.RawFirst() == 0)
        {
            count = 0;
        }
        else
        {
            count = ((int)renderableNodes.RawLast() - (int)renderableNodes.RawFirst()) >> 2;
        }
        for (int i = 0; i < count; ++i)
        {
            Graphics::IRenderableNode *node = *NodePtrAt(renderableNodes, i);
            if (node->GetKind() == 1)
            {
                Graphics::IRenderableNode *n2 = *NodePtrAt(renderableNodes, i);
                ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(n2);
                mesh->ApplyTextureVariant();
            }
        }
    }
}

// From
// src/Rendering/0x00545A90_GraphicsStructures_Object_SetLightmapOnMeshNodes.cpp
// FUNCTION: 0x00545A90
void GraphicsStructures::Object::SetLightmapOnMeshNodes(void *textures, const Math::VectorUA4f *offsetScale,
                                                        const wchar_t *meshName)
{
    bool emptyName = wcslen(meshName) == 0;
    unsigned count = renderableNodes.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (NodeAt(renderableNodes, i)->GetKind() != 1)
            continue;
        ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(NodeAt(renderableNodes, i));
        unsigned char has =
            static_cast<Graphics::MaterialObjectInstance *>(mesh->GetMaterialInstance())->HasTextureParameters();
        if (has && emptyName)
        {
            mesh->OverrideTextures(textures);
            static Math::VectorUA4f s_lightmapOffsetAndScale(0.0f, 0.0f, 1.0f, 1.0f);
            mesh->SetLightmapOffsetAndScale(&s_lightmapOffsetAndScale);
        }
        else if (has)
        {
            ECBase::ECString *name = mesh->GetMeshName();
            if (name->operator==(meshName))
            {
                mesh->OverrideTextures(textures);
                mesh->SetLightmapOffsetAndScale(offsetScale);
                break;
            }
        }
    }
}

// From src/Rendering/0x00545C20_GraphicsStructures_Object_vfunction12.cpp
// FUNCTION: 0x00545C20
void GraphicsStructures::Object::vfunction12(int value)
{
    unsigned count = renderableNodes.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode *node = NodeAt(renderableNodes, i);
        if (node->GetKind() == 1)
            node->lightSubsetId = value;
    }
}

// From
// src/Rendering/0x00545C90_GraphicsStructures_Object_GetSingleMeshInterface.cpp
// FUNCTION: 0x00545C90
void *GraphicsStructures::Object::GetSingleMeshInterface()
{
    ObjectNodeMesh *found = 0;
    int count = renderableNodes.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode *node = NodeAt(renderableNodes, i);
        if (node->GetKind() == 1)
        {
            if (found)
                return 0;
            found = static_cast<ObjectNodeMesh *>(node);
        }
    }
    return static_cast<IObjectNodeMesh *>(found);
}

// From src/Rendering/0x00545D20_GraphicsStructures_Object_HasNodeOfKind.cpp
// FUNCTION: 0x00545D20
bool GraphicsStructures::Object::HasNodeOfKind(int kind)
{
    unsigned count = renderableNodes.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        if (NodeAt(renderableNodes, i)->GetKind() == kind)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00545D90
Graphics::IRenderableNode *GraphicsStructures::Object::FindRenderableNodeByName(const ECBase::ECString *name)
{
    int count = (int)renderableNodes.size();
    for (int i = 0; i < count; ++i)
    {
        if (static_cast<ECBase::ECString *>(NodeAt(renderableNodes, i)->GetName())
                ->EqualsNoCase(*const_cast<ECBase::ECString *>(name)) == true)
        {
            return NodeAt(renderableNodes, i);
        }
    }
    return 0;
}

// From src/Rendering/0x00545E30_GraphicsStructures_Object_BakeStatic.cpp
// FUNCTION: 0x00545E30
void GraphicsStructures::Object::BakeStatic()
{
    Math::Matrix4x4f mat;
    Math::Vector4f pos;
    Math::Vector4f sc;
    Math::Vector4f c;
    __declspec(align(16)) Math::Vector4f diff;
    float len;
    if (controllers.size() == 0)
    {
        ClearFlagBits(0x40);
        placeChanged = true;
        transformsPending = true;
        UpdateTransforms(0);
        rootNode->BakeWorldPlacement();
        SetFlagBits(0x40);
        _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&boundsMax.x), _mm_load_ps(&boundsMin.x)));
        len = sqrtf((diff.y * diff.y + diff.x * diff.x) + diff.z * diff.z);
        pos.x = place.x;
        pos.y = place.y;
        pos.z = place.z;
        sc.x = scale;
        sc.y = scale;
        sc.z = scale;
        Math::Matrix4x4f::FromQuaternionTranslationScale(&mat, &orientation.x, &pos.x, &sc.x);
        c.x = (diff.x / 2.0) + boundsMin.x;
        c.y = (diff.y / 2.0) + boundsMin.y;
        c.z = (diff.z / 2.0) + boundsMin.z;
        c.w = 1.0f;
        float *r = Math::Matrix4x4f::MultiplyVector4(&diff.x, mat.Floats(), &c.x);
        if (&boundingSphereCenter != (Math::Vector4f *)r)
        {
            boundingSphereCenter = *(Math::Vector4f *)r;
        }
        boundingSphereRadius = (float)(len * 0.5);
        SetFlagBits(0x20000);
    }
}

// From
// src/Rendering/0x00545FD0_GraphicsStructures_Object_CreateTriggerSubObject.cpp
// FUNCTION: 0x00545FD0
void GraphicsStructures::Object::CreateTriggerSubObject(const void *points, const void *triangleCorners,
                                                        unsigned int pointCount, unsigned int cornerCount)
{
    triggerSubObject = new TriggerSubObject(points, triangleCorners, pointCount, cornerCount);
}

static inline bool ClipTriggerSegmentToAABB(const Math::Vector4f *start, const Math::Vector4f *end,
                                            const Math::Vector4f *boxMin, const Math::Vector4f *boxMax);

// From
// src/Rendering/0x00546070_GraphicsStructures_Object_IntersectTriggerSegment.cpp
// FUNCTION: 0x00546070
bool GraphicsStructures::Object::IntersectTriggerSegment(void *start, void *end, int *index, void *hit, void *tolerance)
{

    struct V
    {
        void *volatile savedHit;
        void *volatile savedTolerance;
        float x, y, z, w;
        int extra[3];
        int *volatile savedIndex;
    };
    V tol;
    tol.savedIndex = index;
    tol.savedHit = hit;
    tol.savedTolerance = tolerance;
    Math::AABB box;

    tol.x = s_triggerSegmentTolerance;
    tol.y = s_triggerSegmentTolerance;
    tol.z = s_triggerSegmentTolerance;
    TriggerSubObject *t = triggerSubObject;
    *(__m128 *)&box.min = _mm_sub_ps(*(__m128 *)&t->collision.min, *(__m128 *)&tol.x);
    tol.x = s_triggerSegmentTolerance;
    tol.y = s_triggerSegmentTolerance;
    tol.z = s_triggerSegmentTolerance;
    *(__m128 *)&box.max = _mm_add_ps(*(__m128 *)&t->collision.max, *(__m128 *)&tol.x);
    if (!ClipTriggerSegmentToAABB(static_cast<const Math::Vector4f *>(start), static_cast<const Math::Vector4f *>(end),
                                  &box.min, &box.max))
        return false;
    unsigned char result = FindTriggerVertexNearSegment(start, end, tol.savedIndex, tol.savedHit);
    if (result == 1)
        return result;
    return IntersectTriggerPolygonSegment(start, end, tol.savedHit, 1.0f, tol.savedTolerance) != 0;
}

// From
// src/Rendering/0x00546210_GraphicsStructures_Object_SumNodeBatchPrimitiveCounts.cpp
// FUNCTION: 0x00546210
int GraphicsStructures::Object::SumNodeBatchPrimitiveCounts()
{
    int total = 0;
    for (unsigned int i = 0; i < renderableNodes.InlineSize(); ++i)
    {
        total += NodeAt(renderableNodes, i)->GetPrimitiveCount();
    }
    return total;
}

// From
// src/Rendering/0x00546280_GraphicsStructures_Object_SumNodeBatchVertexCounts.cpp
// FUNCTION: 0x00546280
int GraphicsStructures::Object::SumNodeBatchVertexCounts()
{
    int total = 0;
    for (unsigned int i = 0; i < renderableNodes.InlineSize(); ++i)
    {
        total += NodeAt(renderableNodes, i)->GetVertexCount();
    }
    return total;
}

// From
// src/Rendering/0x005462F0_GraphicsStructures_Object_SetUserParametersOnNodes.cpp
// FUNCTION: 0x005462F0
void GraphicsStructures::Object::SetUserParametersOnNodes(void *parameters)
{
    unsigned int count = renderableNodes.InlineSize();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            Graphics::IRenderableNode *node = NodeAt(renderableNodes, i);
            node->SetUserParameters(parameters);
            ++i;
        } while (i < count);
    }
}

// From
// src/Rendering/0x00546350_GraphicsStructures_Object_ApplyRemoteMaterial.cpp
// FUNCTION: 0x00546350
void GraphicsStructures::Object::ApplyRemoteMaterial(void *param)
{
    unsigned int i;
    if (param != 0)
    {
        unsigned int count = renderableNodes.InlineSize();
        _ReadWriteBarrier();
        i = 0;
        if (count > i)
        {
            do
            {
                Graphics::MaterialObjectInstance *mi =
                    static_cast<Graphics::MaterialObjectInstance *>(NodeAt(renderableNodes, i)->GetMaterialInstance());
                if (mi != 0)
                {
                    bool has = mi->GetMaterialObjectHandle()->Get()->HasTextureParameter(
                        const_cast<ECBase::ECString *>(NameArgument(L"mml_tRMPDecal")));
                    if (has)
                    {
                        mi->SetTextureParameter(L"mml_tRMPDecal",
                                                static_cast<const RemoteMaterial *>(param)->decalName);
                        hasAppliedRemoteMaterial = true;
                        appliedRemoteMaterial = param;
                    }
                }
                ++i;
            } while (i < count);
        }
    }
}

// From
// src/Rendering/0x00546490_GraphicsStructures_Object_RemoveRemoteMaterial.cpp
// FUNCTION: 0x00546490
void GraphicsStructures::Object::RemoveRemoteMaterial(void *material)
{
    Object *other;
    if (material != 0 && (other = static_cast<Object *>(static_cast<Graphics::IBaseObject *>(material))) != 0 &&
        appliedRemoteMaterial != 0 && other->remoteMaterial == appliedRemoteMaterial)
    {
        unsigned count = renderableNodes.InlineSize();
        for (unsigned i = 0; i < count; ++i)
        {
            Graphics::MaterialObjectInstance *inst =
                static_cast<Graphics::MaterialObjectInstance *>(NodeAt(renderableNodes, i)->GetMaterialInstance());
            if (inst != 0)
            {
                bool has = inst->GetMaterialObjectHandle()->Get()->HasTextureParameter(
                    const_cast<ECBase::ECString *>(NameArgument(L"mml_tRMPDecal")));
                if (has)
                {
                    inst->RemoveTextureParameter(const_cast<ECBase::ECString *>(NameArgument(L"mml_tRMPDecal")));
                }
            }
        }
        appliedRemoteMaterial = 0;
        hasAppliedRemoteMaterial = false;
    }
}

// From
// src/Rendering/0x005465F0_GraphicsStructures_Object_SetVfxMeshColorOnNodes.cpp
// FUNCTION: 0x005465F0
void GraphicsStructures::Object::SetVfxMeshColorOnNodes(void *color)
{
    unsigned int count = renderableNodes.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        NodeAt(renderableNodes, i)->slot0A(color);
    }
}

// FUNCTION: 0x00546650
void GraphicsStructures::Object::SetEnvModelCutAwayOverride(bool override)
{
    unsigned int count = renderableNodes.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (NodeAt(renderableNodes, i)->GetKind() == 1)
        {
            static_cast<ObjectNodeMesh *>(NodeAt(renderableNodes, i))->byte1C9 = override;
        }
    }
    if (override)
    {
        flags |= 8;
    }
    else
    {
        flags &= ~8u;
    }
}

// From src/Rendering/0x00546700_GraphicsStructures_Object_SetVariationTint.cpp
// FUNCTION: 0x00546700
void GraphicsStructures::Object::SetVariationTint(const void *tint)
{
    Math::VectorUA4f &tintValue = variationTint;
    tintValue.Math::VectorUA4f::VectorUA4f(tint);
    unsigned int count = renderableNodes.InlineSize();
    ECBase::ECString name(L"mml_vUserColorMultiplier");
    for (unsigned int i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode *node = NodeAt(renderableNodes, i);
        if (node != 0)
        {
            ObjectNodeMesh *mesh;
            switch (node->GetKind())
            {
            case 1:
            case 6:
            case 7:
                mesh = static_cast<ObjectNodeMesh *>(node);
                break;
            case 0x13:
            case 0x14:
            case 0x15:
                mesh = &static_cast<ObjectNodeMesh &>(*node);
                break;
            default:
                continue;
            }
            if (mesh != 0)
            {
                ObjectNodeBlueprint *bp = mesh->blueprint;
                if (bp->GetUseVariationTint())
                {
                    Graphics::MaterialObjectInstance *material = mesh->materialInstance;
                    if (material != 0)
                    {
                        material->SetParameter(&name, &tintValue, 1);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00546850 ECBase::ECDynArray<GraphicsStructures::ExportValue>::GetSize

// FUNCTION: 0x00546870 ECBase::ECDynArray<Animation::ClipContribution>::InlineSize

// From src/Rendering/0x00546920_GraphicsStructures_Object_SetTintColor.cpp
// FUNCTION: 0x00546920
void GraphicsStructures::Object::SetTintColor(void *src)
{
    __declspec(align(16)) Vector3 local30;
    Math::Vector4f local20;
    local30.CopyXYZ(src);
    // 0x004D4E90 is named on VectorUA4f by the address library (one folded body);
    // the frame is 16-aligned and builds no VectorUA4f, so the local is a
    // Vector4f
    void *tint = reinterpret_cast<Math::VectorUA4f *>(&local20)->SetFromVector3W(&local30.x, tintColor.w);
    ApplyTintColor(tint);
}

// From src/Rendering/0x00546970_GraphicsStructures_Object_SetTintAlpha.cpp
// FUNCTION: 0x00546970
void GraphicsStructures::Object::SetTintAlpha(const float *alpha)
{
    ApplyTintColor(&Math::VectorUA4f(tintColor.x, tintColor.y, tintColor.z, *alpha));
}

// From
// src/Rendering/0x005469C0_GraphicsStructures_Object_FindMaterialInstanceByNodeName.cpp
// FUNCTION: 0x005469C0
Graphics::MaterialObjectInstance *GraphicsStructures::Object::FindMaterialInstanceByNodeName(
    ObjectNode *node, const ECBase::ECString &nodeName)
{
    if (node != 0)
    {
        if (*static_cast<ECBase::ECString *>(node->GetName()) == nodeName)
        {
            return node->materialInstance;
        }
        if (node->children.size() != 0)
        {
            for (unsigned i = 0;; ++i)
            {
                if (!(i < node->children.size()))
                {
                    break;
                }
                Graphics::MaterialObjectInstance *r =
                    this->FindMaterialInstanceByNodeName(AtOrDefault(node->children, i), nodeName);
                if (r != 0)
                {
                    return r;
                }
            }
        }
    }
    return 0;
}

// From
// src/Rendering/0x00546A70_GraphicsStructures_Object_CountPlayingAnimationEntries.cpp
// FUNCTION: 0x00546A70
int GraphicsStructures::Object::CountPlayingAnimationEntries()
{
    int count = 0;
    for (unsigned i = 0; i < animationTrees.InlineSize(); ++i)
    {
        Animation::ModelAnimationTree *tree = AtOrDefault(animationTrees, i);
        int n = TreeEntries(tree).InlineSize();
        for (unsigned j = 0; (int)j < n; ++j)
        {
            Animation::ModelAnimationTree::Entry *e = &AtOrDefault(TreeEntries(tree), j);
            if (e && e->tween.currentWeight > 0.0f && e->alive && e->GetClipLength() > -1.0f)
                ++count;
        }
    }
    return count;
}

// From src/Rendering/0x00546B90_GraphicsStructures_Object_UpdatePhase.cpp
// FUNCTION: 0x00546B90
void GraphicsStructures::Object::UpdatePhase(double t, unsigned int phase)
{
    if (phase == 0)
    {
        completedPhases = 0;
        return;
    }
    if (completedPhases & phase)
    {
        return;
    }
    switch (phase)
    {
    case 0x100:
        UpdateTreeWeights();
        break;
    case 1:
        UpdateControllers(t);
        break;
    case 0x10:
        if (exportValues.GetSize() > 0)
        {
            UpdateAnimationControllers(t);
        }
        break;
    case 0x1000:
        UpdateBoundsBoxAndExports(t);
        break;
    case 0x10000:
        if (exportValues.GetSize() > 0)
        {
            BuildClipLists(t);
        }
        break;
    }
    completedPhases = completedPhases | phase;
}

// From src/Rendering/0x00546C50_GraphicsStructures_Object_HasAnimationNode.cpp
// FUNCTION: 0x00546C50
// The first argument is the node's name, the second the tree's (an empty tree
// name searches every tree).
bool GraphicsStructures::Object::HasAnimationNode(const ECBase::ECString &nodeName, const ECBase::ECString &treeName)
{
    bool found = false;
    if (treeName.size() != 0)
    {
        Animation::ModelAnimationTree *tree = FindAnimationTree(treeName);
        if (tree != 0)
        {
            found = tree->HasNode(nodeName.c_str());
        }
    }
    else
    {
        unsigned i = 0;
        while (i < animationTrees.InlineSize() && !found)
        {
            Animation::ModelAnimationTree *tree = animationTrees[i];
            found = tree->HasNode(nodeName.c_str());
            ++i;
        }
    }
    return found;
}

// From src/Rendering/0x00546D10_GraphicsStructures_Object_RegisterBoneNode.cpp
// FUNCTION: 0x00546D10
void GraphicsStructures::Object::RegisterBoneNode(int index, ObjectNode *node)
{
    ECBase::ECString *name = reinterpret_cast<ECBase::ECString *>(node->GetName());
    if (headBaseNodeIndex == -1)
    {
        bool eq = name->operator==(*(const ECBase::ECString *)GetHeadBaseNodeName());
        if (eq)
        {
            headBaseNodeIndex = index;
            goto done;
        }
    }
    if (trackedNode == 0 && g_graphics != 0)
    {
        if (g_graphics->IsGameRenderingEnabled())
        {
            if (name->EqualsNoCase(s_rootBoneName))
            {
                trackedNode = node;
            }
        }
    }
done:
    if (index != -1 && (unsigned)index < boneNodes.size())
        boneNodes[index] = node;
}

// From src/Rendering/0x00546DE0_GraphicsStructures_Object_PlayNodeOnTree.cpp
// FUNCTION: 0x00546DE0
bool GraphicsStructures::Object::PlayNodeOnTree(Animation::ModelAnimationTree *tree, const ECBase::ECString *nodeName,
                                                float speed, float startTime)
{
    return tree->PlayNode((void *)nodeName->c_str(), speed, startTime);
}

// From src/Rendering/0x00546E20_GraphicsStructures_Object_ReleaseTrackRow.cpp
// FUNCTION: 0x00546E20
void GraphicsStructures::Object::ReleaseTrackRow(unsigned slot)
{
    unsigned row = slot / exportValues.size();
    if (row < trackRowsInUse.size())
        trackRowsInUse[row] = 0;
}

// From src/Rendering/0x00546EB0_GraphicsStructures_Object_StopAnimationNode.cpp
// FUNCTION: 0x00546EB0
bool GraphicsStructures::Object::StopAnimationNode(const void *treeName, const ECBase::ECString &nodeName)
{
    Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
    if (tree != 0)
    {
        tree->StopNode((void *)nodeName.c_str());
    }
    return false;
}

// From
// src/Rendering/0x00546F00_GraphicsStructures_Object_SetAnimationNodeSpeed.cpp
// FUNCTION: 0x00546F00
bool GraphicsStructures::Object::SetAnimationNodeSpeed(const void *treeName, const void *nodeName, float speed)
{
    Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
    if (tree != 0)
    {
        const wchar_t *name = static_cast<const ECBase::ECString *>(nodeName)->c_str();
        return tree->SetSpeed((void *)(name), speed);
    }
    return false;
}

// From src/Rendering/0x00546F40_GraphicsStructures_Object_SeekAnimationNode.cpp
// FUNCTION: 0x00546F40
bool GraphicsStructures::Object::SeekAnimationNode(const void *treeName, const void *nodeName, float time, int flag)
{
    Animation::ModelAnimationTree *tree = FindAnimationTree(*static_cast<const ECBase::ECString *>(treeName));
    if (tree != 0)
    {
        const wchar_t *name = static_cast<const ECBase::ECString *>(nodeName)->c_str();
        typedef bool(__thiscall * SeekFn)(Animation::ModelAnimationTree *, const void *, float, int);
        return (*reinterpret_cast<SeekFn **>(tree))[0x3C / 4](tree, name, time, flag);
    }
    return false;
}

// From
// src/Rendering/0x00546F90_GraphicsStructures_Object_GetAnimationNodeTime.cpp
// FUNCTION: 0x00546F90
float GraphicsStructures::Object::GetAnimationNodeTime(const void *treeName, const void *nodeName)
{
    float result = 0.0f;
    Animation::ModelAnimationTree *tree = FindAnimationTree(*static_cast<const ECBase::ECString *>(treeName));
    if (tree != 0)
    {
        result = tree->GetTime(const_cast<wchar_t *>(static_cast<const ECBase::ECString *>(nodeName)->c_str()));
    }
    return result;
}

// From
// src/Rendering/0x00546FD0_GraphicsStructures_Object_StopAnimationNodes.cpp
// FUNCTION: 0x00546FD0
bool GraphicsStructures::Object::StopAnimationNodes(const void *treeName,
                                                    const ECBase::ECDynArray<ECBase::ECString> *nodeNames)
{
    Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
    if (tree != 0)
    {
        bool result = true;
        unsigned count = nodeNames->size();
        for (unsigned i = 0; i < count; ++i)
        {
            const ECBase::ECString &s = (*nodeNames)[i];
            bool ok = tree->StopNode((void *)(s.c_str()));
            result = result & ok;
        }
        return result;
    }
    return false;
}

// From
// src/Rendering/0x00547090_GraphicsStructures_Object_SetAnimationNodeWeight.cpp
// FUNCTION: 0x00547090
bool GraphicsStructures::Object::SetAnimationNodeWeight(const void *treeName, const ECBase::ECString &nodeName,
                                                        float weight, float second)
{
    Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
    if (tree != 0)
    {
        return tree->SetWeight((void *)nodeName.c_str(), weight, second);
    }
    return false;
}

// From
// src/Rendering/0x005470E0_GraphicsStructures_Object_SetAnimationNodeWeightEased.cpp
// FUNCTION: 0x005470E0
bool GraphicsStructures::Object::SetAnimationNodeWeightEased(const void *treeName, const void *nodeName, float weight,
                                                             float second)
{
    Animation::ModelAnimationTree *tree =
        (Animation::ModelAnimationTree *)FindAnimationTree(*(const ECBase::ECString *)treeName);
    if (tree != 0)
    {
        return tree->SetWeightEased(const_cast<wchar_t *>(static_cast<const ECBase::ECString *>(nodeName)->c_str()),
                                    weight, second);
    }
    return false;
}

// From
// src/Rendering/0x00547130_GraphicsStructures_Object_SetAnimationNodeWeightCurve.cpp
// FUNCTION: 0x00547130
bool GraphicsStructures::Object::SetAnimationNodeWeightCurve(const void *treeName, const void *nodeName, unsigned int a,
                                                             unsigned int b)
{
    Animation::ModelAnimationTree *tree = FindAnimationTree(*static_cast<const ECBase::ECString *>(treeName));
    if (tree != 0)
    {
        typedef bool(__thiscall * SetCurveFn)(Animation::ModelAnimationTree *, const void *, unsigned int,
                                              unsigned int);
        return (*reinterpret_cast<SetCurveFn **>(tree))[0x18 / 4](
            tree, static_cast<const ECBase::ECString *>(nodeName)->c_str(), a, b);
    }
    return false;
}

// From
// src/Rendering/0x00547170_GraphicsStructures_Object_SetAnimationNodeNotifyTime.cpp
// FUNCTION: 0x00547170
bool GraphicsStructures::Object::SetAnimationNodeNotifyTime(const void *treeName, const void *nodeName, float time)
{
    bool result = false;
    Animation::ModelAnimationTree *tree =
        (Animation::ModelAnimationTree *)FindAnimationTree(*(const ECBase::ECString *)treeName);
    if (tree != 0)
    {
        result =
            tree->SetNotifyTime(const_cast<wchar_t *>(static_cast<const ECBase::ECString *>(nodeName)->c_str()), time);
    }
    return result;
}

// From
// src/Rendering/0x005471C0_GraphicsStructures_Object_GetAnimationNodeWeight.cpp
// FUNCTION: 0x005471C0
float GraphicsStructures::Object::GetAnimationNodeWeight(const void *treeName, const ECBase::ECString &nodeName)
{
    Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
    if (tree)
    {
        return tree->GetWeightByName(nodeName.c_str());
    }
    return 0.0f;
}

// From src/Rendering/0x00547210_GraphicsStructures_Object_GetClipLength.cpp
// FUNCTION: 0x00547210
float GraphicsStructures::Object::GetClipLength(ECBase::ECString *name, const void *param)
{
    ECBase::ECString *treeName = (ECBase::ECString *)param;
    float result = -1.0f;
    if (treeName->size() != 0)
    {
        Animation::ModelAnimationTree *tree = FindAnimationTree(*treeName);
        if (tree != 0)
        {
            result = tree->GetClipLength((void *)name->c_str());
        }
        return result;
    }
    unsigned int i = 0;
    while (i < animationTrees.InlineSize())
    {
        if (result != -1.0f)
            return result;
        Animation::ModelAnimationTree *t = animationTrees[i];
        result = t->GetClipLength((void *)name->c_str());
        ++i;
    }
    return result;
}

// From
// src/Rendering/0x005472E0_GraphicsStructures_Object_IsAnimationNodeAdditive.cpp
// FUNCTION: 0x005472E0
bool GraphicsStructures::Object::IsAnimationNodeAdditive(const void *clipName, const void *treeName)
{
    union {
        bool value;
        unsigned char raw;
    } looping;
    looping.value = false;
    bool found = false;
    if (((const ECBase::ECString *)treeName)->size() != 0)
    {
        Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
        if (tree != 0)
        {
            tree->IsAdditive(const_cast<wchar_t *>(static_cast<const ECBase::ECString *>(clipName)->c_str()),
                             &looping.raw);
        }
    }
    else
    {
        unsigned int i = 0;
        while (i < animationTrees.InlineSize() && !found)
        {
            Animation::ModelAnimationTree *tree = *AnimationTreeAt(animationTrees, i);
            unsigned char *out = &looping.raw;
            found = tree->IsAdditive(const_cast<wchar_t *>(((const ECBase::ECString *)clipName)->c_str()), out);
            ++i;
        }
    }
    return looping.value;
}

// From
// src/Rendering/0x005473C0_GraphicsStructures_Object_IsAnimationNodeOverride.cpp
// FUNCTION: 0x005473C0
bool GraphicsStructures::Object::IsAnimationNodeOverride(const void *clipName, const void *treeName)
{
    union {
        bool value;
        unsigned char raw;
    } looping;
    looping.value = false;
    bool found = false;
    if (((const ECBase::ECString *)treeName)->size() != 0)
    {
        Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
        if (tree != 0)
        {
            tree->IsOverride(const_cast<wchar_t *>(static_cast<const ECBase::ECString *>(clipName)->c_str()),
                             &looping.raw);
        }
    }
    else
    {
        unsigned int i = 0;
        while (i < animationTrees.InlineSize() && !found)
        {
            Animation::ModelAnimationTree *tree = *AnimationTreeAt(animationTrees, i);
            unsigned char *out = &looping.raw;
            found = tree->IsOverride(const_cast<wchar_t *>(((const ECBase::ECString *)clipName)->c_str()), out);
            ++i;
        }
    }
    return looping.value;
}

// From
// src/Rendering/0x005474A0_GraphicsStructures_Object_IsAnimationNodeLooping.cpp
// FUNCTION: 0x005474A0
unsigned char GraphicsStructures::Object::IsAnimationNodeLooping(const void *clipName, const void *treeName)
{
    bool looping = false;
    bool found = false;
    if (((const ECBase::ECString *)treeName)->size() != 0)
    {
        Animation::ModelAnimationTree *tree = FindAnimationTree(*(const ECBase::ECString *)treeName);
        if (tree != 0)
        {
            tree->IsLooping(const_cast<wchar_t *>(static_cast<const ECBase::ECString *>(clipName)->c_str()), &looping);
        }
    }
    else
    {
        unsigned int i = 0;
        while (i < animationTrees.InlineSize() && !found)
        {
            Animation::ModelAnimationTree *tree = *AnimationTreeAt(animationTrees, i);
            bool *out = &looping;
            found = tree->IsLooping(const_cast<wchar_t *>(((const ECBase::ECString *)clipName)->c_str()), out);
            ++i;
        }
    }
    return looping;
}

// From src/Rendering/0x00547580_GraphicsStructures_Object_UpdateControllers.cpp
// FUNCTION: 0x00547580
void GraphicsStructures::Object::UpdateControllers(double dt)
{
    for (unsigned int i = 0; i < animationTrees.InlineSize(); ++i)
    {
        animationTrees[i]->Advance(dt, applyAnimationTrees);
    }
    for (unsigned int i = 0; i < controllers.InlineSize(); ++i)
    {
        controllers[i]->Update(dt);
    }
}

// From src/Rendering/0x00547640_GraphicsStructures_Object_UpdateTreeWeights.cpp
// FUNCTION: 0x00547640
void GraphicsStructures::Object::UpdateTreeWeights()
{
    unsigned int i = 0;
    while (i < animationTrees.InlineSize())
    {
        animationTrees[i]->UpdateWeights();
        ++i;
    }
}

// From
// src/Rendering/0x005476A0_GraphicsStructures_Object_UpdateBoundsBoxAndExports.cpp
// FUNCTION: 0x005476A0
void GraphicsStructures::Object::UpdateBoundsBoxAndExports(double unused)
{
    Object *volatile &box = boundsBox;
    if (boundsBox != 0)
    {
        __m128 maximum = boundsMax.v;
        __m128 minimum = boundsMin.v;
        box->rootNode->localScale.v = _mm_sub_ps(maximum, minimum);
        ObjectNode *node = box->rootNode;
        node->restTranslation.v = boundsMin.v;
    }
    if (placeChanged == true)
    {
        for (unsigned i = 0; i < exportCopies.size(); ++i)
        {
            ExportCopy &e = exportCopies[i];
            memcpy(e.destination, e.source, e.size);
        }
    }
}

// attachedObjects' first element as DetachFromPhysicsScene and
// ReleaseNodePhysicsActor read it: the second default slot when empty
static __forceinline GraphicsStructures::Object *&FirstAttachedObject(
    ECBase::ECDynArray<GraphicsStructures::Object *> &objects)
{
    if (objects.InlineSize() != 0)
        return objects.CheckedAt(0);
    return ECBase::ECDynArray<GraphicsStructures::Object *>::s_default2;
}

// FUNCTION: 0x00547780
bool GraphicsStructures::Object::DetachFromPhysicsScene(void *physicsScene)
{
    unsigned i = 0;
    if (physicsObject != 0)
    {
        delete physicsObject;
    }
    physicsObject = 0;
    while (attachedObjects.InlineSize() != 0)
    {
        Object *e = FirstAttachedObject(attachedObjects);
        UnbindEmittersFromPhysics(static_cast<Graphics::IBaseObject *>(e));
    }
    for (; i < emitters.InlineSize(); ++i)
    {
        ObjectNodeEmitter *em = emitters[i];
        if (em->emitterBlueprint->flags130 & 1)
        {
            em->UnregisterPhysics(physicsScene);
        }
    }
    return true;
}

static inline bool HasAttachedObjects(const ECBase::ECDynArray<GraphicsStructures::Object *> &objects);

// FUNCTION: 0x00547880
void GraphicsStructures::Object::ReleaseNodePhysicsActor(void *actor)
{
    physicsObject->ReleaseActor(actor);
    while (HasAttachedObjects(attachedObjects))
    {
        Object *e = FirstAttachedObject(attachedObjects);
        UnbindEmittersFromPhysics(static_cast<Graphics::IBaseObject *>(e));
    }
}

static inline bool HasAnyAnimationTrees(const ECBase::ECDynArray<Animation::ModelAnimationTree *> &trees);

// From src/Rendering/0x00547910_GraphicsStructures_Object_HasAnimationTrees.cpp
// FUNCTION: 0x00547910
bool GraphicsStructures::Object::HasAnimationTrees()
{
    return HasAnyAnimationTrees(animationTrees);
}

// From src/Rendering/0x00547940_GraphicsStructures_Object_SetPlaceTeleport.cpp
// FUNCTION: 0x00547940
void GraphicsStructures::Object::SetPlaceTeleport(const Math::Vector4f *place)
{
    Math::Vector4f *pVVar1 = &this->place;
    if (pVVar1 != place)
    {
        *pVVar1 = *place;
    }
    placeChanged = true;
    transformsPending = true;
    if (physicsObject != 0)
    {
        Math::Vector4f &last = lastPlace;
        float fVar3 = last.w != 0.0f ? 1.0f / last.w : 1.0f;
        Math::Vector4f B;
        B.x = last.x * fVar3;
        B.y = last.y * fVar3;
        B.z = last.z * fVar3;
        float inv = place->w != 0.0f ? 1.0f / place->w : 1.0f;
        Math::Vector4f A;
        A.x = place->x * inv;
        A.y = place->y * inv;
        A.z = place->z * inv;
        *(__m128 *)&B = _mm_sub_ps(*(__m128 *)&A, *(__m128 *)&B);
        Physics::PhysicsObject *phys = physicsObject;
        phys->SetPosition(&B.x);
    }
    if (emitters.InlineSize() != 0)
    {
        transformsPending = true;
        EnsureTransformsUpdated();
        unsigned int uVar4 = 0;
        while (uVar4 < emitters.InlineSize())
        {
            emitters[uVar4]->UpdateMotionFrames(true);
            uVar4 = uVar4 + 1;
        }
    }
    if (&lastPlace != pVVar1)
    {
        int *dst = (int *)&lastPlace;
        int *src = (int *)pVVar1;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
}

// From
// src/Rendering/0x00547AE0_GraphicsStructures_Object_GetTexturedMeshNames.cpp
// FUNCTION: 0x00547AE0
bool GraphicsStructures::Object::GetTexturedMeshNames(wchar_t *out, unsigned int capacity)
{
    unsigned int used = 0;
    unsigned int count = renderableNodes.InlineSize();
    unsigned int i = 0;
    for (; i < count;)
    {
        {
            if (NodeAt(renderableNodes, i)->GetKind() == 1)
            {
                ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(NodeAt(renderableNodes, i));
                bool hasTex = static_cast<Graphics::MaterialObjectInstance *>(mesh->GetMaterialInstance())
                                  ->HasTextureParameters();
                if (hasTex)
                {
                    ECBase::ECString *name = mesh->GetMeshName();
                    unsigned int n = name->size();
                    if (used + n + 1 >= capacity)
                        return false;
                    wcsncpy(out + used, name->c_str(), n);
                    used += n;
                    out[used] = 0;
                    ++used;
                }
            }
            ++i;
        }
    }
    if (used >= capacity - 1)
        return false;
    out[used] = 0;
    return true;
}

// From
// src/Rendering/0x00547C10_GraphicsStructures_Object_FindExportValueByTarget.cpp
// FUNCTION: 0x00547C10
GraphicsStructures::ExportValue *GraphicsStructures::Object::FindExportValueByTarget(const void *target)
{
    unsigned int index = 0;
    ExportValue *found = 0;
    const unsigned int count = exportValues.InlineSize();

    while (found == 0 && index < count)
    {
        if (IsTarget(exportValues[index], target))
            found = &exportValues[index];
        ++index;
    }
    return found;
}

// From src/Rendering/0x00547D20_GraphicsStructures_Object_FindCrustHookNode.cpp
// FUNCTION: 0x00547D20
void *GraphicsStructures::Object::FindCrustHookNode(int hookId)
{
    if (crustMap != 0)
    {
        void **slot = crustMap->FindSlot(hookId);
        CrustHookMap::NodeList *arr = (CrustHookMap::NodeList *)*slot;
        if (arr != 0 && arr->RawFirst() != 0 && (unsigned)(arr->RawLast() - arr->RawFirst()) > 0)
        {
            void **elem = (void **)arr->At(0);
            return *elem;
        }
    }
    return 0;
}

// From
// src/Rendering/0x00547D60_GraphicsStructures_Object_FindCrustHookNodeByName.cpp
// FUNCTION: 0x00547D60
GraphicsStructures::ObjectNodeCrust *GraphicsStructures::Object::FindCrustHookNodeByName(int hookId,
                                                                                         const ECBase::ECString &name)
{
    if (crustMap)
    {
        CrustNodes *nodes = static_cast<CrustNodes *>(*crustMap->FindSlot(hookId));
        if (nodes)
        {
            for (unsigned i = 0; i < nodes->size(); ++i)
            {
                if (*static_cast<ECBase::ECString *>((*nodes)[i]->GetName()) == name)
                {
                    return (*nodes)[i];
                }
            }
        }
    }
    return 0;
}

// From
// src/Rendering/0x00547E10_GraphicsStructures_Object_GetSnapToPointPosition.cpp
// FUNCTION: 0x00547E10
void GraphicsStructures::Object::GetSnapToPointPosition(float *out, unsigned int index)
{
    if (index < snapToPointNodes.size())
    {
        GraphicsStructures::ObjectNode *node = snapToPointNodes[index];
        Math::Vector4f local(0.0f, 0.0f, 0.0f, 1.0f);
        node->GetWorldTranslation(&local.x);
        local = *local.NormalizeW();
        *(Vector3 *)out = *(const Vector3 *)&local; // a 12-byte copy (dword moves), not three float stores
        return;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
}

// From
// src/Rendering/0x00547EF0_GraphicsStructures_Object_GetSnapToPointRotation.cpp
// FUNCTION: 0x00547EF0
void GraphicsStructures::Object::GetSnapToPointRotation(float *out, unsigned int index)
{
    if (index < snapToPointNodes.size())
    {
        ObjectNode *node = snapToPointNodes[index];
        Quaternion local;
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = 0.0f;
        local.w = 1.0f;
        node->UpdateAndGetWorldRotation(&local.x);
        out[0] = local.x;
        out[1] = local.y;
        out[2] = local.z;
        out[3] = local.w;
        return;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
}

// From src/Rendering/0x00547FA0_GraphicsStructures_Object_GetUsePointNode.cpp
// FUNCTION: 0x00547FA0
GraphicsStructures::ObjectNode *GraphicsStructures::Object::GetUsePointNode(unsigned int index)
{
    if (index < usePointNodes.size())
    {
        return usePointNodes[index];
    }
    return 0;
}

// From
// src/Rendering/0x00548000_GraphicsStructures_Object_GetMemoryFootprint.cpp
// FUNCTION: 0x00548000
void GraphicsStructures::Object::GetMemoryFootprint(int *system, int *other)
{
    unsigned i;
    unsigned int *po = (unsigned *)other;
    unsigned int *ps = (unsigned *)system;
    unsigned count;
    unsigned sys, oth;
    *ps = 0;
    *po = 0;
    *ps += 0x310;
    *ps += modelName.size() * 2;
    *ps += textureVariant.size() * 2;
    if (rootNode != 0)
    {
        rootNode->GetMemoryFootprint((int *)&sys, (int *)&oth);
        *ps += sys;
        *po += oth;
    }
    {
        count = animationTrees.InlineSize();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i)
        {
            animationTrees[i]->GetMemoryFootprint((int *)&sys, (int *)&oth);
            *ps += sys;
            *po += oth;
        }
    }
    if (physicsObject != 0)
    {
        physicsObject->GetMemoryFootprint((int *)&sys, (int *)&oth);
        *ps += sys;
        *po += oth;
    }
    {
        count = exportValues.InlineSize();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i)
        {
            ExportValue *e;
            if (i < exportValues.InlineSize())
            {
                e = exportValues.RawFirst() + i;
            }
            else
            {
                e = &ECBase::ECDynArray<GraphicsStructures::ExportValue>::s_default;
            }
            GetExportFootprint(*e, &sys, &oth);
            *ps += sys;
            *po += oth;
        }
    }
    {
        count = dependencies.InlineSize();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i)
        {
            dependencies[i]->GetMemoryFootprint((int *)&sys, (int *)&oth);
            *ps += sys;
            *po += oth;
        }
    }
    if (triggerSubObject != 0)
    {
        triggerSubObject->GetMemoryFootprint((int *)&sys, (int *)&oth);
        *ps += sys;
        *po += oth;
    }
    if (remoteMaterial != 0)
    {
        *ps += 0x40;
    }
}

// From
// src/Rendering/0x005482C0_GraphicsStructures_Object_ClearEmittersOnNextUpdate.cpp
// FUNCTION: 0x005482C0
void GraphicsStructures::Object::ClearEmittersOnNextUpdate()
{
    unsigned int count = emitters.size();
    unsigned int i = 0;
    if (i < count)
    {
        do
        {
            emitters[i]->b4dc = true;
            ++i;
        } while (i < count);
    }
}

// From
// src/Rendering/0x00548320_GraphicsStructures_Object_PresimulateEmitters.cpp
// FUNCTION: 0x00548320
void GraphicsStructures::Object::PresimulateEmitters()
{
    if (blueprint.target != 0)
    {
        ObjectBlueprint *bp = blueprint.Get();
        float zero = 0.0f;
        if (bp->presimulateTime > zero)
        {
            unsigned int count = emitters.size();
            unsigned int i = 0;
            if (i < count)
            {
                do
                {
                    emitters[i]->Update(true, (-1.0f));
                    ++i;
                } while (i < count);
            }
        }
    }
}

// From
// src/Rendering/0x005483B0_GraphicsStructures_Object_ReloadEmitterParameters.cpp
// FUNCTION: 0x005483B0
void GraphicsStructures::Object::ReloadEmitterParameters()
{
    unsigned count = emitters.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        emitters[i]->LoadLiveParametersFromBlueprint();
    }
}

// FUNCTION: 0x005484B0 std::list<GraphicsStructures::ObjectNode *>::clear

// FUNCTION: 0x005484F0 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::Begin

// FUNCTION: 0x00548540 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::End

// From src/Rendering/0x005485E0_GraphicsStructures_Object_FindAnimationTree.cpp
// FUNCTION: 0x005485E0
Animation::ModelAnimationTree *GraphicsStructures::Object::FindAnimationTree(const ECBase::ECString &treeName)
{
    Animation::ModelAnimationTree **begin;
    Animation::ModelAnimationTree **end;
    animationTrees.GetRange(&begin, &end);
    Animation::ModelAnimationTree **it = begin;
    Animation::ModelAnimationTree **last = end;
    ECBase::ECString *key = const_cast<ECBase::ECString *>(&treeName);
    if (it < last)
    {
        do
        {
            wchar_t *name = reinterpret_cast<wchar_t *>((*it)->GetTreeName());
            if (key->EqualsNoCase(name) == 1)
            {
                return *it;
            }
            ++it;
        } while (it < last);
    }
    return 0;
}

// From
// src/Rendering/0x00548650_GraphicsStructures_Object_FindAnimationTreeIndex.cpp
// FUNCTION: 0x00548650
int GraphicsStructures::Object::FindAnimationTreeIndex(ECBase::ECString *treeName)
{
    Animation::ModelAnimationTree **end;
    Animation::ModelAnimationTree **begin;
    animationTrees.GetRange(&begin, &end);
    Animation::ModelAnimationTree **it = begin;
    int index = 0;
    if (it < end)
    {
        do
        {
            wchar_t *name = reinterpret_cast<wchar_t *>((*it)->GetTreeName());
            char r = treeName->EqualsNoCase(name);
            if (r == 1)
            {
                return index;
            }
            ++it;
            ++index;
        } while (it < end);
    }
    return -1;
}

// From src/Rendering/0x005486C0_GraphicsStructures_Object_PlayAnimationNode.cpp
// FUNCTION: 0x005486C0
bool GraphicsStructures::Object::PlayAnimationNode(void *treeName, void *nodeName, float speed, float startTime)
{
    unsigned int idx = FindAnimationTreeIndex((ECBase::ECString *)treeName);
    if (idx != 0xffffffff)
    {
        Animation::ModelAnimationTree *tree = animationTrees[idx];
        if (tree != 0)
            return PlayNodeOnTree(tree, (ECBase::ECString *)nodeName, speed, startTime);
    }
    return false;
}

// From
// src/Rendering/0x00548730_GraphicsStructures_Object_PlayAnimationNodes.cpp
// FUNCTION: 0x00548730
bool GraphicsStructures::Object::PlayAnimationNodes(ECBase::ECString *treeName,
                                                    ECBase::ECDynArray<ECBase::ECString> *nodeNames, float speed,
                                                    float startTime)
{
    int index = FindAnimationTreeIndex(treeName);
    bool result = false;
    if (index != -1)
    {
        Animation::ModelAnimationTree *tree = animationTrees[index];
        ECBase::ECDynArray<ECBase::ECString> *names = nodeNames;
        result = names->InlineSize() != 0 && tree != 0;
        if (tree != 0)
        {
            unsigned n = names->InlineSize();
            for (unsigned i = 0; i < n; ++i)
            {
                ECBase::ECString *nodeName = &(*names)[i];
                bool r = PlayNodeOnTree(tree, nodeName, speed, startTime);
                result = result & r;
            }
        }
    }
    return result;
}

// From
// src/Rendering/0x00548860_GraphicsStructures_Object_ApplyLightmapRecords.cpp
// FUNCTION: 0x00548860
void GraphicsStructures::Object::ApplyLightmapRecords(ECBase::ECDynArray<LightmapRecord> *records)
{
    if (records->empty())
        return;
    unsigned count = renderableNodes.InlineSize();
    unsigned idx = 0;
    if (idx < count)
    {
        do
        {
            Graphics::IRenderableNode *node = NodeAt(renderableNodes, idx);
            if (node->GetKind() == 1)
            {
                ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(node);
                if (static_cast<Graphics::MaterialObjectInstance *>(mesh->GetMaterialInstance())
                        ->HasTextureParameters())
                {
                    ECBase::ECString *meshName = mesh->GetMeshName();
                    std::vector<LightmapRecord>::iterator cur = records->begin();
                    bool found = false;
                    for (;;)
                    {
                        std::vector<LightmapRecord>::iterator end = records->end();
                        if (cur == end)
                            break;
                        if (cur->meshName == *meshName)
                        {
                            found = true;
                            break;
                        }
                        ++cur;
                    }
                    if (found)
                    {
                        mesh->OverrideTextures((void *)cur._Myptr->textureName.c_str());
                        mesh->SetLightmapOffsetAndScale(&cur._Myptr->offsetScale);
                    }
                }
            }
            ++idx;
        } while (idx < count);
    }
}

// FUNCTION: 0x005489A0
void GraphicsStructures::Object::OnFlagsChanged(unsigned int oldFlags)
{
    unsigned int curFlags = flags;
    if (MaskedFlagsDiffer(1, oldFlags, curFlags) || MaskedFlagsDiffer(2, oldFlags, curFlags))
    {
        bool visible = (curFlags & 1) && !(curFlags & 2);
        Graphics::IRenderableNode **first;
        Graphics::IRenderableNode **last;
        ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes = GetRenderableNodes();
        nodes->GetRange(&first, &last);
        for (; first < last; ++first)
        {
            Graphics::IRenderableNode *node = *first;
            unsigned int prev = node->flags;
            unsigned int next = prev;
            if (visible)
            {
                next &= ~0x200u;
            }
            else
            {
                next |= 0x200u;
            }
            node->flags = next;
            if (next != prev)
            {
                node->SyncUmbraProperties(prev);
            }
        }
        SyncUmbraProxyVisibility();
    }
    else if (MaskedFlagsDiffer(0x4000, oldFlags, curFlags))
    {
        SyncUmbraProxyVisibility();
    }
}

// FUNCTION: 0x00548C40 ECBase::ECDynArray<Animation::TrackCursor>::GetRange

// From src/Rendering/0x00548D50_GraphicsStructures_Object_SetRoom.cpp
// FUNCTION: 0x00548D50
void GraphicsStructures::Object::SetRoom(void *newRoom)
{
    void *r = newRoom;
    if (r != room)
    {
        GraphicsStructures::ObjectNode *node = rootNode;
        room = r;
        if (node != 0)
        {
            node->SetRoom(r);
        }
        GraphicsStructures::Dependency **volatile begin;
        GraphicsStructures::Dependency **volatile end;
        dependents.GetRange((GraphicsStructures::Dependency ***)&begin, (GraphicsStructures::Dependency ***)&end);
        GraphicsStructures::Dependency **p = begin;
        GraphicsStructures::Dependency **last = end;
        for (; p != last; ++p)
        {
            GraphicsStructures::Dependency *d = *p;
            if (d->IsObjectAttachment() == true)
            {
                static_cast<GraphicsStructures::ObjectAttachDependency *>(*p)->follower->SetRoom(r);
            }
        }
    }
}

// From src/Rendering/0x00548DD0_GraphicsStructures_Object_SetRoomId.cpp
// FUNCTION: 0x00548DD0
void GraphicsStructures::Object::SetRoomId(int roomId)
{
    GraphicsStructures::Dependency **begin;
    GraphicsStructures::Dependency **end;
    dependents.GetRange(&begin, &end);
    for (; begin != end; ++begin)
    {
        if ((*begin)->IsObjectAttachment() == true)
        {
            static_cast<GraphicsStructures::ObjectAttachDependency *>(*begin)->follower->SetRoomId(roomId);
        }
    }
    if (physicsObject == 0)
        return;
    physicsObject->SetRoomId(roomId);
}

// From
// src/Rendering/0x00548E50_GraphicsStructures_Object_InvalidateDependencies.cpp
// FUNCTION: 0x00548E50
void GraphicsStructures::Object::InvalidateDependencies()
{
    transformsPending = true;
    GraphicsStructures::Dependency **end;
    GraphicsStructures::Dependency **begin;
    dependencies.GetRange(&begin, &end);
    GraphicsStructures::Dependency **it = begin;
    GraphicsStructures::Dependency **e = end;
    if (it != e)
    {
        do
        {
            (*it)->appliedThisFrame = false;
            ++it;
        } while (it != e);
        begin = it;
    }
    dependents.GetRange(&begin, &end);
    it = begin;
    e = end;
    if (it != e)
    {
        do
        {
            (*it)->appliedThisFrame = false;
            ++it;
        } while (it != e);
    }
}

// From src/Rendering/0x00548ED0_GraphicsStructures_Object_UpdateTransforms.cpp
// FUNCTION: 0x00548ED0
bool GraphicsStructures::Object::UpdateTransforms(ECBase::ECDynArray<Graphics::IRenderableNode *> **out)
{

    unsigned char anyPending;
    bool result = false;

    if (GetFlags() & 2)
        return false;
    if (transformsPending != 1)
        goto done;

    union {
        GraphicsStructures::Dependency **begin;
        Umbra::Object *proxy;
    };
    union {
        GraphicsStructures::Dependency **end;
        float radius;
    };
    anyPending = 0;
    dependencies.GetRange(&begin, &end);
    {
        GraphicsStructures::Dependency **it = begin;
        GraphicsStructures::Dependency **last = end;
        if (it != last)
        {
            do
            {
                anyPending |= (*it)->Update();
                ++it;
            } while (it != last);
            begin = it;
        }
    }
    if (anyPending != 1)
    {
        if (forceUpdate != 1 && placeChanged != 1)
        {
            transformsPending = 0;
            goto done;
        }
    }

    result = true;
    if (Math::VectorUA4f::NotEqualsHomogeneous(&lastPlace, &place))
        SetPlace(&place);
    if (Math::VectorUA4f::NotEquals4(&orientation.x, &lastOrientation.x))
        SetOrientation(&orientation);

    {
        Math::Vector4f s;
        s.x = scale;
        s.y = scale;
        s.z = scale;
        Math::Matrix4x4f m;
        Math::Matrix4x4f::FromQuaternionTranslationScale((Math::Matrix4x4f *)&m, &orientation.x, &place.x, &s.x);
        if (rootNode != 0)
        {
            Math::Matrix4x4f cell;
            rootNode->UpdateWorldTransform(&m, &m, ((Math::Matrix4x4f *)&m)->InverseScaled((float *)&cell, &s.x));
        }
    }

    transformsPending = 0;
    placeChanged = 0;

    dependents.GetRange(&begin, &end);
    if (begin != end)
    {
        GraphicsStructures::Dependency **it = begin;
        GraphicsStructures::Dependency **last = end;
        for (;;)
        {
            if ((*it)->targetNode != 0)
            {
                (*it)->Update();
                if (++it == last)
                    break;
            }
            else
            {
                if (++it == last)
                    break;
            }
        }
    }

done:
    if (out != 0)
        *out = &renderableNodes;
    if (umbraProxy != 0)
    {
        Math::Vector4f center(0.0f, 0.0f, 0.0f);
        if (GetWorldBoundingSphere(&center, &radius))
        {
            proxy = static_cast<ObjectUmbraProxy *>(umbraProxy)->primaryObject;
            Math::Matrix4x4f m2;
            Math::Vector4f rs;
            rs.x = radius;
            rs.y = radius;
            rs.z = radius;
            Math::Matrix4x4f::FromScale((float *)&m2, &rs.x);
            m2.m30 = center.x;
            m2.m31 = center.y;
            m2.m32 = center.z;
            Math::Matrix4x4f cell = m2;
            proxy->setObjectToCellMatrix((float *)&cell);
            if (static_cast<ObjectUmbraProxy *>(umbraProxy)->secondaryObject != 0)
                static_cast<ObjectUmbraProxy *>(umbraProxy)->secondaryObject->setObjectToCellMatrix((float *)&cell);
        }
    }
    return result;
}

// From
// src/Rendering/0x00549140_GraphicsStructures_Object_ComputeBoundsFromMeshNodes.cpp
// FUNCTION: 0x00549140
void GraphicsStructures::Object::ComputeBoundsFromMeshNodes(float *minOut, float *maxOut)
{
    ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes;
    UpdateTransforms(&nodes);
    unsigned int count = nodes->size();
    Graphics::IRenderableNode *const *data = nodes->GetData();

    Math::AABB aabb;
    Math::Sphere sphere;

    minOut[0] = 0.0f;
    minOut[1] = 0.0f;
    minOut[2] = 0.0f;
    bool first = true;
    maxOut[0] = 0.0f;
    maxOut[1] = 0.0f;
    maxOut[2] = 0.0f;

    for (unsigned int i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode *rnode = data[i];
        if (rnode->GetKind() == 1)
        {
            ObjectNodeMesh *objNode = static_cast<ObjectNodeMesh *>(rnode);
            if (objNode->GetMeshChunkFlag_0x1D0())
            {
                objNode->GetBounds(&sphere, &aabb);
                const float *m = static_cast<Graphics::IRenderableNode *>(objNode)->GetWorldMatrix();
                Math::Vector4f pos(m[3], m[7], m[11]);
                if (first)
                {
                    first = false;
                    SetVec3(minOut, (pos.x + aabb.min.x) - place.x, (pos.y + aabb.min.y) - place.y,
                            (pos.z + aabb.min.z) - place.z);
                    SetVec3(maxOut, (aabb.max.x + pos.x) - place.x, (aabb.max.y + pos.y) - place.y,
                            (aabb.max.z + pos.z) - place.z);
                }

                __declspec(align(16)) Math::Vector4f nodeMin;
                nodeMin.x = (pos.x + aabb.min.x) - place.x;
                nodeMin.y = (pos.y + aabb.min.y) - place.y;
                nodeMin.z = (pos.z + aabb.min.z) - place.z;
                minOut[0] = (nodeMin.x < minOut[0]) ? nodeMin.x : minOut[0];
                minOut[1] = (nodeMin.y < minOut[1]) ? nodeMin.y : minOut[1];
                minOut[2] = (nodeMin.z < minOut[2]) ? nodeMin.z : minOut[2];

                nodeMin.x = (pos.x + aabb.max.x) - place.x;
                nodeMin.y = (pos.y + aabb.max.y) - place.y;
                nodeMin.z = (pos.z + aabb.max.z) - place.z;
                maxOut[0] = (nodeMin.x > maxOut[0]) ? nodeMin.x : maxOut[0];
                maxOut[1] = (nodeMin.y > maxOut[1]) ? nodeMin.y : maxOut[1];
                maxOut[2] = (nodeMin.z > maxOut[2]) ? nodeMin.z : maxOut[2];
            }
        }
    }
}

// From src/Rendering/0x005494F0_GraphicsStructures_Object_vfunction1.cpp
// FUNCTION: 0x005494F0
// The array's element type is not known: a walk over 4-byte elements that does
// nothing with them.
void GraphicsStructures::Object::vfunction1(void *array)
{
    ECBase::ECDynArray<void *> *a = (ECBase::ECDynArray<void *> *)array;
    void **it = a->Begin();
    while (it != a->End())
    {
        ++it;
    }
}

// From
// src/Rendering/0x00549580_GraphicsStructures_Object_ResetClipKeyCursors.cpp
// FUNCTION: 0x00549580
void GraphicsStructures::Object::ResetClipKeyCursors(void *clipEntry)
{
    unsigned short uVar2 = static_cast<Animation::ModelAnimationTree::Entry *>(clipEntry)->clipId;
    if (uVar2 != 0xffff)
    {
        int iVar5 = exportValues.InlineSize();
        Animation::TrackCursor *begin;
        Animation::TrackCursor *rangeEnd;
        clipKeyCursors.GetRange(&begin, &rangeEnd);
        Animation::TrackCursor *p = begin + uVar2;
        Animation::TrackCursor *end = p + iVar5;
        for (; p < end; ++p)
        {
            p->key = 0;
        }
    }
}

// From
// src/Rendering/0x00549600_GraphicsStructures_Object_UpdateAnimationNow.cpp
// FUNCTION: 0x00549600
void GraphicsStructures::Object::UpdateAnimationNow()
{
    SetFlagBits(0x20);
    Animation::AnimationTask *task = GetAnimationTask();
    task->Execute(0.0f);
    InvalidateDependencies();
}

// From src/Rendering/0x00549640_GraphicsStructures_Object_SetFlagBits.cpp
// FUNCTION: 0x00549640
void GraphicsStructures::Object::SetFlagBits(unsigned int mask)
{
    unsigned int oldFlags = flags;
    flags = oldFlags | mask;
    OnFlagsChanged(oldFlags);
}

// From src/Rendering/0x00549660_GraphicsStructures_Object_ClearFlagBits.cpp
// FUNCTION: 0x00549660
void GraphicsStructures::Object::ClearFlagBits(unsigned int mask)
{
    unsigned int oldFlags = flags;
    flags = ~mask & oldFlags;
    if ((~mask & oldFlags) != oldFlags)
    {
        OnFlagsChanged(oldFlags);
        return;
    }
}

// From src/Rendering/0x00549690_GraphicsStructures_Object_ReleaseDependents.cpp
// FUNCTION: 0x00549690
void GraphicsStructures::Object::ReleaseDependents()
{
    Dependency **it = dependents.Begin();
    while (it != dependents.End())
    {
        (*it)->OnDetached();
        (*it)->Forget();
        ++it;
    }
}

// From src/Rendering/0x00549740_GraphicsStructures_Object_RebindDependents.cpp
// FUNCTION: 0x00549740
void GraphicsStructures::Object::RebindDependents()
{
    Dependency **it = dependents.Begin();
    while (it != dependents.End())
    {
        (*it)->SetTarget(this);
        (*it)->OnAttached();
        ++it;
    }
}

// From
// src/Rendering/0x00549800_GraphicsStructures_Object_TriggerEmitterBurst.cpp
// FUNCTION: 0x00549800
void GraphicsStructures::Object::TriggerEmitterBurst(const wchar_t *name)
{
    if (!*name)
    {
        for (ObjectNodeEmitter **i = emitters.Begin(); i != emitters.End(); ++i)
            if ((*i)->emitType == 1)
                (*i)->b410 = true;
    }
    else
    {
        for (ObjectNodeEmitter **i = emitters.Begin(); i != emitters.End(); ++i)
            if ((*i)->emitType == 1 && ((ECBase::ECString *)(*i)->GetName())->EqualsNoCase(name) == 1)
                (*i)->b410 = true;
    }
}

// From src/Rendering/0x00549970_GraphicsStructures_Object_OnObjectAttached.cpp
// FUNCTION: 0x00549970
void GraphicsStructures::Object::OnObjectAttached(Graphics::IBaseObject *childInterface)
{
    bool found = false;
    GraphicsStructures::Object *obj = static_cast<GraphicsStructures::Object *>(childInterface);
    if (obj != 0)
    {
        RemoteMaterial *material = obj->remoteMaterial;
        if (material != 0)
        {
            Dependency **begin;
            Dependency **end;
            dependents.GetRange(&begin, &end);
            while (begin != end)
            {
                if ((*begin)->IsObjectAttachment() == true &&
                    static_cast<GraphicsStructures::ObjectAttachDependency *>(*begin)->follower == obj)
                {
                    found = true;
                }
                ++begin;
            }
            if (found)
            {
                ApplyRemoteMaterial(material);
            }
        }
    }
}

// FUNCTION: 0x00549A00 ECBase::ECDynArray<Animation::BlendNode>::Back

// From src/Rendering/0x00549B80_GraphicsStructures_Object_GetBounds.cpp
// FUNCTION: 0x00549B80
void GraphicsStructures::Object::GetBounds(float *minOut, float *maxOut, bool toWorld)
{
    static unsigned int s_guard;
    static float s_epsilon;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_epsilon = 9.999999e-09f;
    }
    Math::Vector4f d;
    *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&boundsMax, *(__m128 *)&boundsMin);
    float len = d.x * d.x + d.y * d.y + d.z * d.z;
    if (len < s_epsilon)
    {
        ComputeBoundsFromMeshNodes(minOut, maxOut);
        *(__m128 *)&boundsMin = *(__m128 *)minOut;
        *(__m128 *)&boundsMax = *(__m128 *)maxOut;
    }
    else
    {
        float fVar2 = boundsMin.y;
        float fVar1 = boundsMin.z;
        minOut[0] = boundsMin.x;
        minOut[1] = fVar2;
        minOut[2] = fVar1;
        fVar1 = boundsMax.y;
        fVar2 = boundsMax.z;
        maxOut[0] = boundsMax.x;
        maxOut[1] = fVar1;
        maxOut[2] = fVar2;
    }
    if (toWorld)
    {
        Math::Vector4f sc;
        sc.x = scale;
        sc.y = scale;
        sc.z = scale;
        Math::Vector4f m[4];
        Math::Matrix4x4f::FromQuaternionTranslationScale((Math::Matrix4x4f *)&m, &orientation.x, &place.x, &sc.x);
        Math::Vector4f v;
        v.x = minOut[0];
        v.y = minOut[1];
        v.z = minOut[2];
        v.w = 1.0f;
        Math::Vector4f res;
        float *r = Math::Matrix4x4f::MultiplyVector4((float *)&res, (float *)&m, (float *)&v);
        Math::Vector4f q;
        q.x = r[0];
        q.y = r[1];
        q.z = r[2];
        q.w = r[3];
        q.NormalizeW();
        *(__m128 *)minOut = *(__m128 *)&q;

        v.x = maxOut[0];
        v.y = maxOut[1];
        v.z = maxOut[2];
        v.w = 1.0f;
        r = Math::Matrix4x4f::MultiplyVector4((float *)&res, (float *)&m, (float *)&v);
        q.x = r[0];
        q.y = r[1];
        q.z = r[2];
        q.w = r[3];
        q.NormalizeW();
        *(__m128 *)maxOut = *(__m128 *)&q;
    }
}

namespace
{
typedef Multithreading::SynchSafePointer<Animation::AnimationTree> AnimationTreeHandle;

// ModelAnimationTree::GetTreeHandle (vtable slot 2, 0x00814FD0) returns the handle by value.
struct TreeHandleAccessor
{
    virtual ~TreeHandleAccessor() = 0;
    virtual void Slot1() = 0;
    virtual AnimationTreeHandle GetTreeHandle() = 0;
};

} // namespace
// From src/Rendering/0x00549D80_GraphicsStructures_Object_GetAnimationNodeClipName.cpp
// FUNCTION: 0x00549D80
void *GraphicsStructures::Object::GetAnimationNodeClipName(void *treeName, void *nodeName)
{
    void *result = 0;
    Animation::ModelAnimationTree *tree = FindAnimationTree(*static_cast<const ECBase::ECString *>(treeName));
    if (tree != 0)
    {
        AnimationTreeHandle handle = reinterpret_cast<TreeHandleAccessor *>(tree)->GetTreeHandle();
        const wchar_t *nameKey = static_cast<const ECBase::ECString *>(nodeName)->c_str();
        int index = handle.Get()->FindEntryIndex(nameKey);
        if (index != -1)
        {
            result = handle.Get()->GetNodeClipName(index);
        }
    }
    return result;
}

static __forceinline void UpdateExportController(GraphicsStructures::ExportValue &value, Animation::BlendNode *nodes,
                                                 unsigned int nodeCount, Animation::ClipContribution *overrides,
                                                 unsigned int overrideCount, Animation::ClipContribution *additives,
                                                 unsigned int additiveCount, Animation::TrackCursor *tracks,
                                                 unsigned int trackCount, int trackStride,
                                                 const Math::Vector4f &animationScale, unsigned int trackBase)
{
    Animation::Animation &controller = reinterpret_cast<Animation::Animation &>(value);
    const int scale = reinterpret_cast<int>(&animationScale);
    switch (value.valueType)
    {
    case 0:
        controller.UpdateFloatController(nodes, nodeCount, overrides, overrideCount, additives, additiveCount, tracks,
                                         trackCount, trackStride, scale, trackBase);
        break;
    case 1:
        controller.UpdateVectorController(nodes, nodeCount, overrides, overrideCount, additives, additiveCount, tracks,
                                          trackCount, trackStride, scale, trackBase);
        break;
    case 2:
        controller.UpdateRotationController(nodes, nodeCount, overrides, overrideCount, additives, additiveCount,
                                            tracks, trackCount, trackStride, scale, trackBase);
        break;
    case 3:
        controller.UpdateVector4Controller(nodes, nodeCount, overrides, overrideCount, additives, additiveCount, tracks,
                                           trackCount, trackStride, scale, trackBase);
        break;
    }
}

// FUNCTION: 0x00549E30
void GraphicsStructures::Object::UpdateAnimationControllers(double)
{
    if (!HasAnimationTrees())
        return;

    const unsigned int overrideCount = overrideClips.InlineSize();
    const unsigned int blendCount = blendNodes.InlineSize();
    const unsigned int additiveCount = additiveClips.InlineSize();
    if (blendCount > 0)
    {
        const unsigned int exportCount = exportValues.InlineSize();
        for (unsigned int index = 0; index < exportCount; ++index)
        {
            UpdateExportController(exportValues[index], blendNodes.Begin(), blendCount, overrideClips.Begin(),
                                   overrideCount, additiveClips.Begin(), additiveCount, clipKeyCursors.Begin(),
                                   trackRowsInUse.InlineSize(), exportCount, animationScale, index);
        }
        placeChanged = true;
    }
}

// From src/Rendering/0x0054A1A0_GraphicsStructures_Object_DetachFromNode.cpp
// FUNCTION: 0x0054A1A0
bool GraphicsStructures::Object::DetachFromNode(ObjectNode *node)
{
    if (node)
        node->owner->UnbindEmittersFromPhysics(static_cast<Graphics::IBaseObject *>(this));

    ECBase::ECDynArray<Dependency *> &deps = dependencies;
    bool found = false;
    unsigned count = deps.size();
    unsigned i = 0;
    Dependency *dep = 0;

    for (; i < count && !found; ++i)
    {
        dep = deps[i];
        found = dep->IsBoundToNode(node);
    }

    if (found)
    {
        dep->OnDetached();
        dep->Detach();
        deps.RemoveValue(dep);
        delete dep;
    }
    return found;
}

// From src/Rendering/0x0054A280_GraphicsStructures_Object_RemoveDependency.cpp
// FUNCTION: 0x0054A280
void GraphicsStructures::Object::RemoveDependency(Dependency *dependency)
{
    dependency->OnDetached();
    dependencies.RemoveValue(dependency);
}

// From src/Rendering/0x0054A2B0_GraphicsStructures_Object_RemoveDependent.cpp
// FUNCTION: 0x0054A2B0
void GraphicsStructures::Object::RemoveDependent(Dependency *dependency)
{
    dependency->OnDetached();
    dependents.RemoveValue(dependency);
}

// FUNCTION: 0x0054A2E0
bool GraphicsStructures::Object::ApplyMorphByName(const void *morphName, bool highLod)
{
    GraphicsStructuresManager *manager;
    D3DDriver::D3DGraphicsDriverManager *driverManager = D3DDriver::D3DGraphicsDriverManager::Get();
    manager = GraphicsStructuresManager::Get();
    Multithreading::SynchSafePointer<Morph> morph =
        Identity(manager)->FindOrLoadMorph(const_cast<void *>(morphName), driverManager->GetCurrentDriver());
    if (morph.target == 0)
    {
        return false;
    }
    return SetMorph(&morph, highLod);
}

// FUNCTION: 0x0054A3E0
void GraphicsStructures::ObjectAttachDependency::RemoveFromFollower()
{
    if (follower != 0)
    {
        follower->RemoveDependency(this);
    }
}

// FUNCTION: 0x0054B4A0
bool GraphicsStructures::Object::CollectNodes(void *filterArg, std::vector<unsigned int> *output)
{
    ECBase::ECDynArray<ObjectNode *> *outNodes = reinterpret_cast<ECBase::ECDynArray<ObjectNode *> *>(output);
    unsigned int before = outNodes->InlineSize();
    Core::ListQueue<ObjectNode *> queue(0);
    ObjectNode *current = rootNode;
    ObjectNode *node = current;
    while (current != 0)
    {
        if ((*static_cast<IObjectNodeFunctor *>(filterArg))(current))
            outNodes->push_back(node);
        ECBase::ECDynArray<ObjectNode *> *children = &current->children;
        for (ObjectNode **value = RangeBegin(*children); value != RangeEnd(*children); ++value)
            queue.push_back(*value);
        current = queue.PopFront();
        node = current;
    }
    return before != outNodes->InlineSize();
}

// From src/Rendering/0x0054B600_GraphicsStructures_Object_AppendEntryNames.cpp
// FUNCTION: 0x0054B600
void GraphicsStructures::Object::AppendEntryNames(std::vector<ECBase::ECString> *outNames)
{
    for (unsigned int i = 0; i < animationTrees.InlineSize(); ++i)
    {
        outNames->push_back(reinterpret_cast<const wchar_t *>((*AnimationTreeAt(animationTrees, i))->GetTreeName()));
    }
}

// From src/Rendering/0x0054B6C0_GraphicsStructures_Object_GetNodesOfKind.cpp
// FUNCTION: 0x0054B6C0
unsigned int GraphicsStructures::Object::GetNodesOfKind(int kind,
                                                        ECBase::ECDynArray<Graphics::IRenderableNode *> *outNodes)
{
    unsigned int count = 0;
    unsigned int n = renderableNodes.InlineSize();
    outNodes->ReserveIfAboveSize(n);
    for (unsigned int i = 0; i < n; ++i)
    {
        if (NodeAt(renderableNodes, i)->GetKind() == kind)
        {
            ++count;
            outNodes->push_back(NodeAt(renderableNodes, i));
        }
    }
    return count;
}

// From
// src/Rendering/0x0054B760_GraphicsStructures_Object_BindCrustEmittersToPhysics.cpp
// FUNCTION: 0x0054B760
bool GraphicsStructures::Object::BindCrustEmittersToPhysics(Object *effectObject)
{
    bool bound = false;
    bool result = false;
    CrustHookMap *map = effectObject->GetCrustMap();
    if (map != 0 && map->followedObject != 0)
    {
        CrustHookMap::Hooks::Iterator it;
        ECBase::ECDynArray<ObjectNode *> nodes(0);
        map->hooks.Begin(it);
        if (it.valid)
        {
            do
            {
                unsigned int key = map->hooks.Key(it);
                CrustHookMap::NodeList *&slot = map->hooks.FindValue(key);
                unsigned int count = slot->size();
                CrustHookMap::NodeList *array = slot;
                for (unsigned int i = 0; i < count; ++i)
                {
                    nodes.resize(0);
                    nodes.ReserveIfAboveSize(20);
                    ObjectNodeCrust *crust = (*array)[i];
                    void *actor = 0;
                    crust->CollectAttachmentEmitters(&nodes);
                    if (nodes.size() != 0)
                    {
                        Dependency *dep = reinterpret_cast<Dependency *>(crust->GetAttachDependency());
                        if (dep != 0 && dep->IsAttachment() && dep->targetNode != 0)
                        {
                            ObjectNode *parent = dep->targetNode->parent;
                            if (parent != 0)
                            {
                                actor = static_cast<Physics::ISimulatableNode *>(parent)->GetPhysicsActor();
                            }
                        }
                        unsigned int n = nodes.size();
                        for (unsigned int j = 0; j < n; ++j)
                        {
                            ObjectNodeEmitter *emitter = static_cast<ObjectNodeEmitter *>(nodes[j]);
                            ECBase::ECDynArray<EmitterPhysicsBindRule> &rules =
                                emitter->emitterBlueprint->physicsBindRules;
                            for (EmitterPhysicsBindRule *r = rules.Begin(); r != rules.End(); ++r)
                            {
                                if (r->type == 4)
                                {
                                    result |=
                                        emitter->BindToPhysicsShapes(actor, r->spawnOnSurface, r->useNormalForVelocity);
                                }
                            }
                        }
                    }
                    else
                    {
                        i = count;
                    }
                }
                map->hooks.Next(it);
            } while (it.valid);
            bound = result;
        }
    }
    return bound;
}

// FUNCTION: 0x0054BAC0
unsigned GraphicsStructures::Object::GetSnapToPointCount()
{
    if (!snapToPointsBuilt)
    {
        for (ObjectNode **it = ChildrenBegin(rootNode->children); it != ChildrenEnd(rootNode->children); ++it)
        {
            if ((*it)->GetKind() == 0x10)
                snapToPointNodes.push_back(*it);
        }
        snapToPointsBuilt = true;
    }
    return snapToPointNodes.InlineSize();
}

// FUNCTION: 0x0054BBC0
unsigned int GraphicsStructures::Object::GetUsePointCount()
{
    if (!usePointsBuilt)
    {
        for (ObjectNode **it = ChildrenBegin(rootNode->children); it != ChildrenEnd(rootNode->children); ++it)
        {
            if ((*it)->GetKind() == 0xf)
                usePointNodes.push_back(*it);
        }
        usePointsBuilt = true;
    }
    return usePointNodes.InlineSize();
}

static __forceinline bool BindFacialBone(FacialAnimation::FacialAnimationPlayer *player,
                                         GraphicsStructures::ObjectNode *node, int level)
{
    FacialAnimation::IFaceAnimatableNode *faceNode = node;
    return player->BindBone(node->GetName(), faceNode, level);
}

static inline void PushObjectNode(Core::ListQueue<GraphicsStructures::ObjectNode *> &queue,
                                  GraphicsStructures::ObjectNode *const &node);

// FUNCTION: 0x0054BCC0
bool GraphicsStructures::Object::SetFacialAnimationPlayer(FacialAnimation::FacialAnimationPlayer *player)
{
    if (facialAnimationPlayer)
    {
        facialAnimationPlayer->UnbindBones();
        FacialAnimation::FacialAnimationManager::Get()->DestroyPlayer(facialAnimationPlayer);
    }
    facialAnimationPlayer = player;

    ObjectNode *poseRoot = FindRootNodeByName(reinterpret_cast<const ECBase::ECString *>(player->GetString_BC()));
    player->SetPoseStore(static_cast<FacialAnimation::IFaceAnimatableNode *>(poseRoot));

    Core::ListQueue<ObjectNode *> queue(0);
    ObjectNode *neck = FindRootNodeByName(static_cast<const ECBase::ECString *>(GetNeckNodeName()));
    if (!neck)
        return false;

    for (ObjectNode **it = neck->children.Begin(); it != neck->children.End(); ++it)
        PushObjectNode(queue, *it);

    bool result = false;
    ObjectNode *head = 0;
    ObjectNode *node = queue.PopFront();
    while (node)
    {
        result |= BindFacialBone(player, node, 0);
        for (ObjectNode **it = node->children.Begin(); it != node->children.End(); ++it)
        {
            if (!head && *static_cast<ECBase::ECString *>((*it)->GetName()) ==
                             *static_cast<const ECBase::ECString *>(GetHeadBaseNodeName()))
                head = *it;
            else
                queue.push_back(*it);
        }
        node = queue.PopFront();
    }

    ObjectNode *mouth = 0;
    if (head)
    {
        ClearObjectNodeQueue(queue);
        queue.push_back(head);
        while ((node = queue.PopFront()) != 0)
        {
            result |= BindFacialBone(player, node, 1);
            for (ObjectNode **it = node->children.Begin(); it != node->children.End(); ++it)
            {
                if (!mouth && *static_cast<ECBase::ECString *>((*it)->GetName()) ==
                                  *static_cast<const ECBase::ECString *>(GetMouthBaseNodeName()))
                    mouth = *it;
                else
                    queue.push_back(*it);
            }
        }
        if (mouth)
        {
            ClearObjectNodeQueue(queue);
            queue.push_back(mouth);
            while ((node = queue.PopFront()) != 0)
            {
                result |= BindFacialBone(player, node, 2);
                for (ObjectNode **it = node->children.Begin(); it != node->children.End(); ++it)
                    queue.push_back(*it);
            }
        }
    }
    return result;
}

// From
// src/Rendering/0x0054C170_GraphicsStructures_Object_CollectUserParamNames.cpp
// FUNCTION: 0x0054C170
void GraphicsStructures::Object::CollectUserParamNames(ECBase::ECDynArray<ECBase::ECString> *outNames)
{
    unsigned int count = renderableNodes.InlineSize();
    ECBase::ECString name;
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            Graphics::IRenderableNode *node = NodeAt(renderableNodes, i);
            node->GetUserParamName(&name);
            if (name.size() > 0)
            {
                if (outNames->IndexOf(name) == -1)
                    outNames->push_back(name);
            }
            ++i;
        } while (i < count);
    }
}

// FUNCTION: 0x0054C810 ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray<Animation::TrackCursor>

// FUNCTION: 0x0054C880 std::vector<Animation::TrackCursor>::resize

// FUNCTION: 0x0054C8A0 ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray<GraphicsStructures::ExportValue>

// FUNCTION: 0x0054C920 std::vector<GraphicsStructures::ExportValue>::resize

// FUNCTION: 0x0054C960 ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray<GraphicsStructures::Object::ExportCopy>

// FUNCTION: 0x0054C9E0 ECBase::ECDynArray<Animation::BlendNode>::ECDynArray<Animation::BlendNode>

// FUNCTION: 0x0054CAB0 ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray<Animation::ClipContribution>

// FUNCTION: 0x0054CB50 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear

// From
// src/Rendering/0x0054CC40_GraphicsStructures_Object_ClearAnimationArrays.cpp
// FUNCTION: 0x0054CC40
void GraphicsStructures::Object::ClearAnimationArrays()
{
    clipKeyCursors.resize(0);
    trackRowsInUse.resize(0);
    exportValues.resize(0);
    controllers.DeleteAll(false);
    dependencies.DeleteAll(false);
    boundingShapeObjects.DeleteAll(false);
}

// From
// src/Rendering/0x0054CCA0_GraphicsStructures_Object_FindMaterialInstancesByName.cpp
// FUNCTION: 0x0054CCA0
ECBase::ECDynArray<unsigned int> GraphicsStructures::Object::FindMaterialInstancesByName(void *name)
{
    ECBase::ECDynArray<unsigned int> result;
    int count = renderableNodes.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode **node = NodePtrAt(renderableNodes, i);
        unsigned int inst = (unsigned int)(*node)->GetMaterialInstance();
        if (inst != 0)
        {
            void *sp = ((MaterialObjectRef *)inst)->GetShaderPointer();
            Graphics::Material *material =
                static_cast<Multithreading::SynchSafePointer<Graphics::Material> *>(sp)->Get();
            ECBase::ECString *s = material->GetName();
            if (s->EqualsNoCase(*static_cast<ECBase::ECString *>(name)) == true)
            {
                result.push_back(inst);
            }
        }
    }
    return result;
}

// From src/Rendering/0x0054CD90_GraphicsStructures_Object_HasPhysicsNodes.cpp
// FUNCTION: 0x0054CD90
bool GraphicsStructures::Object::HasPhysicsNodes()
{
    if (!physicsNodesBuilt)
    {
        physicsNodes.Clear(false);
        PhysicsNodeFunctor functor;
        CollectNodes(&functor, reinterpret_cast<std::vector<unsigned int> *>(&physicsNodes));
        physicsNodesBuilt = true;
    }
    ObjectNode **first = physicsNodes.RawFirst();
    int count;
    if (first == 0)
    {
        count = 0;
    }
    else
    {
        count = ((int)physicsNodes.RawLast() - (int)first) >> 2;
    }
    return count != 0;
}

namespace GraphicsStructures
{
void SetColor(Graphics::IBaseObject *object, void *color);

} // namespace GraphicsStructures
// The world translation is the matrix's last column; the orientation comes
// from the matrix scaled by the object's uniform scale.
static __forceinline void ReadPlacement(GraphicsStructures::ObjectNodeMesh *mesh, GraphicsStructures::Object *owner,
                                        Math::Vector4f &place, Quaternion &orientation)
{
    Math::Matrix4x4f *matrix =
        reinterpret_cast<Math::Matrix4x4f *>(static_cast<Graphics::IRenderableNode *>(mesh)->GetWorldMatrix());
    place.x = matrix->row0.w;
    place.y = matrix->row1.w;
    place.z = matrix->row2.w;
    place.w = matrix->row3.w;
    matrix->ToQuaternion(&orientation.x, owner->scale);
}

// FUNCTION: 0x0054CE30
ECBase::ECDynArray<GraphicsStructures::Object *> *GraphicsStructures::Object::GetBoundingShapeObjects()
{
    ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes = GetRenderableNodes();
    Graphics::IRenderableNode *const *data = nodes->GetData();
    int count = nodes->size();
    Math::Sphere sphere;
    Math::AABB bounds;
    Math::Vector4f place(0, 0, 0, 1);
    Quaternion orientation(0, 0, 0, 1);
    if (boundingShapeObjects.empty())
    {
        for (int i = 0; i < count; ++i)
        {
            if (data[i]->GetKind() == 1)
            {
                ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(data[i]);
                if (!mesh->GetMeshChunkFlag_0x1D0())
                {
                    boundingShapeObjects.push_back(0);
                }
                else
                {
                    mesh->GetBounds(&sphere, &bounds);
                    ReadPlacement(mesh, this, place, orientation);
                    Graphics::IBaseObject *box = static_cast<Graphics::IBaseObject *>(
                        CreateBoxPrimitive(&bounds.min, &bounds.max, false, -1, false, false, 10.0f));
                    // The array stores the IBaseObject subobject address.
                    Object *shape = reinterpret_cast<Object *>(box);
                    Math::VectorUA4f color(1, 1, 1, 1);
                    SetColor(box, &color);
                    box->SetPlace(&place);
                    box->SetOrientation(&orientation);
                    static_cast<Object &>(*box).UpdateTransforms(0);
                    boundingShapeObjects.push_back(shape);
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < count; ++i)
        {
            if (data[i]->GetKind() == 1)
            {
                ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(data[i]);
                if (mesh->GetMeshChunkFlag_0x1D0())
                {
                    ReadPlacement(mesh, this, place, orientation);
                    reinterpret_cast<Graphics::IBaseObject *>(boundingShapeObjects[i])->SetPlace(&place);
                    reinterpret_cast<Graphics::IBaseObject *>(boundingShapeObjects[i])->SetOrientation(&orientation);
                    static_cast<Object *>(reinterpret_cast<Graphics::IBaseObject *>(boundingShapeObjects[i]))
                        ->UpdateTransforms(0);
                }
            }
        }
    }
    return &boundingShapeObjects;
}

// From src/Rendering/0x0054D230_GraphicsStructures_Object_AddAnimationTree.cpp
// FUNCTION: 0x0054D230
bool GraphicsStructures::Object::AddAnimationTree(
    Multithreading::SynchSafePointer<Animation::AnimationTree> animationTree)
{
    if (animationTree.target == 0)
    {
        return false;
    }
    Animation::AnimationTree *factory = animationTree.Get();
    bool exists = HasAnimationTree(this, factory->treeName);
    if (!exists)
    {
        Animation::ModelAnimationTree *tree = (Animation::ModelAnimationTree *)factory->CreateInstance();
        tree->model = (int)this;
        Animation::ModelAnimationTree *added = tree;
        animationTrees.push_back(added);
    }
    return true;
}

static inline void RemoveAnimationTreeAtSwap(ECBase::ECDynArray<Animation::ModelAnimationTree *> &trees,
                                             unsigned int index);

// From
// src/Rendering/0x0054D320_GraphicsStructures_Object_RemoveAnimationTree.cpp
// FUNCTION: 0x0054D320
bool GraphicsStructures::Object::RemoveAnimationTree(const void *name)
{
    unsigned int index = FindAnimationTreeIndex(static_cast<ECBase::ECString *>(const_cast<void *>(name)));
    if ((int)index < 0)
    {
        return false;
    }
    Animation::ModelAnimationTree *tree = animationTrees[index];
    if (tree != 0)
    {
        delete tree;
    }
    RemoveAnimationTreeAtSwap(animationTrees, index);
    return true;
}

// From src/Rendering/0x0054D380_GraphicsStructures_Object_AcquireTrackRow.cpp
// FUNCTION: 0x0054D380
void GraphicsStructures::Object::AcquireTrackRow(Animation::ModelAnimationTree *tree, void *entry)
{
    unsigned int count = exportValues.InlineSize();
    if (count != 0)
    {
        int key = 0;
        unsigned int idx = trackRowsInUse.IndexOf(key);
        if (idx == (unsigned int)-1)
        {
            idx = trackRowsInUse.InlineSize();
            trackRowsInUse.resize(trackRowsInUse.InlineSize() + 1);
            clipKeyCursors.resize(clipKeyCursors.InlineSize() + count);
        }
        trackRowsInUse[idx] = 1; // the row is in use (the static default is the
                                 // library's ECDynArray<int>::s_default 0x00C2A8D4)
        idx *= count;
        tree->BindClip(entry, &exportValues, &clipKeyCursors[idx]);
        static_cast<Animation::ModelAnimationTree::Entry *>(entry)->clipId = (unsigned short)idx;
    }
}

// From
// src/Rendering/0x0054D4A0_GraphicsStructures_Object_RemoveAllAnimationTrees.cpp
// FUNCTION: 0x0054D4A0
void GraphicsStructures::Object::RemoveAllAnimationTrees()
{
    animationTrees.DeleteAll(false);
}

// FUNCTION: 0x0054D4B0
void GraphicsStructures::Object::BuildClipLists(double)
{
    if (HasAnimationTrees() == true)
    {
        blendNodes.resize(0);
        additiveClips.resize(0);
        overrideClips.resize(0);
        unsigned i;
        for (i = 0; i < animationTrees.InlineSize(); ++i)
            animationTrees[i]->CollectActiveClips(&blendNodes, &overrideClips, &additiveClips, &animationScale);
        unsigned start = blendNodes.InlineSize();
        unsigned count = 0;
        for (i = 0; i < animationTrees.InlineSize(); ++i)
        {
            Animation::ModelAnimationTree *tree = animationTrees[i];
            if (tree->AppendCachedRoot(&blendNodes))
                ++count;
        }
        if (count > 1)
        {
            blendNodes.resize(blendNodes.InlineSize() + 1);
            Animation::BlendNode &node = blendNodes.Back();
            node.weight = 1.0f;
            node.firstChild = start;
            node.childCount = count;
        }
        for (i = 0; i < blendNodes.InlineSize(); ++i)
        {
            Animation::BlendNode &node = blendNodes[i];
            float sum = 0.0f;
            unsigned j;
            for (j = 0; j < (unsigned)node.childCount; ++j)
                sum += blendNodes[node.firstChild + j].weight;
            for (j = 0; j < (unsigned)node.childCount; ++j)
                blendNodes[node.firstChild + j].weight /= sum;
        }
    }
}

void ProfileLoadTag(int);

// From
// src/Rendering/0x0054D730_GraphicsStructures_Object_CreateNodePhysicsActors.cpp
// FUNCTION: 0x0054D730
void GraphicsStructures::Object::CreateNodePhysicsActors()
{
    if (blueprint.target != 0 && physicsObject != 0)
    {
        physicsObject->SetUnk2C(1);
        ProfileLoadTag(7);
        rootNode->CreatePhysicsActors(physicsObject);
        physicsObject->SetUnk2C(1);
        HasPhysicsNodes();
        ProfileLoadTag(7);
    }
}

// From src/Rendering/0x0054D790_GraphicsStructures_Object_AddRenderableNode.cpp
// FUNCTION: 0x0054D790
void GraphicsStructures::Object::AddRenderableNode(Graphics::IRenderableNode *node)
{
    if (renderableNodes.IndexOf(node) == -1)
        renderableNodes.push_back(node);
}

// From src/Rendering/0x0054D7C0_GraphicsStructures_Object_AddLightNode.cpp
// FUNCTION: 0x0054D7C0
void GraphicsStructures::Object::AddLightNode(void *lightInterface)
{
    if (lightNodes.IndexOf((ILight *&)lightInterface) == -1)
        lightNodes.push_back((ILight *&)lightInterface);
}

// From src/Rendering/0x0054D7F0_GraphicsStructures_Object_AddEmitterNode.cpp
// FUNCTION: 0x0054D7F0
void GraphicsStructures::Object::AddEmitterNode(
    ObjectNode *volatile node) // top-level volatile: same signature as the header's
{
    ObjectNode *n = node;
    if (n->GetKind() != 6 && n->GetKind() != 7 && n->GetKind() != 0x13 && n->GetKind() != 0x14)
        return;

    ECBase::ECDynArray<unsigned int> *list = reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&emitters);
    if (list->IndexOf(*(const unsigned int *)&node) == -1)
        list->push_back((unsigned int &)node);
}

// From src/Rendering/0x0054D860_GraphicsStructures_Object_AttachToObjectNode.cpp
// FUNCTION: 0x0054D860
bool GraphicsStructures::Object::AttachToObjectNode(Object *targetObject, ObjectNode *targetNode,
                                                    const ECBase::ECString *nodeName,
                                                    const Math::VectorUA4f *offsetTranslation,
                                                    const Math::VectorUA4f *offsetRotation)
{
    if (targetObject == 0)
        return false;
    if (targetNode == 0)
        return false;
    if (nodeName->empty())
        return false;
    {
        unsigned i = 0;
        bool foundTarget = false;
        ECBase::ECDynArray<Dependency *> *array = &dependencies;
        unsigned int count = array->size();
        Dependency *attach = 0;
        bool reusedAttachment = false;
        do
        {
            if (i >= count)
                break;
            Dependency *__restrict d = (*array)[i];
            Dependency *value = d;
            if (d->IsAttachment() && d->target == targetObject)
            {
                foundTarget = true;
                if (d->targetNode != targetNode)
                {
                    d->OnDetached();
                    d->Detach();
                    array->RemoveValue(value);
                    delete d;
                }
                else
                {
                    attach = d;
                    d->appliedThisFrame = false;
                    reusedAttachment = true;
                }
            }
            ++i;
        } while (!foundTarget);
        if (attach == 0)
        {
            ObjectAttachDependency *created = new ObjectAttachDependency(this);
            attach = created;
            created->Initialize(targetObject, targetNode, nodeName);
            array->push_back(attach);
            created->OnAttached();
        }
        if (offsetTranslation != 0)
        {
            if (((ObjectAttachDependency *volatile &)attach)->IsObjectAttachment())
            {
                ((ObjectAttachDependency *volatile &)attach)->SetOffsetTranslation(offsetTranslation);
            }
        }
        if (offsetRotation != 0)
        {
            if (((ObjectAttachDependency *volatile &)attach)->IsObjectAttachment())
            {
                ((ObjectAttachDependency *volatile &)attach)
                    ->SetOffsetRotation(Math::VectorUA4f(*(const Math::Vector4f *)offsetRotation));
            }
        }
        transformsPending = true;
        EnsureTransformsUpdated();
        if (!reusedAttachment)
        {
            for (unsigned int k = 0; k < emitters.size(); ++k)
            {
                emitters[k]->UpdateMotionFrames(true);
            }
        }
        targetObject->BindEmittersToPhysics(this);
        return true;
    }
}

// From
// src/Rendering/0x0054DAC0_GraphicsStructures_Object_ReleaseDependencies.cpp
// FUNCTION: 0x0054DAC0
void GraphicsStructures::Object::ReleaseDependencies()
{
    ECBase::ECDynArray<Dependency *> &deps = dependencies;
    unsigned count = deps.size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            Dependency *d = deps[i];
            d->OnDetached();
            Graphics::IBaseObject *self = this;
            static_cast<Object *>(d->target)->UnbindEmittersFromPhysics(self);
            d->Detach();
            ++i;
        } while (i < (unsigned)count);
    }
    dependencies.DeleteAll(false);
}

// From
// src/Rendering/0x0054DB60_GraphicsStructures_Object_GetPhysicsDescriptionNames.cpp
// FUNCTION: 0x0054DB60
unsigned int GraphicsStructures::Object::GetPhysicsDescriptionNames(void *outNames)
{
    ECBase::ECDynArray<ECBase::ECString> *out = (ECBase::ECDynArray<ECBase::ECString> *)outNames;
    HasPhysicsNodes();
    ObjectNode **cur = RangeBegin(physicsNodes);
    for (;;)
    {
        ObjectNode **endp = RangeEnd(physicsNodes);
        if (cur == endp)
            break;
        // the physics description's shape array (+4): PhysicsDescription has no
        // header yet
        ECBase::ECDynArray<Physics::ShapePrototype *> *shapes =
            reinterpret_cast<ECBase::ECDynArray<Physics::ShapePrototype *> *>(
                (char *)(*cur)->blueprint->physicsDescription + 4);
        for (unsigned int i = 0; i < shapes->size(); ++i)
        {
            Physics::ShapePrototype *shape = (*shapes)[i];
            out->push_back(shape->name8);
        }
        cur = cur + 1;
    }
    return out->size();
}

// From src/Rendering/0x0054DCA0_GraphicsStructures_Object_AddDependent.cpp
// FUNCTION: 0x0054DCA0
void GraphicsStructures::Object::AddDependent(Dependency *dependency)
{
    dependents.push_back(dependency);
}

// From src/Rendering/0x0054DCC0_GraphicsStructures_Object_ReleaseDependents.cpp
// FUNCTION: 0x0054DCC0
void GraphicsStructures::Object::ClearDependents()
{
    Dependency **it = dependents.Begin();
    while (it != dependents.End())
    {
        (*it)->OnDetached();
        (*it)->RemoveFromFollower();
        (*it)->Clear();
        ++it;
    }
    dependents.DeleteAll(false);
}

// From
// src/Rendering/0x0054E0C0_GraphicsStructures_Object_UnbindEmittersFromPhysics.cpp
// FUNCTION: 0x0054E0C0
void GraphicsStructures::Object::UnbindEmittersFromPhysics(void *effectInterface)
{
    GraphicsStructures::Object *obj;
    if (effectInterface != 0)
    {
        obj = (GraphicsStructures::Object *)((char *)effectInterface - 8);
    }
    else
    {
        obj = 0;
    }
    effectInterface = obj;
    if (attachedObjects.VectorContains((GraphicsStructures::Object *&)effectInterface))
    {
        attachedObjects.RemoveValue((GraphicsStructures::Object *&)effectInterface);
        unsigned int count = obj->emitters.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            ObjectNodeEmitter *em = obj->emitters[i];
            if (em != 0)
            {
                em->b4c0 = 0;
                em->shapes.Clear(false);
                em->f4d4 = 0.0f;
            }
        }
    }
}

#pragma inline_depth(0)
static __forceinline unsigned int OutOfLineVectorSize(const std::vector<Animation::ModelAnimationTree *> &v)
{
    return v.size();
}

#pragma inline_depth()
// From src/Rendering/0x0054E180_GraphicsStructures_Object_TakeOverFrom.cpp
// FUNCTION: 0x0054E180
void GraphicsStructures::Object::TakeOverFrom(Object *source, bool takePhysics, bool copyMaterials)
{
    if (source == 0 || source == this)
        return;

    ECBase::ECDynArray<Object *> attached(source->attachedObjects);
    if (takePhysics)
    {
        Physics::PhysicsObject *physics = static_cast<Physics::PhysicsObject *>(source->DetachPhysicsObject());
        UpdateTransforms(0);
        SetPhysicsObject(physics);
    }
    Graphics::ISceneInstance *sourceScene = source->GetScene();
    if (sourceScene != 0)
    {
        sourceScene->RemoveObject(static_cast<Graphics::IBaseObject *>(source), false);
        sourceScene->AddObject(this, !takePhysics);
    }
    Math::Vector4f sourcePlace = static_cast<Graphics::IRenderable *>(source)->GetPlace();
    Quaternion sourceOrientation = static_cast<Graphics::IRenderable *>(source)->GetOrientation();
    SetPlace(&sourcePlace);
    SetOrientation(&sourceOrientation);
    animationScale.v = source->animationScale.v;
    _ReadWriteBarrier();
    SetRoom(source->room);
    ClearFlagBits(~0u);
    SetFlagBits(source->flags);
    SetFlagBits(0x80000);

    animationTrees.DeleteAll(false);
    animationTrees.resize(source->animationTrees.InlineSize());
    for (unsigned int i = 0; i < OutOfLineVectorSize(source->animationTrees); ++i)
    {
        Animation::ModelAnimationTree *tree = source->animationTrees[i];
        tree->ClearClipIds();
        tree->model = reinterpret_cast<int>(this);
        animationTrees[i] = tree;
    }
    source->animationTrees.resize(0);
    source->trackRowsInUse.resize(0);
    source->clipKeyCursors.resize(0);

    source->ReleaseDependents();
    dependents = source->dependents;
    source->dependents.Clear(false);
    RebindDependents();
    dependencies = source->dependencies;
    for (unsigned int i = 0; i < dependencies.size(); ++i)
    {
        Dependency *dependency = dependencies[i];
        if (dependency->IsAttachment())
        {
            dependency->OnDetached();
            static_cast<ObjectAttachDependency *>(dependency)->follower = this;
            dependency->OnAttached();
        }
    }
    source->dependencies.Clear(false);
    for (unsigned int i = 0; i < attached.size(); ++i)
    {
        BindEmittersToPhysics(attached[i]);
    }

    ECBase::ECDynArray<Graphics::IRenderableNode *> sourceNodes;
    ECBase::ECDynArray<Graphics::IRenderableNode *> destinationNodes;
    source->GetNodesOfKind(1, &sourceNodes);
    GetNodesOfKind(1, &destinationNodes);
    unsigned int sourceCount = sourceNodes.InlineSize();
    unsigned int destinationCount = destinationNodes.InlineSize();
    if (sourceCount > 0)
    {
        Graphics::IRenderableNode *first = sourceNodes[0];
        if (first && (first->flags & 0x4000))
        {
            int value = first->lightSubsetId;
            for (unsigned int i = 0; i < destinationCount; ++i)
            {
                destinationNodes[i]->lightSubsetId = value;
            }
        }
    }
    if (copyMaterials)
    {
        for (unsigned int i = 0; i < sourceCount; ++i)
        {
            Graphics::IRenderableNode *sourceNode = sourceNodes[i];
            Graphics::MaterialObjectInstance *sourceMaterial =
                static_cast<Graphics::MaterialObjectInstance *>(sourceNode->GetMaterialInstance());
            ECBase::ECString *name = static_cast<ECBase::ECString *>(sourceNode->GetName());
            for (unsigned int j = 0; j < destinationCount; ++j)
            {
                Graphics::IRenderableNode *destinationNode = destinationNodes[j];
                Graphics::MaterialObjectInstance *destinationMaterial =
                    static_cast<Graphics::MaterialObjectInstance *>(destinationNode->GetMaterialInstance());
                if (*name == *static_cast<ECBase::ECString *>(destinationNode->GetName()))
                {
                    destinationMaterial->CopyParametersFrom(sourceMaterial);
                    CopyRenderableNodeFlags(destinationNode, sourceNodes[i]);
                    break;
                }
            }
        }
    }
    ApplyRemoteMaterial(source->appliedRemoteMaterial);
    animationSpeed = source->animationSpeed;
    SyncUmbraProxyVisibility();
}

// FUNCTION: 0x0054E7E0
Animation::ModelAnimationTree::Entry::Entry(bool flag, float time) : Multithreading::SynchSafePointer<int>(0)
{
    alive = flag;
    double t = time * 65535.0;
    rate = (float)(t / GetClipLength());
    previousTime = 0;
    playhead = 0;
    clipId = 0xffff;
    eventIndex = -1;
    notifyTime = -1.0f;
}

// From
// src/Rendering/0x0054E880_GraphicsStructures_Object_AttachToPhysicsScene.cpp
// FUNCTION: 0x0054E880
bool GraphicsStructures::Object::AttachToPhysicsScene(void *physicsScene)
{
    Physics::ISimulatable *node = this;
    float inv;
    if (place.w != 0.0f)
    {
        inv = 1.0f / place.w;
    }
    else
    {
        inv = 1.0f;
    }
    Math::Vector4f pos;
    pos.x = inv * place.x;
    pos.y = place.y * inv;
    pos.z = inv * place.z;

    Physics::IPhysicsScene *scene = (Physics::IPhysicsScene *)physicsScene;
    Physics::PhysicsObject *newObj = scene->CreatePhysicsObject(&pos.x, node);
    Physics::PhysicsObject *old = physicsObject;
    if (old != 0)
    {
        delete old;
    }
    physicsObject = newObj;
    newObj->SetUnk2C(1);
    CreateNodePhysicsActors();
    physicsObject->CreateJoints();
    physicsObject->CreateLinkedObjects();
    physicsObject->AttachCloths();
    if (groupsMaskPending)
    {
        physicsObject->SetGroupsMask(groupsMask);
        groupsMaskPending = false;
    }
    else
    {
        groupsMask = physicsObject->GetGroupsMask();
    }
    physicsObject->SetUnk2C(2);

    for (unsigned int i = 0; i < emitters.InlineSize(); ++i)
    {
        emitters[i]->RegisterPhysics(physicsScene);
    }

    for (unsigned int i = 0; i < dependents.InlineSize(); ++i)
    {
        Dependency *d = dependents[i];
        if (d->IsAttachment())
        {
            if (d->IsObjectAttachment())
            {
                Object *follower = static_cast<GraphicsStructures::ObjectAttachDependency *>(d)->follower;
                BindEmittersToPhysics(follower);
            }
        }
    }
    return true;
}

// FUNCTION: 0x0054EA50
void GraphicsStructures::Object::AddCrustNode(void *crustNode)
{
    if (crustMap == 0)
    {
        crustMap = new CrustHookMap;
    }
    crustMap->AddNode(crustNode);
}

// FUNCTION: 0x0054EB00 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer<GraphicsStructures::Morph>

// From src/Rendering/0x0054EB20_GraphicsStructures_Object_SetMorph.cpp
// FUNCTION: 0x0054EB20
bool GraphicsStructures::Object::SetMorph(const Multithreading::SynchSafePointer<Morph> *morphPointer, bool highLod)
{
    bool result = true;
    if (morphPointer->target == 0)
    {
        return result;
    }
    if (morphRef.target != 0)
    {
        return morphRef == *morphPointer;
    }
    morphRef = *morphPointer;
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<ObjectNode *> pending(0);
    ObjectNode *node = rootNode;
    while (node != 0)
    {
        Multithreading::SynchSafePointer<Morph> &source =
            const_cast<Multithreading::SynchSafePointer<Morph> &>(*morphPointer);
        result = result & node->ApplyMorph(source.Get(), highLod, 0);
        for (ObjectNode **cur = node->children.Begin(); cur != node->children.End(); ++cur)
        {
            PushObjectNode(pending, *cur);
        }
        node = pending.PopFront();
    }
    rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    return result;
}

// From src/Rendering/0x0054ECA0_GraphicsStructures_Object_ClearMorph.cpp
// FUNCTION: 0x0054ECA0
bool GraphicsStructures::Object::ClearMorph()
{
    bool ok = true;
    Multithreading::SynchSafePointer<Morph> morph(morphRef);
    if (!morph.target)
        return true;
    morphRef = (Morph *)0;
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<ObjectNode *> pending(0);
    ObjectNode *node = rootNode;
    while (node)
    {
        Multithreading::SynchSafePointer<Morph> &source = morph;
        ok &= node->ApplyMorph(source.Get(), 0, 2);
        for (ObjectNode **it = node->children.Begin(); it != node->children.End(); ++it)
            PushObjectNode(pending, *it);
        node = pending.PopFront();
    }
    rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    return ok;
}

// From src/Rendering/0x0054EE40_GraphicsStructures_Object_AddMorphTargets.cpp
// FUNCTION: 0x0054EE40
bool Object::AddMorphTargets(const ECBase::ECString *name, void *preset)
{
    typedef ECBase::ECDynArray<ECBase::ECString> ParameterArray;
    void *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    int existing = 1;
    if (morphRef.target == 0)
    {
        morphRef = new Morph(driver);
        morphRef.Get()->AddTargets(preset);
        existing = 0;
    }
    Morph *morph = morphRef.Get();
    _ReadWriteBarrier();
    morph->name = *name;
    morph = morphRef.Get();
    _ReadWriteBarrier();
    morph->partNames = *static_cast<const ParameterArray *>(preset);
    morph = morphRef.Get();
    morph->tintFileNames = static_cast<const ParameterArray *>(preset)[1];
    morphRef.Get()->ApplyMaterialParameters(preset);
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<ObjectNode *> queue(0);
    ObjectNode *node = rootNode;
    ObjectNode *head = 0;
    while (node)
    {
        node->blueprint->ApplyMorph(&morphRef, (char *)preset + 0x20, false);
        node->ApplyMorph(morphRef.Get(), 0, existing);
        if (*static_cast<ECBase::ECString *>(node->GetName()) ==
            *static_cast<const ECBase::ECString *>(GetHeadBaseNodeName()))
        {
            head = node;
        }
        else
        {
            for (ObjectNode **i = node->children.Begin(); i != node->children.End(); ++i)
                queue.push_back(*i);
        }
        node = queue.PopFront();
    }
    if (head)
    {
        ClearObjectNodeQueue(queue);
        for (ObjectNode **i = head->children.Begin(); i != head->children.End(); ++i)
            queue.push_back(*i);
        while ((node = queue.PopFront()) != 0)
        {
            node->blueprint->ApplyMorph(&morphRef, (char *)preset + 0x20, true);
            node->ApplyMorph(morphRef.Get(), 0, existing);
            for (ObjectNode **i = node->children.Begin(); i != node->children.End(); ++i)
                queue.push_back(*i);
        }
        rootNode->UpdateBindPose((void *)Math::Matrix4x4f::GetIdentity());
    }
    return true;
}

// FUNCTION: 0x0054F230
GraphicsStructures::Object::~Object()
{
    if (scene)
    {
        scene->RemoveObject(static_cast<Graphics::IBaseObject *>(this), 0);
        scene = 0;
    }
    ObjectUmbraProxy *p = static_cast<ObjectUmbraProxy *>(umbraProxy);
    if (p)
    {
        if (p->primaryObject)
        {
            operator delete(p->primaryRef->getUserPointer());
            p->primaryRef->release();
        }
        if (p->model)
        {
            p->model->release();
        }
        if (p->secondaryObject)
        {
            operator delete(p->secondaryRef->getUserPointer());
            p->secondaryRef->release();
        }
        operator delete(p);
    }
    umbraProxy = 0;
    if (animationTask)
    {
        delete animationTask;
        animationTask = 0;
    }
    if (boundsBox)
    {
        if (boundsBox->GetScene())
        {
            boundsBox->GetScene()->RemoveObject(static_cast<Graphics::IBaseObject *>(boundsBox), 0);
            boundsBox->SetScene(0);
        }
        delete boundsBox;
        boundsBox = 0;
    }
    if (unk254)
    {
        // The concrete type is unknown. Slot 0 is its scalar deleting destructor.
        typedef void *(__thiscall * DeletingDestructor)(void *, unsigned int);
        (*static_cast<DeletingDestructor **>(unk254))[0](unk254, 1);
        unk254 = 0;
    }
    if (triggerSubObject)
    {
        delete triggerSubObject;
        triggerSubObject = 0;
    }
    ReleaseDependencies();
    ClearDependents();
    RemoteMaterial *material = remoteMaterial;
    if (material)
    {
        delete material;
        remoteMaterial = 0;
    }
    CrustHookMap *crust = crustMap;
    if (crust)
    {
        crust->Tidy();
        operator delete(crust);
        crustMap = 0;
    }
    if (physicsObject)
    {
        delete physicsObject;
        physicsObject = 0;
    }
    if (rootNode)
    {
        delete rootNode;
        rootNode = 0;
    }
    blueprint = (ObjectBlueprint *)0;
    ClearAnimationArrays();
    animationTrees.DeleteAll(false);
    if (facialAnimationPlayer)
    {
        FacialAnimation::FacialAnimationManager *m = FacialAnimation::FacialAnimationManager::Get();
        m->DestroyPlayer(facialAnimationPlayer);
        facialAnimationPlayer = 0;
    }
    if (lightState)
    {
        GraphicsStructuresManager::Get()->ReleaseLightState(lightState);
        lightState = 0;
    }
    GraphicsStructuresManager *g = GraphicsStructuresManager::Get();
    g->UnregisterObject(static_cast<Graphics::IBaseObject *>(this));
}

// From
// src/Rendering/0x0054F5F0_GraphicsStructures_Object_SetSimulatableUserData.cpp
// FUNCTION: 0x0054F5F0
inline void GraphicsStructures::Object::SetSimulatableUserData(void *value)
{
    simulatableUserData = value;
}

// From
// src/Rendering/0x0054F600_GraphicsStructures_Object_GetSimulatableUserData.cpp
// FUNCTION: 0x0054F600
inline void *GraphicsStructures::Object::GetSimulatableUserData()
{
    return simulatableUserData;
}

// From src/Rendering/0x0054F610_GraphicsStructures_Object_GetScene.cpp
// FUNCTION: 0x0054F610
inline Graphics::ISceneInstance *GraphicsStructures::Object::GetScene()
{
    return scene;
}

// From src/Rendering/0x0054F620_GraphicsStructures_Object_SetScene.cpp
// FUNCTION: 0x0054F620
inline void GraphicsStructures::Object::SetScene(Graphics::ISceneInstance *scene)
{
    this->scene = scene;
}

// From src/Rendering/0x0054F630_GraphicsStructures_Object_IsInScene.cpp
// FUNCTION: 0x0054F630
inline bool GraphicsStructures::Object::IsInScene(void *scene)
{
    return scene == this->scene;
}

// From src/Rendering/0x0054F650_GraphicsStructures_Object_GetAnimatable.cpp
// FUNCTION: 0x0054F650
inline Graphics::IAnimatable *GraphicsStructures::Object::GetAnimatable()
{
    return this;
}

// From src/Rendering/0x0054F660_GraphicsStructures_Object_GetAnimationTask.cpp
// FUNCTION: 0x0054F660
inline Animation::AnimationTask *GraphicsStructures::Object::GetAnimationTask()
{
    return animationTask;
}

// From src/Rendering/0x0054F670_GraphicsStructures_Object_SetRoomIds.cpp
// FUNCTION: 0x0054F670
inline void GraphicsStructures::Object::SetRoomIds(int roomId1, int roomId2)
{
    this->roomId1 = roomId1;
    this->roomId2 = roomId2;
}

// From src/Rendering/0x0054F690_GraphicsStructures_Object_GetRoomIds.cpp
// FUNCTION: 0x0054F690
inline void GraphicsStructures::Object::GetRoomIds(int *roomId1, int *roomId2)
{
    *roomId1 = this->roomId1;
    *roomId2 = this->roomId2;
}

// From src/Rendering/0x0054F6B0_GraphicsStructures_Object_IsVisible.cpp
// FUNCTION: 0x0054F6B0
inline bool GraphicsStructures::Object::IsVisible()
{
    return (GetFlags() & 0x20) == 0x20;
}

// From
// src/Rendering/0x0054F6D0_GraphicsStructures_Object_SetApplyAnimationTrees.cpp
// FUNCTION: 0x0054F6D0
inline void GraphicsStructures::Object::SetApplyAnimationTrees(bool value)
{
    applyAnimationTrees = value;
}

// From src/Rendering/0x0054F6E0_GraphicsStructures_Object_SetByte_0xEF.cpp
// FUNCTION: 0x0054F6E0
inline void GraphicsStructures::Object::SetByte_0xEF(const unsigned char *value)
{
    flagEF = *value;
}

// From src/Rendering/0x0054F6F0_GraphicsStructures_Object_GetPlace.cpp
// FUNCTION: 0x0054F6F0
inline Math::Vector4f GraphicsStructures::Object::GetPlace()
{
    return place;
}

// From src/Rendering/0x0054F720_GraphicsStructures_Object_GetOrientation.cpp
// FUNCTION: 0x0054F720
inline Quaternion GraphicsStructures::Object::GetOrientation()
{
    return orientation;
}

// From src/Rendering/0x0054F760_GraphicsStructures_Object_GetByte_0xEF.cpp
// FUNCTION: 0x0054F760
inline unsigned char GraphicsStructures::Object::GetByte_0xEF()
{
    return flagEF;
}

// From src/Rendering/0x0054F770_GraphicsStructures_Object_AsSimulatable.cpp
// FUNCTION: 0x0054F770
inline Physics::ISimulatable *GraphicsStructures::Object::AsSimulatable()
{
    return this;
}

inline const Physics::ISimulatable *GraphicsStructures::Object::AsSimulatable() const
{
    return this;
}

// From src/Rendering/0x0054F780_GraphicsStructures_Object_AsRenderable.cpp
// FUNCTION: 0x0054F780
inline Graphics::IRenderable *GraphicsStructures::Object::AsRenderable()
{
    return this;
}

inline const Graphics::IRenderable *GraphicsStructures::Object::AsRenderable() const
{
    return this;
}

// From src/Rendering/0x0054F790_GraphicsStructures_Object_AsAnimatable.cpp
// FUNCTION: 0x0054F790
inline Graphics::IAnimatable *GraphicsStructures::Object::AsAnimatable()
{
    return this;
}

inline const Graphics::IAnimatable *GraphicsStructures::Object::AsAnimatable() const
{
    return this;
}

inline bool GraphicsStructures::Object::slot32()
{
    return isCrustEffect;
}

// From src/Rendering/0x0054F7A0_GraphicsStructures_Object_AsFaceAnimatable.cpp
// FUNCTION: 0x0054F7A0
inline FacialAnimation::IFaceAnimatable *GraphicsStructures::Object::AsFaceAnimatable()
{
    return this;
}

// FUNCTION: 0x0054F7B0
inline float GraphicsStructures::Object::GetScale()
{
    return scale;
}

// From
// src/Rendering/0x0054F7C0_GraphicsStructures_Object_SetAnimationScaleVector.cpp
// FUNCTION: 0x0054F7C0
inline void GraphicsStructures::Object::SetAnimationScaleVector(const Math::Vector4f *scale)
{
    __m128 v = *(const __m128 *)scale;
    *(__m128 *)&animationScale = v;
}

// From
// src/Rendering/0x0054F7E0_GraphicsStructures_Object_GetAnimationScaleVector.cpp
// FUNCTION: 0x0054F7E0
inline int *GraphicsStructures::Object::GetAnimationScaleVector()
{
    return (int *)(&animationScale);
}

// From
// src/Rendering/0x0054F7F0_GraphicsStructures_Object_GetMorphSafePointer.cpp
// FUNCTION: 0x0054F7F0
inline Multithreading::SynchSafePointer<GraphicsStructures::Morph> *GraphicsStructures::Object::GetMorphSafePointer()
{
    return &morphRef;
}

// From src/Rendering/0x0054F800_GraphicsStructures_Object_GetCrustMap.cpp
// FUNCTION: 0x0054F800
inline GraphicsStructures::CrustHookMap *GraphicsStructures::Object::GetCrustMap()
{
    return crustMap;
}

// FUNCTION: 0x0054F820
inline unsigned char GraphicsStructures::Object::slot33()
{
    return flag279;
}

// From src/Rendering/0x0054F830_GraphicsStructures_Object_SetAnimationSpeed.cpp
// FUNCTION: 0x0054F830
inline void GraphicsStructures::Object::SetAnimationSpeed(double speed)
{
    animationSpeed = speed;
}

// From
// src/Rendering/0x0054F840_GraphicsStructures_Object_GetFacialAnimationPlayer.cpp
// FUNCTION: 0x0054F840
inline FacialAnimation::FacialAnimationPlayer *GraphicsStructures::Object::GetFacialAnimationPlayer()
{
    return facialAnimationPlayer;
}

// From src/Rendering/0x0054F850_GraphicsStructures_Object_GetFlags.cpp
// FUNCTION: 0x0054F850
inline unsigned int GraphicsStructures::Object::GetFlags()
{
    return flags;
}

// From
// src/Rendering/0x0054F860_GraphicsStructures_Object_GetBoundsBoxInterface.cpp
// FUNCTION: 0x0054F860
inline void *GraphicsStructures::Object::GetBoundsBoxInterface()
{
    return static_cast<Graphics::IBaseObject *>(boundsBox);
}

// From src/Rendering/0x0054F880_GraphicsStructures_Object_HasRemoteMaterial.cpp
// FUNCTION: 0x0054F880
inline bool GraphicsStructures::Object::HasRemoteMaterial()
{
    return remoteMaterial != 0;
}

// The linker keeps this copy for Stub::GetAddress_0x5C; Graphics::MaterialPassTemp::GetState folds into it.
// FUNCTION: 0x0054F890
inline ECBase::ECDynArray<Graphics::IRenderableNode *> *GraphicsStructures::Object::GetRenderableNodes()
{
    return &renderableNodes;
}

// From
// src/Rendering/0x0054F8A0_GraphicsStructures_Object_SetTransformsDirty.cpp
// FUNCTION: 0x0054F8A0
inline void GraphicsStructures::Object::SetTransformsDirty(bool dirty)
{
    placeChanged = dirty;
    transformsPending = dirty;
}

// FUNCTION: 0x0054F8C0 [thunk]:GraphicsStructures::Object::GetPlace`adjustor{4}'

// FUNCTION: 0x0054F8D0 [thunk]:GraphicsStructures::Object::GetOrientation`adjustor{4}'

// FUNCTION: 0x0054F900 [thunk]:GraphicsStructures::Object::GetAnimatable`adjustor{8}'

// FUNCTION: 0x0054F930 [thunk]:GraphicsStructures::Object::GetWorldBoundingBoxCorners`adjustor{4}'

// From
// src/Rendering/0x0054F940_GraphicsStructures_Object_GetRenderableNodeCount.cpp
// FUNCTION: 0x0054F940
inline unsigned int GraphicsStructures::Object::GetRenderableNodeCount()
{
    return renderableNodes.InlineSize();
}

// FUNCTION: 0x0054F960 [thunk]:GraphicsStructures::Object::GetWorldBoundingSphere`adjustor{4}'

// From src/Rendering/0x0054F990_GraphicsStructures_Object_Object.cpp
// FUNCTION: 0x0054F990
GraphicsStructures::Object::Object(const ECBase::ECString &name, unsigned int a, unsigned int b,
                                   unsigned int groupsMask, bool flag)
    : modelName(name), unk30(a), unk34(b), groupsMask(groupsMask), groupsMaskPending(false), blueprint(0), parts(0),
      rootNode(0), scale(1.0f), renderableNodes(0), lightNodes(0), boneNodes(0), attachedObjects(0), emitters(0),
      physicsNodes(0), snapToPointNodes(0), usePointNodes(0), physicsNodesBuilt(false), snapToPointsBuilt(false),
      usePointsBuilt(false), headBaseNodeIndex(-1), trackedNode(0), transformsPending(true), forceUpdate(false),
      hasEmitterBindRules(false), place(0.0f, 0.0f, 0.0f, 1.0f), lastPlace(0.0f, 0.0f, 0.0f, 1.0f),
      orientation(0.0f, 0.0f, 0.0f, 1.0f), lastOrientation(0.0f, 0.0f, 0.0f, 1.0f), boundsMin(0.0f, 0.0f, 0.0f),
      boundsMax(0.0f, 0.0f, 0.0f), animationTrees(0), clipKeyCursors(0), trackRowsInUse(0), controllers(0),
      physicsObject(0), facialAnimationPlayer(0), unk1C4(0), exportValues(0), exportCopies(0), completedPhases(0),
      dependencies(0), blendNodes(0), overrideClips(0), additiveClips(0), boundingShapeObjects(0), triggerSubObject(0),
      simulatableUserData(0), boundsBox(0), unk254(0), room(0), scene(0), flags(0x4001), dependents(0), crustMap(0),
      isCrustEffect(false), flag279(0), morphRef(0), animationScale(1.0f, 1.0f, 1.0f), applyAnimationTrees(true),
      boundingSphereCenter(0.0f, 0.0f, 0.0f, 0.0f), boundingSphereRadius(0.0f), tintColor(0.0f, 0.0f, 0.0f, 0.0f),
      variationTint(1.0f, 1.0f, 1.0f, 1.0f), animationSpeed(1.0), soundMaterial(-1), remoteMaterial(0),
      appliedRemoteMaterial(0), hasAppliedRemoteMaterial(false), umbraProxy(0), roomId1(-1), roomId2(-1), lightState(0)
{
    animationTask = new Animation::AnimationTask(this);
    flags |= 0x80000;
    placeChanged = true;
    flagEF = true;
    if (flag)
    {
        flags |= 4;
    }
    else
    {
        GraphicsStructuresManager::Get()->RegisterObject(static_cast<Graphics::IBaseObject *>(this));
    }
}

// From src/Rendering/0x0054FE20_GraphicsStructures_Object_CreateCopy.cpp
// FUNCTION: 0x0054FE20
void *GraphicsStructures::Object::CreateCopy(void *arg)
{
    if (blueprint.target != 0)
    {
        Object *inst;
        {
            inst =
                blueprint.Get()->Instantiate(*(const ECBase::ECString *)arg, unk30, groupsMask, 0,
                                             ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
        }
        if (inst != 0)
        {
            Graphics::IBaseObject *b = inst;
            b->SetMorph(&morphRef, 0);
            return b;
        }
    }
    return 0;
}

// folded in the exe with Eclipse::IGraphicsInternal::GetCurrentScene (0x0052AE60)
void *GraphicsStructures::Object::slot26()
{
    return rootNode;
}

// folded in the exe with 0x004431A0
unsigned int GraphicsStructures::Object::slot31()
{
    return unk30;
}

// folded in the exe with Stub::SetDword_0x28 (0x0054F750)
void GraphicsStructures::Object::slot16(int value)
{
    unk30 = static_cast<unsigned int>(value);
}

// folded in the exe with Stub::GetAddress_0x68 (0x00439320)
void *GraphicsStructures::Object::slot45()
{
    return &lightNodes;
}

// folded in the exe with Stub::SetDword_0x28 (0x0054F750)
void GraphicsStructures::Object::vf1C(unsigned int value)
{
    unk34 = value;
}

// folded in the exe with G2DA::GetColumnCount (0x004ECF70)
unsigned int GraphicsStructures::Object::GetColumnCount()
{
    return groupsMask;
}

static inline void RefreshBoundsBox(GraphicsStructures::Object *self, Graphics::ISceneInstance *scene)
{
    self->ShowBoundsBox(true, scene);
}

static inline void ReadTrackedWorldTranslation(GraphicsStructures::ObjectNode *node, float *out)
{
    node->GetWorldTranslationXYZ(out);
}

static inline bool ClipTriggerSegmentToAABB(const Math::Vector4f *start, const Math::Vector4f *end,
                                            const Math::Vector4f *boxMin, const Math::Vector4f *boxMax)
{
    return Geometry::ClipSegmentToAABB(start, end, boxMin, boxMax, 0, 0);
}

static inline bool HasAttachedObjects(const ECBase::ECDynArray<GraphicsStructures::Object *> &objects)
{
    return objects.size() != 0;
}

static inline bool HasAnyAnimationTrees(const ECBase::ECDynArray<Animation::ModelAnimationTree *> &trees)
{
    return trees.size() > 0;
}

static inline void PushObjectNode(Core::ListQueue<GraphicsStructures::ObjectNode *> &queue,
                                  GraphicsStructures::ObjectNode *const &node)
{
    queue.push_back(node);
}

static inline void RemoveAnimationTreeAtSwap(ECBase::ECDynArray<Animation::ModelAnimationTree *> &trees,
                                             unsigned int index)
{
    trees.RemoveAtSwap(index);
}

const float GraphicsStructures::Object::s_triggerSegmentTolerance = 0.5f;
