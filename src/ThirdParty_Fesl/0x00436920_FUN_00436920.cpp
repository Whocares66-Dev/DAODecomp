#include <string.h>
#include "Fesl/Allocator.h"
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
};
struct FUN_004244C0_Class
{
    void Init();
};
struct Data
{
    char text[64];
    int unk40;
    int unk44;
    char unk48;
    void FUN_00431710(int, int);
};
struct Input
{
    int kind;
    Data data;
};
struct Callback;
struct Scheduler
{
    virtual void f0();
    virtual void f1();
    virtual void run(void *, const Callback &, int, int);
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
    virtual void write(FeslFields *, Data *, int, int, int);
};
struct Context
{
    char pad[0x80];
    Interface *iface;
};
void FUN_00431FA0();
#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FUN_00436920_Class;
typedef void (FUN_00436920_Class::*Method)();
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
    Callback(FUN_00436920_Class *p, Method m)
    {
        MethodStorage storage(m);
        fn = FUN_00431FA0;
        self = p;
        memcpy(data, storage.data, sizeof(data));
    }
};
struct FUN_00436920_Class
{
    int unk0;
    Context *context;
    int unk8, unkC;
    Data *data;
    int result;
    void FUN_00436920(Input *);
    void FUN_004365F0();
};
// Copies the input data and schedules a request.
// FUNCTION: 0x00436920
void FUN_00436920_Class::FUN_00436920(Input *input)
{
    Input *p = input ? (input->kind == 7 ? input : 0) : 0;
    Data *src = &p->data;
    data = (Data *)Fesl::Allocator::GetInstance()->vf07_Allocate(0x4c, 0);
    Data *allocated = data;
    if (allocated)
    {
        allocated->unk40 = 0;
        allocated->unk44 = 0;
        allocated->unk48 = 0;
        allocated->text[0] = 0;
    }
    Data *dst = data;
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
    Method m = &FUN_00436920_Class::FUN_004365F0;
    Scheduler *scheduler = context->iface->get()->get();
    scheduler->run(&fields, Callback(this, m), 0, 10000);
    result = fields.data[9];
    ((FUN_004244C0_Class *)&fields)->Init();
}
