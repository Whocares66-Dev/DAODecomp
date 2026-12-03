// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
struct FeslRecord
{
    char data[0x60];
    FeslRecord &operator=(const FeslRecord &);
};
struct FeslRecordNode;
struct Iterator
{
    FeslRecordNode *node;
    Iterator(FeslRecordNode *p) : node(p)
    {
    }
    Iterator(const Iterator &x) : node(x.node)
    {
    }
};
// A list of FeslRecord nodes; this is the list header (sentinel node).
class FeslRecordList
{
  public:
    FeslRecordNode *next;
    Iterator *FUN_004387A0(Iterator *, Iterator, Iterator);
    void FUN_00438560(FeslRecordNode *, FeslRecordNode *, FeslRecordNode *, int);
    FeslRecordList &FUN_00438E60(const FeslRecordList *);
};
struct FeslRecordNode
{
    FeslRecordNode *next;
    FeslRecordNode *prev;
    FeslRecord value;
};

bool __fastcall FUN_00436F30(char *self);
class FeslState
{
  public:
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
FeslState *FUN_0041E260();
class FeslEntry
{
  public:
    char pad[0x64];
    int unk64;
};
class FeslGroup
{
  public:
    FeslEntry *FUN_00439AD0(char *);
};
class FeslManager
{
  public:
    FeslGroup *FUN_00439C00(char *);
};
class FeslService
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual FeslManager *f15();
};

#include <new>
struct FeslStorage
{
    char *begin;
    char *end;
    char *cap;
    int unkC;
    FeslStorage *FUN_0042A250(char *first, char *last);
    __forceinline FeslStorage &operator=(const FeslStorage &src)
    {
        if (&src != this)
            FUN_0042A250(src.begin, src.end);
        return *this;
    }
};
struct FeslPair
{
    FeslStorage a, b;
    FeslPair(const FeslPair &src); // 0x00438690
};
struct FeslVecAlloc
{
    FeslPair *FUN_0041CE80(unsigned bytes, int flags);
    void FUN_0041CEC0(void *storage, int bytes);
};
struct FeslIter
{
    FeslPair *p;
    __forceinline FeslIter()
    {
    }
    __forceinline FeslIter(FeslPair *x) : p(x)
    {
    }
    __forceinline FeslPair *base() const
    {
        return p;
    }
};
struct FeslFalseType
{
    __forceinline FeslFalseType()
    {
    }
};
FeslIter FUN_00438A30(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType)
{
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new ((void *)cur.p) FeslPair(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d)
{
    return FUN_00438A30(f, l, d, FeslFalseType());
}
FeslStorage *FUN_00438B60(FeslStorage *first, FeslStorage *last, FeslStorage *dest);
struct FeslContainer
{
    FeslPair *mpBegin;
    FeslPair *mpEnd;
    FeslPair *mpCapacity;
    FeslVecAlloc mAllocator;
    void FUN_00438ED0(FeslPair *first, FeslPair *last);
    void FUN_0043AC60(FeslIter position, const FeslPair &value);
};

// From src/ThirdParty_Fesl/0x00438E60_FUN_00438E60.cpp
// Copies linked records from another list and adjusts the destination length.
// FUNCTION: 0x00438E60
FeslRecordList &FeslRecordList::FUN_00438E60(const FeslRecordList *other)
{
    const FeslRecordList *original = *(const FeslRecordList *volatile *)&other;
    if (this != original)
    {
        FeslRecordNode *first = next;
        FeslRecordNode *source = original->next;
        while (first != (FeslRecordNode *)this && source != (FeslRecordNode *)original)
        {
            first->value = source->value;
            first = first->next;
            source = source->next;
        }
        if (source == (FeslRecordNode *)original)
        {
            FUN_004387A0((Iterator *)&other, Iterator(first), Iterator((FeslRecordNode *)this));
        }
        else
        {
            FUN_00438560((FeslRecordNode *)this, source, (FeslRecordNode *)original, (int)*(const FeslRecordList *volatile *)&other);
        }
    }
    return *this;
}

// From src/ThirdParty_Fesl/0x0043A0D0_FUN_0043A0D0.cpp
// Resolves the named group and entry and copies its value.
// FUNCTION: 0x0043A0D0
void __fastcall FUN_0043A0D0(char *self)
{
    if (!FUN_00436F30(self) && FUN_0041E260())
    {
        if (FUN_0041E260()->f2() == 5)
            return;
        if (FUN_0041E260()->f2() == 4)
            return;
    }
    FeslManager *manager = reinterpret_cast<FeslService *>(DAT_00C1D9E4)->f15();
    FeslGroup *group = manager->FUN_00439C00(self + 4);
    if (group)
    {
        FeslEntry *entry = group->FUN_00439AD0(self + 0x24);
        if (entry)
            *(int *)(self + 0x44) = entry->unk64;
    }
}

// From src/ThirdParty_Fesl/0x0043AC60_FUN_0043AC60.cpp
// Inserts a pair at pos, shifting the suffix and growing the allocation when
// full.
// FUNCTION: 0x0043AC60
void FeslContainer::FUN_0043AC60(FeslIter position, const FeslPair &value)
{
    if (mpEnd != mpCapacity)
    {
        const FeslPair *pValue = &value;
        FeslPair *pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd)
            ++pValue;
        ::new ((void *)mpEnd) FeslPair(*(mpEnd - 1));
        FUN_00438B60(&pPosition->a, &(mpEnd - 1)->a, &mpEnd->a);
        *pPosition = *pValue;
        ++mpEnd;
    }
    else
    {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslPair *pNewData = nNewSize ? mAllocator.FUN_0041CE80(nNewSize * sizeof(FeslPair), 0) : 0;
        FeslPair *pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new ((void *)pNewEnd) FeslPair(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_00438ED0(mpBegin, mpEnd);
        if (mpBegin)
            mAllocator.FUN_0041CEC0(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslPair));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}
