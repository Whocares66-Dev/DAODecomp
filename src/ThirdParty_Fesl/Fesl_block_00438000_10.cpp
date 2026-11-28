struct FeslPacketCopy
{
    FeslPacketCopy *copy(const FeslPacketCopy &);
};
struct Node
{
    Node *next;
    Node *prev;
    FeslPacketCopy value;
};
struct Iterator
{
    Node *node;
    Iterator(Node *p) : node(p)
    {
    }
    Iterator(const Iterator &p) : node(p.node)
    {
    }
};
namespace Fesl
{
class FeslDate
{
  public:
    void FeslDate_Constructor_or_Destructor(Node **, Iterator, Iterator);
};
class FeslDateTime
{
  public:
    Node *next;
    void FUN_00438740(Node *, Node *, Node *, int);
    FeslDateTime *FUN_00438DF0(FeslDateTime *);
};
} // namespace Fesl

#include <string.h>
struct State
{
    virtual void f0();
    virtual void f1();
    virtual int status();
};
State *FUN_0041E260();
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
};
struct FUN_004244C0_Class
{
    void Init();
};
struct FeslObject
{
    void invoke(int, int);
};
typedef void(__thiscall *Callback)(void *, int, int);
struct FeslContainer
{
    void FUN_00437E20(Callback, int, int);
};
struct Errors
{
    int FUN_00437650(int);
    char pad[0xA0];
    FeslContainer callbacks;
};
struct Identity
{
    virtual void f0();
    virtual void f1();
    virtual __int64 get();
};
struct Account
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
    virtual Identity *identity();
};
struct Accounts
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
    virtual Identity *account();
};
struct Request
{
    virtual void f0();
    virtual void f1();
    virtual void submit(void *, void *, int, int);
};
struct Id;
struct Service
{
    virtual Request *request();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void build(FeslFields *, Id *, void **, int, int, int);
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
    virtual Errors *errors();
    virtual void f16();
    virtual void f17();
    virtual Accounts *accounts();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual Service *service();
};
extern Manager *DAT_00C1D9E4;
void FUN_004320B0();
void FUN_00437B40();
struct FUN_004397C0_Class;
typedef void (FUN_004397C0_Class::*Method)(int, int);
struct FUN_004397C0_Class
{
    int unk0;
    int unk4;
    void FUN_00439160(int, int);
    void FUN_004397C0(int);
};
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
struct CallbackData
{
    void (*fn2)();
    void *self;
    int data[4];
    CallbackData(void *p, Method m)
    {
        MethodStorage storage(m);
        memcpy(data, storage.data, sizeof(data));
        fn2 = FUN_00437B40;
        self = p;
    }
};
struct Id
{
    __int64 value;
    int flag;
};

namespace Physics
{
struct MemoryReadStream
{
    const char *vfunction8(const char *);
};
} // namespace Physics

struct Span
{
    char *first;
    char *last;
};

struct Record
{
    char *first;
    char *last;
    int unk8[23];
};

void __stdcall FUN_0041CEC0(void *, int);
bool FUN_00438210(const Span *, const Record *);
Record *FUN_00438970(Record *, Record *, Span *, unsigned char);

struct FeslBuffer
{
    char *first;
    char *last;
    char *end;
    Physics::MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
};

struct RecordRange
{
    Record *first;
    Record *second;
    __forceinline RecordRange(Record *a, Record *b) : first(a), second(b)
    {
    }
};

__forceinline Record *FindRange(Record *const &first, Record *end, Span *const &key, const unsigned char &flag)
{
    Record *it = FUN_00438970(first, end, key, flag);
    RecordRange range(it, it);
    if (it != end && !FUN_00438210(key, it))
        range.second = it + 1;
    return range.first != range.second ? range.first : end;
}

struct FeslLookup
{
    int pad[56];
    Record *first;
    Record *end;
    int unkE8[2];
    unsigned char flag;
    void *FUN_00439C00(const char *);
};

// From src/ThirdParty_Fesl/0x00438DF0_FUN_00438DF0.cpp
// Assigns linked records from another list, updating or removing existing
// records.
// FUNCTION: 0x00438DF0
Fesl::FeslDateTime *Fesl::FeslDateTime::FUN_00438DF0(FeslDateTime *src)
{
    FeslDateTime *other = *(FeslDateTime *volatile *)&src;
    if (this != other)
    {
        Node *i = next;
        Node *j = other->next;
        while (i != (Node *)this && j != (Node *)other)
        {
            i->value.copy(j->value);
            i = i->next;
            j = j->next;
        }
        if (j == (Node *)other)
        {
            Iterator a(i), b((Node *)this);
            ((FeslDate *)this)->FeslDate_Constructor_or_Destructor((Node **)&src, a, b);
        }
        else
        {
            FUN_00438740((Node *)this, j, (Node *)other, (int)*(FeslDateTime *volatile *)&src);
        }
    }
    return this;
}

// From src/ThirdParty_Fesl/0x004397C0_FUN_004397C0.cpp
// Dispatches a request through the Fesl service or reports an unavailable
// state.
// FUNCTION: 0x004397C0
void FUN_004397C0_Class::FUN_004397C0(int arg)
{
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->status() == 5)
            ready = true;
        else if (FUN_0041E260()->status() == 4)
            ready = true;
    }
    if (!ready)
    {
        Errors *e = DAT_00C1D9E4->errors();
        int error = e->FUN_00437650(-707);
        Errors *e2 = DAT_00C1D9E4->errors();
        e2->callbacks.FUN_00437E20((Callback)FUN_004320B0, (int)this, error);
        return;
    }
    int buffer[64];
    FeslFields fields;
    fields.FUN_00424460((unsigned char *)buffer, 256);
    void *p = &unk4;
    Id id = {0, 0};
    id.value = DAT_00C1D9E4->accounts()->account()->get();
    id.flag = 1;
    DAT_00C1D9E4->service()->build(&fields, &id, &p, 1, arg, 0);
    Request *request = DAT_00C1D9E4->service()->request();
    request->submit(&fields, &CallbackData(this, &FUN_004397C0_Class::FUN_00439160), 0, 10000);
    ((FUN_004244C0_Class *)&fields)->Init();
}

// From src/ThirdParty_Fesl/0x00439C00_FUN_00439C00.cpp
// Looks up a string key in an ordered collection of records and returns its
// payload.
// FUNCTION: 0x00439C00
void *FeslLookup::FUN_00439C00(const char *key)
{
    Physics::MemoryReadStream alloc;
    const char *name = alloc.vfunction8("EASTL basic_string");
    FeslBuffer str;
    str.first = 0;
    str.last = 0;
    str.end = 0;
    str.alloc.vfunction8(name);
    str.FUN_00433270(key, key + strlen(key));

    Record *result = FindRange(first, end, (Span *)&str, flag);
    if (result == end)
    {
        if (str.end - str.first > 1 && str.first)
            ((void(__thiscall *)(Physics::MemoryReadStream *, void *, int))FUN_0041CEC0)(&str.alloc, str.first,
                                                                                         str.end - str.first);
        return 0;
    }

    void *ret = (char *)result + 0x10;
    if (str.end - str.first > 1 && str.first)
        ((void(__thiscall *)(Physics::MemoryReadStream *, void *, int))FUN_0041CEC0)(&str.alloc, str.first,
                                                                                     str.end - str.first);
    return ret;
}
