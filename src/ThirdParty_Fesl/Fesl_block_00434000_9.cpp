// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <string.h>
#include "Fesl/Allocator.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041F960.h"

// The sort comparison reads the date at +0x10 of each history entry.
struct FeslHistoryEntry
{
    int pad[4];
    Fesl::FeslDateTime date;
};
typedef Fesl::FeslUnknown_0041F960 FeslFields;
struct RecordData
{
    char text[64];
    int unk40, unk44;
    char unk48;
    char pad[3];
    void FUN_00431710(int, int);
};
struct FUN_00435730_Class;
void FUN_00431FA0();
#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef void (FUN_00435730_Class::*Method)();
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
struct Callback
{
    void (*fn)();
    void *self;
    union {
        Method method;
        int data[4];
    };
    Callback(FUN_00435730_Class *p, Method m)
    {
        MethodStorage storage(m);
        fn = FUN_00431FA0;
        self = p;
        memcpy(data, storage.data, sizeof(data));
    }
};
struct Service
{
    virtual void v00();
    virtual void v04();
    virtual void v08(FeslFields *, const Callback &, int, int);
};
struct Intermediate
{
    virtual Service *v00();
};
struct Handler
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54(FeslFields *, RecordData *);
};
struct Manager
{
    virtual void v00();
    virtual Intermediate *v04();
    char pad[0x68];
    Handler *handler;
};
struct Context
{
    char pad[0x80];
    Manager *manager;
};
struct FUN_00435730_Class
{
    int unk00;
    Context *context;
    int unk08, unk0c;
    RecordData *record;
    int unk14, unk18;
    void FUN_00434880();
    void FUN_00435730(RecordData *);
};

struct FeslState
{
    virtual void f0();
    virtual void f4();
    virtual int f8();
};
struct FeslQueue
{
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void fC(FeslFields *);
};
struct FeslService
{
    virtual FeslQueue *f0();
    virtual void f4();
    virtual void f8();
    virtual void fC();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38(FeslFields *, int, int, int);
};
struct FeslManager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4C();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5C();
    virtual FeslService *f60();
};
extern FeslManager *DAT_00C1D9E4;
FeslState *FUN_0041E260();

// From src/ThirdParty_Fesl/0x00435730_FUN_00435730.cpp
// Copies a record and submits a request with a callback.
// FUNCTION: 0x00435730
void FUN_00435730_Class::FUN_00435730(RecordData *input)
{
    int buffer[32];
    FeslFields request((unsigned char *)buffer, 128);
    RecordData *allocated = (RecordData *)Fesl::Allocator::GetInstance()->vf07_Allocate(0x4c, 0);
    record = allocated;
    if (allocated)
    {
        allocated->unk40 = 0;
        allocated->unk44 = 0;
        allocated->unk48 = 0;
        allocated->text[0] = 0;
    }
    RecordData *dst = record;
    if (!input)
        dst->text[0] = 0;
    else
        strncpy(dst->text, input->text, 64);
    dst->unk48 = input->unk48;
    dst->FUN_00431710(input->unk40, input->unk44);
    context->manager->handler->v54(&request, input);
    Method m = &FUN_00435730_Class::FUN_00434880;
    Service *service = context->manager->v04()->v00();
    service->v08(&request, Callback(this, m), 0, 10000);
    unk18 = request.GetUnk24();
}

// From src/ThirdParty_Fesl/0x00437500_FUN_00437500.cpp
// Compares and then tests the objects embedded at +0x10.
// FUNCTION: 0x00437500
int FUN_00437500(void *second, void *first)
{
    const Fesl::FeslDateTime &a = ((const FeslHistoryEntry *)first)->date;
    const Fesl::FeslDateTime &b = ((const FeslHistoryEntry *)second)->date;
    if (b < a)
        return -1;
    return !(b == a);
}

// From src/ThirdParty_Fesl/0x00437870_FUN_00437870.cpp
// Sends a request through the service when the connection is in an accepted
// state.
// FUNCTION: 0x00437870
void __stdcall FUN_00437870(int a, int b, int c)
{
    if (FUN_0041E260() && (FUN_0041E260()->f8() == 5 || FUN_0041E260()->f8() == 4))
    {
        FeslFields request;
        FeslService *s = DAT_00C1D9E4->f60();
        s->f38(&request, a, b, c);
        DAT_00C1D9E4->f60()->f0()->fC(&request);
    }
}
