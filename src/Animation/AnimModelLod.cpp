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
class ConstructMergeObjectTask : public Multithreading::Task
{
  public:
    int Execute(float);
    ConstructMergeObjectTask(void *, void *, ECBase::ECString *, int, unsigned int, int, int, int);
    int pad[(0x54 - 0x18) / 4];
};
class ConstructMorphMergeObjectTask : public Multithreading::Task
{
  public:
    int Execute(float);
    ConstructMorphMergeObjectTask(void *, void *, Multithreading::SynchSafePointer<int>, unsigned char, void *, int,
                                  int, int, int, int);
    int pad[(0x60 - 0x18) / 4];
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
        if (unk1D == true)
        {
            if (!unk10)
                return false;
            result = (AnimModel *)((GraphicsStructures::ConstructTask *)unk10)->unk18;
            delete unk10;
            unk10 = 0;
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
    Multithreading::Task *unk10;
    Multithreading::Event unk14;
    unsigned int flags;
    bool unk1C;
    bool unk1D;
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
    if (!unk1C)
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
            unk14.Reset();
            Multithreading::ThreadManager::Get()->QueueTask(unk10, 0);
            unk1C = true;
        }
    }
    if (unk1C == true && unk1D == false)
        unk1D = unk14.Wait(0);

    AnimModel *result;
    if (!TryPollResult(result))
        result = 0;
    *outResult = result;
    return unk1D;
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
    if (unk1C == 1 && unk1D == 0)
    {
        if (!Multithreading::ThreadManager::Get()->RemoveTask(unk10))
        {
            if (!unk14.Wait(0))
                unk14.Wait(0xffffffff);
            if (((GraphicsStructures::ConstructTask *)unk10)->unk18 != 0)
                delete (Multithreading::Task *)((GraphicsStructures::ConstructTask *)unk10)->unk18;
        }
    }
    if (unk10 != 0)
        delete unk10;
    unk10 = 0;
    DestroyEntries(false);
}

#pragma inline_depth(255)
// From src/Animation/0x00A6DA00_AnimModelLod_AnimModelLod.cpp
// FUNCTION: 0x00A6DA00
AnimModelLod::AnimModelLod(const ECBase::ECString &name, int a, int b, int c, int d)
    : std::vector<void *>(1), unk14(1, 1)
{
    flags = 0;
    unk1C = false;
    unk1D = false;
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
    unk10 = new GraphicsStructures::ConstructObjectTask((void *)&unk14, (void *)&name, (void *)d,
                                                        (int)Stub::ReturnMaxInt(), (int)ECMemory::GetCurrentPoolId(), a,
                                                        (void *)b, (void *)c, (int)&g_emptyString, (int)&g_emptyString);
}

// From src/Animation/0x00A6DB20_AnimModelLod_AnimModelLod.cpp
// FUNCTION: 0x00A6DB20
AnimModelLod::AnimModelLod(ECBase::ECDynArray<ECBase::ECString> *models, Multithreading::SynchSafePointer<int> morph,
                           int p4, int p5, int p6, int p7, int p8)
    : std::vector<void *>(0), unk14(1, 1)
{
    flags = 0;
    unk1C = false;
    unk1D = false;
    unsigned count = models->size();
    for (unsigned i = 0; i < count; ++i)
    {
        Add(new Entry((*models)[i]));
    }
    if (morph.pad0[0] == 0)
    {
        unk10 = new GraphicsStructures::ConstructMergeObjectTask(
            &unk14, models, (ECBase::ECString *)p8, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), p5, p6, p7);
    }
    else
    {
        unk10 = new GraphicsStructures::ConstructMorphMergeObjectTask(&unk14, models, morph, (unsigned char)p4,
                                                                      (void *)p8, Stub::ReturnMaxInt(),
                                                                      ECMemory::GetCurrentPoolId(), p5, p6, p7);
    }
}
