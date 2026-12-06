#include "PCH/GraphicsPCH.h"
#ifndef WIN32
#define WIN32
#endif

#include <fstream>
#include <intrin.h>
#include <limits>
#include <new>
#include <stddef.h>
#include <string>
#include <vector>
#include <xmmintrin.h>

#include "IntLimits.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECMemory/PoolScope.h"
#include "Multithreading/Event.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ThreadManager.h"
#include "Math/Point4f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "ChunkPool.h"
#include "Geometry.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/LightState.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/ConstructMorphMergeObjectTask.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include "GraphicsStructures/DependencyList.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectParams.h"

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

template <> inline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

struct Vector3f;

namespace GraphicsStructures
{
Graphics::IBaseObject *__cdecl CreatePolygonPrimitive(const Vector3f *lines, unsigned int lineCount,
                                                      const Vector3f *triangles, int triangleCount,
                                                      const Math::Vector4f *triangleColor,
                                                      const Math::Vector4f *lineColor);

void __cdecl TriangulatePolygon(ECBase::ECDynArray<unsigned int> *__restrict indices,
                                Array<Math::Vector4f> *__restrict points, Array<Math::Vector4f> *__restrict out);
} // namespace GraphicsStructures

float g_triangulateInfinity = std::numeric_limits<float>::infinity();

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
