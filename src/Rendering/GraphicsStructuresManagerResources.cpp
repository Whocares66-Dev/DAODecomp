#include "PCH/GraphicsPCH.h"
#ifndef WIN32
#define WIN32
#endif

#include <intrin.h>
#include <limits>

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECMemory/PoolScope.h"
#include "ECResMan.h"
#include "Resources.h"
#include "WideStringStream.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/ThreadManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/DependencyList.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/LoadMorph.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshBuilderGFF.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "GraphicsStructures/ModelHierarchyReader.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/PHYLoader.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser3000/ExpatParser.h"

extern Eclipse::IGraphicsInternal *g_graphics;
extern ECBase::ECString g_emptyString;
extern const unsigned int DAT_00AF046C;
extern unsigned char g_vfxModelLoadInProgress;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace ECMemory
{
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();

inline PoolScope::~PoolScope()
{
    PopPoolId(poolId);
}
} // namespace ECMemory

namespace XMLParser2
{
IXMLParser *CreateXMLParser(void *buffer, unsigned int length);
void DestroyXMLParser(IXMLParser *parser);
} // namespace XMLParser2

namespace GraphicsStructures
{
void __cdecl ApplyLightmapsOrTextureVariant(void *object, void *lightmaps, void *variant);
} // namespace GraphicsStructures

inline Resources::~Resources()
{
    Release();
}

// External COMDAT owned by XMLToGff4Converter.cpp.
template <> WStringMap<Gff4::FlatRef>::~WStringMap();

// External specialization owned by ConstructObjectTask_Execute.cpp (0x00572810).
template <> void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong();

// FUNCTION: 0x00574CB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh>>::Back
// FUNCTION: 0x00574D10 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph>>::Back
// FUNCTION: 0x00574D70 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::Back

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
