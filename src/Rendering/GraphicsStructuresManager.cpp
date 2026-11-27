#include "GraphicsStructures/GraphicsStructuresManager.h"
#include <fstream>
#include "GraphicsStructures/Object.h"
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
#include "Renderer/LightStatePool.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include <string>
#include <vector>

namespace Graphics {
class IObjectIface {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual unsigned int vfA0();
    virtual unsigned int vfA4();
};
}


namespace Graphics {
class GraphicsDevice {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20();
    virtual ISceneInstance* vf24();
};
}


extern Graphics::GraphicsDevice* g_graphics;

namespace GraphicsStructures {
__declspec(align(16)) struct Vec3 {
    float x, y, z, w;
};
}


namespace GraphicsStructures {
void* CreateSphereDeviceMesh(Vec3* centre, float radius, int segments);
}


namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
}


namespace ECMemory {
void __cdecl PopPoolId(unsigned int id) throw();
}


class PoolScope {
public:
    unsigned int id;
    PoolScope(unsigned int i) : id(i) { ECMemory::PushPoolId(i); }
    ~PoolScope() throw() { ECMemory::PopPoolId(id); }
};

namespace GraphicsStructures {
void __cdecl ApplyLightmapsOrTextureVariant(void* object, void* lightmaps, void* variant);
}


namespace GraphicsStructures {
void* __cdecl CreateBoxDeviceMesh(Vec3* corner0, Vec3* corner1);
}

inline Resources::~Resources() { Release(); }

extern ECBase::ECString g_emptyString;
extern ECBase::ECString g_mmhExtension;
extern ECBase::ECString g_xmlExtension;
extern int DAT_00af046c;
extern bool g_vfxModelLoadInProgress;

namespace XMLParser2 {
IXMLParser* CreateXMLParser(void* buffer, unsigned int length);
void DestroyXMLParser(IXMLParser* parser);
}

namespace GraphicsStructures {
Multithreading::SynchSafePointer<Morph> LoadMorph(void* name, void* device);
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

GraphicsStructures::GraphicsStructuresManager* GraphicsStructures::GraphicsStructuresManager::s_instance;

// FUNCTION: 0x00572500
GraphicsStructures::GraphicsStructuresManager* GraphicsStructures::GraphicsStructuresManager::Get()
{
    return s_instance;
}

// FUNCTION: 0x00572510
void __cdecl GraphicsStructures::GraphicsStructuresManager::Destroy()
{
    if (s_instance != 0) {
        delete s_instance;
        s_instance = 0;
    }
}

// From src/Rendering/0x00572530_GraphicsStructures_GraphicsStructuresManager_DestroyObject.cpp
// FUNCTION: 0x00572530
bool GraphicsStructures::GraphicsStructuresManager::DestroyObject(void* objectIface, int batched)
{
    if (objectIface != 0) {
        char* obj = (char*)objectIface - 8;
        unsigned int flags = ((Graphics::IObjectIface*)(obj + 8))->vfA4();
        if ((flags & 2) == 0) {
            if (batched == 0) {
                batched = (int)g_graphics->vf24();
            }
            ((Graphics::ISceneInstance*)batched)->SetObjectDetached((Graphics::IBaseObject*)objectIface, 1);
            Object::ReleaseContents(obj);
        }
        return true;
    }
    return false;
}

// From src/Rendering/0x00572590_GraphicsStructures_GraphicsStructuresManager_GetObject.cpp
// FUNCTION: 0x00572590
void * GraphicsStructures::GraphicsStructuresManager::GetObject(int handle)
{
    void* p = FindByName((void*)handle);
    if (p != 0) {
        return (char*)p - 8;
    }
    return 0;
}

// From src/Rendering/0x005725B0_GraphicsStructures_GraphicsStructuresManager_GetRenderable.cpp
// FUNCTION: 0x005725B0
void * GraphicsStructures::GraphicsStructuresManager::GetRenderable(int handle)
{
    void* p = FindByName((void*)handle);
    if (p != 0) {
        char* q = (char*)p - 8;
        if (q != 0) {
            return q + 4;
        }
    }
    return 0;
}

// From src/Rendering/0x00573010_GraphicsStructures_GraphicsStructuresManager_GetUnitSphereDeviceMesh.cpp
// FUNCTION: 0x00573010
void* GraphicsStructures::GraphicsStructuresManager::GetUnitSphereDeviceMesh()
{
    if (unitSphereDeviceMesh == 0) {
        GraphicsStructures::Vec3 centre;
        centre.x = 0.0f;
        centre.y = 0.0f;
        centre.z = 0.0f;
        unitSphereDeviceMesh = GraphicsStructures::CreateSphereDeviceMesh(&centre, 1.0f, 8);
    }
    return unitSphereDeviceMesh;
}

// FUNCTION: 0x00573060
void* GraphicsStructures::GraphicsStructuresManager::GetUnitBoxDeviceMesh()
{
    if (unitBoxDeviceMesh == 0) {
        GraphicsStructures::Vec3 lo;
        GraphicsStructures::Vec3 hi;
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

// From src/Rendering/0x00573880_GraphicsStructures_GraphicsStructuresManager_ApplyLightmapToExistingModel.cpp
// FUNCTION: 0x00573880
void GraphicsStructures::GraphicsStructuresManager::ApplyLightmapToExistingModel(void* object, void* block, int a3, int pool)
{
    PoolScope scope(pool);
    GraphicsStructures::ApplyLightmapsOrTextureVariant(object, (char*)block + 0x7c, (char*)block + 0x60);
}

// FUNCTION: 0x005738F0
void* GraphicsStructures::GraphicsStructuresManager::FindByName(void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int count = objects.InlineSize();
    for (unsigned int i = 0; i < count; ++i) {
        if (((ECBase::ECString*)((Graphics::IBaseObject*)*objects.GetOrDefault(i))->slot02())->EqualsNoCase((ECBase::ECString*)name)) {
            return (void*)*objects.GetOrDefault(i);
        }
    }
    return 0;
}

// FUNCTION: 0x00573A00
void GraphicsStructures::GraphicsStructuresManager::GetMemoryFootprint(int* total, int* other)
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
        for (int i = 0; i < count; ++i) {
            if (meshes[i].target) {
                meshes[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
    {
        int count = objectBlueprints.InlineSize();
        for (int i = 0; i < count; ++i) {
            if (objectBlueprints[i].target) {
                objectBlueprints[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
    {
        int count = morphs.InlineSize();
        for (int i = 0; i < count; ++i) {
            if (morphs[i].target) {
                morphs[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
    {
        int count = objects.InlineSize();
        for (int i = 0; i < count; ++i) {
            if (objects[i]) {
                ((Graphics::IBaseObject*)objects[i])->GetMemoryFootprint(&systemBytes, &videoBytes);
                *total += systemBytes;
                *other += videoBytes;
            }
        }
    }
}

// FUNCTION: 0x00575110
void GraphicsStructures::GraphicsStructuresManager::ReleaseDeviceResources()
{
    Graphics::GraphicsDriver* drv = Graphics::GetSubmitDriver();
    if (unitSphereDeviceMesh != 0) {
        drv->DestroyBatch((Graphics::Batch*)unitSphereDeviceMesh);
        unitSphereDeviceMesh = 0;
    }
    if (unitBoxDeviceMesh != 0) {
        drv->DestroyBatch((Graphics::Batch*)unitBoxDeviceMesh);
        unitBoxDeviceMesh = 0;
    }
    ((Renderer::LightStatePool*)lightStatePool)->ReleaseAll();
}

// FUNCTION: 0x00575170
void* GraphicsStructures::GraphicsStructuresManager::CreateMergeObjectWithMorph(void* name, int a, int b, int c, int d)
{
    if (*(int*)((char*)name + 0x14) == 0) {
        return 0;
    }
    Multithreading::SynchSafePointer<Morph> morph = GetMorph(name);
    if (morph.target == 0) {
        return 0;
    }
    char* base = (char*)morph.Get();
    Graphics::IBaseObject* p = (Graphics::IBaseObject*)CreateMergeObject(base + 0x90, *(const ECBase::ECString*)a, b, c, d);
    if (p != 0) {
        p->SetMorph(&morph, 0);
    }
    return p;
}

// FUNCTION: 0x00575250
void GraphicsStructures::GraphicsStructuresManager::UnregisterObject(void* object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    objects.RemoveValue(*(unsigned int*)&object);
}

// FUNCTION: 0x005752D0
void GraphicsStructures::GraphicsStructuresManager::ReleaseLightState(void* lightState)
{
    ((Renderer::LightStatePool*)lightStatePool)->Release(&lightState);
}

// FUNCTION: 0x005771B0
void* GraphicsStructures::GraphicsStructuresManager::CreateMergeObject(void* a, const ECBase::ECString& name, int c, int d, int e)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructMergeObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, *(const ECBase::ECDynArray<ECBase::ECString>*)a, *(const std::wstring*)&name, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task*)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void*)s_task.unk18;
    }
    return this->CreateMergeObjectDirect(a, (void*)&name, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
}

// FUNCTION: 0x00578340
void* GraphicsStructures::GraphicsStructuresManager::CreateObject(void* objectParams)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, objectParams, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task*)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void*)s_task.unk18;
    }
    char* o = (char*)objectParams;
    return this->CreateObjectDirect(objectParams, o + 0x1c, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(),
                                    *(int*)(o + 0x38), *(int*)(o + 0x3c), *(int*)(o + 0x40),
                                    o + 0x44, o + 0x60, o + 0x7c);
}

// FUNCTION: 0x005784A0
void* GraphicsStructures::GraphicsStructuresManager::CreateObjectFromArgs(void* name, void* name2, int a, int b, int c, void* name3, void* variant)
{
    void* v = variant;
    ObjectParams params;
    params.name = *static_cast<const ECBase::ECString*>(name);
    params.name2 = *static_cast<const ECBase::ECString*>(name2);
    params.unk38 = a;
    params.unk3C = b;
    params.unk40 = c;
    params.word = *static_cast<const ECBase::ECString*>(name3);
    params.pool = *static_cast<const ECBase::ECString*>(v);
    void* result = this->CreateObject(&params);
    return result;
}

// FUNCTION: 0x00578700
void GraphicsStructures::GraphicsStructuresManager::RegisterObject(void* object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    objects.push_back(*(unsigned int*)&object);
}

// FUNCTION: 0x00578780
bool GraphicsStructures::GraphicsStructuresManager::FindObjectsByModelName(void* name, void* outVector)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<unsigned int>* out = (ECBase::ECDynArray<unsigned int>*)outVector;
    out->Clear(false);
    unsigned int count = objects.size();
    for (unsigned int i = 0; i < count; ++i) {
        if (((ECBase::ECString*)((Graphics::IBaseObject*)objects[i])->GetModelName())->EqualsNoCase((ECBase::ECString*)name)) {
            out->push_back(objects[i]);
        }
    }
    if (out->size() > 0) {
        return true;
    }
    return false;
}

// FUNCTION: 0x005788B0
void* GraphicsStructures::GraphicsStructuresManager::OpenMeshXml(const ECBase::ECString& dir, const ECBase::ECString& name)
{
    std::wofstream* stream = new std::wofstream();
    ECBase::ECString fullName = dir + name + L".msh.xml";
    std::wstring path = fullName.c_str();
    std::string narrow(path.begin(), path.end());
    stream->open(narrow.c_str(), std::ios::out);
    *stream << L"<?xml version=\"1.0\" ?>\n";
    *stream << L"<ModelMeshData Name=\"" << name.c_str() << L"\" Version=\"1\">\n";
    return stream;
}

// From src/Rendering/0x00579300_GraphicsStructures_GraphicsStructuresManager_CloseMeshXml.cpp
// FUNCTION: 0x00579300
void GraphicsStructures::GraphicsStructuresManager::CloseMeshXml(void* stream)
{
    std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >*)stream;
    if (s != 0) {
        std::operator<<(*s, L"</ModelMeshData>");
        s->close();
        delete s;
    }
}

// FUNCTION: 0x00579960
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::GraphicsStructuresManager::FindOrLoadMesh(void* name, int unused)
{
    Multithreading::SynchSafePointer<Mesh> local = this->FindMesh(name);
    if (local.target != 0) {
        return local;
    }
    return this->LoadMesh(name);
}

// FUNCTION: 0x00579A30
Multithreading::SynchSafePointer<GraphicsStructures::Morph> GraphicsStructures::GraphicsStructuresManager::GetMorph(void* name)
{
    return FindOrLoadMorph(name, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
}

// FUNCTION: 0x00579A70
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::GraphicsStructuresManager::LoadMesh(void* name)
{
    GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionFromMeshName(name);
    ECBase::ECString lower = ((ECBase::ECString*)name)->ToLowerAscii();
    static char s_mshExtension[28];
    const ECBase::ECString& right = lower.find(*(ECBase::ECString*)s_mshExtension, 0) != -1 ? g_emptyString : *(ECBase::ECString*)s_mshExtension;
    ECBase::ECString t1 = lower + right;
    Multithreading::SynchSafePointer<GraphicsStructures::Mesh> result(0);
    Resources res = Resources::Find(t1 + g_xmlExtension, DAT_00af046c);
    if (res.resource != 0) {
        XMLParser2::IXMLParser* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        GraphicsStructures::MeshBuilderXML2* piVar7 = new GraphicsStructures::MeshBuilderXML2(parser, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        if (parser->Parse()) {
            result = reinterpret_cast<const Multithreading::SynchSafePointer<GraphicsStructures::Mesh>&>(piVar7->TakeResult());
        }
        if (piVar7 != 0) {
            delete piVar7;
        }
        XMLParser2::DestroyXMLParser(parser);
    }
    GraphicsStructures::StreamDataXMLBuilder::ClearFullPrecisionPositions();
    if (result.target == 0) {
        GraphicsStructures::MeshBuilderGFF gff(D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        if (gff.Load(name)) {
            result = gff.GetMesh();
        }
    }
    if (result.target != 0) {
        this->AddMesh(&result);
    }
    return result;
}

// FUNCTION: 0x00579D20
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::GraphicsStructuresManager::FindObjectBlueprint(void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int count = objectBlueprints.InlineSize();
    unsigned int i = 0;
    if (i < count) {
        do {
            if (objectBlueprints.GetOrDefault(i)->target != 0) {
                if (objectBlueprints.GetOrDefault(i)->target != 0) {
                    ECBase::ECString* s = (ECBase::ECString*)((char*)objectBlueprints.GetOrDefault(i)->Get() + 8);
                    if (s->EqualsNoCase((ECBase::ECString*)name)) {
                        Multithreading::SynchSafePointer<ObjectBlueprint> local(*objectBlueprints.GetOrDefault(i));
                        local.MakeStrong();
                        return local;
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    return Multithreading::SynchSafePointer<ObjectBlueprint>((void*)0);
}

// FUNCTION: 0x0057A0A0
unsigned char GraphicsStructures::GraphicsStructuresManager::ExportObjectMorphXml(void* object8, void* name, void* arg)
{
    if (object8 != 0) {
        void* other = ((GraphicsStructures::Object*)((char*)object8 - 8))->GetMorphSafePointer();
        Multithreading::SynchSafePointer<Morph> sp(*(Multithreading::SynchSafePointer<Morph>*)other);
        if (sp.target == 0) {
        } else {
            if (*(int*)((char*)name + 0x14) != 0) {
                char* holder = (char*)sp.Get();
                ((ECBase::ECString*)(holder + 8))->operator=(*(ECBase::ECString*)name);
            }
            return sp.Get()->WriteXML(*static_cast<WideStringStream*>(arg));
        }
    }
    return 0;
}

// FUNCTION: 0x0057A6F0
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>
GraphicsStructures::GraphicsStructuresManager::LoadObjectBlueprint(void* name)
{
    ECBase::ECString lower = ((ECBase::ECString*)name)->ToLowerAscii();
    const ECBase::ECString& ext = lower.find(g_mmhExtension, 0) != -1 ? g_emptyString : g_mmhExtension;
    ECBase::ECString path = lower + ext;
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    Graphics::GraphicsDriver* driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Resources res = Resources::Find(path + g_xmlExtension, DAT_00af046c);
    if (res.resource != 0) {
        unsigned char* mmhData = 0;
        unsigned char* phyData = 0;
        int mmhSize = 0;
        int phySize = 0;
        XMLToGff4Converter conv((const char*)res.Data(), res.Size());
        bool mmhOk = conv.BuildMMH(&mmhData, &mmhSize, 0x20204350);
        unsigned char hasPhy = 0;
        if (mmhOk && conv.BuildPHY(&phyData, &phySize, &hasPhy, 0x20204350)) {
            ModelHierarchyReader reader((unsigned int)driver);
            if (reader.ReadGff4(mmhData, mmhSize)) {
                result = reader.GetBlueprint();
                if (result.target != 0 && hasPhy != 0) {
                    PHYLoader loader(*(Multithreading::SynchSafePointer<int>*)&result);
                    loader.LoadPHY(phyData, phySize, 1);
                }
            }
        }
    } else {
        ModelHierarchyReader reader((unsigned int)driver);
        if (reader.LoadModelHierarchy(&path)) {
            result = reader.GetBlueprint();
            if (result.target != 0) {
                if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId || g_vfxModelLoadInProgress == 0) {
                    PHYLoader loader(*(Multithreading::SynchSafePointer<int>*)&result);
                    static char s_phyExtension[28];
                    ECBase::ECString phyPath = path.Left(path.length() - 4) + *(ECBase::ECString*)s_phyExtension;
                    loader.LoadFromResource(&phyPath, 1);
                }
            }
        }
    }
    if (result.target != 0) {
        this->AddObjectBlueprint(&result);
    }
    return result;
}

// FUNCTION: 0x0057AD10
void GraphicsStructures::GraphicsStructuresManager::AddMesh(void* handle)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    meshes.push_back(*(Multithreading::SynchSafePointer<Mesh>*)handle);
    meshes.Back().MakeWeak();
}

// FUNCTION: 0x0057ADA0
Multithreading::SynchSafePointer<GraphicsStructures::Morph> GraphicsStructures::GraphicsStructuresManager::FindOrLoadMorph(void* name, void* device)
{
    Multithreading::SynchSafePointer<Morph> result((void*)0);
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        unsigned int count = morphs.size();
        for (unsigned int i = 0; i < count; ++i) {
            if (morphs.GetOrDefault(i)->target) {
                ECBase::ECString* str = &morphs.GetOrDefault(i)->Get()->name;
                if (str->EqualsNoCase((ECBase::ECString*)name)) {
                    result = *morphs.GetOrDefault(i);
                    result.MakeStrong();
                    return result;
                }
            }
        }
    }
    result = GraphicsStructures::LoadMorph(name, device);
    if (result.target) {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        morphs.push_back(result);
        morphs.Back().MakeWeak();
    }
    return result;
}

// FUNCTION: 0x0057AFB0
unsigned char GraphicsStructures::GraphicsStructuresManager::AddObjectMorphTargets(void* object8, const ECBase::ECString& name, void* preset)
{
    if (!object8) return 0;
    {
        GraphicsStructures::Object* obj = (GraphicsStructures::Object*)((char*)object8 - 8);
        Multithreading::SynchSafePointer<Morph> p(*obj->GetMorphSafePointer());
        if (p.target != 0) {
            p.MakeWeak();
        }
        unsigned char success = ((Graphics::IBaseObject*)object8)->AddMorphTargets(&name, preset);
        if (!success) {
            return 0;
        }
        if (!(*obj->GetMorphSafePointer() == p)) {
            if (!((Eclipse::IGraphicsInternal*)g_graphics)->IsGameRenderingEnabled() && p.target != 0) {
                char* dwFirst = (char*)obj->GetMorphSafePointer()->Get();
                char* dwSecond = (char*)p.Get();
                dwSecond += 8;
                dwFirst += 8;
                if (*(ECBase::ECString*)dwSecond == *(ECBase::ECString*)dwFirst) {
                    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
                }
            }
            {
                Multithreading::ScopedLock lock(&mutex, false);
                lock.Lock(-1);
                Multithreading::SynchSafePointer<Morph>* ptr = obj->GetMorphSafePointer();
                morphs.push_back(*ptr);
                morphs.Back().MakeWeak();
            }
        }
        return obj->GetMorphSafePointer()->target != 0;
    }
}

// FUNCTION: 0x0057B250
GraphicsStructures::GraphicsStructuresManager* GraphicsStructures::GraphicsStructuresManager::Create()
{
    GraphicsStructuresManager* p = new GraphicsStructuresManager();
    s_instance = p;
    return p;
}

// FUNCTION: 0x0057B2D0
void GraphicsStructures::GraphicsStructuresManager::AddObjectBlueprint(void* handle)
{
    if (*(int*)handle != 0) {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        objectBlueprints.push_back(*(Multithreading::SynchSafePointer<ObjectBlueprint>*)handle);
        objectBlueprints.Back().MakeWeak();
    }
}

// FUNCTION: 0x0057B370
void* GraphicsStructures::GraphicsStructuresManager::CreateObjectDirect(
    void* name, void* objectName, int a3, int pool, int w1, int w2, int w3,
    void* replaceNode, void* variant, void* lightmaps)
{
    PoolScope scope(pool);
    ECBase::ECString lowered = static_cast<const ECBase::ECString*>(name)->ToLowerAscii();
    unsigned int idx = lowered.find(g_mmhExtension, 0);
    if (idx != (unsigned int)-1)
        lowered = lowered.CheckedSubstring(0, idx);

    Multithreading::SynchSafePointer<ObjectBlueprint> handle = FindObjectBlueprint(&lowered);
    if (!handle.target) {
        handle = LoadObjectBlueprint(&lowered);
        if (!handle.target)
            return 0;
    }

    Object* inst = handle.Get()->Instantiate(
        *static_cast<const ECBase::ECString*>(objectName), w1, w2, w3,
        ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    void* result;
    if (inst) {
        inst->CacheSoundMaterial();
        if (static_cast<ECBase::ECString*>(replaceNode)->size() != 0)
            ReplaceFirstMeshNode(static_cast<Graphics::IBaseObject*>(inst), replaceNode);
        result = static_cast<Graphics::IBaseObject*>(inst);
        ApplyLightmapsOrTextureVariant(result, lightmaps, variant);
    } else {
        result = 0;
    }
    return result;
}
