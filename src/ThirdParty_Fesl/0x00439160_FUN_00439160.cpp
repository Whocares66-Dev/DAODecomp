#include "Stub.h"
struct FeslTagOwner;
struct Source
{
    int data[34];
};
struct Dest
{
    int data[28];
    Dest *FUN_004373D0(const Source *);
};
namespace Fesl
{
struct FeslDateTime
{
    int data[28];
    void *FUN_00437920(const void *);
};
} // namespace Fesl
struct FeslRecord
{
    int data[4];
    Source source;
};
FeslRecord *__fastcall FUN_004221B0(FeslRecord *);
struct FeslChunkFlag
{
    int data[3];
    FeslChunkFlag(Stub *);
    bool FUN_00426790(FeslRecord *);
};
struct Allocator
{
    void *FUN_0041CE80(unsigned, int);
};
struct Node
{
    Node *next;
    Node *prev;
    Fesl::FeslDateTime value;
};
struct Entry
{
    char pad[0x68];
    Node *next;
    Node *prev;
};
struct Table
{
    virtual void v0();
    virtual void v1();
    virtual Entry *v2(Source *);
};
struct FeslContainer
{
    void FUN_00437E20(void (*)(void), int, int);
};
struct Manager
{
    char pad[0xa0];
    FeslContainer container;
    int FUN_00437650(int);
};
struct Global
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual Manager *v15();
};
extern Global *DAT_00C1D9E4;

void FUN_004320B0();
struct FeslHandler
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    char pad[0x20];
    Table table;
    void FUN_00439160(Stub *, int);
};
// Processes records and schedules the resulting callback.
// FUNCTION: 0x00439160
void FeslHandler::FUN_00439160(Stub *owner, int unused)
{
    int result;
    if (!owner->IsDwordSet_0x20())
    {
        v3();
        FeslChunkFlag flag(owner);
        FeslRecord record;
        FUN_004221B0(&record);
        if (flag.FUN_00426790(&record))
        {
            do
            {
                Dest dest;
                dest.FUN_004373D0((Source *)&record);
                Entry *entry = table.v2(&record.source);
                Node *head = (Node *)&entry->next;
                Node *node = (Node *)((Allocator *)((char *)head + 8))->FUN_0041CE80(0x78, 0);
                if (&node->value)
                    node->value.FUN_00437920(&dest);
                node->next = head;
                node->prev = head->prev;
                head->prev->next = node;
                head->prev = node;
            } while (flag.FUN_00426790(&record));
        }
        Manager *manager = DAT_00C1D9E4->v15();
        result = manager->FUN_00437650(0);
    }
    else
    {
        int code = owner->GetDword_0x20();
        Manager *manager = DAT_00C1D9E4->v15();
        result = manager->FUN_00437650(code);
    }
    Manager *manager = DAT_00C1D9E4->v15();
    manager->container.FUN_00437E20(FUN_004320B0, (int)this, result);
}
