// The original translation unit of the object 0x00572C40..0x00576060 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "ECMemory/PoolScope.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "GraphicsStructures/ConstructMorphMergeObjectTask.h"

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

#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/ConstructCrustObjectTask.h"

// The original destructor omits the vftable store; keep constructor emission
// above.

namespace GraphicsStructures
{
class __declspec(novtable) ConstructCrustObjectTask;

}

#include "IntLimits.h"
#include "ECBase/ECDynArray.h"

template <> __forceinline ECBase::ECDynArray<unsigned>::~ECDynArray()
{
}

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

extern ECBase::ECString g_mmhExtension;

extern ECBase::ECString g_xmlExtension;

extern const unsigned int DAT_00AF046C;

extern unsigned char g_vfxModelLoadInProgress;

namespace XMLParser2
{
IXMLParser *CreateXMLParser(void *buffer, unsigned int length);

void DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2

#include "GraphicsStructures/LoadMorph.h"
#pragma intrinsic(_ReadWriteBarrier)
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

extern ECBase::ECString DAT_00C31D8C;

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

extern float g_triangulateInfinity;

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
