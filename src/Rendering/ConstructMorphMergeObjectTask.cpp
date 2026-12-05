// The original translation unit of the object 0x00576FA0..0x0057B820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif

#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

#include "IntLimits.h"
#include "ECBase/ECDynArray.h"

template __declspec(noinline) std::vector<unsigned int>::~vector();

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
#include "GraphicsStructures/ConstructObjectTask.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Point4f.h"
#include "ChunkPool.h"
#include "Renderer/LightState.h"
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

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

} // namespace ECMemory

template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);
template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);

template <> GraphicsStructures::Array<Math::Point4f>::~Array() throw();

template <> GraphicsStructures::Array<Math::Vector4f>::~Array() throw();

namespace GraphicsStructures
{
void *CreatePolygonPrimitive(void *points, unsigned int count, void *corners, unsigned int cornerCount, int a, int b);

void TriangulatePolygon(ECBase::ECDynArray<unsigned int> *indices, Array<Math::Vector4f> *points,
                        Array<Math::Vector4f> *out);

void *CreateSphereDeviceMesh(const Math::Vector4f *centre, float radius, int segments);

void __cdecl ApplyLightmapsOrTextureVariant(void *object, void *lightmaps, void *variant);

void *__cdecl CreateBoxDeviceMesh(void *corner0, void *corner1);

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
#include "Geometry.h"

#include <limits>
#include <new>

namespace
{
class ScopedPoolId
{
  public:
    explicit ScopedPoolId(unsigned int id) : id(id)
    {
        ECMemory::PushPoolId(id);
    }
    ~ScopedPoolId() throw()
    {
        ECMemory::PopPoolId(id);
    }

  private:
    unsigned int id;
};

} // namespace

struct Vector3f;

namespace GraphicsStructures
{
Graphics::IBaseObject *__cdecl CreatePolygonPrimitive(const Vector3f *lines, unsigned int lineCount,
                                                      const Vector3f *triangles, int triangleCount,
                                                      const Math::Vector4f *triangleColor,
                                                      const Math::Vector4f *lineColor);

}

ECBase::ECString g_mmhExtension(L".mmh");

// Built at startup (0x00ACFA20).
#pragma bss_seg(push, ".bss$msh")

static ECBase::ECString s_mshExtension(L".msh");

#pragma bss_seg(pop)

ECBase::ECString g_xmlExtension(L".xml");

// Built at startup (0x00ACFA60).
#pragma bss_seg(push, ".bss$phy")

static ECBase::ECString s_phyExtension(L".phy");

#pragma bss_seg(pop)

GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::GraphicsStructuresManager::s_instance;

float g_triangulateInfinity = std::numeric_limits<float>::infinity();

namespace GraphicsStructures
{
void __cdecl TriangulatePolygon(ECBase::ECDynArray<unsigned int> *__restrict indices,
                                Array<Math::Vector4f> *__restrict points, Array<Math::Vector4f> *__restrict out);

}

#include <stddef.h>

template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);

template __declspec(noinline) std::vector<void *>::size_type std::vector<void *>::size() const;

namespace
{
typedef ChunkPool<Renderer::LightState> StdLayoutClass0;

typedef char StdOffset0_items[offsetof(StdLayoutClass0, chunks) == 0x0 ? 1 : -1];

typedef char StdOffset0_freeList[offsetof(StdLayoutClass0, records) == 0x10 ? 1 : -1];

typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, usedCount) == 0x20 ? 1 : -1];

typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x24 ? 1 : -1];

} // namespace

// From src/Rendering/0x00574EF0_Renderer_LightStatePool_ReleaseAll.cpp

#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ExportValue.h"
#include "GraphicsStructures/RemoteMaterial.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Math/Matrix4x4f.h"
#include <algorithm>
#include <functional>

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

// the exe calls the list's push_back out of line (0x0054B3E0)
template __declspec(noinline) void std::list<GraphicsStructures::ObjectNodeBlueprint *>::push_back(
    GraphicsStructures::ObjectNodeBlueprint *const &value);

#include "GraphicsStructures/ConstructMorphMergeObjectTask.h"

template <> inline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

#include "GraphicsStructures/DependencyList.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

typedef GraphicsStructures::DependencyList::DependencyMap DependencyMap;

template __declspec(noinline) DependencyMap::Iterator DependencyMap::Base::_Mybase::lower_bound(
    const wchar_t *const &key);

static __forceinline Gff4::ListReader ReadList(Gff4::StructReader &reader, Gff4::Field *field)
{
    if (field)
    {
        int offset = field->offset;
        char *ptr = reader.dataPtr;
        int off = *(int *)(ptr + offset);
        if (off != -1)
        {
            unsigned int elem = static_cast<unsigned short>(field->typeWord);
            char *data = reinterpret_cast<char *>(reader.image) + reader.image->dataBase + off;
            return Gff4::ListReader(reinterpret_cast<unsigned int>(data), reinterpret_cast<unsigned int>(reader.image),
                                    reader.imageSize, elem);
        }
    }
    return Gff4::ListReader(0, 0, 0, -1);
}

static __forceinline void SetDependencyEntry(DependencyEntry *__restrict dst, const char *data, unsigned int offset)
{
    dst->data = data;
    dst->offset = offset;
}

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

Math::VectorUA4f g_primitiveColor(Math::VectorUA4f::Uninitialized);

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

#include "Math/Float4.h"
#include <windows.h>
#include <string.h>
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SpawnVolumeSphere.h"
#include "GraphicsStructures/SpawnVolumeCylinder.h"
#include "GraphicsStructures/SpawnVolumeBox.h"
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Gff4/ListPtr.h"
#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ModelExport.h"
#include "Gff4/GenericRef.h"
#include "Math/Vector3.h"
#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterGroupBlueprint.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeBone.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "GraphicsStructures/ClothDescription.h"
#include "GraphicsStructures/ClothAttachment.h"
#include "Gff4/FieldIds.h"

namespace GraphicsStructures
{
// What Gff4::StructReader::GetListPtrById writes: the list's data and the image it lives in.
struct ChildListPtr
{
    unsigned *data;
    Gff4::Block *block;
    unsigned imageSize;
};

// One element of the list's data: a type word and the offset of the struct.
struct ChildListEntry
{
    unsigned short type;
    unsigned short pad;
    int offset;
};

struct ChildRef : Gff4::GenericRef
{
    __forceinline ChildRef(Gff4::Block *b, unsigned size, int offset, unsigned type)
    {
        block = b;
        a = offset;
        imageSize = size;
        typeIndex = type;
    }
};

} // namespace GraphicsStructures

using namespace GraphicsStructures;

#pragma intrinsic(_WriteBarrier, _ReadBarrier)

// The list header GetListPtrById fills in: the count-prefixed (type, offset) table and its image.
struct ListPtr_58FAC0
{
    const unsigned int *data;
    Gff4::Block *block;
    unsigned int size;
    unsigned int Count() const
    {
        return data ? *data : 0;
    }
    __forceinline Gff4::GenericRef GetElement(const unsigned int *p) const
    {
        unsigned int offset = p[1];
        _ReadBarrier();
        Gff4::GenericRef r;
        r.block = block;
        r.imageSize = size;
        r.a = offset;
        r.typeIndex = (unsigned short)p[0];
        return r;
    }
    __forceinline Gff4::GenericRef GetElement(const unsigned int *p, unsigned int imageSize) const
    {
        unsigned int offset = p[1];
        _ReadBarrier();
        Gff4::GenericRef r;
        r.block = block;
        r.imageSize = imageSize;
        r.a = offset;
        r.typeIndex = (unsigned short)p[0];
        return r;
    }
};

typedef ECBase::ECString (Gff4::StructReader::*StringReader_58FAC0)(unsigned int, const ECBase::ECString &);

// ReadWStringById exposes the hidden ECString result pointer in the shared
// header.
typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(unsigned int, const ECBase::ECString &);

#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "ECMemory/Pools.h"
#include "dao_vc8_intrin.h"
#include <NxPhysics.h>
#include <NxConvexShapeDesc.h>
#include <NxTriangleMeshShapeDesc.h>
#include "Physics/ConvexShapePrototype.h"
#include "GraphicsStructures/StreamData.h"
#include "XML_Document_Node.h"
#include "XMLParser3000/ExpatParser.h"
#include "Gff4/Template.h"
#include "WideStringStream.h"
#include "Gff4/FlatRef.h"
#include "Physics/ClothMeshPrototype.h"
#include "GraphicsStructures/VertexElement.h"
#include <stdlib.h>
#include "Gff4/FlatFile.h"
#include "GraphicsStructures/LightmapRecord.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "ECResMan.h"

extern float g_jointLimitInfinity;

static __forceinline void AddTemplateField(Gff4::Template &t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}

static __forceinline ECBase::ECString &GetAttr(XML_Document_Node *n, const ECBase::ECString &name,
                                               const ECBase::ECString &def)
{
    return n->GetAttribute(name, const_cast<ECBase::ECString &>(def));
}

#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"

extern float g_triangulateInfinity;

// From src/Rendering/0x00574EF0_Renderer_LightStatePool_ReleaseAll.cpp

template <> std::vector<MeshLightmapRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

// From
// src/Rendering/0x00576FA0_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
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

template __declspec(noinline) unsigned int &std::vector<unsigned int>::back();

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
    std::wstring path = fullName.c_str();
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

static __forceinline const ECBase::ECString &GetMeshName(ECBase::ECDynArray<ECBase::ECString> &names, unsigned index)
{
    ECBase::ECString *const volatile &first = names.RawFirstRef();
    const ECBase::ECString *start = first;
    unsigned count = start ? names.RawLast() - start : 0;
    if (index < count)
    {
        const ECBase::ECString *name = first + index;
        _ReadWriteBarrier();
        return *name;
    }
    _ReadWriteBarrier();
    return ECBase::ECDynArray<ECBase::ECString>::s_default;
}

static __forceinline GraphicsStructures::ExportValue &GetExportValueAt(GraphicsStructures::Object *object,
                                                                       unsigned int idx)
{
    if (idx < object->exportValues.InlineSize())
        return object->exportValues.RawFirst()[idx];
    return ECBase::ECDynArray<GraphicsStructures::ExportValue>::s_default;
}

namespace GraphicsStructures
{
struct ExportCopySourceLess
{
    bool operator()(const GraphicsStructures::Object::ExportCopy &lhs,
                    const GraphicsStructures::Object::ExportCopy &rhs) const
    {
        return lhs.source < rhs.source;
    }
};

} // namespace GraphicsStructures

static __forceinline Math::Vector4f NormalizedW(const Math::Vector4f &value)
{
    Math::Vector4f copy(value);
    copy.NormalizeW();
    return copy;
}

template __declspec(noinline) void std::vector<GraphicsStructures::ExportValue>::resize(unsigned count);

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;

typedef ECBase::ECDynArray<BlueprintPointer> BlueprintParts;

template __declspec(noinline) void std::_Sort(GraphicsStructures::ExportValue *, GraphicsStructures::ExportValue *, int,
                                              std::less<GraphicsStructures::ExportValue>);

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
GraphicsStructures::ConstructMorphMergeObjectTask::~ConstructMorphMergeObjectTask()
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
            if (meshes.GetOrDefault(i)->target != 0)
            {
                if (meshes.GetOrDefault(i)->target != 0)
                {
                    if (meshes.GetOrDefault(i)->Get()->GetName()->EqualsNoCase(*static_cast<ECBase::ECString *>(name)))
                    {
                        Multithreading::SynchSafePointer<Mesh> local(*meshes.GetOrDefault(i));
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
            if (objectBlueprints.GetOrDefault(i)->target != 0)
            {
                if (objectBlueprints.GetOrDefault(i)->target != 0)
                {
                    ECBase::ECString *s = &objectBlueprints.GetOrDefault(i)->Get()->name;
                    if (s->EqualsNoCase(*(ECBase::ECString *)name))
                    {
                        Multithreading::SynchSafePointer<ObjectBlueprint> local(*objectBlueprints.GetOrDefault(i));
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
    ScopedPoolId scope(pool);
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

// Emitter modeling MeshChunkXMLBuilder::Finish's 16-byte-aligned frame so VC8
// chooses the exe's custom CC.
void Emit_FindIndexRange32(const unsigned int *indices, unsigned int count, unsigned int &minIndex,
                           unsigned int &maxIndex);

// Emitter modeling MeshChunkXMLBuilder::Finish's 16-byte-aligned frame so VC8
// chooses the exe's custom CC.
void Emit_FindIndexRange16(const unsigned short *indices, unsigned int count, unsigned int &minIndex,
                           unsigned int &maxIndex);

} // namespace GraphicsStructures

template __declspec(noinline) bool std::vector<GraphicsStructures::LightmapRecord>::empty() const;

extern ECBase::ECString DAT_00C31D8C;

static __forceinline bool MorphParseSucceeded(bool value)
{
    return value != __noop();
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

extern "C" void _ReadWriteBarrier(void);

namespace GraphicsStructures
{
__forceinline void CopyRows(float *d, const void *s)
{
    __m128 *o = (__m128 *)d;
    const __m128 *p = (const __m128 *)s;
    o[0] = p[0];
    o[1] = p[1];
    o[2] = p[2];
    o[3] = p[3];
}

} // namespace GraphicsStructures

static __forceinline unsigned char ReadSpawnByte(Gff4::StructReader *reader, unsigned id, const unsigned char &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadByte(field, const_cast<unsigned char *>(&fallback));
}

static __forceinline float ReadSpawnFloat(Gff4::StructReader *reader, unsigned id, const float &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadFloat(field, const_cast<float *>(&fallback));
}

static __forceinline Math::Vector4f ReadSpawnVector(Gff4::StructReader *reader, unsigned id,
                                                    const Math::Vector4f &fallback)
{
    Math::Vector4f value;
    reader->ReadFloatVector3(&value, reader->GetTemplateView().FindFieldById(id), &fallback.x);
    return value;
}

// out of line in the exe (0x0058E340)
template __declspec(noinline) void std::vector<GraphicsStructures::AgeMapKey>::resize(unsigned int count);

// out of line in the exe (0x0058E290)
template __declspec(noinline) void std::vector<GraphicsStructures::TriangleIndices16>::resize(unsigned int count);

#pragma intrinsic(_ReadBarrier)

template __declspec(noinline) void std::vector<GraphicsStructures::ModelExport>::resize(unsigned int count);

// Inline in the original: ReadClothMeshGroup (0x0058ECE0) destroys its bounds
// without a call.
// Same-unit bodies: ReadClothMeshGroup's register use needs them visible here
// (out of line at 0x004E4300 and 0x00A485A0).
static __forceinline char *ImageDataFromWord(unsigned int word)
{
    Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(word);
    return reinterpret_cast<char *>(header) + header->dataBase;
}

inline __declspec(noinline) unsigned int Gff4::StructReader::ReadDword(void *field, unsigned int *value)
{
    if (field)
    {
        unsigned int buf[2];
        char *data = ImageDataFromWord(*GetQword_0x0(buf));
        return ReadDwordAt(data, static_cast<Field *>(field)->offset + static_cast<unsigned int>(dataPtr - data));
    }
    return *value;
}

inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *out, void *valueRef)
{
    Field *field = static_cast<Field *>(valueRef);
    ListPointer *list = static_cast<ListPointer *>(out);
    if (field)
    {
        unsigned int offset = *reinterpret_cast<unsigned int *>(dataPtr + field->offset);
        if (offset != (unsigned int)-1)
        {
            unsigned int buf[2];
            list->data = ImageDataFromWord(*GetQword_0x0(buf));
            list->offset = offset;
            return out;
        }
    }
    list->data = 0;
    list->offset = (unsigned int)-1;
    return out;
}

static __forceinline Gff4::Field *FindClothField_58ECE0(Gff4::StructReader &reader, unsigned int id)
{
    Gff4::TemplateView view;
    return reader.GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline unsigned int ReadClothDword_58ECE0(Gff4::StructReader &reader, unsigned int id,
                                                        const unsigned int &fallback = 0)
{
    return reader.ReadDword(FindClothField_58ECE0(reader, id), const_cast<unsigned int *>(&fallback));
}

static __forceinline void ReadClothBoundsVector_58ECE0(Gff4::StructReader &bounds, unsigned int id, Math::Vector4f &dst)
{
    __declspec(align(16)) Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    __declspec(align(16)) Math::Vector4f out;
    bounds.ReadFloatVector4(&out, FindClothField_58ECE0(bounds, id), &v.x);
    v.x = out.x;
    v.y = out.y;
    v.z = out.z;
    v.w = out.w;
    v.NormalizeW();
    dst.v = v.v;
}

static __forceinline unsigned int ReadAttachmentDword_58F3E0(Gff4::StructReader *reader, unsigned int id,
                                                             const unsigned int &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, const_cast<unsigned int *>(&fallback));
}

static __forceinline unsigned char ReadAttachmentByte_58F3E0(Gff4::StructReader *reader, unsigned int id,
                                                             const unsigned char &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadByte(field, const_cast<unsigned char *>(&fallback));
}

typedef unsigned int (Gff4::StructReader::*DwordValueReader)(unsigned int, unsigned int *);

static __forceinline unsigned int ReadExportDword_58F690(Gff4::StructReader *reader, unsigned int id,
                                                         const unsigned int &zero)
{
    void *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(static_cast<unsigned int *>(field), const_cast<unsigned int *>(&zero));
}

namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset); // 0x0058C600

}

static __forceinline void *FindField_5902D0(Gff4::StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

static __forceinline void *ClothFieldById_5918A0(Gff4::StructReader *reader, unsigned id)
{
    Gff4::TemplateView view;
    return reader->GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline void SetClothFlag(unsigned &flags, unsigned mask, bool value)
{
    if (value)
        flags |= mask;
    else
        flags &= ~mask;
}

// Each float default of ReadClothBlueprint takes an 8-byte slot of its own.
struct FloatDefault_5918A0
{
    float value;
    int pad4;
};

// The list element as ReadClothBlueprint builds it: the fields in order.
struct ClothChildRef_5918A0 : Gff4::GenericRef
{
    __forceinline ClothChildRef_5918A0(Gff4::Block *b, unsigned int size, unsigned int offset, unsigned int type)
    {
        block = b;
        imageSize = size;
        a = offset;
        typeIndex = type;
    }
};

// the vector's four words at once (movaps): the description keeps the fourth as padding
static __forceinline void StoreVector_5918A0(float *dst, const Math::Vector4f &v)
{
    _mm_store_ps(dst, v.v);
}

struct AmbientChildRef : Gff4::GenericRef
{
    __forceinline AmbientChildRef(const Gff4::ListPtr &list, const unsigned *entry)
    {
        unsigned offset = entry[1];
        _ReadBarrier();
        block = list.block;
        imageSize = list.imageSize;
        a = offset;
        typeIndex = static_cast<unsigned short>(*entry);
    }
};

// The list element as ReadPointLightBlueprint builds it: the offset read first.
struct PointLightChildRef_5946F0 : Gff4::GenericRef
{
    __forceinline PointLightChildRef_5946F0(Gff4::Block *const &b, const unsigned int &size,
                                            const ChildListEntry *entry)
    {
        a = entry->offset;
        block = b;
        imageSize = size;
        typeIndex = entry->type;
    }
};

static __forceinline Gff4::GenericRef MeshChildRef(const Gff4::ListPtr &list, const unsigned *offsetWord)
{
    unsigned type = offsetWord[-1];
    unsigned offset = *offsetWord;
    Gff4::GenericRef ref;
    ref.typeIndex = static_cast<unsigned short>(type);
    ref.block = list.block;
    ref.a = offset;
    ref.imageSize = list.imageSize;
    return ref;
}

static __forceinline bool ReadMeshFlag(Gff4::StructReader *reader, unsigned id)
{
    unsigned char fallback = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadByte(field, &fallback) != 0;
}

using ECBase::ECString;

extern ECString g_emptyString;

extern ECString g_mmhExtension;

template __declspec(noinline) void ECBase::PoolString::resize(unsigned);

typedef ECString (Gff4::ListReader::*ListElementReader)(unsigned);

typedef ECString (Gff4::StructReader::*FieldWStringReader)(Gff4::Field *, const ECString &);

static __forceinline Gff4::Field *FieldById_595E90(Gff4::StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

static __forceinline unsigned ReadUnsigned_595E90(Gff4::StructReader *reader, unsigned id, unsigned fallback)
{
    return reader->ReadDword(FieldById_595E90(reader, id), &fallback);
}

static __forceinline float ReadFloat_595E90(Gff4::StructReader *reader, unsigned id, float fallback)
{
    return reader->ReadFloat(FieldById_595E90(reader, id), &fallback);
}

// The child list's (type, offset) table and the image holding it: the body of
// StructReader::GetListPtrById (0x0058B770), inline here.
static __forceinline void ReadChildList_595E90(Gff4::StructReader *reader, Gff4::TemplateView &view, void *result)
{
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MMHChildren);
    if (field)
    {
        unsigned base = field->offset;
        int offset = *reinterpret_cast<const int *>(base + reader->dataPtr);
        if (offset != -1)
        {
            Gff4::ImageHeader *image = reader->image;
            unsigned size = reader->imageSize;
            const char *list = reinterpret_cast<const char *>(image) + image->dataBase;
            list += offset;
            Gff4::ListPtr *out = static_cast<Gff4::ListPtr *>(result);
            out->list = reinterpret_cast<const unsigned *>(list);
            out->block = reinterpret_cast<Gff4::Block *>(image);
            out->imageSize = size;
            return;
        }
    }
    Gff4::ListPtr *out = static_cast<Gff4::ListPtr *>(result);
    out->list = 0;
    out->block = 0;
    out->imageSize = 0;
}

static __forceinline unsigned StringCount_595E90(const Gff4::StructReader::ListPointer &list)
{
    const char *data = list.data;
    _ReadBarrier();
    if (data && list.offset != ~0u)
        return *reinterpret_cast<const unsigned *>(list.offset + data);
    return 0;
}

static __forceinline Gff4::GenericRef ObjectChildRef_595E90(const Gff4::ListPtr &list, const unsigned *offsetWord)
{
    unsigned type = offsetWord[-1];
    unsigned offset = *offsetWord;
    Gff4::GenericRef ref;
    ref.typeIndex = static_cast<unsigned short>(type);
    ref.block = list.block;
    ref.a = offset;
    ref.imageSize = list.imageSize;
    return ref;
}

// Points a prototype at the parsed vertex (xyz floats) and triangle (3 indices) lists for cooking.
static __forceinline void SetCookSource(Physics::ConvexShapePrototype &shape, std::vector<float> *vertices,
                                        std::vector<unsigned> *indices)
{
    shape.field_0xF8 = &(*indices)[0];
    shape.field_0xF4 = &(*vertices)[0];
    shape.field_0xE0 = vertices->size() / 3;
    shape.field_0xE4 = indices->size() / 3;
    shape.field_0xE8 = 3 * sizeof(float);
    shape.field_0xEC = sizeof(unsigned);
}

static __forceinline void SetCookSource(Physics::MeshShapePrototype &shape, std::vector<float> *vertices,
                                        std::vector<unsigned> *indices)
{
    shape.triangleIndices = &(*indices)[0];
    shape.vertices = &(*vertices)[0];
    shape.vertexCount = vertices->size() / 3;
    shape.triangleCount = indices->size() / 3;
    shape.vertexStrideBytes = 3 * sizeof(float);
    shape.indexSizeBytes = sizeof(unsigned);
}

// Keep the StreamData vector's push_back out of line as in the executable.
#pragma inline_depth(1)
#pragma inline_depth()

static __forceinline void SetFloatVal(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDwordVal(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteVal(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}

// ---- from g5.cpp

static __forceinline void SetFloatFieldByValue_599300(Gff4::FlatRef *ref, unsigned int id, float value)
{
    ref->SetFloatField(ref->GetTemplateView().FindFieldById(id), &value);
}

namespace Math
{
float __cdecl SphereVolume(float radius);

float __cdecl BoxVolume(float *extents);

float __cdecl CapsuleVolume(float length, float radius);

} // namespace Math

struct AgeMapColor_598010
{
    float v[4];
    __forceinline AgeMapColor_598010(float r, float g, float b, float a)
    {
        v[0] = r;
        v[1] = g;
        v[2] = b;
        v[3] = a;
    }
};

struct NameLiteral_5982A0 : ECBase::ECString
{
    NameLiteral_5982A0(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

struct SpawnVolumeVectors_5982A0
{
    __declspec(align(16)) float axis[4];
    __declspec(align(16)) float maxc[4];
    __declspec(align(16)) float minc[4];
};

static __forceinline void SetDwordById_5A4770(Gff4::FlatRef *ref, unsigned int id, unsigned int value)
{
    ref->SetDwordField(ref->GetTemplateView().FindFieldById(id), &value);
}

namespace GraphicsStructures
{
// 0x00599C40: the vector's first element, or null when it is empty; out of line
// with the vector in ecx.
template <class T> T *__fastcall VectorFrontOrNull(ECBase::ECDynArray<T> *v);

} // namespace GraphicsStructures

template __declspec(noinline) std::vector<long>::vector(unsigned int);

// The original unit sees this body (noinline, still called out of line); it
// changes how the callers' stack slots are shared.
__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value)
{
    if (field)
        *(unsigned char *)GetFieldPtr(field) = *value;
}

static __forceinline void SetVector_g7(Gff4::FlatRef *out, unsigned int id, const Math::Vector4f &v)
{
    out->SetVector4Field(out->GetTemplateView().FindFieldById(id), &v.x);
}

static __forceinline void SetFloat_g7(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDword_g7(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByte_g7(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline ECBase::ECString &GetAttr_g7(XML_Document_Node *n, const ECBase::ECString &name,
                                                  const ECBase::ECString &def)
{
    return n->GetAttribute(name, const_cast<ECBase::ECString &>(def));
}

static __forceinline void *GetField_59DE20(Gff4::FlatRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    return out->GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline void SetOffset_59DE20(Gff4::FlatRef *out, unsigned int id, unsigned int v)
{
    out->SetOffsetField(GetField_59DE20(out, id), v);
}

static __forceinline void SetDword_59DE20(Gff4::FlatRef *out, unsigned int id, const unsigned int &v)
{
    out->SetDwordField(GetField_59DE20(out, id), &v);
}

static __forceinline void SetFloat_59DE20(Gff4::FlatRef *out, unsigned int id, const float &v)
{
    out->SetFloatField(GetField_59DE20(out, id), &v);
}

static __forceinline void SetByte_59DE20(Gff4::FlatRef *out, unsigned int id, const unsigned char &v)
{
    out->SetByteField(GetField_59DE20(out, id), &v);
}

static __forceinline void SetVector_59DE20(Gff4::FlatRef *out, unsigned int id, const Math::Vector4f &v)
{
    out->SetVector4Field(static_cast<Gff4::FieldRef *>(GetField_59DE20(out, id)), &v.x);
}

static __forceinline void SetFloatVal_g8(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDwordVal_g8(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteVal_g8(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteById_g8(Gff4::FlatRef *out, unsigned int id, unsigned char value)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void SetDwordById_g8(Gff4::FlatRef *out, unsigned int id, unsigned int value)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), &value);
}

struct TemplateViewTemp_g8
{
    Gff4::TemplateView view;
    __forceinline TemplateViewTemp_g8()
    {
    }
};

static __forceinline void SetDwordByIdT_g8(Gff4::FlatRef *out, unsigned int id, unsigned int value,
                                           const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetDwordField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
}

static __forceinline void SetFloatByIdT_g8(Gff4::FlatRef *out, unsigned int id, float value,
                                           const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetFloatField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
}

static __forceinline void SetByteByIdT_g8(Gff4::FlatRef *out, unsigned int id, unsigned char value,
                                          const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetByteField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
}

static __forceinline void SetByteRefT_g8(Gff4::FlatRef *out, unsigned int id, const unsigned char &value,
                                         const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetByteField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
}

// The attribute name and default are by-reference temporaries of a derived string.
struct NodeText_g8 : ECBase::ECString
{
    __forceinline NodeText_g8(const wchar_t *s) : ECBase::ECString(s)
    {
    }
    __forceinline NodeText_g8(const char *s) : ECBase::ECString(s)
    {
    }
};

static __forceinline Gff4::FlatRef EmptyExportRef()
{
    Gff4::FlatRef ref;
    ref.file = 0;
    return ref;
}

// The spawn-volume stream calls these ECDynArray accessors out of line.
template __declspec(noinline) float *ECBase::ECDynArray<float>::Begin();

template __declspec(noinline) float *ECBase::ECDynArray<float>::End();

static __forceinline Gff4::Field *FindSpawnField(Gff4::FlatRef *ref, unsigned int id)
{
    Gff4::TemplateView view;
    return ref->GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline unsigned int AppendSpawnVectors(Gff4::FlatFile *file,
                                                     GraphicsStructures::Array<Math::Vector4f> &vectors)
{
    return file->AppendVector4Array(vectors.size, &vectors[0]);
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0

}

static __forceinline void WriteClothFloat(Gff4::FlatRef *out, unsigned int field, const float &value)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(field), &value);
}

static __forceinline void WriteClothFlag(XML_Document_Node *node, Gff4::FlatRef *out, unsigned int field,
                                         const ECBase::ECString &name)
{
    out->SetByteFieldById(field, node->GetAttribute(name, g_emptyString).WideToLong() != 0);
}

static __forceinline void WriteClothSettings(GraphicsStructures::XMLToGff4Converter *self, XML_Document_Node *node,
                                             Gff4::FlatRef *out, ECBase::ECString &attr, const float &thickness,
                                             const float &density, const float &bendingStiffness,
                                             const float &stretchingStiffness, const float &dampingCoefficient,
                                             const float &friction, const float &pressure, const float &tearFactor,
                                             const float &collisionResponse, const float &attachmentResponse,
                                             const float &attachmentTearFactor, const unsigned int &solverIterations,
                                             const float &wakeUpCounter, float sleepLinearVelocity)
{
    Vector3f externalAcceleration;
    attr = node->GetAttribute(L"ExternalAcceleration", g_emptyString);
    if (!attr.empty())
    {
        self->ParseVector3Text(attr, &externalAcceleration.x);
    }

    out->SetStringField(0x1770, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(0x1774, &node->GetAttribute(L"ID", g_emptyString));
    out->SetStringField(0x1771, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(0x1772, &node->GetAttribute(L"MaterialLibrary", g_emptyString));

    WriteClothFlag(node, out, 0x1820, L"CastRuntimeShadow");

    WriteClothFloat(out, 0x1833, thickness);
    WriteClothFloat(out, 0x1834, density);
    WriteClothFloat(out, 0x1835, bendingStiffness);
    WriteClothFloat(out, 0x1836, stretchingStiffness);
    WriteClothFloat(out, 0x1837, dampingCoefficient);
    WriteClothFloat(out, 0x1838, friction);
    WriteClothFloat(out, 0x1839, pressure);
    WriteClothFloat(out, 0x183a, tearFactor);
    WriteClothFloat(out, 0x183b, collisionResponse);
    WriteClothFloat(out, 0x183c, attachmentResponse);
    WriteClothFloat(out, 0x183d, attachmentTearFactor);
    out->SetDwordField(out->GetTemplateView().FindFieldById(0x183e), &solverIterations);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x183f), &externalAcceleration.x);
    WriteClothFloat(out, 0x1840, wakeUpCounter);
    WriteClothFloat(out, 0x1841, sleepLinearVelocity);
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

// FUNCTION: 0x0057ABC0
void GraphicsStructures::GraphicsStructuresManager::PurgeExpired()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);

    unsigned int i = 0;
    while (i < (unsigned int)meshes.size())
    {
        if (meshes.GetOrDefault(i)->target != 0)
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
        if (objectBlueprints.GetOrDefault(i)->target != 0)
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
        if (morphs.GetOrDefault(i)->target != 0)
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
            if (morphs.GetOrDefault(i)->target)
            {
                ECBase::ECString *str = &morphs.GetOrDefault(i)->Get()->name;
                if (str->EqualsNoCase(*(ECBase::ECString *)name))
                {
                    result = *morphs.GetOrDefault(i);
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

static __forceinline void LoadDependencies(GraphicsStructures::DependencyList &dependencies,
                                           const ECBase::ECString &file)
{
    dependencies.Load(&file);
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
    ScopedPoolId scope(pool);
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
    ScopedPoolId guard(pool);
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
