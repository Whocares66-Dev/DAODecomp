#include <intrin.h>
#include <string.h>
#include "Fesl/Allocator.h"

typedef void(__thiscall *Callback)(void *, int, int);

struct FeslObject
{
    int pad0[7];
    int unk1C, unk20, unk24, unk28;
};
struct Key
{
    unsigned a, b, c, d, e, f;
};
struct Item
{
    unsigned id;
    int state;
    int pad8[6];
    Key key;
    int pad38;
    unsigned unk3C;
    int pad40[6];
    int unk58;
};
struct FUN_00420FF0
{
    bool Add(unsigned, Key, unsigned);
};
struct Service
{
    virtual void f0();
    virtual void f1(FeslObject *, unsigned);
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int f5(int, FeslObject *);
    virtual int f6(FeslObject *, int, int);
};
struct Provider
{
    virtual void f0();
    virtual int f1();
};
struct FactoryTable
{
    int pad[9];
    int(__thiscall *f9)(void *, FeslObject *, int);
};
struct Factory
{
    FactoryTable *table;
};
extern Factory *FUN_00425C00();
extern int DAT_00C1D9E4;
struct FeslOwner
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(FeslObject *);
    char pad4[0x1c];
    int count;
    int pad24;
    Service *service;
    char pad2C[0x3394];
    Provider *provider;
    char pad33C4[0x10];
    FUN_00420FF0 queue;
    Item *FUN_0042FC80();
    void FUN_004209F0(Item *, unsigned);
    int FUN_0042FB90(FeslObject *, int);
    void FUN_004305B0(FeslObject *, Key *, unsigned, unsigned);
};
// Starts an outbound transaction or reports an error.

// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes
// differ. NAME: 0x00C1DA18 library name is empty and cannot be declared in C++;
// compiler-generated function-local static has a nonempty name. Renaming static
// did not fix checker reference error. Volatile field access and cached
// interface produced identical instructions; barrier fixed store order.
struct Request
{
    int pad[7];
    volatile int unk1C;
    int unk20, unk24;
    int unk28;
};
struct InterfaceA
{
    virtual void f0();
    virtual int f1();
};
struct InterfaceB
{
    virtual void f0();
    virtual void f1(Request *, int);
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int f5(int, Request *);
    virtual int f6(Request *, int, int);
};
struct InterfaceC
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
    virtual int f9(Request *, int);
};
struct Context
{
    int pad[8];
    int submittedTransactionCount;
    int pad24;
    InterfaceB *transactionTransport;
    int pad2c[(0x33c0 - 0x2c) / 4];
    InterfaceA *unk33C0;
    int FUN_0042FB90(Request *, const char *);
    int FUN_00430A30(Request *);
};
extern InterfaceC *DAT_00BF1DEC;
extern int DAT_00C1D9E4;
// Its destructor is inline: the atexit thunk 0x00AD5350 only restores the
// vftable 0x00AE16D4.
struct StaticObject
{
    virtual ~StaticObject()
    {
    }
};
// Checks and registers a request.

namespace Fesl
{
struct FeslDate
{
    char pad[4];
    signed char month;
    unsigned char day;
    unsigned short year;
    int SetDate(int, int, short);
};
} // namespace Fesl
__forceinline void copy(char *dst, const char *src, int n)
{
    if (!src)
        *dst = (char)(size_t)src;
    else
        strncpy(dst, src, n);
}
// Copies the record fields and sets its date.

struct NamedItem
{
    char pad[0x88];
    int unk88;
};
struct Date
{
    int unk0;
    signed char unk4, unk5;
    short unk6;
};
struct NamedList
{
    NamedItem *FindByName(const char *);
    bool FUN_00431C20(const char *, int, int, int);
};
struct FeslInterface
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
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual Date *f74();
};
FeslInterface *FUN_0041E260();
// Compares the current date against a named item's threshold and the supplied
// date.

// Frees the buffer at +0x92c of the owner's owner through the Fesl allocator.

struct FeslInner
{
    char pad[0x92c];
    void *buffer;
};
struct FeslMid
{
    char pad[0x7c];
    FeslInner *inner;
};
struct FeslObj
{
    int unk0;
    FeslMid *mid;
    void FUN_00431DF0(int unused);
};

namespace DirtySDK
{
void __cdecl NetConnConnect(int, int, int);
}
// Connects the network if needed, then updates the object's state.

typedef void(__thiscall *FeslCallback)(void *, int, int);
struct FeslCallbackData
{
    int unk0;
    char *unk4;
    FeslCallback unk8;
    int unkC;
};
// Invokes the callback with its context pointer adjusted by the stored offset.

__forceinline void Copy(char *d, const char *s, unsigned off, unsigned n)
{
    if (s)
        strncpy(d, s, n);
    else
        d[off] = 0;
}
// Initializes a type tag, three bounded strings, and a flag.

// Forwards four arguments through a stack temporary, then initializes an
// embedded object.
typedef struct
{
    int unk0[298];
    int FUN_004320C0(int, int, int, int);
} Temp;

typedef struct
{
    int unk0;
    int unk4;
    int FUN_004311F0(int);
} Inner;

typedef struct
{
    int state;
    Inner inner;
    int pad8[1];
    int unkC;
    int pad10[29];
    int unk84;
    int pad88[7];
    int unkA4;
    int padA8[254];
    int unk4A4;
    int FUN_00432150(int, int, int, int);
} Outer;

// From src/ThirdParty_Fesl/0x004305B0_FUN_004305B0.cpp
// FUNCTION: 0x004305B0
void FeslOwner::FUN_004305B0(FeslObject *obj, Key *key, unsigned arg, unsigned delay)
{
    if (!key->a && !key->c)
    {
        f3(obj);
        return;
    }
    if (obj->unk20)
    {
        queue.Add(-103, *key, arg);
        return;
    }
    int version = obj->unk28;
    if (version != provider->f1())
    {
        queue.Add(-105, *key, arg);
        return;
    }
    Item *item = FUN_0042FC80();
    FUN_004209F0(item, delay);
    item->key = *key;
    item->unk3C = arg;
    item->state = 1;
    service->f1(obj, item->id);
    obj->unk24 = item->id;
    obj->unk1C = service->f6(obj, 1, 0);
    Factory *factory = FUN_00425C00();
    int(__thiscall * *fn)(void *, FeslObject *, int) = &factory->table->f9;
    item->unk58 = (*fn)(factory, obj, service->f5(DAT_00C1D9E4, obj));
    if (!item->unk58 ? FUN_0042FB90(obj, (int)"->N") : (++count, 0))
        queue.Add(-111, *key, arg);
}

// From src/ThirdParty_Fesl/0x00430A30_FUN_00430A30.cpp
// FUNCTION: 0x00430A30
int Context::FUN_00430A30(Request *request)
{
    if (request->unk20)
        return -103;
    InterfaceA *a = unk33C0;
    Request *r = request;
    int id = r->unk28;
    int actual = a->f1();
    if (id != actual)
        return -105;
    transactionTransport->f1(request, request->unk24);
    request->unk1C = transactionTransport->f6(request, 0, 0);
    _ReadWriteBarrier();
    Request *saved = request;
    (Request *volatile &)request = 0;
    static StaticObject obj;
    InterfaceC *c = DAT_00BF1DEC;
    if (!c->f9(saved, transactionTransport->f5(DAT_00C1D9E4, saved)))
        return FUN_0042FB90(saved, "->R");
    ++submittedTransactionCount;
    return (int)request;
}

// From src/ThirdParty_Fesl/0x004314F0_FUN_004314F0.cpp
// FUNCTION: 0x004314F0
char *__fastcall FUN_004314F0(char *dst, void *, const char *src)
{
    copy(dst, src, 0x80);
    copy(dst + 0x80, src + 0x80, 0x20);
    copy(dst + 0xa0, src + 0xa0, 0x80);
    copy(dst + 0x120, src + 0x120, 4);
    copy(dst + 0x124, src + 0x124, 4);
    const Fesl::FeslDate *date = (const Fesl::FeslDate *)(src + 0x148);
    ((Fesl::FeslDate *)(dst + 0x148))->SetDate(date->month, date->day, date->year);
    copy(dst + 0x128, src + 0x128, 0x20);
    dst[0x33c] = src[0x33c];
    dst[0x33d] = src[0x33d];
    copy(dst + 0x150, src + 0x150, 0x33);
    copy(dst + 0x183, src + 0x183, 0x33);
    copy(dst + 0x1b6, src + 0x1b6, 0x80);
    copy(dst + 0x236, src + 0x236, 0x80);
    copy(dst + 0x2b6, src + 0x2b6, 0x40);
    copy(dst + 0x2f6, src + 0x2f6, 0x40);
    *(int *)(dst + 0x338) = *(const int *)(src + 0x338);
    return dst;
}

// From src/ThirdParty_Fesl/0x00431C20_FUN_00431C20.cpp
// FUNCTION: 0x00431C20
bool NamedList::FUN_00431C20(const char *name, int a, int b, int c)
{
    NamedItem *item = FindByName(name);
    if (!item)
        return false;
    int threshold = item->unk88;
    Date *date = FUN_0041E260()->f74();
    int year = date->unk6 - c;
    int month = date->unk4 - b;
    if (year < threshold)
        return false;
    return (year != threshold || (month >= 0 && (month != 0 || date->unk5 - a >= 0))) ? true : false;
}

// From src/ThirdParty_Fesl/0x00431DF0_FUN_00431DF0.cpp
// FUNCTION: 0x00431DF0
void FeslObj::FUN_00431DF0(int unused)
{
    FeslInner *inner = mid->inner;
    if (inner->buffer != 0)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(inner->buffer, 0);
        inner->buffer = 0;
    }
}

// From src/ThirdParty_Fesl/0x00431EC0_FUN_00431EC0.cpp
// FUNCTION: 0x00431EC0
void __fastcall FUN_00431EC0(void **object)
{
    void *target = object[1];
    Callback *vtable = *(Callback **)target;
    vtable[1](target, 4, 0);
}

// From src/ThirdParty_Fesl/0x00431EF0_FUN_00431EF0.cpp
// FUNCTION: 0x00431EF0
void __fastcall FUN_00431EF0(void **object)
{
    void *target = object[1];
    Callback *vtable = *(Callback **)target;
    vtable[1](target, 1, 0);
}

// From src/ThirdParty_Fesl/0x00431F00_FUN_00431F00.cpp
// FUNCTION: 0x00431F00
void __fastcall FUN_00431F00(void **object)
{
    void *target = object[1];
    Callback *vtable = *(Callback **)target;
    vtable[1](target, 2, 0);
}

// From src/ThirdParty_Fesl/0x00431F70_FUN_00431F70.cpp
// FUNCTION: 0x00431F70
void __fastcall FUN_00431F70(int *self, void *, int unused)
{
    int *object = (int *)self[1];
    if (object[0x74 / 4] != 5)
        DirtySDK::NetConnConnect(0, 0, 0);
    object = (int *)self[1];
    typedef void(__thiscall * Method)(int *, int, int);
    ((Method)(*(int **)object)[1])(object, 5, 0);
}

// From src/ThirdParty_Fesl/0x00431FA0_FUN_00431FA0.cpp
// FUNCTION: 0x00431FA0
void FUN_00431FA0(FeslCallbackData *volatile input, volatile int arg1, volatile int arg2)
{
    FeslCallbackData *data = input;
    int b = arg2;
    int a = arg1;
    data->unk8(data->unk4 + data->unkC, a, b);
}

// From src/ThirdParty_Fesl/0x004320C0_FUN_004320C0.cpp
// FUNCTION: 0x004320C0
void *__fastcall FUN_004320C0(void *self, void *, const char *a, const char *b, const char *c, char flag)
{
    char *p = (char *)self;
    *(int *)p = 2;
    Copy(a ? p + 4 : p, a, 4, 0x80);
    Copy(b ? p + 0x84 : p, b, 0x84, 0x20);
    Copy(c ? p + 0xa4 : p, c, 0xa4, 0x400);
    p[0x4a4] = flag;
    return self;
}

// From src/ThirdParty_Fesl/0x00432150_FUN_00432150.cpp
// FUNCTION: 0x00432150
int Outer::FUN_00432150(int a, int b, int c, int d)
{
    int local_4a8[298];
    state = 3;
    Inner *p = &inner;
    ((unsigned char *)p)[4] = 0;
    ((unsigned char *)p)[0x84] = 0;
    ((unsigned char *)p)[0xa4] = 0;
    ((unsigned char *)p)[0x4a4] = 0;
    p->unk0 = 2;
    int result = ((Temp *)local_4a8)->FUN_004320C0(a, b, c, d);
    p->FUN_004311F0(result);
    return (int)this;
}
