// Candidate for 0x0062E7D0 CreatureAbilities::RefreshReadyFlags.

struct Elem8
{
    int abilityId;
    int itemId;
};

namespace std
{
template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    T *capacity;
    void *operator=(void *other);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

namespace AbilityChains
{
extern Elem8 s_outOfRangeEntry;
std::vector<void *> CollectEntriesNotIn(void *list, void *other);
} // namespace AbilityChains

extern "C" void __cdecl _invalid_parameter_noinfo();
__forceinline unsigned EntryCount(std::vector<Elem8> *list)
{
    return list->first == 0 ? 0 : (unsigned)(list->last - list->first);
}
__forceinline Elem8 &EntryAt(std::vector<Elem8> *list, unsigned i)
{
    if (i < EntryCount(list))
    {
        if (!(i < EntryCount(list)))
            _invalid_parameter_noinfo();
        return list->first[i];
    }
    return AbilityChains::s_outOfRangeEntry;
}
#include "Stub.h"

namespace ECBase
{
class ECString;
}
class CCItem;

class CClientExoApp
{
  public:
    CCItem *GetItemById(unsigned int id);
};
extern CClientExoApp *g_clientExoApp;

namespace SmartData
{
class Attribute
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(int value);
    int data[3];
    int Get();
};

} // namespace SmartData

class AbilityInstance
{
  public:
    char pad0[0x68];
    SmartData::Attribute status;
    SmartData::Attribute isError;
    char pad88[0x10];
    SmartData::Attribute isWarning;
    char padA8[0x168 - 0xa8];
    SmartData::Attribute pendingActivation;
    void *cooldownEntry;
};

class CreatureAbilities
{
  public:
    char pad0[0x13c];
    std::vector<Elem8> lastQueuedAbilities;
    AbilityInstance *FindInstance(int abilityId, ECBase::ECString *itemTag);
    void RefreshReadyFlags(std::vector<Elem8> *list);
};

// FUNCTION: 0x0062E7D0
void CreatureAbilities::RefreshReadyFlags(std::vector<Elem8> *list)
{
    unsigned int i = 0;
    if (i < ((Stub *)list)->VectorSize_Shift3())
    {
        do
        {
            int abilityId = EntryAt(list, i).abilityId;
            Elem8 *b = &EntryAt(list, i);
            ECBase::ECString *item = 0;
            if (b->itemId != -1)
            {
                CCItem *it = g_clientExoApp->GetItemById(b->itemId);
                if (it != 0)
                {
                    item = (ECBase::ECString *)((char *)it + 0xb8);
                }
            }
            AbilityInstance *ai = (AbilityInstance *)FindInstance(abilityId, item);
            if (ai != 0)
            {
                float t = ai->cooldownEntry ? ((Stub *)((char *)ai->cooldownEntry + 0x24))->GetFloat_0xC() : 0.0f;
                ai->pendingActivation.SetValue(t == 0.0f && ai->status.Get() == 0 && ai->isError.Get() == 0 &&
                                               ai->isWarning.Get() == 0);
            }
            i++;
        } while (i < ((Stub *)list)->VectorSize_Shift3());
    }

    std::vector<void *> notIn = AbilityChains::CollectEntriesNotIn(list, &this->lastQueuedAbilities);
    unsigned int j = 0;
    while (j < EntryCount((std::vector<Elem8> *)&notIn))
    {
        int abilityId = EntryAt((std::vector<Elem8> *)&notIn, j).abilityId;
        Elem8 *d = &EntryAt((std::vector<Elem8> *)&notIn, j);
        ECBase::ECString *item = 0;
        if (d->itemId != -1)
        {
            CCItem *it = g_clientExoApp->GetItemById(d->itemId);
            if (it != 0)
            {
                item = (ECBase::ECString *)((char *)it + 0xb8);
            }
        }
        AbilityInstance *ai = (AbilityInstance *)FindInstance(abilityId, item);
        if (ai != 0)
        {
            ai->pendingActivation.SetValue(0);
        }
        ++j;
    }
    this->lastQueuedAbilities.operator=(list);
}
