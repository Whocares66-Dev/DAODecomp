// The original translation unit of the object 0x005774A0..0x00578340 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ConstructObjectTask.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"                // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)

namespace GraphicsStructures
{
class PoolScope
{
  public:
    unsigned int id;
    PoolScope(unsigned int i)
    {
        id = i;
        ECMemory::PushPoolId(i);
    }
    ~PoolScope()
    {
        ECMemory::PopPoolId(id);
    }
};

} // namespace GraphicsStructures

#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"

namespace GraphicsStructures
{
class PoolIdScope
{
  public:
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i)
    {
        ECMemory::PushPoolId(i);
    }
    ~PoolIdScope()
    {
        ECMemory::PopPoolId(id);
    }
};

} // namespace GraphicsStructures

#include "IntLimits.h"
#include "ECBase/ECDynArray.h"

template __declspec(noinline) __declspec(nothrow) void std::vector<unsigned int>::_Tidy();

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
#include "GraphicsStructures/ConstructMergeObjectTask.h"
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

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

} // namespace ECMemory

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

template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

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

extern float g_triangulateInfinity;

template <class T> __declspec(noinline) void ECBase::ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

#include <stddef.h>

template __declspec(noinline) __declspec(nothrow) void std::vector<Renderer::LightState *>::_Tidy();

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

template <> std::vector<MeshLightmapRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

struct PoolIdScope
{
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i)
    {
        PushPoolId(i);
    }
    ~PoolIdScope()
    {
        PopPoolId(id);
    }
};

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
    dev->LoadMeshFromXFile(reinterpret_cast<int>(modelName), reinterpret_cast<int>(&a0), reinterpret_cast<int>(&a1),
                           reinterpret_cast<int>(&a2), reinterpret_cast<int>(&a3), reinterpret_cast<int>(&a4),
                           reinterpret_cast<int>(&indices));
    void *stream =
        OpenMeshXml(*static_cast<const ECBase::ECString *>(dir), *static_cast<const ECBase::ECString *>(name));
    WriteMeshGroupXml(stream, name, &a0, &a1, &a2, &a3, &a4, &indices);
    CloseMeshXml(stream);
}

static __forceinline void LoadDependencies(GraphicsStructures::DependencyList &dependencies,
                                           const ECBase::ECString &file)
{
    dependencies.Load(&file);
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
