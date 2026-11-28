#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
// Keep the pool-string declarations local: AnimModelLod.h is shared and still
// declares this class with the legacy standard-allocator string signatures.
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include <vector>
#include <string>

class AnimModel;
namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    void CopyFrom(const SynchSafePointer &);
    SynchSafePointer(const SynchSafePointer &other)
    {
        CopyFrom(other);
    }
    ~SynchSafePointer()
    {
        Release();
    }
    void Release();
    int pad0[2];
};
} // namespace Multithreading
namespace GraphicsStructures
{
class ConstructMergeObjectTask : public ConstructTask
{
  public:
    int Execute(float);
    ConstructMergeObjectTask(void *, void *, ECBase::ECString *, int, unsigned int, int, int, int);
    int pad[(0x54 - 0x1C) / 4];
};
class ConstructMorphMergeObjectTask : public ConstructTask
{
  public:
    int Execute(float);
    ConstructMorphMergeObjectTask(void *, void *, Multithreading::SynchSafePointer<int>, unsigned char, void *, int,
                                  int, int, int, int);
    int pad[(0x60 - 0x1C) / 4];
};
} // namespace GraphicsStructures
class AnimModelLod : public std::vector<void *>
{
  public:
    class Entry
    {
      public:
        Entry(const ECBase::ECString &);
        ~Entry();
        bool PollResources();
        int pad[0x54 / 4];
    };
    __forceinline void **At(unsigned i)
    {
        if (_Myfirst && i < size())
            return &operator[](i);
        return &s_defaultEntry;
    }
    __forceinline void Add(void *value)
    {
        push_back(value);
    }
    __forceinline bool TryPollResult(AnimModel *&result)
    {
        if (taskFinished == true)
        {
            if (!constructTask)
                return false;
            result = (AnimModel *)constructTask->unk18;
            delete constructTask;
            constructTask = 0;
        }
        else
        {
            result = 0;
        }
        return true;
    }
    bool Poll(AnimModel **);
    void DestroyEntries(bool);
    ~AnimModelLod();
    AnimModelLod(const ECBase::ECString &, int, int, int, int);
    AnimModelLod(ECBase::ECDynArray<ECBase::ECString> *, Multithreading::SynchSafePointer<int>, int, int, int, int,
                 int);
    static void *s_defaultEntry;
    GraphicsStructures::ConstructTask *constructTask;
    Multithreading::Event taskFinishedEvent;
    unsigned int flags;
    bool taskQueued;
    bool taskFinished;
};

extern ECBase::ECString g_emptyString;
namespace ECMemory
{
unsigned int GetCurrentPoolId();
}
namespace Stub
{
int ReturnMaxInt();
}
void _invalid_parameter_noinfo();
typedef AnimModelLod::Entry Entry;
#define first _Myfirst
#define last _Mylast
template <> std::vector<void *>::vector(size_type);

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

// From src/Animation/0x00A6CE20_AnimModelLod_DestroyEntries.cpp
// FUNCTION: 0x00A6CE20
void AnimModelLod::DestroyEntries(bool eraseAll)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i)
    {
        Entry *e = (Entry *)(*this)[i];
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
            if (constructTask->unk18 != 0)
                delete (Multithreading::Task *)constructTask->unk18;
        }
    }
    if (constructTask != 0)
        delete constructTask;
    constructTask = 0;
    DestroyEntries(false);
}

#pragma inline_depth(255)
// From src/Animation/0x00A6DA00_AnimModelLod_AnimModelLod.cpp
// FUNCTION: 0x00A6DA00
AnimModelLod::AnimModelLod(const ECBase::ECString &name, int a, int b, int c, int d)
    : std::vector<void *>(1), taskFinishedEvent(1, 1)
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
        (void *)&taskFinishedEvent, (void *)&name, (void *)d, (int)Stub::ReturnMaxInt(),
        (int)ECMemory::GetCurrentPoolId(), a, (void *)b, (void *)c, (int)&g_emptyString, (int)&g_emptyString);
}

// From src/Animation/0x00A6DB20_AnimModelLod_AnimModelLod.cpp
// FUNCTION: 0x00A6DB20
AnimModelLod::AnimModelLod(ECBase::ECDynArray<ECBase::ECString> *models, Multithreading::SynchSafePointer<int> morph,
                           int p4, int p5, int p6, int p7, int p8)
    : std::vector<void *>(0), taskFinishedEvent(1, 1)
{
    flags = 0;
    taskQueued = false;
    taskFinished = false;
    unsigned count = models->size();
    for (unsigned i = 0; i < count; ++i)
    {
        Add(new Entry((*models)[i]));
    }
    if (morph.pad0[0] == 0)
    {
        constructTask = new GraphicsStructures::ConstructMergeObjectTask(&taskFinishedEvent, models,
                                                                         (ECBase::ECString *)p8, Stub::ReturnMaxInt(),
                                                                         ECMemory::GetCurrentPoolId(), p5, p6, p7);
    }
    else
    {
        constructTask = new GraphicsStructures::ConstructMorphMergeObjectTask(
            &taskFinishedEvent, models, morph, (unsigned char)p4, (void *)p8, Stub::ReturnMaxInt(),
            ECMemory::GetCurrentPoolId(), p5, p6, p7);
    }
}
