// The original translation unit of the object 0x00576FA0..0x005774A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)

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

#include "Geometry.h"

extern float g_triangulateInfinity;

template <class T> __declspec(noinline) void ECBase::ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

static __forceinline void LoadDependencies(GraphicsStructures::DependencyList &dependencies,
                                           const ECBase::ECString &file)
{
    dependencies.Load(&file);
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
