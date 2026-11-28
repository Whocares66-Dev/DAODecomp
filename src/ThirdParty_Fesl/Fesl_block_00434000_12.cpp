#include <string.h>
struct FUN_00424420_Type
{
    int data[16];
    FUN_00424420_Type();
    void Init();
};
struct FUN_004244C0_Class
{
    void Init();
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
    virtual void v54();
    virtual void v58();
    virtual void v5c(FUN_00424420_Type *);
};
void FUN_00431FA0();
#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FUN_004362D0_Class;
typedef void (FUN_004362D0_Class::*Method)();
struct Callback
{
    void (*fn)();
    void *self;
    union {
        Method method;
        int data[4];
    };
    Callback(FUN_004362D0_Class *p, Method m)
    {
        memset(data, 0, sizeof(data));
        fn = FUN_00431FA0;
        self = p;
        method = m;
    }
};
struct Service
{
    virtual void v00();
    virtual void v04();
    virtual void v08(FUN_00424420_Type *, const Callback &, int, int);
};
struct Intermediate
{
    virtual Service *v00();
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
void FUN_00435EC0();
struct FUN_004362D0_Class
{
    int unk00;
    Context *context;
    void FUN_004362D0();
    void FUN_00435EC0();
};

struct FeslFields : FUN_004244C0_Class
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
};
struct FeslState
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
FeslState *FUN_0041E260();
struct FeslSink
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(FeslFields *);
};
struct FeslService
{
    virtual FeslSink *f0();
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
    virtual void f14(FeslFields *, void *, void **, int);
};
struct FeslManager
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
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual FeslService *f24();
};
extern FeslManager *DAT_00C1D9E4;
struct FUN_00437220_Class
{
    int unk0;
    char unk4[100];
    int unk68;
    void FUN_00437220();
};

#include "Stub.h"
#include "Fesl/Allocator.h"
namespace Physics
{
struct MemoryReadStream
{
    const char *vfunction8(const char *);
};
} // namespace Physics
struct FeslStorage
{
    char *begin;
    char *end;
    char *capacity;
    Physics::MemoryReadStream alloc;
};
struct List
{
    FeslStorage **first;
    FeslStorage **last;
    FeslStorage **end;
    Physics::MemoryReadStream alloc;
    void FUN_00434E40(unsigned);
};
struct FeslContext
{
    void *input;
    int index;
    int number;
    FeslContext *FUN_00421A30(void *);
    unsigned char Read(char *, int);
};
void __fastcall FUN_00433890(List **);
void __fastcall FUN_004361C0(List **, int, FeslStorage *);
void *__stdcall FUN_0041CE80(unsigned, int);
void __stdcall FUN_0041CEC0(void *, int);
int FUN_0041E7E0(int, int, int);
void FUN_00431FD0();
void FUN_00432020();
void __fastcall FUN_00437E20(int *, void *, void (*)(), int, int);
void __fastcall FUN_004380E0(int *, void *, void (*)(), int, int, int);
extern char DAT_00C1DA14[], DAT_00C1DA15[];

// From src/ThirdParty_Fesl/0x004362D0_FUN_004362D0.cpp
// Initializes a request and submits it to the service with a callback.
// FUNCTION: 0x004362D0
void FUN_004362D0_Class::FUN_004362D0()
{
    FUN_00424420_Type request;
    context->manager->handler->v5c(&request);
    Method m = &FUN_004362D0_Class::FUN_00435EC0;
    Service *service = context->manager->v04()->v00();
    service->v08(&request, Callback(this, m), 0, 10000);
    ((FUN_004244C0_Class *)&request)->Init();
}

// From src/ThirdParty_Fesl/0x004365F0_FUN_004365F0.cpp
// Processes a response and dispatches the resulting list or error.
// FUNCTION: 0x004365F0
void __fastcall FUN_004365F0(int *self, void *, Stub *input, int unused)
{
    self[5] = 0;
    if (!input->GetDword_0x20())
    {
        FeslContext context;
        context.FUN_00421A30(input);
        int *object = *(int **)(self[1] + 0x7c);
        int *owner = (int *)object[1];
        List **list = (List **)(owner + 1);
        FUN_00433890(list);
        if (!*list)
        {
            List *p = (List *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
            *list = p;
            if (p)
            {
                p->first = 0;
                p->last = 0;
                p->end = 0;
                p->alloc.vfunction8("EASTL vector");
            }
        }
        (*list)->FUN_00434E40(4);
        int bufferStorage[64];
        char *buffer = (char *)bufferStorage;
        while (context.Read(buffer, 256))
        {
            struct
            {
                FeslStorage value;
                char pad0, pad1, pad2;
                Physics::MemoryReadStream alloc;
            } locals;
            const char *allocatorName = locals.alloc.vfunction8("EASTL basic_string");
            locals.value.begin = 0;
            locals.value.end = 0;
            locals.value.capacity = 0;
            locals.value.alloc.vfunction8(allocatorName);
            char *end = buffer + strlen(buffer);
            unsigned len = (unsigned)(end - buffer) + 1;
            if (len > 1)
            {
                locals.value.end = locals.value.begin =
                    (char *)((void *(__thiscall *)(Physics::MemoryReadStream *, unsigned, int))FUN_0041CE80)(
                        &locals.value.alloc, len, 0);
                locals.value.capacity = locals.value.begin + len;
            }
            else
            {
                locals.value.end = locals.value.begin = DAT_00C1DA14;
                locals.value.capacity = DAT_00C1DA15;
            }
            char *destination = locals.value.begin;
            memmove(destination, buffer, end - buffer);
            locals.value.end = destination + (end - buffer);
            *locals.value.end = 0;
            ((void(__thiscall *)(List **, FeslStorage *))FUN_004361C0)(list, &locals.value);
            if (locals.value.capacity - locals.value.begin > 1 && locals.value.begin)
                ((void(__thiscall *)(Physics::MemoryReadStream *, void *, int))FUN_0041CEC0)(
                    &locals.value.alloc, locals.value.begin, locals.value.capacity - locals.value.begin);
        }
        int *ctx = (int *)self[1];
        ((void(__thiscall *)(int *, void (*)(), int, int))FUN_00437E20)(ctx[28] ? (int *)ctx[28] : ctx + 12,
                                                                        FUN_00431FD0, (int)owner, self[4]);
    }
    else
    {
        int *ctx = (int *)self[1];
        unsigned result = input->GetDword_0x20();
        if (result == 0xa0 || result == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, result);
        ((void(__thiscall *)(int *, void (*)(), int, int, int))FUN_004380E0)(ctx[28] ? (int *)ctx[28] : ctx + 12,
                                                                             FUN_00432020, result, 0, 0);
    }
}

// From src/ThirdParty_Fesl/0x00437220_FUN_00437220.cpp
// Builds and dispatches fields when the service state is 4 or 5.
// FUNCTION: 0x00437220
void FUN_00437220_Class::FUN_00437220()
{
    if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4))
    {
        int buffer[64];
        FeslFields fields;
        fields.FUN_00424460((unsigned char *)buffer, 256);
        void *p = &unk4;
        DAT_00C1D9E4->f24()->f14(&fields, &unk68, &p, 1);
        DAT_00C1D9E4->f24()->f0()->f3(&fields);
        fields.Init();
    }
}
