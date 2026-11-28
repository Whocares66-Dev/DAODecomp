#include <string.h>
struct FUN_00424420_Type
{
    int data[16];
    FUN_00424420_Type();
};
struct FUN_004244C0_Class
{
    void Init();
};
void FUN_00431FA0();
void FUN_00434530();
struct Callback
{
    void (*fn)();
    void *obj;
    Callback(void (*f)(), void *o) : fn(f), obj(o)
    {
    }
    Callback()
    {
    }
};
struct Request
{
    Callback a;
    Callback b;
    int x[2];
};
struct FeslTask
{
    virtual void v0();
    virtual void v1();
    virtual void submit(FUN_00424420_Type *, Request *, int, int);
};
struct FeslService
{
    virtual FeslTask *task();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setup(FUN_00424420_Type *, const char *);
};
struct FeslInner
{
    char pad[0x6c];
    FeslService *service;
};
struct FeslOuter
{
    char pad[0x80];
    FeslInner *inner;
};
struct FUN_00435560_Class
{
    int unk0;
    FeslOuter *outer;
    void FUN_00435560(const char *);
};
__forceinline void Submit(FeslTask *task, FUN_00424420_Type *local, void (*a)(), void *ao, Callback b)
{
    Request request;
    memset(&request.b, 0, 16);
    request.a.fn = a;
    request.a.obj = ao;
    request.b = b;
    task->submit(local, &request, 0, 30000);
}

struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void Init();
};
struct RecordData
{
    int type;
    int kind;
    char data[1];
};
#pragma pointers_to_members(full_generality, multiple_inheritance)
class OnlineFeatures
{
  public:
    void FUN_00436410(void *, int);
};
typedef void (OnlineFeatures::*MemberCallback)(void *, int);
class FUN_00433700_Class
{
  public:
    void FUN_00433700(FeslFields *, OnlineFeatures *, MemberCallback, int, int);
};
class Service
{
  public:
    virtual FUN_00433700_Class *run();
};
class Source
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
    virtual void f60();
    virtual void f64(FeslFields *);
};
class Manager
{
  public:
    virtual void f00();
    virtual Service *f04();
    char pad[0x68];
    Source *source;
};
struct Context
{
    char pad[0x80];
    Manager *manager;
};
class FUN_00436840_Class
{
  public:
    char pad0[4];
    Context *context;
    char pad8[0x18];
    char flag;
    void FUN_00435730(RecordData *);
    void FUN_00435840(char *);
    void FUN_00436840(RecordData *);
};

struct FeslObject
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct FeslId
{
    virtual void f0();
    virtual void f1();
    virtual __int64 f2();
};
struct FeslMiddle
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
    virtual FeslId *f10();
};
struct FeslRoot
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
    virtual FeslMiddle *f18();
};
extern FeslRoot *DAT_00C1D9E4;
extern FeslObject *FUN_0041E260();

namespace Fesl
{
struct Block
{
    int x[8];
};
class FeslDate
{
  public:
    virtual void f();
    unsigned char a, b;
    unsigned short c;
    FeslDate(const FeslDate &o) : a(o.a), b(o.b), c(o.c)
    {
    }
};
class FeslDateTime : public FeslDate
{
  public:
    unsigned char d, e, f;
    int g;
    Block h, i;
    __forceinline FeslDateTime(const FeslDateTime &o) : FeslDate(o), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i)
    {
    }
};
} // namespace Fesl
struct FeslRecord
{
    int a, b, c, d;
    Fesl::FeslDateTime date;
    FeslRecord(const FeslRecord &);
    FeslRecord &operator=(const FeslRecord &);
};
struct Node
{
    Node *next;
    Node *prev;
    FeslRecord value;
};
struct InlineRecord
{
    int a, b, c, d;
    Fesl::FeslDateTime date;
};
typedef bool(__cdecl *Compare)(InlineRecord, FeslRecord);

// From src/ThirdParty_Fesl/0x00435560_FUN_00435560.cpp
// Prepares and submits a Fesl request.
// FUNCTION: 0x00435560
void FUN_00435560_Class::FUN_00435560(const char *name)
{
    FUN_00424420_Type local;
    if (name && !*name)
        name = 0;
    outer->inner->service->setup(&local, name);
    Submit(outer->inner->service->task(), &local, FUN_00431FA0, this, Callback(FUN_00434530, 0));
    ((FUN_004244C0_Class *)&local)->Init();
}

// From src/ThirdParty_Fesl/0x00436840_FUN_00436840.cpp
// Handles a FESL response and dispatches its result.
// FUNCTION: 0x00436840
void FUN_00436840_Class::FUN_00436840(RecordData *input)
{
    int zero = 0;
    RecordData *p = input ? (RecordData *)((unsigned)input & ((int)(input->type != 6) - 1)) : 0;
    int kind = p ? p->kind : zero;
    flag = zero;
    switch (kind)
    {
    case 0: {
        int buffer[32];
        FeslFields fields;
        fields.FUN_00424460((unsigned char *)buffer, 128);
        context->manager->source->f64(&fields);
        MemberCallback method = &OnlineFeatures::FUN_00436410;
        context->manager->f04()->run()->FUN_00433700(&fields, (OnlineFeatures *)this, method, zero, 10000);
        ((FUN_004244C0_Class *)&fields)->Init();
        break;
    }
    case 1:
        FUN_00435730((RecordData *)p->data);
        break;
    case 2:
        FUN_00435840((char *)p + 0x54);
        break;
    }
}

// From src/ThirdParty_Fesl/0x00436F30_FUN_00436F30.cpp
// Checks the current state and compares the stored identifier.
// FUNCTION: 0x00436F30
int __fastcall FUN_00436F30(char *self)
{
    if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4))
    {
        FeslId *id = DAT_00C1D9E4->f18()->f10();
        __int64 value = *(__int64 *)(self + 0x48);
        return value == id->f2();
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00437F20_FUN_00437F20.cpp
// Sorts records in a linked range using the supplied comparison.
// FUNCTION: 0x00437F20
void FUN_00437F20(Node *first, Node *last, Compare compare)
{
    if (first != last)
    {
        for (Node *i = first->next; i != last; i = i->next)
        {
            FeslRecord temp(i->value);
            Node *p = i;
            Node *prev = i->prev;
            while (p != first && compare(*(InlineRecord *)&temp, prev->value))
            {
                p->value = prev->value;
                p = p->prev;
                prev = prev->prev;
            }
            p->value = temp;
        }
    }
}
