#include "Fesl/FeslUnknown_0041D1C0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428B40.h"
#include "Fesl/FeslDate.h"
class FeslBuf
{
  public:
    void Reset();
};
class FeslObject : public FeslBuf
{
  public:
    char pad[0x18];
    unsigned unk18;
    char pad1[0xc];
    unsigned unk28;
    void FUN_00424580(const char *, unsigned);
    void FUN_00424690(const char *, const char *);
};
// Initializes a Fesl request with game and player filters.
// From src/ThirdParty_Fesl/0x0042D4B0_FUN_0042D4B0.cpp
// FUNCTION: 0x0042D4B0
void Fesl::FeslUnknown_00428B40::FUN_0042D4B0(FeslUnknown_0041F960 *p, unsigned lid, int type, bool fav, bool full,
                                              bool priv, bool closed, unsigned minsize, void *attrs, const char *player,
                                              const char *game, int gid, unsigned count, const char *playeruid,
                                              const char *gameuid)
{
    p->FUN_0041FE20();
    p->SetMessageType(0x474c5354);
    p->SetUnk28(3);
    p->FUN_00424580("LID", lid);
    switch (type)
    {
    case 0:
        p->FUN_00424690("TYPE", "G");
        break;
    case 1:
        p->FUN_00424690("TYPE", "P");
        break;
    }
    p->FUN_00424580("FILTER-FAV-ONLY", fav != 0);
    p->FUN_00424580("FILTER-NOT-FULL", full != 0);
    p->FUN_00424580("FILTER-NOT-PRIVATE", priv != 0);
    p->FUN_00424580("FILTER-NOT-CLOSED", closed != 0);
    p->FUN_00424580("FILTER-MIN-SIZE", minsize);
    if (attrs)
        static_cast<FeslUnknown_0041D1C0 *>(attrs)->vf58(p, "FILTER-ATTR-U-", "");
    p->FUN_00424690("FAV-PLAYER", player);
    p->FUN_00424690("FAV-GAME", game);
    if (gid > 0)
        p->FUN_00424580("GID", gid);
    p->FUN_00424580("COUNT", count);
    p->FUN_00424690("FAV-PLAYER-UID", playeruid);
    p->FUN_00424690("FAV-GAME-UID", gameuid);
}

class FeslContext
{
  public:
    void FUN_0042E390(int);
};
class ContextProvider
{
  public:
    virtual FeslContext *Get();
};
class Manager
{
  public:
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual ContextProvider *Get();
};
extern Manager *DAT_00C1D9E4;
extern int DAT_00AE56C0, DAT_00AE5674, DAT_00AE1A0C, DAT_00AE55A0;
void __stdcall FUN_0041CEC0(void *, int);
struct FeslU06Node
{
    void FUN_0041CEC0(void *, int);
    FeslU06Node *next;
    int unk4;
    int *vtable;
    char pad[0x78];
    int *innerVtable;
    FeslU06Node *innerNext;
    int unk8c;
};
// The record each node holds, from its table pointer at node + 8.
struct FeslU06Object
{
    int *vtable;
    char pad[0x78];
    int *innerVtable;
    FeslU06Node *innerNext;
};
struct FeslU06DateNode
{
    FeslU06DateNode *next;
    FeslU06DateNode *prev;
    int pad8[4];
    Fesl::FeslDate date;
};
// Destroys the nodes in a Fesl list and their nested date nodes.
// From src/ThirdParty_Fesl/0x0043A900_FUN_0043A900.cpp
// FUNCTION: 0x0043A900
void __fastcall FUN_0043A900(FeslU06Node *head)
{
    FeslU06Node *cursor = head->next;
    if (cursor == head)
        return;
    FeslU06Node *end;
    do
    {
        FeslU06Node *node = cursor;
        cursor = node->next;
        FeslU06Object *obj = (FeslU06Object *)&node->vtable;
        node->vtable = &DAT_00AE56C0;
        ContextProvider *first = DAT_00C1D9E4->Get();
        if (first && first->Get())
        {
            ContextProvider *p = DAT_00C1D9E4->Get();
            FeslContext *context = p ? p->Get() : 0;
            context->FUN_0042E390((int)obj);
        }
        obj->innerVtable = &DAT_00AE5674;
        FeslU06Node *innerHead = (FeslU06Node *)&obj->innerNext;
        FeslU06Node *inner = innerHead->next;
        if (inner != innerHead)
        {
            FeslU06Node *allocator = (FeslU06Node *)((char *)innerHead + 8);
            do
            {
                FeslU06Node *dying = inner;
                inner = inner->next;
                ((FeslU06DateNode *)dying)->date.Fesl::FeslDate::~FeslDate();
                allocator->FUN_0041CEC0(dying, 0x68);
            } while (inner != innerHead);
        }
        end = *(FeslU06Node *volatile *)&head;
        *(int *volatile *)&obj->innerVtable = &DAT_00AE1A0C;
        *(int *volatile *)&obj->vtable = &DAT_00AE55A0;
        ((FeslU06Node *)((char *)end + 8))->FUN_0041CEC0(node, 0x98);
    } while (cursor != end);
}

int DAT_00AE1A0C = 4334736;
int DAT_00AE55A0 = 4419984;
