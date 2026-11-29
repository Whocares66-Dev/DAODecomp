#include "ECBase/ECDynArray.h"
template <> __declspec(nothrow) void std::vector<unsigned>::_Tidy();
template <> __forceinline ECBase::ECDynArray<unsigned>::~ECDynArray()
{
}

#include "GraphicsStructures/GraphicsStructuresManager.h"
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
#include "GraphicsStructures/ConstructObjectTask.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Point4f.h"
#include "Renderer/LightStatePool.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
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

template <> void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::_Tidy();
template <> void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::_Tidy();
template <> void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::_Tidy();
template <> void std::vector<GraphicsStructures::Object *>::_Tidy() throw();

template <> void std::vector<unsigned int>::resize(size_type);
template <> GraphicsStructures::Array<Math::Point4f>::~Array() throw();
template <> GraphicsStructures::Array<Math::Vector4f>::~Array() throw();

namespace GraphicsStructures
{
void *CreatePolygonPrimitive(void *points, unsigned int count, void *corners, unsigned int cornerCount, int a, int b);
void TriangulatePolygon(ECBase::ECDynArray<unsigned int> *indices, Array<Math::Vector4f> *points,
                        Array<Math::Vector4f> *out);
void *CreateSphereDeviceMesh(const Math::Vector4f *centre, float radius, int segments);
} // namespace GraphicsStructures
namespace GraphicsStructures
{
void __cdecl ApplyLightmapsOrTextureVariant(void *object, void *lightmaps, void *variant);
}

namespace GraphicsStructures
{
void *__cdecl CreateBoxDeviceMesh(void *corner0, void *corner1);
}

inline Resources::~Resources()
{
    Release();
}

extern ECBase::ECString g_emptyString;
extern ECBase::ECString g_mmhExtension;
extern ECBase::ECString g_xmlExtension;
extern int DAT_00af046c;
extern bool g_vfxModelLoadInProgress;

namespace XMLParser2
{
IXMLParser *CreateXMLParser(void *buffer, unsigned int length);
void DestroyXMLParser(IXMLParser *parser);
} // namespace XMLParser2

#include "GraphicsStructures/LoadMorph.h"

GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::GraphicsStructuresManager::s_instance;

// FUNCTION: 0x00572500
GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::GraphicsStructuresManager::Get()
{
    return s_instance;
}

// FUNCTION: 0x00572510
void __cdecl GraphicsStructures::GraphicsStructuresManager::Destroy()
{
    if (s_instance != 0)
    {
        delete s_instance;
        s_instance = 0;
    }
}

// From
// src/Rendering/0x00572530_GraphicsStructures_GraphicsStructuresManager_DestroyObject.cpp
// FUNCTION: 0x00572530
bool GraphicsStructures::GraphicsStructuresManager::DestroyObject(void *objectIface, int batched)
{
    if (objectIface != 0)
    {
        Graphics::IBaseObject *iface = static_cast<Graphics::IBaseObject *>(objectIface);
        Object &obj = static_cast<Object &>(*iface);
        unsigned int flags = obj.GetFlags();
        if ((flags & 2) == 0)
        {
            if (batched == 0)
            {
                batched = (int)g_graphics->GetCurrentScene();
            }
            ((Graphics::ISceneInstance *)batched)->SetObjectDetached((Graphics::IBaseObject *)objectIface, 1);
            Object::ReleaseContents(&obj);
        }
        return true;
    }
    return false;
}

// From
// src/Rendering/0x00572590_GraphicsStructures_GraphicsStructuresManager_GetObject.cpp
// FUNCTION: 0x00572590
void *GraphicsStructures::GraphicsStructuresManager::GetObject(int handle)
{
    void *p = FindByName((void *)handle);
    if (p != 0)
    {
        return static_cast<Object *>(static_cast<Graphics::IBaseObject *>(p));
    }
    return 0;
}

// From
// src/Rendering/0x005725B0_GraphicsStructures_GraphicsStructuresManager_GetRenderable.cpp
// FUNCTION: 0x005725B0
void *GraphicsStructures::GraphicsStructuresManager::GetRenderable(int handle)
{
    void *p = FindByName((void *)handle);
    if (p != 0)
    {
        Object *object = static_cast<Object *>(static_cast<Graphics::IBaseObject *>(p));
        return static_cast<Graphics::IRenderable *>(object);
    }
    return 0;
}

// FUNCTION: 0x005725D0
void GraphicsStructures::GraphicsStructuresManager::ReplaceFirstMeshNode(void *objectIface, void *mesh)
{
    Graphics::IBaseObject *object = static_cast<Graphics::IBaseObject *>(objectIface);
    IObjectNodeMesh *node = static_cast<IObjectNodeMesh *>(object->GetSingleMeshInterface());
    if (node != 0)
    {
        node->ReplaceMesh(mesh);
        object->SetFlagBits(0x200);
    }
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

// From
// src/Rendering/0x00573880_GraphicsStructures_GraphicsStructuresManager_ApplyLightmapToExistingModel.cpp
// FUNCTION: 0x00573880
void GraphicsStructures::GraphicsStructuresManager::ApplyLightmapToExistingModel(void *object, void *block, int a3,
                                                                                 int pool)
{
    ScopedPoolId scope(pool);
    ObjectParams *params = static_cast<ObjectParams *>(block);
    GraphicsStructures::ApplyLightmapsOrTextureVariant(object, &params->meshes, &params->pool);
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
                ->EqualsNoCase((ECBase::ECString *)name))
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
    lightStatePool.Release(&lightState);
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
        s_task.Reset(&s_doneEvent, *(const ECBase::ECDynArray<ECBase::ECString> *)a, name, Stub::ReturnMaxInt(),
                     ECMemory::GetCurrentPoolId(), c, d, e);
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task *)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void *)s_task.unk18;
    }
    return this->CreateMergeObjectDirect(a, (void *)&name, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
}

#include "Geometry.h"
#include "GraphicsStructures/Array.h"
#include "ECBase/ECDynArray.h"

extern float g_triangulateInfinity;

template <class T> __declspec(noinline) void ECBase::ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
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

// FUNCTION: 0x00578340
void *GraphicsStructures::GraphicsStructuresManager::CreateObject(void *objectParams)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
    {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, objectParams, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task *)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void *)s_task.unk18;
    }
    ObjectParams *o = static_cast<ObjectParams *>(objectParams);
    return this->CreateObjectDirect(objectParams, &o->name2, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(),
                                    o->unk38, o->unk3C, o->groupsMask, &o->word, &o->pool, &o->meshes);
}

// FUNCTION: 0x005784A0
void *GraphicsStructures::GraphicsStructuresManager::CreateObjectFromArgs(void *name, void *name2, int a, int b, int c,
                                                                          void *name3, void *variant)
{
    void *v = variant;
    ObjectParams params;
    params.name = *static_cast<const ECBase::ECString *>(name);
    params.name2 = *static_cast<const ECBase::ECString *>(name2);
    params.unk38 = a;
    params.unk3C = b;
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
    void *prim = CreatePolygonPrimitive(points, count, &triangles[0], triangles.size, a, b);
    Object *this_00;
    if (prim != 0)
    {
        this_00 = static_cast<Object *>(static_cast<Graphics::IBaseObject *>(prim));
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
                ->EqualsNoCase((ECBase::ECString *)name))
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
                    if (meshes.GetOrDefault(i)->Get()->GetName()->EqualsNoCase(static_cast<ECBase::ECString *>(name)))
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
    static char s_mshExtension[28];
    const ECBase::ECString &right =
        lower.find(*(ECBase::ECString *)s_mshExtension, 0) != -1 ? g_emptyString : *(ECBase::ECString *)s_mshExtension;
    ECBase::ECString t1 = lower + right;
    Multithreading::SynchSafePointer<GraphicsStructures::Mesh> result(0);
    Resources res = Resources::Find(t1 + g_xmlExtension, DAT_00af046c);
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
                    if (s->EqualsNoCase((ECBase::ECString *)name))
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

// FUNCTION: 0x0057A6F0
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::GraphicsStructuresManager::
    LoadObjectBlueprint(void *name)
{
    ECBase::ECString lower = ((ECBase::ECString *)name)->ToLowerAscii();
    const ECBase::ECString &ext = lower.find(g_mmhExtension, 0) != -1 ? g_emptyString : g_mmhExtension;
    ECBase::ECString path = lower + ext;
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Resources res = Resources::Find(path + g_xmlExtension, DAT_00af046c);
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
                    static char s_phyExtension[28];
                    ECBase::ECString phyPath = path.Left(path.length() - 4) + *(ECBase::ECString *)s_phyExtension;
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
                if (str->EqualsNoCase((ECBase::ECString *)name))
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

// The executable emits DependencyList's composite destructor out of line.
template <> void std::vector<Resources>::_Tidy();
template <> void std::list<std::pair<const wchar_t *const, DependencyEntry> >::_Tidy() throw();

// FUNCTION: 0x00577140
GraphicsStructures::DependencyList::~DependencyList()
{
}
