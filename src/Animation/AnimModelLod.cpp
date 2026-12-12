// The original translation unit of the object 0x00A6CB00..0x00A6DD60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "AnimModelLod.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Graphics/MaterialObjectManager.h"
#include "Gff4/StructReader.h"
#include "ECMemory/PoolScope.h"
#include "IntLimits.h"

extern const unsigned int DAT_00AF0468;

template __declspec(noinline) bool std::vector<Resources>::empty() const;

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00A6CB00
bool AnimModelLod::Entry::PollResources()
{
    if (!resourcesReady)
    {
        unsigned count = resources.size();
        while (nextResourceIndex < count)
        {
            if (resources[nextResourceIndex].State() == 1)
                return false;
            ++nextResourceIndex;
        }
        resourcesReady = true;
    }
    return resourcesReady;
}

// FUNCTION: 0x00A6CB70
bool AnimModelLod::Poll(Graphics::IBaseObject **outResult)
{
    if (!taskQueued)
    {
        bool ok = true;
        unsigned int count = size();
        for (unsigned int i = 0; i < count; ++i)
        {
            Entry *entry = static_cast<Entry *>(*At(i));
            if (entry)
                ok &= entry->PollResources();
        }
        if (ok == true)
        {
            taskFinishedEvent.Reset();
            Multithreading::ThreadManager::Get()->QueueTask(constructTask, 0);
            taskQueued = true;
        }
    }
    if (taskQueued == true && taskFinished == false)
        taskFinished = taskFinishedEvent.Wait(0);

    Graphics::IBaseObject *result;
    if (!TryPollResult(result))
        result = 0;
    *outResult = result;
    return taskFinished;
}

// FUNCTION: 0x00A6CC60
AnimModelLod::Entry::~Entry()
{
}

// FUNCTION: 0x00A6CCE0 std::_Uninit_copy<Multithreading::SynchSafePointer<Graphics::MaterialObject>*,Multithreading::SynchSafePointer<Graphics::MaterialObject>*,std::allocator<Multithreading::SynchSafePointer<Graphics::MaterialObject> > >

// FUNCTION: 0x00A6CD80 std::_Uninit_fill_n<Multithreading::SynchSafePointer<Graphics::MaterialObject>*,unsigned int,Multithreading::SynchSafePointer<Graphics::MaterialObject>,std::allocator<Multithreading::SynchSafePointer<Graphics::MaterialObject> > >

// FUNCTION: 0x00A6CE20
void AnimModelLod::DestroyEntries(bool eraseAll)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete static_cast<Entry *>(ElementAt(i));
    }
    if (eraseAll)
    {
        clear();
        std::vector<void *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

// FUNCTION: 0x00A6CF40
AnimModelLod::~AnimModelLod()
{
    if (taskQueued == 1 && taskFinished == 0)
    {
        if (!Multithreading::ThreadManager::Get()->RemoveTask(constructTask))
        {
            if (!taskFinishedEvent.Wait(0))
                taskFinishedEvent.Wait(0xffffffff);
            if (constructTask->constructedObject != 0)
                delete constructTask->constructedObject;
        }
    }
    delete constructTask;
    constructTask = 0;
    DestroyEntries(false);
}

// FUNCTION: 0x00A6D010 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::_Ufill

// FUNCTION: 0x00A6D050 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::_Umove<Multithreading::SynchSafePointer<Graphics::MaterialObject>*>

// FUNCTION: 0x00A6D080 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::_Insert_n

// FUNCTION: 0x00A6D320 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::resize

// FUNCTION: 0x00A6D410 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::insert

// FUNCTION: 0x00A6D4A0 std::vector<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::push_back

// FUNCTION: 0x00A6D530 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::ECDynArray

// FUNCTION: 0x00A6D5A0
void AnimModelLod::Entry::RequestResources()
{
    static ECBase::ECString s_fileName;
    static ECBase::ECString s_extension;
    static ECBase::ECString s_maoExtension(L"mao");
    static ECBase::ECString s_mshExtension(L"msh");
    static ECBase::ECString s_mmhExtension(L".mmh");

    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    ptrA = mgr->FindObjectBlueprint(&name);
    if (ptrA.target == 0)
    {
        DependencyEntry found = mgr->dependencies.FindNoCase(name + s_mmhExtension);
        if (found.data != 0 && found.offset != 0xFFFFFFFF)
        {
            unsigned int count = *Gff4::StructReader::ListPointer::HeaderAt(found.data, found.offset);
            for (unsigned int i = 0; i < count; ++i)
            {
                const wchar_t *s = Gff4::ReadStringPtrAt(found.data, found.offset + 4 + i * 4);
                s_fileName.Assign(s);
                unsigned int dot = s_fileName.find(L'.', 0);
                if (dot != ECBase::ECString::npos)
                {
                    s_extension = s_fileName.CheckedSubstring(dot + 1, ECBase::ECString::npos);
                    if (s_extension == s_maoExtension)
                    {
                        Graphics::MaterialObjectManager::Handle h =
                            Graphics::MaterialObjectManager::Get()->Find(&s_fileName);
                        if (h.target != 0)
                        {
                            ptrs.push_back(h);
                            continue;
                        }
                    }
                    else if (s_extension == s_mshExtension)
                    {
                        ptrB = mgr->FindMesh(&s_fileName);
                        if (ptrB.target != 0)
                        {
                            continue;
                        }
                    }
                }
                Resources res;
                res = Resources::FindNoWait(s_fileName, DAT_00AF0468);
                if (res.resource != 0)
                {
                    res.State();
                    resources.push_back(res);
                }
            }
        }
    }
    resourcesReady = resources.empty();
}

// FUNCTION: 0x00A6D960
AnimModelLod::Entry::Entry(const ECBase::ECString &name) : name(name), resources(0), ptrs(0), ptrA(0), ptrB(0)
{
    nextResourceIndex = 0;
    resourcesReady = false;
    RequestResources();
}

// FUNCTION: 0x00A6DA00
AnimModelLod::AnimModelLod(const ECBase::ECString &name, int a, int b, int c, const ECBase::ECString *d)
    : ECBase::ECDynArray<void *>(1), taskFinishedEvent(1, 1)
{
    flags = 0;
    taskQueued = false;
    taskFinished = false;
    Entry *entry = new Entry(name);
    void *&slot = size() ? ElementAt(0) : s_defaultEntry;
    slot = entry;
    constructTask = new GraphicsStructures::ConstructObjectTask(&taskFinishedEvent, &name, d, GetMaxInt(), PoolIdTop(),
                                                                a, b, c, &g_emptyString, &g_emptyString);
}

// FUNCTION: 0x00A6DB20
AnimModelLod::AnimModelLod(ECBase::ECDynArray<ECBase::ECString> *models,
                           Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph, bool p4, int p5, int p6,
                           int p7, const ECBase::ECString *p8)
    : ECBase::ECDynArray<void *>(0), taskFinishedEvent(1, 1)
{
    flags = 0;
    taskQueued = false;
    taskFinished = false;
    unsigned count = models->size();
    for (unsigned i = 0; i < count; ++i)
    {
        Add(new Entry((*models)[i]));
    }
    if (morph.target == 0)
    {
        constructTask = new GraphicsStructures::ConstructMergeObjectTask(&taskFinishedEvent, *models, *p8, GetMaxInt(),
                                                                         PoolIdTop(), p5, p6, p7);
    }
    else
    {
        constructTask = new GraphicsStructures::ConstructMorphMergeObjectTask(
            &taskFinishedEvent, models, morph, p4, *p8, GetMaxInt(), PoolIdTop(), p5, p6, p7);
    }
}

void *AnimModelLod::s_defaultEntry;

// FUNCTION: 0x00AD9660 `AnimModelLod::Entry::RequestResources'::`2'::`dynamic atexit destructor for 's_mmhExtension''
// FUNCTION: 0x00AD9670 `AnimModelLod::Entry::RequestResources'::`2'::`dynamic atexit destructor for 's_mshExtension''
// FUNCTION: 0x00AD9680 `AnimModelLod::Entry::RequestResources'::`2'::`dynamic atexit destructor for 's_maoExtension''
// FUNCTION: 0x00AD9690 `AnimModelLod::Entry::RequestResources'::`2'::`dynamic atexit destructor for 's_extension''
// FUNCTION: 0x00AD96A0 `AnimModelLod::Entry::RequestResources'::`2'::`dynamic atexit destructor for 's_fileName''
