// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
struct FeslRequestContext;
struct FeslGroupEntry
{
    char pad[0x70];
    int value;
    int count;
    char tail[0x10];
};
struct FeslLookupResult
{
    char pad[0x40];
    FeslGroupEntry *begin;
    FeslGroupEntry *end;
};
struct Service
{
    FeslLookupResult *FUN_00439C00(void *);
};
struct Manager
{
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
    virtual Service *f15();
};
struct FeslRequestState
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
extern FeslRequestState *FUN_0041E260();
int __fastcall FUN_004371B0(FeslRequestContext *);
struct FeslRequestContext
{
    char pad[4];
    char unk04[0x74];
    int unk78;
    int FUN_0043A2D0();
};

struct FeslAchievementNode;
struct FeslAllocator
{
    void *FUN_0041CE80(unsigned, int);
};
// The achievement record copied by 0x00439DA0 (0x78 bytes).
struct FeslAchievementRecord
{
    char data[0x78];
    FeslAchievementRecord(const FeslAchievementRecord &other);
};
struct FeslAchievementNode
{
    FeslAchievementNode *next;
    FeslAchievementNode *prev;
    FeslAchievementRecord value;
};
// A list of achievement records; this is the list header (sentinel node).
class FeslAchievementList
{
  public:
    void FUN_00438560(FeslAchievementNode *, FeslAchievementNode *, FeslAchievementNode *, int);
};

// From src/ThirdParty_Fesl/0x0043A2D0_FUN_0043A2D0.cpp
// Finds the largest eligible value and caches it in the context.
// FUNCTION: 0x0043A2D0
int FeslRequestContext::FUN_0043A2D0()
{
    if (!FUN_0041E260())
        goto fail;
    if (FUN_0041E260()->f2() != 5 && FUN_0041E260()->f2() != 4)
    {
    fail:
        return -1;
    }
    if ((char)FUN_004371B0(this))
    {
        Service *service = reinterpret_cast<Manager *>(DAT_00C1D9E4)->f15();
        FeslLookupResult *r = service->FUN_00439C00(unk04);
        int best = -1;
        FeslGroupEntry *p = r->begin;
        FeslGroupEntry *end = r->end;
        if (p != end)
        {
            int *v = &p->value;
            do
            {
                if (*v > best && v[1] > 0)
                    best = *v;
                ++p;
                v += 0x22;
            } while (p != end);
        }
        unk78 = best;
    }
    return unk78;
}

// From src/ThirdParty_Fesl/0x0043AB40_FUN_0043AB40.cpp
// Copies a range of linked records before the given position.
// FUNCTION: 0x0043AB40
void FeslAchievementList::FUN_00438560(FeslAchievementNode *pos, FeslAchievementNode *first, FeslAchievementNode *last,
                                       int unused)
{
    for (; first != last; first = first->next)
    {
        FeslAchievementNode *node = (FeslAchievementNode *)((FeslAllocator *)((char *)this + 8))->FUN_0041CE80(0x80, 0);
        if (&node->value)
            node->value.FeslAchievementRecord::FeslAchievementRecord(first->value);
        node->next = pos;
        node->prev = pos->prev;
        pos->prev->next = node;
        pos->prev = node;
    }
}
