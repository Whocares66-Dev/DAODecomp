// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
struct FeslRequestContext;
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
