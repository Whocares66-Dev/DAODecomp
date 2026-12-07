// The original translation unit of the object 0x00A6CB00..0x00A6DD60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "AnimModelLod.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Graphics/MaterialObjectManager.h"
#include "Gff4/StructReader.h"

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF0468;

template __declspec(noinline) bool std::vector<Resources>::empty() const;

template __declspec(noinline) void std::vector<Multithreading::SynchSafePointer<int> >::push_back(
    const Multithreading::SynchSafePointer<int> &value);

#include "IntLimits.h"

class AnimModel;

extern ECBase::ECString g_emptyString;

namespace ECMemory
{
unsigned int GetCurrentPoolId();

}

void _invalid_parameter_noinfo();

typedef AnimModelLod::Entry Entry;

// From src/Animation/0x00A6CB00_AnimModelLod_Entry_PollResources.cpp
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

// From src/Animation/0x00A6CB70_AnimModelLod_Poll.cpp
// FUNCTION: 0x00A6CB70
bool AnimModelLod::Poll(AnimModel **outResult)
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

    AnimModel *result;
    if (!TryPollResult(result))
        result = 0;
    *outResult = result;
    return taskFinished;
}

// From src/Animation/0x00A6CC60_AnimModelLod_Entry_Entry.cpp
// FUNCTION: 0x00A6CC60
AnimModelLod::Entry::~Entry()
{
}

// From src/Animation/0x00A6CE20_AnimModelLod_DestroyEntries.cpp
// FUNCTION: 0x00A6CE20
void AnimModelLod::DestroyEntries(bool eraseAll)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i)
    {
        Entry *e = (Entry *)std::vector<void *>::operator[](i);
        if (e != 0)
        {
            e->~Entry();
            operator delete(e);
        }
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

#pragma inline_depth(0)

// From src/Animation/0x00A6CF40_AnimModelLod_AnimModelLod.cpp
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
                delete (Multithreading::Task *)constructTask->constructedObject;
        }
    }
    if (constructTask != 0)
        delete constructTask;
    constructTask = 0;
    DestroyEntries(false);
}
#pragma inline_depth()

// FUNCTION: 0x00A6D5A0
void AnimModelLod::Entry::RequestResources()
{
    static ECBase::ECString s_fileName;
    static ECBase::ECString s_extension;
    static ECBase::ECString s_maoExtension(L"mao");
    static ECBase::ECString s_mshExtension(L"msh");
    static ECBase::ECString s_mmhExtension(L".mmh");

    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    ptrA = reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(mgr->FindObjectBlueprint(&name));
    if (ptrA.target == 0)
    {
        DependencyEntry found = mgr->dependencies.FindNoCase(name + s_mmhExtension);
        if (found.data != 0 && found.offset != 0xFFFFFFFF)
        {
            unsigned int count = *Gff4::StructReader::ListPointer::HeaderAt(found.data, found.offset);
            for (unsigned int i = 0; i < count; ++i)
            {
                const wchar_t *s =
                    static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(found.data, found.offset + 4 + i * 4));
                s_fileName.Assign(s);
                unsigned int dot = s_fileName.find(L'.', 0);
                if (dot != (unsigned int)-1)
                {
                    s_extension = s_fileName.CheckedSubstring(dot + 1, (unsigned int)-1);
                    if (s_extension == s_maoExtension)
                    {
                        Graphics::MaterialObjectManager::Handle h =
                            Graphics::MaterialObjectManager::Get()->Find(&s_fileName);
                        if (h.target != 0)
                        {
                            ptrs.push_back(reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(h));
                            continue;
                        }
                    }
                    else if (s_extension == s_mshExtension)
                    {
                        ptrB =
                            reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(mgr->FindMesh(&s_fileName));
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

// From src/Animation/0x00A6D960_AnimModelLod_Entry_Entry.cpp
// FUNCTION: 0x00A6D960
AnimModelLod::Entry::Entry(const ECBase::ECString &name) : name(name), resources(0), ptrs(0), ptrA(0), ptrB(0)
{
    nextResourceIndex = 0;
    resourcesReady = false;
    RequestResources();
}

#define first _Myfirst
#define last _Mylast

#pragma inline_depth(255)

// From src/Animation/0x00A6DA00_AnimModelLod_AnimModelLod.cpp
// FUNCTION: 0x00A6DA00
AnimModelLod::AnimModelLod(const ECBase::ECString &name, int a, int b, int c, int d)
    : ECBase::ECDynArray<void *>(1), taskFinishedEvent(1, 1)
{
    flags = 0;
    taskQueued = false;
    taskFinished = false;
    Entry *entry = new Entry(name);
    void **slot;
    if (first == 0 || last - first == 0)
    {
        slot = (void **)&s_defaultEntry;
    }
    else
    {
        unsigned int count = last - first;
        if (!(0u < count))
            _invalid_parameter_noinfo();
        slot = first;
    }
    *slot = entry;
    constructTask = new GraphicsStructures::ConstructObjectTask(
        (void *)&taskFinishedEvent, (void *)&name, (void *)d, (int)GetMaxInt(), (int)ECMemory::GetCurrentPoolId(), a,
        (void *)b, (void *)c, (int)&g_emptyString, (int)&g_emptyString);
}

// From src/Animation/0x00A6DB20_AnimModelLod_AnimModelLod.cpp
// FUNCTION: 0x00A6DB20
AnimModelLod::AnimModelLod(ECBase::ECDynArray<ECBase::ECString> *models,
                           Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph, bool p4, int p5, int p6,
                           int p7, int p8)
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
        constructTask =
            new GraphicsStructures::ConstructMergeObjectTask(&taskFinishedEvent, *models, *(const ECBase::ECString *)p8,
                                                             GetMaxInt(), ECMemory::GetCurrentPoolId(), p5, p6, p7);
    }
    else
    {
        constructTask = new GraphicsStructures::ConstructMorphMergeObjectTask(
            &taskFinishedEvent, models, morph, (unsigned char)p4, *(const ECBase::ECString *)p8, GetMaxInt(),
            ECMemory::GetCurrentPoolId(), p5, p6, p7);
    }
}

void *AnimModelLod::s_defaultEntry;
