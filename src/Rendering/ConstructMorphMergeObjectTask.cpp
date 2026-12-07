// Graphics structures tasks and resource management (0x00572810..0x0057B5A0).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Array.h"

namespace GraphicsStructures
{
template <> Array<Math::Vector4f>::Array(unsigned int initialCapacity);
template <> Array<Math::Vector4f>::~Array();
template <> void Array<Math::Vector4f>::SetCapacity(unsigned int n);
template <> Math::Vector4f &Array<Math::Vector4f>::operator[](unsigned int index);
} // namespace GraphicsStructures
#include "GraphicsStructures/ConstructObjectTask.h"
#include "GraphicsStructures/DependencyList.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "ECMemory/PoolScope.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "GraphicsStructures/ConstructMorphMergeObjectTask.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "IntLimits.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/IObjectNodeMesh.h"
#include <fstream>
#include <intrin.h>
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/ModelHierarchyReader.h"
#include "GraphicsStructures/PHYLoader.h"
#include "GraphicsStructures/MeshBuilderGFF.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "XMLParser2/IXMLParser.h"
#include "GraphicsStructures/ObjectParams.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Point4f.h"
#include "ChunkPool.h"
#include "Renderer/LightState.h"
#include <new>
#include "Multithreading/ScopedLock.h"
#include "Multithreading/ThreadManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include <string>
#include <vector>
#include "GraphicsStructures/LoadMorph.h"
#include <xmmintrin.h>
#include "Multithreading/SynchSafePointer.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsManager.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "D3DDriver/D3DBatch.h"
#include "Renderer/FrameBufferEffects.h"
#include <malloc.h>
#include "GraphicsStructures/PrimitiveMesh.h"
#include <dao_x87.h>
#include "Graphics/MaterialObjectManager.h"
#include <math.h>
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include <stddef.h>
#include "GraphicsStructures/LightmapRecord.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "XMLParser3000/ExpatParser.h"
#include "ECResMan.h"
#include "Gff4/StructReader.h"
#include "Math/Float4.h"
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/ShadowMaps/Partition.h"
#include "Geometry.h"
#include <limits>
#include "WideStringStream.h"

template <> inline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

namespace ECMemory
{
inline PoolScope::~PoolScope()
{
    PopPoolId(poolId);
}

} // namespace ECMemory

float g_triangulateInfinity = std::numeric_limits<float>::infinity();

ECBase::ECString DAT_00C31D8C(L".mor");

ECBase::ECString g_mmhExtension(L".mmh");

// Built at startup (0x00ACFA20; atexit destructor 0x00AD5F50).
static ECBase::ECString s_mshExtension(L".msh");

ECBase::ECString g_xmlExtension(L".xml");

// Built at startup (0x00ACFA60; atexit destructor 0x00AD5F70).
static ECBase::ECString s_phyExtension(L".phy");

GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::GraphicsStructuresManager::s_instance = 0;

// FUNCTION: 0x00ACFA20 `dynamic initializer for 's_mshExtension''
// FUNCTION: 0x00AD5F50 `dynamic atexit destructor for 's_mshExtension''
// FUNCTION: 0x00ACFA60 `dynamic initializer for 's_phyExtension''
// FUNCTION: 0x00AD5F70 `dynamic atexit destructor for 's_phyExtension''

// WStringMap<Gff4::FlatRef> is destroyed out of line.
template <> WStringMap<Gff4::FlatRef>::~WStringMap();

extern Eclipse::IGraphicsInternal *g_graphics;

namespace ECMemory
{
unsigned int __cdecl GetCurrentPoolId();

}

template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

template <> GraphicsStructures::Array<Math::Point4f>::~Array() throw();

template <> GraphicsStructures::Array<Math::Vector4f>::~Array() throw();

namespace GraphicsStructures
{
void *CreatePolygonPrimitive(void *points, unsigned int count, void *corners, unsigned int cornerCount, int a, int b);

void TriangulatePolygon(ECBase::ECDynArray<unsigned int> *indices, Array<Math::Vector4f> *points,
                        Array<Math::Vector4f> *out);

Graphics::Batch *CreateSphereDeviceMesh(const Math::Vector4f *centre, float radius, int segments);

void __cdecl ApplyLightmapsOrTextureVariant(void *object, void *lightmaps, void *variant);

Graphics::Batch *__cdecl CreateBoxDeviceMesh(void *volatile corner0, void *corner1);

} // namespace GraphicsStructures

inline Resources::~Resources()
{
    Release();
}

extern ECBase::ECString g_emptyString;

extern const unsigned int DAT_00AF046C;

extern unsigned char g_vfxModelLoadInProgress;

namespace XMLParser2
{
IXMLParser *CreateXMLParser(void *buffer, unsigned int length);

void DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2

#pragma intrinsic(_ReadWriteBarrier)

extern int g_primitiveSegments;

extern Graphics::GraphicsDriver *g_primitiveGraphicsDriver;

extern bool g_primitiveMaterialNoD;

extern bool g_primitiveMaterialW;

inline void *operator new(size_t, Math::VectorUA4f *destination) throw()
{
    return destination;
}

extern Math::VectorUA4f g_primitiveColor;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveBoxMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveConeMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCylinderMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCapsuleMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveSphereMesh;

extern Graphics::RenderStream *g_primitiveSphereVertexBuffer;

extern Graphics::RenderStream *g_primitiveBoxVertexBuffer;

extern Graphics::RenderStream *g_primitiveSphereIndexBuffer;

extern Graphics::RenderStream *g_primitiveBoxIndexBuffer;

extern int g_primitiveDebugScene;

extern bool g_primitiveMaterialText;

extern float g_primitiveAlpha;

namespace GraphicsStructures
{
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint *, const ECBase::ECString &);

void __cdecl AddNodeTreeRenderFlags(ObjectNode *, unsigned int);

void __cdecl SetColor(Graphics::IBaseObject *, void *);

void __cdecl SetPrimitiveMaterial(Graphics::IBaseObject *, bool, bool);

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateBoxMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateConeMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCylinderMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCapsuleMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateSphereMesh();

__declspec(noalias) void __cdecl BuildSphereMesh(const Math::Vector4f *, float, int, float **, int *, unsigned short **,
                                                 int *);

extern unsigned short s_frameStamp; // 0x00BF8510 (a word: UpdateBonePalette 0x0055B180 reads it with movzx)

} // namespace GraphicsStructures

namespace Physics
{
RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *halfExtents, const Vector3f *position,
                                                 const Math::VectorUA4f *rotation);

}

// Round each scaled coordinate to float before passing it to the physics
// prototype.
static __forceinline Vector3f HalfOf(__m128 v)
{
    float *p = (float *)&v;
    float a = p[0] * 0.5;
    float b = p[1] * 0.5;
    float c = p[2] * 0.5;
    Vector3f r;
    r.x = a;
    r.y = b;
    r.z = c;
    return r;
}

static __forceinline void __fastcall SetShapeOwner(Physics::ShapePrototype *shape, int owner)
{
    shape->collisionMask = owner;
}

struct ShapeRange
{
    Physics::ShapePrototype **first;
    Physics::ShapePrototype **last;
};

static __forceinline ShapeRange GetShapes(ECBase::ECDynArray<Physics::ShapePrototype *> *shapes)
{
    Physics::ShapePrototype **first;
    Physics::ShapePrototype **last;
    shapes->GetRange(&first, &last);
    ShapeRange result = {first, last};
    return result;
}

namespace GraphicsStructures
{
extern int s_primitiveTopologies[7];

extern float s_primitivePointSize;

} // namespace GraphicsStructures

// the vector's first element or 0, with the checked iterator's tests inline
// (the exe's code)
template <class V> __forceinline typename V::value_type *PrimitiveData(V *v)
{
    if (v->size() > 0)
        return &*v->begin();
    return 0;
}

template __declspec(noinline) void std::vector<unsigned>::resize(unsigned);

namespace GraphicsStructures
{
void __cdecl BuildCircleVertices(const float *, float, int, float *);

}

namespace ECMemory
{
unsigned int GetCurrentPoolId();

}

template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);

namespace
{
typedef ChunkPool<Renderer::LightState> StdLayoutClass0;

typedef char StdOffset0_items[offsetof(StdLayoutClass0, chunks) == 0x0 ? 1 : -1];

typedef char StdOffset0_freeList[offsetof(StdLayoutClass0, records) == 0x10 ? 1 : -1];

typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, usedCount) == 0x20 ? 1 : -1];

typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x24 ? 1 : -1];

} // namespace

// FUNCTION: 0x00572810 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong
template <> void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong()
{
    if (weak == true)
    {
        GraphicsStructures::Morph *t = target;
        weak = false;
        if (t != 0)
        {
            t->AcquireStrong();
        }
    }
}

// From
// src/Rendering/0x00572C40_GraphicsStructures_ConstructObjectTask_Execute.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x00572830
template <> void Array<Vector3f>::PushBack(const Vector3f &value)
{
    if (size == capacity)
    {
        unsigned int cap = capacity;
        double next;
        if (cap != 0)
        {
            float count = static_cast<float>(cap);
            next = count * 1.414f;
        }
        else
        {
            next = 16.0;
        }
        SetCapacity(static_cast<unsigned int>(next));
    }
    Vector3f *slot = data + size;
    ++size;
    slot->simd = value.simd;
}

// FUNCTION: 0x005728C0
template <> Array<Math::Point4f> &Array<Math::Point4f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    memcpy((void *)(data = new Math::Point4f[other.capacity]), other.data, size * sizeof(*data));
    return *this;
}

// FUNCTION: 0x00572980
template <> void Array<Math::Point4f>::SetCapacity(unsigned int n)
{
    Math::Point4f *old = data;
    capacity = n;
    data = new Math::Point4f[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        Math::Point4f *dest = &data[i];
        Math::Point4f *source = &old[i];
        if (dest != source)
        {
            *dest = *source;
        }
    }
    if (old != 0)
    {
        ::operator delete(old);
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00572A50 Multithreading::Task::~Task

// FUNCTION: 0x00572A60
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask() : GraphicsStructures::ConstructTask()
{
    mergePartNames = 0;
}

// FUNCTION: 0x00572AD0
GraphicsStructures::ConstructCrustObjectTask::ConstructCrustObjectTask() : GraphicsStructures::ConstructTask()
{
}

// The original destructor omits the vftable store; keep constructor emission
// above.

namespace GraphicsStructures
{
class __declspec(novtable) ConstructCrustObjectTask;

}

// FUNCTION: 0x00572B40
GraphicsStructures::ConstructCrustObjectTask::~ConstructCrustObjectTask()
{
}

// FUNCTION: 0x00572C40
int GraphicsStructures::ConstructObjectTask::Execute(float timeout)
{
    ECMemory::PoolScope scope(unkB0);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructuresManager::Get();
    constructedObject = mgr->CreateObjectDirect(&unk20, &unk20.name2, unkAC, unkB0, unk20.objectId, unk20.detailParam,
                                                unk20.groupsMask, &unk20.word, &unk20.pool, &unk20.meshes);
    Multithreading::SynchSafeDeleteQueue *q2 = Multithreading::SynchSafeDeleteQueue::Get();
    q2->drainMutex.Unlock();
    if (unk1C != 0)
    {
        ((Multithreading::Event *)unk1C)->Set();
    }
    return 3;
}

// From
// src/Rendering/0x00572D10_GraphicsStructures_ConstructLightmapForExistingModelTask_Execute.cpp
// FUNCTION: 0x00572D10
int GraphicsStructures::ConstructLightmapForExistingModelTask::Execute(float timeout)
{
    ECMemory::PoolScope scope(unkB0);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    mgr->ApplyLightmapToExistingModel(constructedObject, &unk20, unkAC, unkB0);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Unlock();
    if (unk1C != 0)
    {
        ((Multithreading::Event *)unk1C)->Set();
    }
    return 3;
}

// From
// src/Rendering/0x00572DC0_GraphicsStructures_ConstructMorphMergeObjectTask_Execute.cpp
// FUNCTION: 0x00572DC0
int GraphicsStructures::ConstructMorphMergeObjectTask::Execute(float timeout)
{
    ECMemory::PoolScope scope(field5C);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructuresManager *mgr = GraphicsStructuresManager::Get();
    constructedObject = mgr->CreateMergeObjectDirect(field20, &field30, field58, field5C, field4C, field50, field54);
    static_cast<MorphObject *>(constructedObject)->Slot49(&field24, field2C);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Unlock();
    if (field1C != 0)
    {
        field1C->Set();
    }
    return 3;
}

// From
// src/Rendering/0x00572E90_GraphicsStructures_ConstructMergeObjectTask_Execute.cpp
// FUNCTION: 0x00572E90
int GraphicsStructures::ConstructMergeObjectTask::Execute(float timeout)
{
    ECMemory::PoolScope scope(memoryPoolId);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    constructedObject =
        mgr->CreateMergeObjectDirect(mergePartNames, &name, unk4C, memoryPoolId, unk40, unk44, groupsMask);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Unlock();
    if (completionEvent != 0)
    {
        completionEvent->Set();
    }
    return 3;
}

// From
// src/Rendering/0x00572F50_GraphicsStructures_ConstructCrustObjectTask_Execute.cpp
// FUNCTION: 0x00572F50
int GraphicsStructures::ConstructCrustObjectTask::Execute(float timeout)
{
    ECMemory::PoolScope pool(this->poolId);
    Multithreading::SynchSafeDeleteQueue *q0 = Multithreading::SynchSafeDeleteQueue::Get();
    q0->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    this->constructedObject =
        mgr->CreateCrustObjectDirect(&this->first, &this->second, this->crustTarget, this->maxLimit, this->poolId,
                                     this->paramA, this->paramB, this->groupsMask);
    Multithreading::SynchSafeDeleteQueue *q1 = Multithreading::SynchSafeDeleteQueue::Get();
    q1->drainMutex.Unlock();
    if (this->doneEvent != 0)
        this->doneEvent->Set();
    return 3;
}

// From
// src/Rendering/0x00573010_GraphicsStructures_GraphicsStructuresManager_GetUnitSphereDeviceMesh.cpp
// FUNCTION: 0x00573010
void *GraphicsStructures::GraphicsStructuresManager::GetUnitSphereDeviceMesh()
{
    if (unitSphereDeviceMesh == 0)
    {
        Math::Vector4f centre;
        centre.x = 0.0f;
        centre.y = 0.0f;
        centre.z = 0.0f;
        unitSphereDeviceMesh = GraphicsStructures::CreateSphereDeviceMesh(&centre, 1.0f, 8);
    }
    return unitSphereDeviceMesh;
}

// FUNCTION: 0x00573060
void *GraphicsStructures::GraphicsStructuresManager::GetUnitBoxDeviceMesh()
{
    if (unitBoxDeviceMesh == 0)
    {
        Math::Vector4f lo;
        Math::Vector4f hi;
        lo.x = -0.5f;
        lo.y = -0.5f;
        lo.z = -0.5f;
        hi.x = 0.5f;
        hi.y = 0.5f;
        hi.z = 0.5f;
        unitBoxDeviceMesh = GraphicsStructures::CreateBoxDeviceMesh(&lo, &hi);
    }
    return unitBoxDeviceMesh;
}

namespace GraphicsStructures
{
struct SphereCount
{
    int value;
};

static __forceinline SphereCount SphereDoubleCount(int count)
{
    SphereCount result = {count * 2};
    return result;
}

void __cdecl SetNodeTreeFloatParameter(ObjectNode *node, const ECBase::ECString &name, float value);

void __cdecl SetNodeTreeParameter(ObjectNode *node, void *name, void *value);

static __forceinline void SetNamedFloat(const ECBase::ECString &name, Graphics::IBaseObject *object, float value)
{
    Object *owner = static_cast<Object *>(object);
    ObjectNode *node = owner->rootNode;
    SetNodeTreeFloatParameter(node, name, value);
}

static __forceinline void SetNamedParameter(const ECBase::ECString &name, Graphics::IBaseObject *object, void *value)
{
    Object *owner = static_cast<Object *>(object);
    SetNodeTreeParameter(owner->rootNode, const_cast<ECBase::ECString *>(&name), value);
}

static __forceinline unsigned int PackColorComponents(float a, float r, float g, float b)
{
    int ia = DAO_FloatToInt(a);
    int ir = DAO_FloatToInt(r);
    int ig = DAO_FloatToInt(g);
    int ib = DAO_FloatToInt(b);
    return ((((ir & 0xff) | (ia << 8)) << 8 | (ig & 0xff)) << 8) | (ib & 0xff);
}

#pragma optimize("y", off)
#pragma optimize("y", on)

} // namespace GraphicsStructures

static __forceinline bool LightmapRecordsEmpty(const std::vector<GraphicsStructures::LightmapRecord> *v)
{
    __pragma(inline_depth(0)) bool b = v->empty();
    __pragma(inline_depth()) return b;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00573220
template <> Array<Math::Point4f>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x00573380
void ApplyLightmapsOrTextureVariant(void *object, void *lightmaps, void *variant)
{
    Graphics::IBaseObject *target = static_cast<Graphics::IBaseObject *>(object);
    ECBase::ECDynArray<LightmapRecord> *records = static_cast<ECBase::ECDynArray<LightmapRecord> *>(lightmaps);
    if (records && !LightmapRecordsEmpty(records))
    {
        target->ApplyLightmapRecords(records);
        return;
    }
    ECBase::ECString *name = static_cast<ECBase::ECString *>(variant);
    if (!name->empty())
        target->SetTextureVariant(name);
}

} // namespace GraphicsStructures

static __forceinline bool MorphParseSucceeded(bool value)
{
    return value != __noop();
}

// From src/Rendering/0x005733C0_GraphicsStructures_GraphicsStructuresManager_CreateCrustObject.cpp
// FUNCTION: 0x005733C0
void *GraphicsStructures::GraphicsStructuresManager::CreateCrustObject(void *name, void *name2, int a3, int a4, int a5,
                                                                       int a6)
{
    Graphics::IBaseObject *target = reinterpret_cast<Graphics::IBaseObject *>(a3);
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
    {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructCrustObjectTask s_task;
        s_doneEvent.Reset();
        s_task.SetParameters(&s_doneEvent, *static_cast<const ECBase::ECString *>(name),
                             *static_cast<const ECBase::ECString *>(name2), target, GetMaxInt(),
                             ECMemory::GetCurrentPoolId(), a4, a5, a6);
        static_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->QueueTask(&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return s_task.constructedObject;
    }
    return CreateCrustObjectDirect(name, name2, target, GetMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
}

// The legacy signature uses an opaque global type. The implementation uses the engine class.
class ObjectNode;

namespace GraphicsStructures
{
bool __stdcall ReadNodeBoundingBox(Gff4::StructReader *reader, Multithreading::SynchSafePointer< ::ObjectNode> nodePtr);

}

#pragma auto_inline(on)

namespace Renderer
{
void *__cdecl CreateFrameBufferResource(const wchar_t *, int);

namespace ShadowMaps
{
extern Partition *s_partitions;

extern int s_partitionCount;

extern FrameBufferEffect *s_effect;

extern FBRenderTargetResource *s_temporaryTarget;

extern int s_mapSize;

extern int s_mapFormat;

extern PartitionDescription *s_partitionDescriptions;

} // namespace ShadowMaps

} // namespace Renderer

static __forceinline ECBase::ECString *EffectName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// From
// src/Rendering/0x00573880_GraphicsStructures_GraphicsStructuresManager_ApplyLightmapToExistingModel.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x005735F0
template <> void Array<Array<Math::Point4f> >::SetCapacity(unsigned int n)
{
    Array<Math::Point4f> *old = data;
    capacity = n;
    data = new Array<Math::Point4f>[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        data[i] = old[i];
    }
    if (old != 0)
    {
        delete[] old;
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00573880
void GraphicsStructures::GraphicsStructuresManager::ApplyLightmapToExistingModel(void *object, void *block, int a3,
                                                                                 int pool)
{
    ECMemory::PoolScope scope(pool);
    ObjectParams *params = static_cast<ObjectParams *>(block);
    ::GraphicsStructures::ApplyLightmapsOrTextureVariant(object, &params->meshes, &params->pool);
}

// FUNCTION: 0x005738F0
void *GraphicsStructures::GraphicsStructuresManager::FindByName(void *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int count = objects.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (((ECBase::ECString *)reinterpret_cast<Graphics::IBaseObject *>(*objects.GetOrDefault(i))->slot02())
                ->EqualsNoCase(*(ECBase::ECString *)name))
        {
            return (void *)*objects.GetOrDefault(i);
        }
    }
    return 0;
}

// FUNCTION: 0x00573A00
void GraphicsStructures::GraphicsStructuresManager::GetMemoryFootprint(int *total, int *other)
{
    int systemBytes;
    int videoBytes;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    *total = 0;
    *other = 0;
    *total += 0xf4;
    {
        int count = meshes.InlineSize();
        for (int i = 0; i < count; ++i)
        {
            if (meshes[i].target)
            {
                meshes[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
    {
        int count = objectBlueprints.InlineSize();
        for (int i = 0; i < count; ++i)
        {
            if (objectBlueprints[i].target)
            {
                objectBlueprints[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
    {
        int count = morphs.InlineSize();
        for (int i = 0; i < count; ++i)
        {
            if (morphs[i].target)
            {
                morphs[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
    {
        int count = objects.InlineSize();
        for (int i = 0; i < count; ++i)
        {
            if (objects[i])
            {
                reinterpret_cast<Graphics::IBaseObject *>(objects[i])->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
}

// From src/Rendering/0x00574DD0_Renderer_LightStatePool_Release.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x00573F20
template <> Array<Array<Math::Point4f> >::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}
} // namespace GraphicsStructures

// FUNCTION: 0x00574CB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh>>::Back
// FUNCTION: 0x00574D10 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph>>::Back
// FUNCTION: 0x00574D70 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::Back

// FUNCTION: 0x00574DD0
template <> void ChunkPool<Renderer::LightState>::Release(Renderer::LightState **item)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*item);
    if (idx == 0xffffffff)
        return;
    if (idx >= usedCount)
        return;
    (*item)->Teardown();
    --usedCount;
    Renderer::LightState **src = &records[usedCount];
    Renderer::LightState **dst = &records[idx];
    *dst = *src;
    src = &records[usedCount];
    *src = *item;
    *item = 0;
}

// FUNCTION: 0x00574EF0
template <> void ChunkPool<Renderer::LightState>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            Renderer::LightState **ref;
            if (i < records.InlineSize())
            {
                ref = records.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<Renderer::LightState *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

// FUNCTION: 0x00575110
void GraphicsStructures::GraphicsStructuresManager::ReleaseDeviceResources()
{
    Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
    if (unitSphereDeviceMesh != 0)
    {
        drv->DestroyBatch((Graphics::Batch *)unitSphereDeviceMesh);
        unitSphereDeviceMesh = 0;
    }
    if (unitBoxDeviceMesh != 0)
    {
        drv->DestroyBatch((Graphics::Batch *)unitBoxDeviceMesh);
        unitBoxDeviceMesh = 0;
    }
    lightStatePool.ReleaseAll();
}

// FUNCTION: 0x00575170
void *GraphicsStructures::GraphicsStructuresManager::CreateMergeObjectWithMorph(void *name, int a, int b, int c, int d)
{
    if (static_cast<const ECBase::ECString *>(name)->empty())
    {
        return 0;
    }
    Multithreading::SynchSafePointer<Morph> morph = GetMorph(name);
    if (morph.target == 0)
    {
        return 0;
    }
    Morph *data = morph.Get();
    Graphics::IBaseObject *p = static_cast<Graphics::IBaseObject *>(
        CreateMergeObject(&data->partNames, *reinterpret_cast<const ECBase::ECString *>(a), b, c, d));
    if (p != 0)
    {
        p->SetMorph(&morph, 0);
    }
    return p;
}

// FUNCTION: 0x00575250
void GraphicsStructures::GraphicsStructuresManager::UnregisterObject(void *object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    objects.RemoveValue(*reinterpret_cast<Object **>(&object));
}

// FUNCTION: 0x005752D0
void GraphicsStructures::GraphicsStructuresManager::ReleaseLightState(void *lightState)
{
    lightStatePool.Release(reinterpret_cast<Renderer::LightState **>(&lightState));
}

static __forceinline void LoadDependencies(GraphicsStructures::DependencyList &dependencies,
                                           const ECBase::ECString &file)
{
    dependencies.Load(&file);
}

// From src/Rendering/0x00575560_Renderer_LightStatePool_LightStatePool.cpp
// FUNCTION: 0x00575560
template <> ChunkPool<Renderer::LightState>::~ChunkPool()
{
    ReleaseAll();
    for (unsigned int i = 0; i < chunks.size(); ++i)
    {
        ::operator delete(chunks[i]);
    }
}

// The lightmap atlas array's vector destructor: out of line, called from
// ObjectParams' destructor (which only declares this specialization).
// FUNCTION: 0x00575740 std::vector<MeshLightmapRecord>::~vector
template __declspec(noinline) std::vector<MeshLightmapRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader()
{
}

// FUNCTION: 0x00576A60
GraphicsStructures::ObjectParams::~ObjectParams()
{
}

// FUNCTION: 0x00576AE0
GraphicsStructures::ConstructObjectTask::~ConstructObjectTask()
{
}

// FUNCTION: 0x00576B60
GraphicsStructures::ConstructMergeObjectTask::~ConstructMergeObjectTask()
{
    if (mergePartNames != 0)
    {
        delete static_cast<std::vector<ECBase::ECString> *>(mergePartNames);
        mergePartNames = 0;
    }
}

// FUNCTION: 0x00576E90 GraphicsStructures::ObjectParams::ObjectParams
// FUNCTION: 0x00576F40 GraphicsStructures::ObjectParams::operator=
template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);

namespace GraphicsStructures
{
Graphics::IBaseObject *__cdecl CreatePolygonPrimitive(const Vector3f *lines, unsigned int lineCount,
                                                      const Vector3f *triangles, int triangleCount,
                                                      const Math::Vector4f *triangleColor,
                                                      const Math::Vector4f *lineColor);

void __cdecl TriangulatePolygon(ECBase::ECDynArray<unsigned int> *__restrict indices,
                                Array<Math::Vector4f> *__restrict points, Array<Math::Vector4f> *__restrict out);
} // namespace GraphicsStructures

Math::VectorUA4f g_primitiveColor(Math::VectorUA4f::Uninitialized);

// FUNCTION: 0x00576FA0
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask(
    void *event, const ECBase::ECDynArray<ECBase::ECString> &partNames, const ECBase::ECString &nameArg, int limit,
    int pool, int w0, int w1, int w2)
    : GraphicsStructures::ConstructTask(), completionEvent(static_cast<Multithreading::Event *>(event)),
      mergePartNames(0), name(nameArg)
{
    unk40 = w0;
    unk44 = w1;
    groupsMask = w2;
    unk4C = limit;
    memoryPoolId = pool;
    mergePartNames = new ECBase::ECDynArray<ECBase::ECString>(partNames);
}

// From
// src/Rendering/0x00577070_GraphicsStructures_ConstructMergeObjectTask_Reset.cpp
// FUNCTION: 0x00577070
void GraphicsStructures::ConstructMergeObjectTask::Reset(void *event,
                                                         const ECBase::ECDynArray<ECBase::ECString> &partNames,
                                                         const ECBase::ECString &nameArg, int limit, int pool, int w0,
                                                         int w1, int w2)
{
    completionEvent = static_cast<Multithreading::Event *>(event);
    if (mergePartNames != 0)
    {
        delete static_cast<std::vector<ECBase::ECString> *>(mergePartNames);
        mergePartNames = 0;
    }
    mergePartNames = new ECBase::ECDynArray<ECBase::ECString>(partNames);
    name = nameArg;
    unk4C = limit;
    memoryPoolId = pool;
    unk40 = w0;
    unk44 = w1;
    groupsMask = w2;
}

// FUNCTION: 0x00577140
GraphicsStructures::DependencyList::~DependencyList()
{
}

// FUNCTION: 0x005771B0
void *GraphicsStructures::GraphicsStructuresManager::CreateMergeObject(void *a, const ECBase::ECString &name, int c,
                                                                       int d, int e)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
    {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructMergeObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, *(const ECBase::ECDynArray<ECBase::ECString> *)a, name, GetMaxInt(),
                     ECMemory::GetCurrentPoolId(), c, d, e);
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task *)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void *)s_task.constructedObject;
    }
    return this->CreateMergeObjectDirect(a, (void *)&name, GetMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
}

// From
// src/Rendering/0x005774A0_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x005774A0
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void *event, void *params, int word, int pool)
    : ConstructTask(), unk1C(event), unk20(*(const ObjectParams *)params)
{
    unkAC = word;
    unkB0 = pool;
}

// From
// src/Rendering/0x00577520_GraphicsStructures_ConstructObjectTask_Reset.cpp
// FUNCTION: 0x00577520
void GraphicsStructures::ConstructObjectTask::Reset(void *event, void *params, int word, int pool)
{
    unk1C = event;
    unkAC = word;
    unkB0 = pool;
    unk20.operator=(*(const ObjectParams *)params);
}

// From
// src/Rendering/0x00577550_GraphicsStructures_ConstructLightmapForExistingModelTask_ConstructLightmapForExi.cpp
// FUNCTION: 0x00577550
GraphicsStructures::ConstructLightmapForExistingModelTask::ConstructLightmapForExistingModelTask(void *existingObject,
                                                                                                 void *event,
                                                                                                 void *params, int word,
                                                                                                 int pool)
    : GraphicsStructures::ConstructObjectTask(existingObject, event, word, pool)
{
    this->params = params;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005775C0
void __cdecl TriangulatePolygon(ECBase::ECDynArray<unsigned int> *__restrict indices,
                                Array<Math::Vector4f> *__restrict points, Array<Math::Vector4f> *__restrict out)
{
    std::vector<unsigned>::size_type (std::vector<unsigned>::*getSize)() const = &std::vector<unsigned>::size;
    // Clip the leftmost ear, splitting the polygon if another vertex projects inside it.
    while ((indices->*getSize)() > 2)
    {
        unsigned int earPosition = -1;
        float minX = g_triangulateInfinity;
        for (unsigned int i = 0; i < indices->size(); ++i)
        {
            unsigned int index = (*indices)[i];
            if ((*points)[index].x < minX)
            {
                minX = (*points)[index].x;
                earPosition = i;
            }
        }

        // Keep the independent wraparound size queries emitted by VC8.
        unsigned int before = ((indices->*getSize)() + earPosition - 1) % (indices->*getSize)();
        unsigned int after = ((indices->*getSize)() + earPosition + 1) % (indices->*getSize)();
        unsigned int firstVertex = (*indices)[before];
        unsigned int currentVertex = (*indices)[earPosition];
        unsigned int lastVertex = (*indices)[after];

        Array<Math::Vector4f> triangle(0);
        triangle.PushBack((*points)[firstVertex]);
        triangle.PushBack((*points)[currentVertex]);
        triangle.PushBack((*points)[lastVertex]);

        float minZ = g_triangulateInfinity;
        float maxZ = -g_triangulateInfinity;
        const Array<Math::Vector4f> &corners = triangle;
        for (unsigned int j = 0; j < corners.size; ++j)
        {
            if (minZ > corners[j].z)
                minZ = corners[j].z - 10.0;
            if (maxZ < corners[j].z)
                maxZ = corners[j].z + 10.0;
        }

        minX = g_triangulateInfinity;
        int interiorPosition = -1;
        for (unsigned int k = 0; k < indices->size(); ++k)
        {
            unsigned int index = (*indices)[k];
            if (index != firstVertex && index != currentVertex && index != lastVertex)
            {
                Math::Vector4f upper, lower, normal;
                Math::Vector4f *point = &(*points)[index];
                upper.x = point->x;
                upper.y = point->y;
                upper.z = point->z;
                point = &(*points)[index];
                lower.x = point->x;
                lower.y = point->y;
                upper.z = maxZ;
                lower.z = minZ;
                normal.x = 0;
                normal.y = 0;
                normal.z = 0;
                // The lower endpoint also receives the intersection point.
                if (Geometry::SegmentIntersectsPolygon(&triangle[0], 3, &upper, &lower, &lower, &normal) &&
                    upper.x < minX)
                {
                    minX = upper.x;
                    interiorPosition = k;
                }
            }
        }

        int splitVertex = -1;
        if (interiorPosition >= 0)
        {
            firstVertex = (*indices)[interiorPosition];

            if (earPosition == indices->size() - 1)
            {
                const unsigned replacement = firstVertex;
                indices->push_back(replacement);
            }
            else
            {
                const unsigned replacement = firstVertex;
                indices->InsertAt(replacement, earPosition + 1);
                splitVertex = firstVertex;
            }
        }
        else
        {
            indices->RemoveAt(earPosition);
        }
        out->PushBack((*points)[firstVertex]);
        out->PushBack((*points)[currentVertex]);
        out->PushBack((*points)[lastVertex]);

        if (splitVertex >= 0)
        {
            for (unsigned int i = 0; i < indices->size(); ++i)
            {
                if ((*indices)[i] == static_cast<unsigned int>(splitVertex))
                {
                    ECBase::ECDynArray<unsigned int> subpolygon(0);
                    unsigned int cutPosition = i + 1;
                    unsigned int vertex;
                    do
                    {
                        vertex = (*indices)[cutPosition];
                        subpolygon.push_back(vertex);
                        indices->RemoveAt(cutPosition);
                    } while (vertex != static_cast<unsigned int>(splitVertex));
                    TriangulatePolygon(&subpolygon, points, out);
                    break;
                }
            }
        }
    }
}

} // namespace GraphicsStructures

template <class T> static __forceinline int PtrAsInt(T *p)
{
    return reinterpret_cast<int>(p);
}

// FUNCTION: 0x00577B70
void GraphicsStructures::GraphicsStructuresManager::ExportObjectMeshXml(void *modelName, void *dir, void *name)
{
    Array<Math::Point4f> a0(0);
    Array<Math::Point4f> a1(0);
    Array<Math::Point4f> a2(0);
    Array<Math::Point4f> a3(0);
    Array<Array<Math::Point4f> > a4(0);
    ECBase::ECDynArray<unsigned int> indices(0);
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    dev->LoadMeshFromXFile(PtrAsInt(modelName), PtrAsInt(&a0), PtrAsInt(&a1), PtrAsInt(&a2), PtrAsInt(&a3),
                           PtrAsInt(&a4), PtrAsInt(&indices));
    void *stream =
        OpenMeshXml(*static_cast<const ECBase::ECString *>(dir), *static_cast<const ECBase::ECString *>(name));
    WriteMeshGroupXml(stream, name, &a0, &a1, &a2, &a3, &a4, &indices);
    CloseMeshXml(stream);
}

// From src/Rendering/0x00577FC0_Renderer_LightStatePool_Grow.cpp
// FUNCTION: 0x00577FC0
template <> bool ChunkPool<Renderer::LightState>::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    Renderer::LightStateOwner *p = (Renderer::LightStateOwner *)::operator new(n * sizeof(Renderer::LightStateOwner));
    if (!p)
        return false;
    chunks.push_back(p);
    unsigned int used = records.InlineSize();
    records.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, ++p)
        records[used + i] = p;
    return true;
}

// From src/Rendering/0x00578080_Renderer_LightStatePool_Acquire.cpp
// FUNCTION: 0x00578080
template <> Renderer::LightState *ChunkPool<Renderer::LightState>::Acquire()
{
    Renderer::LightState *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.InlineSize();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = records[idx];
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(Renderer::LightState **)records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// FUNCTION: 0x00578170
GraphicsStructures::ObjectParams::ObjectParams() : objectId(-1), detailParam(-1), groupsMask(0), meshes(0)
{
}

// From
// src/Rendering/0x00578200_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00578200
GraphicsStructures::ConstructObjectTask::ConstructObjectTask()
{
}

// From
// src/Rendering/0x00578260_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00578260
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void *event, void *name, void *name2, int a, int b, int c,
                                                             void *name3, void *variant, int word, int pool)
    : ConstructTask(), unk1C(event)
{
    unkAC = a;
    unkB0 = b;
    unk20.name = *(ECBase::ECString *)name;
    unk20.name2 = *(ECBase::ECString *)name2;
    unk20.objectId = c;
    unk20.detailParam = (int)name3;
    unk20.groupsMask = (int)variant;
    unk20.word = *(ECBase::ECString *)word;
    unk20.pool = *(ECBase::ECString *)pool;
    unk20.meshes.Clear(false);
}

// FUNCTION: 0x00578340
void *GraphicsStructures::GraphicsStructuresManager::CreateObject(void *objectParams)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
    {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, objectParams, GetMaxInt(), ECMemory::GetCurrentPoolId());
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task *)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void *)s_task.constructedObject;
    }
    ObjectParams *o = static_cast<ObjectParams *>(objectParams);
    return this->CreateObjectDirect(objectParams, &o->name2, GetMaxInt(), ECMemory::GetCurrentPoolId(), o->objectId,
                                    o->detailParam, o->groupsMask, &o->word, &o->pool, &o->meshes);
}

// FUNCTION: 0x005784A0
void *GraphicsStructures::GraphicsStructuresManager::CreateObjectFromArgs(void *name, void *name2, int a, int b, int c,
                                                                          void *name3, void *variant)
{
    void *v = variant;
    ObjectParams params;
    params.name = *static_cast<const ECBase::ECString *>(name);
    params.name2 = *static_cast<const ECBase::ECString *>(name2);
    params.objectId = a;
    params.detailParam = b;
    params.groupsMask = c;
    params.word = *static_cast<const ECBase::ECString *>(name3);
    params.pool = *static_cast<const ECBase::ECString *>(v);
    void *result = this->CreateObject(&params);
    return result;
}

// FUNCTION: 0x005785B0
void *GraphicsStructures::GraphicsStructuresManager::CreatePolygonObject(void *points, unsigned int count, int a, int b)
{
    unsigned int index = 0;
    Array<Math::Vector4f> triangles(0);
    Array<Math::Vector4f> pointsArr(0);
    ECBase::ECDynArray<unsigned int> indices(0);
    pointsArr.SetSize(count);
    indices.resize(count);
    if (count > 0)
    {
        __m128 *src = (__m128 *)points;
        do
        {
            indices[index] = index;
            __m128 *dst = (__m128 *)&pointsArr[index];
            index = index + 1;
            *dst = *src;
            src = src + 1;
        } while (index < count);
    }
    TriangulatePolygon(&indices, &pointsArr, &triangles);
    Graphics::IBaseObject *prim = CreatePolygonPrimitive(
        static_cast<const Vector3f *>(points), count, reinterpret_cast<const Vector3f *>(&triangles[0]),
        static_cast<int>(triangles.size), reinterpret_cast<const Math::Vector4f *>(a),
        reinterpret_cast<const Math::Vector4f *>(b));
    Object *this_00;
    if (prim != 0)
    {
        this_00 = static_cast<Object *>(prim);
    }
    else
    {
        this_00 = 0;
    }
    this_00->CreateTriggerSubObject(points, &triangles[0], count, (unsigned int)triangles.size);
    return prim;
}

// FUNCTION: 0x00578700
void GraphicsStructures::GraphicsStructuresManager::RegisterObject(void *object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    objects.push_back(*reinterpret_cast<Object **>(&object));
}

// FUNCTION: 0x00578780
bool GraphicsStructures::GraphicsStructuresManager::FindObjectsByModelName(void *name, void *outVector)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Object *> *out = static_cast<ECBase::ECDynArray<Object *> *>(outVector);
    out->Clear(false);
    unsigned int count = objects.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (((ECBase::ECString *)reinterpret_cast<Graphics::IBaseObject *>(objects[i])->GetModelName())
                ->EqualsNoCase(*(ECBase::ECString *)name))
        {
            out->push_back(objects[i]);
        }
    }
    if (out->size() > 0)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x005788B0
void *GraphicsStructures::GraphicsStructuresManager::OpenMeshXml(const ECBase::ECString &dir,
                                                                 const ECBase::ECString &name)
{
    std::wofstream *stream = new std::wofstream();
    ECBase::ECString fullName = dir + name + L".msh.xml";
    ECBase::PoolString path = fullName.c_str();
    std::string narrow(path.begin(), path.end());
    stream->open(narrow.c_str(), std::ios::out);
    *stream << L"<?xml version=\"1.0\" ?>\n";
    *stream << L"<ModelMeshData Name=\"" << name.c_str() << L"\" Version=\"1\">\n";
    return stream;
}

// FUNCTION: 0x00578B90
void GraphicsStructures::GraphicsStructuresManager::WriteMeshGroupXml(void *stream, void *name, void *positions,
                                                                      void *normals, void *tangents, void *binormals,
                                                                      void *texCoords, void *triangleIndices)
{
    std::wostream *os = static_cast<std::wostream *>(stream);
    const wchar_t *nameText = static_cast<const ECBase::ECString *>(name)->c_str();
    *os << L"<MeshGroup Name=\"" << nameText << L"\">\n";
    unsigned int count = static_cast<Array<Math::Point4f> *>(positions)->size;
    if (count > 0)
    {
        *os << L"<Data Semantic=\"POSITION\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i)
        {
            Array<Math::Point4f> *arr = (Array<Math::Point4f> *)positions;
            float w = (*arr)[i].w;
            float z = (*arr)[i].z;
            float y = (*arr)[i].y;
            float x = (*arr)[i].x;
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    Array<Array<Math::Point4f> > *arrays = static_cast<Array<Array<Math::Point4f> > *>(texCoords);
    count = arrays->size;
    if (count > 0)
    {
        for (unsigned int j = 0; j < count; ++j)
        {
            Array<Math::Point4f> local((*arrays)[j]);
            unsigned int n = local.size;
            *os << L"<Data Semantic=\"TEXCOORD\" Type=\"Float2\" ElementCount=\"" << n << L"\">\n";
            *os << L"<![CDATA[";
            for (unsigned int i = 0; i < n; ++i)
            {
                const Math::Point4f &v = local[i];
                float y = v.y;
                float x = v.x;
                *os << x << L" " << y << L"\n";
            }
            *os << L"]]>\n" << L"</Data>\n";
        }
    }
    count = static_cast<Array<Math::Point4f> *>(tangents)->size;
    if (count > 0)
    {
        *os << L"<Data Semantic=\"TANGENT\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i)
        {
            Array<Math::Point4f> *arr = (Array<Math::Point4f> *)tangents;
            float w = (*arr)[i].w;
            float z = (*arr)[i].z;
            float y = (*arr)[i].y;
            float x = (*arr)[i].x;
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    count = static_cast<Array<Math::Point4f> *>(binormals)->size;
    if (count > 0)
    {
        *os << L"<Data Semantic=\"BINORMAL\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i)
        {
            Array<Math::Point4f> *arr = (Array<Math::Point4f> *)binormals;
            float w = (*arr)[i].w;
            float z = (*arr)[i].z;
            float y = (*arr)[i].y;
            float x = (*arr)[i].x;
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    count = static_cast<Array<Math::Point4f> *>(normals)->size;
    if (count > 0)
    {
        *os << L"<Data Semantic=\"NORMAL\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i)
        {
            Array<Math::Point4f> *arr = (Array<Math::Point4f> *)normals;
            float w = (*arr)[i].w;
            float z = (*arr)[i].z;
            float y = (*arr)[i].y;
            float x = (*arr)[i].x;
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    ECBase::ECDynArray<unsigned int> *indices = (ECBase::ECDynArray<unsigned int> *)triangleIndices;
    unsigned int n = indices->size();
    if (n > 0)
    {
        *os << L"<Data Semantic=\"Indices\" IndexType=\"Index32\" IndexCount=\"" << n << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < n / 3; ++i)
        {
            *os << (*indices)[i * 3] << L" " << (*indices)[i * 3 + 1] << L" " << (*indices)[i * 3 + 2] << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    *os << L"</MeshGroup>";
}

// From
// src/Rendering/0x00579300_GraphicsStructures_GraphicsStructuresManager_CloseMeshXml.cpp
// FUNCTION: 0x00579300
void GraphicsStructures::GraphicsStructuresManager::CloseMeshXml(void *stream)
{
    std::basic_ofstream<wchar_t, std::char_traits<wchar_t> > *s =
        (std::basic_ofstream<wchar_t, std::char_traits<wchar_t> > *)stream;
    if (s != 0)
    {
        std::operator<<(*s, L"</ModelMeshData>");
        s->close();
        delete s;
    }
}

// From src/Rendering/0x005793F0_Renderer_LightStatePool_LightStatePool.cpp
// FUNCTION: 0x005793F0
template <> ChunkPool<Renderer::LightState>::ChunkPool(unsigned int count) : usedCount(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// From src/Rendering/0x00579480_Renderer_LightStatePool_AcquireConstructed.cpp
// FUNCTION: 0x00579480
template <> Renderer::LightState *ChunkPool<Renderer::LightState>::AcquireAndInit()
{
    Renderer::LightState *p = Acquire();
    if (p)
        new (p) Renderer::LightStateOwner;
    return p;
}

// The entry at 0x005794E0 receives the manager and tail-calls its embedded
// pool.
// FUNCTION: 0x005794E0
__declspec(noinline) Renderer::LightState *GraphicsStructures::GraphicsStructuresManager::AcquireLightState()
{
    return lightStatePool.AcquireAndInit();
}

// From
// src/Rendering/0x005794F0_GraphicsStructures_ConstructMorphMergeObjectTask_ConstructMorphMergeObjectTask.cpp
// FUNCTION: 0x005794F0
GraphicsStructures::ConstructMorphMergeObjectTask::ConstructMorphMergeObjectTask(
    Multithreading::Event *event, ECBase::ECDynArray<ECBase::ECString> *partNames,
    Multithreading::SynchSafePointer<Morph> morphHandle, unsigned char flag, const ECBase::ECString &name, int w58,
    int pool, int w4c, int w50, int w54)
    : ConstructTask(), field1C(event), field20(0), field24(morphHandle), field2C(flag), field30(name)
{
    field4C = w4c;
    field50 = w50;
    field54 = w54;
    field58 = w58;
    field5C = pool;
    field20 = new ECBase::ECDynArray<ECBase::ECString>(*partNames);
}

// From
// src/Rendering/0x005795F0_GraphicsStructures_ConstructMorphMergeObjectTask_ConstructMorphMergeObjectTask.cpp
// FUNCTION: 0x005795F0
inline GraphicsStructures::ConstructMorphMergeObjectTask::~ConstructMorphMergeObjectTask()
{
    std::vector<ECBase::ECString> *v = field20;
    if (v)
    {
        v->~vector();
        ::operator delete(v);
        field20 = 0;
    }
}

// FUNCTION: 0x005796A0
GraphicsStructures::DependencyList::DependencyList()
{
}

// FUNCTION: 0x00579710
GraphicsStructures::GraphicsStructuresManager::~GraphicsStructuresManager()
{
}

static __forceinline Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &AtOrDefault(
    ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> > &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::s_default;
}

static __forceinline Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> &AtOrDefault(
    ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> > &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::s_default;
}

static __forceinline Multithreading::SynchSafePointer<GraphicsStructures::Morph> &AtOrDefault(
    ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> > &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::s_default;
}

// FUNCTION: 0x005797C0
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::GraphicsStructuresManager::FindMesh(
    void *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int count = meshes.InlineSize();
    unsigned int i = 0;
    if (i < count)
    {
        do
        {
            if (AtOrDefault(meshes, i).target != 0)
            {
                if (AtOrDefault(meshes, i).target != 0)
                {
                    if (AtOrDefault(meshes, i).Get()->GetName()->EqualsNoCase(*static_cast<ECBase::ECString *>(name)))
                    {
                        Multithreading::SynchSafePointer<Mesh> local(AtOrDefault(meshes, i));
                        local.MakeStrong();
                        return local;
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    return Multithreading::SynchSafePointer<Mesh>(0);
}

// FUNCTION: 0x00579960
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::GraphicsStructuresManager::
    FindOrLoadMesh(void *name, int unused)
{
    Multithreading::SynchSafePointer<Mesh> local = this->FindMesh(name);
    if (local.target != 0)
    {
        return local;
    }
    return this->LoadMesh(name);
}

// FUNCTION: 0x00579A30
Multithreading::SynchSafePointer<GraphicsStructures::Morph> GraphicsStructures::GraphicsStructuresManager::GetMorph(
    void *name)
{
    return FindOrLoadMorph(name, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
}

// FUNCTION: 0x00579A70
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::GraphicsStructuresManager::LoadMesh(
    void *name)
{
    GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionFromMeshName(name);
    ECBase::ECString lower = ((ECBase::ECString *)name)->ToLowerAscii();
    const ECBase::ECString &right = lower.find(s_mshExtension, 0) != -1 ? g_emptyString : s_mshExtension;
    ECBase::ECString t1 = lower + right;
    Multithreading::SynchSafePointer<GraphicsStructures::Mesh> result(0);
    Resources res = Resources::Find(t1 + g_xmlExtension, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        GraphicsStructures::MeshBuilderXML2 *piVar7 = new GraphicsStructures::MeshBuilderXML2(
            parser, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        if (parser->Parse())
        {
            result = reinterpret_cast<const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &>(
                piVar7->TakeResult());
        }
        if (piVar7 != 0)
        {
            delete piVar7;
        }
        XMLParser2::DestroyXMLParser(parser);
    }
    GraphicsStructures::StreamDataXMLBuilder::ClearFullPrecisionPositions();
    if (result.target == 0)
    {
        GraphicsStructures::MeshBuilderGFF gff(D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        if (gff.Load(name))
        {
            result = gff.GetMesh();
        }
    }
    if (result.target != 0)
    {
        this->AddMesh(&result);
    }
    return result;
}

// FUNCTION: 0x00579D20
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::GraphicsStructuresManager::
    FindObjectBlueprint(void *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int count = objectBlueprints.InlineSize();
    unsigned int i = 0;
    if (i < count)
    {
        do
        {
            if (AtOrDefault(objectBlueprints, i).target != 0)
            {
                if (AtOrDefault(objectBlueprints, i).target != 0)
                {
                    ECBase::ECString *s = &AtOrDefault(objectBlueprints, i).Get()->name;
                    if (s->EqualsNoCase(*(ECBase::ECString *)name))
                    {
                        Multithreading::SynchSafePointer<ObjectBlueprint> local(AtOrDefault(objectBlueprints, i));
                        local.MakeStrong();
                        return local;
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    return Multithreading::SynchSafePointer<ObjectBlueprint>((void *)0);
}

// FUNCTION: 0x00579EB0
void *GraphicsStructures::GraphicsStructuresManager::CreateCrustObjectDirect(void *name, void *effectName,
                                                                             Graphics::IBaseObject *target, int a4,
                                                                             int pool, int w1, int w2, int w3)
{
    ECMemory::PoolScope scope(pool);
    if (target != 0)
    {
        Object &object = static_cast<Object &>(*target);
        if (object.GetCrustMap() != 0)
        {
            ECBase::ECString lowered = static_cast<const ECBase::ECString *>(name)->ToLowerAscii();
            unsigned int pos = lowered.find(g_mmhExtension, 0);
            if (pos != (unsigned int)-1)
                lowered = lowered.CheckedSubstring(0, pos);
            Multithreading::SynchSafePointer<ObjectBlueprint> handle = FindObjectBlueprint(&lowered);
            if (handle.target == 0)
                handle = LoadObjectBlueprint(&lowered);
            if (handle.target == 0)
                return 0;
            Object *result = handle.Get()->InstantiateAsCrust(*static_cast<const ECBase::ECString *>(effectName),
                                                              &object, w1, w2, w3);
            return result ? static_cast<Graphics::IBaseObject *>(result) : 0;
        }
    }
    return 0;
}

// FUNCTION: 0x0057A0A0
unsigned char GraphicsStructures::GraphicsStructuresManager::ExportObjectMorphXml(void *object8, void *name, void *arg)
{
    if (object8 != 0)
    {
        void *other = static_cast<Object *>(static_cast<Graphics::IBaseObject *>(object8))->GetMorphSafePointer();
        Multithreading::SynchSafePointer<Morph> sp(*(Multithreading::SynchSafePointer<Morph> *)other);
        if (sp.target == 0)
        {
        }
        else
        {
            if (!static_cast<const ECBase::ECString *>(name)->empty())
            {
                Morph *holder = sp.Get();
                holder->name = *static_cast<ECBase::ECString *>(name);
            }
            return sp.Get()->WriteXML(*static_cast<WideStringStream *>(arg));
        }
    }
    return 0;
}

// FUNCTION: 0x0057A180
unsigned char GraphicsStructures::GraphicsStructuresManager::ExportObjectMorph(void *object8, void *name, int a, int b,
                                                                               int c)
{
    if (object8)
    {
        Object *object = static_cast<Object *>(static_cast<Graphics::IBaseObject *>(object8));
        Multithreading::SynchSafePointer<Morph> morph(*object->GetMorphSafePointer());
        if (!morph.target)
            return 0;
        ECBase::ECString *outputName = static_cast<ECBase::ECString *>(name);
        if (!outputName->empty())
        {
            Morph *target = morph.Get();
            target->name = *outputName;
        }
        return morph.Get()->Write(a, reinterpret_cast<void **>(b), reinterpret_cast<unsigned *>(c));
    }
    return 0;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0057A260
Multithreading::SynchSafePointer<Morph> LoadMorph(ECBase::ECString *name, Graphics::GraphicsDriver *device)
{
    Multithreading::SynchSafePointer<Morph> result(0);
    ECBase::ECString lower = name->ToLowerAscii();
    unsigned int extension = lower.find(DAT_00C31D8C, 0);
    const ECBase::ECString &suffix = extension != ECBase::ECString::npos ? g_emptyString : DAT_00C31D8C;
    ECBase::ECString morphName = lower + suffix;
    ECBase::ECString xmlName = morphName + g_xmlExtension;
    if (ECResMan::IsValidResourceName(xmlName, false))
    {
        Resources res = Resources::Find(xmlName, DAT_00AF046C);
        if (res.resource)
        {
            XMLParser3000::ExpatParser parser;
            MorphBuilderXML builder(device);
            if (MorphParseSucceeded(parser.Parse(static_cast<const char *>(res.Data()), res.Size(), &builder)))
            {
                result = static_cast<Morph *>(builder.TakeMorph());
            }
        }
    }
    if (!result.target)
    {
        Resources res = Resources::Find(morphName, DAT_00AF046C);
        if (res.resource)
        {
            MorphBuilderXML builder(device);
            if (MorphParseSucceeded(builder.Load(&res)))
            {
                result = static_cast<Morph *>(builder.TakeMorph());
            }
        }
    }
    return result;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0057A510
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::ModelHierarchyReader::
    GetBlueprint()
{
    return blueprint;
}

// FUNCTION: 0x0057A550
GraphicsStructures::XMLToGff4Converter::~XMLToGff4Converter()
{
}

// FUNCTION: 0x0057A6F0
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::GraphicsStructuresManager::
    LoadObjectBlueprint(void *name)
{
    ECBase::ECString lower = ((ECBase::ECString *)name)->ToLowerAscii();
    const ECBase::ECString &ext = lower.find(g_mmhExtension, 0) != -1 ? g_emptyString : g_mmhExtension;
    ECBase::ECString path = lower + ext;
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Resources res = Resources::Find(path + g_xmlExtension, DAT_00AF046C);
    if (res.resource != 0)
    {
        unsigned char *mmhData = 0;
        unsigned char *phyData = 0;
        int mmhSize = 0;
        int phySize = 0;
        XMLToGff4Converter conv((const char *)res.Data(), res.Size());
        bool mmhOk = conv.BuildMMH(&mmhData, &mmhSize, 0x20204350);
        unsigned char hasPhy = 0;
        if (mmhOk && conv.BuildPHY(&phyData, &phySize, &hasPhy, 0x20204350))
        {
            ModelHierarchyReader reader((unsigned int)driver);
            if (reader.ReadGff4(mmhData, mmhSize))
            {
                result = reader.GetBlueprint();
                if (result.target != 0 && hasPhy != 0)
                {
                    PHYLoader loader(*(Multithreading::SynchSafePointer<int> *)&result);
                    loader.LoadPHY(phyData, phySize, 1);
                }
            }
        }
    }
    else
    {
        ModelHierarchyReader reader((unsigned int)driver);
        if (reader.LoadModelHierarchy(&path))
        {
            result = reader.GetBlueprint();
            if (result.target != 0)
            {
                if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId || g_vfxModelLoadInProgress == 0)
                {
                    PHYLoader loader(*(Multithreading::SynchSafePointer<int> *)&result);
                    ECBase::ECString phyPath = path.Left(path.length() - 4) + s_phyExtension;
                    loader.LoadFromResource(&phyPath, 1);
                }
            }
        }
    }
    if (result.target != 0)
    {
        this->AddObjectBlueprint(&result);
    }
    return result;
}

// FUNCTION: 0x0057AB20 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::VectorEraseAt

// FUNCTION: 0x0057ABC0
void GraphicsStructures::GraphicsStructuresManager::PurgeExpired()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);

    unsigned int i = 0;
    while (i < (unsigned int)meshes.size())
    {
        if (AtOrDefault(meshes, i).target != 0)
        {
            i = i + 1;
        }
        else
        {
            meshes.VectorEraseAt(i);
        }
    }

    i = 0;
    while (i < (unsigned int)objectBlueprints.size())
    {
        if (AtOrDefault(objectBlueprints, i).target != 0)
        {
            i = i + 1;
        }
        else
        {
            objectBlueprints.VectorEraseAt(i);
        }
    }

    i = 0;
    while (i < (unsigned int)morphs.size())
    {
        if (AtOrDefault(morphs, i).target != 0)
        {
            i = i + 1;
        }
        else
        {
            morphs.VectorEraseAt(i);
        }
    }

    lock.Unlock();
}

// FUNCTION: 0x0057AD10
void GraphicsStructures::GraphicsStructuresManager::AddMesh(void *handle)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    meshes.push_back(*(Multithreading::SynchSafePointer<Mesh> *)handle);
    meshes.Back().MakeWeak();
}

// FUNCTION: 0x0057ADA0
Multithreading::SynchSafePointer<GraphicsStructures::Morph> GraphicsStructures::GraphicsStructuresManager::
    FindOrLoadMorph(void *name, void *device)
{
    Multithreading::SynchSafePointer<Morph> result((void *)0);
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        unsigned int count = morphs.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            if (AtOrDefault(morphs, i).target)
            {
                ECBase::ECString *str = &AtOrDefault(morphs, i).Get()->name;
                if (str->EqualsNoCase(*(ECBase::ECString *)name))
                {
                    result = AtOrDefault(morphs, i);
                    result.MakeStrong();
                    return result;
                }
            }
        }
    }
    result = LoadMorph(static_cast<ECBase::ECString *>(name), static_cast<Graphics::GraphicsDriver *>(device));
    if (result.target)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        morphs.push_back(result);
        morphs.Back().MakeWeak();
    }
    return result;
}

// FUNCTION: 0x0057AFB0
unsigned char GraphicsStructures::GraphicsStructuresManager::AddObjectMorphTargets(void *object8,
                                                                                   const ECBase::ECString &name,
                                                                                   void *preset)
{
    if (!object8)
        return 0;
    {
        GraphicsStructures::Object *obj = static_cast<Object *>(static_cast<Graphics::IBaseObject *>(object8));
        Multithreading::SynchSafePointer<Morph> p(*obj->GetMorphSafePointer());
        if (p.target != 0)
        {
            p.MakeWeak();
        }
        unsigned char success = ((Graphics::IBaseObject *)object8)->AddMorphTargets(&name, preset);
        if (!success)
        {
            return 0;
        }
        if (!(*obj->GetMorphSafePointer() == p))
        {
            if (!g_graphics->IsGameRenderingEnabled() && p.target != 0)
            {
                void *current = obj->GetMorphSafePointer()->Get();
                void *previous = p.Get();
                previous = &static_cast<Morph *>(previous)->name;
                current = &static_cast<Morph *>(current)->name;
                if (*static_cast<ECBase::ECString *>(previous) == *static_cast<ECBase::ECString *>(current))
                {
                    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
                }
            }
            {
                Multithreading::ScopedLock lock(&mutex, false);
                lock.Lock(-1);
                Multithreading::SynchSafePointer<Morph> *ptr = obj->GetMorphSafePointer();
                morphs.push_back(*ptr);
                morphs.Back().MakeWeak();
            }
        }
        return obj->GetMorphSafePointer()->target != 0;
    }
}

// FUNCTION: 0x0057B150
GraphicsStructures::GraphicsStructuresManager::GraphicsStructuresManager()
    : mutex(true, 0), unitSphereDeviceMesh(0), unitBoxDeviceMesh(0), lightStatePool(500)
{
    LoadDependencies(dependencies, L"modelhierarchies.fdl");
}

// FUNCTION: 0x0057B250
GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::GraphicsStructuresManager::Create()
{
    GraphicsStructuresManager *p = new GraphicsStructuresManager();
    s_instance = p;
    return p;
}

// FUNCTION: 0x0057B2D0
void GraphicsStructures::GraphicsStructuresManager::AddObjectBlueprint(void *handle)
{
    if (*(int *)handle != 0)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        objectBlueprints.push_back(*(Multithreading::SynchSafePointer<ObjectBlueprint> *)handle);
        objectBlueprints.Back().MakeWeak();
    }
}

// FUNCTION: 0x0057B370
void *GraphicsStructures::GraphicsStructuresManager::CreateObjectDirect(void *name, void *objectName, int a3, int pool,
                                                                        int w1, int w2, int w3, void *replaceNode,
                                                                        void *variant, void *lightmaps)
{
    ECMemory::PoolScope scope(pool);
    ECBase::ECString lowered = static_cast<const ECBase::ECString *>(name)->ToLowerAscii();
    unsigned int idx = lowered.find(g_mmhExtension, 0);
    if (idx != (unsigned int)-1)
        lowered = lowered.CheckedSubstring(0, idx);

    Multithreading::SynchSafePointer<ObjectBlueprint> handle = FindObjectBlueprint(&lowered);
    if (!handle.target)
    {
        handle = LoadObjectBlueprint(&lowered);
        if (!handle.target)
            return 0;
    }

    Object *inst = handle.Get()->Instantiate(*static_cast<const ECBase::ECString *>(objectName), w1, w2, w3,
                                             ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    void *result;
    if (inst)
    {
        inst->CacheSoundMaterial();
        if (static_cast<ECBase::ECString *>(replaceNode)->size() != 0)
            ReplaceFirstMeshNode(static_cast<Graphics::IBaseObject *>(inst), replaceNode);
        result = static_cast<Graphics::IBaseObject *>(inst);
        ApplyLightmapsOrTextureVariant(result, lightmaps, variant);
    }
    else
    {
        result = 0;
    }
    return result;
}

// FUNCTION: 0x0057B5A0
void *GraphicsStructures::GraphicsStructuresManager::CreateMergeObjectDirect(void *partNames, void *objectName, int a3,
                                                                             int pool, int w1, int w2, int w3)
{
    ECMemory::PoolScope guard(pool);
    const ECBase::ECDynArray<ECBase::ECString> *names =
        static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(partNames);
    if (names->size() == 0)
    {
        return 0;
    }
    ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> > parts(0);
    Multithreading::SynchSafePointer<ObjectBlueprint> cur(0);
    const unsigned n = names->size();
    _ReadWriteBarrier();
    for (unsigned j = 0; j < n; ++j)
    {
        cur = FindObjectBlueprint(const_cast<ECBase::ECString *>(&(*names)[j]));
        if (cur.target == 0)
            cur = LoadObjectBlueprint(const_cast<ECBase::ECString *>(&(*names)[j]));
        if (cur.target != 0)
            parts.push_back(cur);
    }
    void *result;
    if (parts.RawFirst() != 0 && parts.InlineSize() != 0)
    {
        cur = parts[0];
        parts.VectorEraseAt(0);
        Object *r = cur.Get()->Instantiate(*static_cast<const ECBase::ECString *>(objectName), w1, w2, w3, parts);
        result = static_cast<Graphics::IBaseObject *>(r);
    }
    else
    {
        result = 0;
    }
    return result;
}
