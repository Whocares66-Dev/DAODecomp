// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include <stdio.h>
#include <string.h>
#include <new>
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0043C3A0.h"

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
__forceinline FeslUnknown_00439950::~FeslUnknown_00439950()
{
}
__forceinline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}
} // namespace Fesl

struct FeslData
{
    void FUN_00437580(int, char *);
};
__int64 FUN_00420BC0(short *, unsigned int);
struct FeslObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    char pad04[0x44];
    int state;
    void FUN_0043D000(void *);
    int FUN_0043E780(char *, int);
};

struct __single_inheritance Fesl43C9ClassA;
typedef void (Fesl43C9ClassA::*Method)(int, int);
void FUN_00437B40();
struct MethodBinding
{
    Fesl43C9ClassA *object;
    Method method;
    __forceinline MethodBinding(Fesl43C9ClassA *target, Method member)
    {
        method = member;
        object = target;
    }
};
struct Fesl43C9Callback
{
    void (*fn)();
    struct
    {
        Fesl43C9ClassA *object;
        unsigned words[4];
    } storage;
    __forceinline Fesl43C9Callback(Fesl43C9ClassA *target, Method method) : fn(FUN_00437B40)
    {
        MethodBinding binding(target, method);
        memset(storage.words, 0, sizeof(storage.words));
        memcpy(&storage, &binding, sizeof(binding));
    }
};
struct Fesl43C9Obj
{
    bool Add(int, Fesl43C9Callback, unsigned);
};
struct Fesl43C9Class
{
    char pad[0x33d4];
    Fesl43C9Obj callbacks;
    void FUN_00438420(int, Fesl43C9ClassA *, Method, unsigned);
    void FUN_00438470(int, Fesl43C9ClassA *, Method, int, int);
};
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void FUN_004244C0();
};
struct FeslInterface
{
    virtual Fesl43C9Class *vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(FeslFields *, void *, void *, int, int);
};
struct Fesl43C9Container
{
    char pad[0x40];
    char *begin;
    char *end;
    void *FUN_00437BF0(int);
};
struct FeslLookup
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual int vf68();
    Fesl43C9Container *FUN_00439C00(const char *);
    int FUN_00437650(int);
};
struct FeslManager
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslLookup *vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual FeslInterface *vf60();
};
int __fastcall FUN_00437650(FeslLookup *, void *, int);
void __fastcall FUN_00438470(Fesl43C9Class *, void *, int, Fesl43C9ClassA *, Method, int, int);
struct Fesl43C9ClassA
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual int vfC();
    char key[0x64];
    int unk68[4];
    int unk78;
    void FUN_0043E500(int, int);
    void FUN_0043F720();
};

// From src/ThirdParty_Fesl/0x0043E780_FUN_0043E780.cpp
// Parses and verifies records separated by at signs.
// FUNCTION: 0x0043E780
int FeslObject::FUN_0043E780(char *data, int size)
{
    if (state == 3)
        return -105;
    vf4();
    if (!data)
        return 0;
    int type;
    __int64 hash;
    sscanf(data, "%d;%I64d", &type, &hash);
    if (type == 3)
    {
        char *s = data + 0x80;
        if (FUN_00420BC0((short *)s, strlen(s)) != hash && type == 3)
            return -703;
        data[size - 1] = 0;
        char *p = strstr(s, "@");
        while (p)
        {
            *p = 0;
            int raw[30];
            Fesl::FeslUnknown_0043C3A0 *d = (Fesl::FeslUnknown_0043C3A0 *)raw;
            new (d) Fesl::FeslUnknown_0043C3A0();
            reinterpret_cast<FeslData *>(d)->FUN_00437580(type, s);
            FUN_0043D000(d);
            s = p + 1;
            p = strstr(s, "@");
            d->Fesl::FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0();
        }
        return 0;
    }
    return -716;
}

// From src/ThirdParty_Fesl/0x0043F720_FUN_0043F720.cpp
// Advances to the next entry and schedules its completion callback.
// FUNCTION: 0x0043F720
void Fesl43C9ClassA::FUN_0043F720()
{
    unk78 = vfC();
    FeslLookup *first = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->vf3c();
    Fesl43C9Container *c = first->FUN_00439C00(key);
    if (c)
    {
        if (unk78 >= (c->end - c->begin) / 0x88 - 1)
        {
            Fesl43C9Class *p = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->vf60()->vf0();
            FeslLookup *l = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->vf3c();
            p->FUN_00438420(l->FUN_00437650(-0x2c8), this, &Fesl43C9ClassA::FUN_0043E500, 0);
            return;
        }
        char *entry = (char *)c->FUN_00437BF0(unk78 + 1);
        if (entry)
        {
            FeslFields fields;
            int buffer[64];
            fields.FUN_00424460((unsigned char *)buffer, 256);
            void *value = entry + 0x3c;
            FeslInterface *iface;
            FeslLookup *lookup = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->vf3c();
            iface = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->vf60();
            typedef void(__thiscall * Submit)(FeslInterface *, FeslFields *, void *, void *, int, int);
            Submit *submit = (Submit *)*(void **)iface + 10;
            (*submit)(iface, &fields, unk68, &value, 1, lookup->vf68());
            reinterpret_cast<FeslManager *>(DAT_00C1D9E4)
                ->vf60()
                ->vf0()
                ->FUN_00438470((int)&fields, this, &Fesl43C9ClassA::FUN_0043E500, 0, 10000);
            fields.FUN_004244C0();
            return;
        }
    }
    Fesl43C9Class *p = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->vf60()->vf0();
    FeslLookup *l = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->vf3c();
    int status = l->FUN_00437650(-0x2ca);
    Fesl43C9Callback cb(this, &Fesl43C9ClassA::FUN_0043E500);
    p->callbacks.Add(status, cb, 0);
}
