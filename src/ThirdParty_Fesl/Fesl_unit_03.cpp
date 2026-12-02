#include "Fesl/FeslUnknown_0041F960.h"
#include <stdio.h>
struct FeslBuf
{
    void Reset();
};
struct FeslObject
{
    char pad0[0x18];
    unsigned unk18;
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, unsigned);
    void FUN_00428530(FeslObject *, const char **, unsigned);
    void FUN_0042D020(FeslObject *, const void *, unsigned, const char **, unsigned, unsigned);
};
extern const char *DAT_00BF1ACC;
int FUN_0041E160(unsigned);
struct FeslU03Owner
{
    __int64 id;
    unsigned type;
    unsigned unkC;
};
// Writes owner IDs, types and period into a FESL request.
// From src/ThirdParty_Fesl/0x0042D020_FUN_0042D020.cpp
// FUNCTION: 0x0042D020
void FeslObject::FUN_0042D020(FeslObject *object, const void *data, unsigned count, const char **values, unsigned n,
                              unsigned period)
{
    const char *txn = DAT_00BF1ACC;
    ((FeslBuf *)object)->Reset();
    object->unk18 = 0x72616e6b;
    object->FUN_00424690("TXN", txn);
    object->FUN_00424580("owners.[]", count);
    if (data)
    {
        const FeslU03Owner *owners = (const FeslU03Owner *)data;
        for (unsigned i = 0; i < count; ++i)
        {
            int keyStorage[8];
            int valueStorage[8];
            char *key = (char *)keyStorage;
            char *value = (char *)valueStorage;
            sprintf(key, "owners.%d.ownerId", i);
            sprintf(value, "%I64d", owners[i].id);
            object->FUN_00424690(key, value);
            sprintf(key, "owners.%d.ownerType", i);
            object->FUN_00424580(key, owners[i].type);
        }
    }
    object->FUN_00424580("periodId", FUN_0041E160(period));
    FUN_00428530(object, values, n);
}

#include <string.h>
#include "Fesl/Allocator.h"
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
};
struct FeslU03Class
{
    void Init();
};
struct FeslU03Data
{
    char text[64];
    int unk40;
    int unk44;
    char unk48;
    void FUN_00431710(int, int);
};
struct FeslU03Input
{
    int kind;
    FeslU03Data data;
};
struct FeslU03Callback;
struct Scheduler
{
    virtual void f0();
    virtual void f1();
    virtual void run(void *, const FeslU03Callback &, int, int);
};
struct Service
{
    virtual Scheduler *get();
};
struct Interface
{
    virtual void f0();
    virtual Service *get();
    char pad[0x68];
    struct Writer *writer;
};
struct Writer
{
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
    virtual void write(FeslFields *, FeslU03Data *, int, int, int);
};
struct FeslU03Context
{
    char pad[0x80];
    Interface *iface;
};
void FUN_00431FA0();
#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslU03ClassA;
typedef void (FeslU03ClassA::*Method)();
struct MethodStorage
{
    int pad0[2];
    int data[4];
    MethodStorage(Method m)
    {
        memset(data, 0, sizeof(data));
        memcpy(data, &m, sizeof(m));
    }
};
struct FeslU03Callback
{
    void (*fn)();
    void *self;
    union {
        Method method;
        int data[4];
    };
    FeslU03Callback(FeslU03ClassA *p, Method m)
    {
        MethodStorage storage(m);
        fn = FUN_00431FA0;
        self = p;
        memcpy(data, storage.data, sizeof(data));
    }
};
struct FeslU03ClassA
{
    int unk0;
    FeslU03Context *context;
    int unk8, unkC;
    FeslU03Data *data;
    int result;
    void FUN_00436920(FeslU03Input *);
    void FUN_004365F0();
};
// Copies the input data and schedules a request.
// From src/ThirdParty_Fesl/0x00436920_FUN_00436920.cpp
// FUNCTION: 0x00436920
void FeslU03ClassA::FUN_00436920(FeslU03Input *input)
{
    FeslU03Input *p = input ? (input->kind == 7 ? input : 0) : 0;
    FeslU03Data *src = &p->data;
    data = (FeslU03Data *)Fesl::Allocator::GetInstance()->vf07_Allocate(0x4c, 0);
    FeslU03Data *allocated = data;
    if (allocated)
    {
        allocated->unk40 = 0;
        allocated->unk44 = 0;
        allocated->unk48 = 0;
        allocated->text[0] = 0;
    }
    FeslU03Data *dst = data;
    if (!src)
        dst->text[0] = 0;
    else
        strncpy(dst->text, src->text, 0x40);
    dst->unk48 = src->unk48;
    dst->FUN_00431710(src->unk40, src->unk44);
    int buffer[256];
    FeslFields fields;
    fields.FUN_00424460((unsigned char *)buffer, 0x400);
    context->iface->writer->write(&fields, src, src->unk40, src->unk44, 4);
    Method m = &FeslU03ClassA::FUN_004365F0;
    Scheduler *scheduler = context->iface->get()->get();
    scheduler->run(&fields, FeslU03Callback(this, m), 0, 10000);
    result = fields.data[9];
    ((FeslU03Class *)&fields)->Init();
}

struct Fesl::FeslUnknown_0041F960;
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
struct FeslU03FeslDateTime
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
    FeslChunkFlag(Fesl::FeslUnknown_0041F960 *);
    bool FUN_00426790(FeslRecord *);
};
struct Allocator
{
    void *FUN_0041CE80(unsigned, int);
};
struct FeslU03Node
{
    FeslU03Node *next;
    FeslU03Node *prev;
    Fesl::FeslU03FeslDateTime value;
};
struct FeslU03Entry
{
    char pad[0x68];
    FeslU03Node *next;
    FeslU03Node *prev;
};
struct Table
{
    virtual void v0();
    virtual void v1();
    virtual FeslU03Entry *v2(Source *);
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
    void FUN_00439160(Fesl::FeslUnknown_0041F960 *, int);
};
// Processes records and schedules the resulting callback.
// From src/ThirdParty_Fesl/0x00439160_FUN_00439160.cpp
// FUNCTION: 0x00439160
void FeslHandler::FUN_00439160(Fesl::FeslUnknown_0041F960 *owner, int unused)
{
    int result;
    if (!owner->HasError())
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
                FeslU03Entry *entry = table.v2(&record.source);
                FeslU03Node *head = (FeslU03Node *)&entry->next;
                FeslU03Node *node = (FeslU03Node *)((Allocator *)((char *)head + 8))->FUN_0041CE80(0x78, 0);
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
        int code = owner->GetStatus();
        Manager *manager = DAT_00C1D9E4->v15();
        result = manager->FUN_00437650(code);
    }
    Manager *manager = DAT_00C1D9E4->v15();
    manager->container.FUN_00437E20(FUN_004320B0, (int)this, result);
}

const char *DAT_00BF1ACC;
