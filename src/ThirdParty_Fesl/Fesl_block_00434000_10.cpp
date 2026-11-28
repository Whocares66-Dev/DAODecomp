// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef void(__thiscall *Callback)(void *);

void __fastcall FUN_00433210(int *, void *, Callback);
void __fastcall FUN_00432080(void *, void *);

struct State
{
    int state;
    int unk14;
    char text[1];
};

struct Inner
{
    char pad0[0x10];
    State state;
};

struct Target
{
    char pad0[0x30];
    int list[16];
    int *other;
    char pad74[8];
    Inner *inner;
    char pad80[0x84];
    char text[0x26];
    char flag;
};

struct Data
{
    int kind;
    char a[0x80];
    char b[0x20];
    char c[0x400];
    unsigned char flag;
};

struct Fn
{
    int unk0;
    Target *target;
    char pad8[0x4b0];
    int unk4b8;

    bool Run(unsigned int);
    void FUN_00435360(const char *, const char *, const char *, unsigned char, const char *);
    void FUN_00435DE0(Data *);
};

typedef unsigned int uint;
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void FUN_004244C0();
};
struct Buffer
{
    int data[64];
};
struct FeslParam
{
    __int64 value;
    int flag;
};
extern void *DAT_00C1D9E4;
extern void *FUN_0041E260();
#define VCALL(obj, slot, type) ((type)(*(void ***)(obj))[slot])

#include "Fesl/FeslAlloc.h"

namespace FESL
{
void __cdecl Free(void *p, unsigned int size);
}

namespace Fesl
{

class FeslUnknown_00431810
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual ~FeslUnknown_00431810();
    virtual void vf33() = 0;
    virtual void vf34();
    virtual void vf35();
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();

    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    char pad04[0xA4];
};

class FeslUnknown_00431F10 : public FeslUnknown_00431810
{
  public:
    FeslUnknown_00431F10();
    virtual ~FeslUnknown_00431F10()
    {
    }
    virtual void vf33();
    virtual void vf36();
    virtual void vf37();
    virtual void vf42();
    virtual void vf43();
};
} // namespace Fesl

struct FeslObject
{
    int unk00, unk04, unk08, unk0C;
    FeslObject *FUN_00431D70(const FeslObject &other);
    void FUN_00435560(const char *data);
    void FUN_00435FE0(const FeslObject *param);
};

// From src/ThirdParty_Fesl/0x00434D60_FUN_00434D60.cpp
// Scalar deleting destructor of FeslUnknown_00431F10 (vftable 0x00AE53F0, slot
// 32, size 0xA8).
// FUNCTION: 0x00434D60 Fesl::FeslUnknown_00431F10::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_00431F10::FeslUnknown_00431F10()
{
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00435DE0_FUN_00435DE0.cpp
// Submits the saved text or a kind-2 result, or invokes the pending callbacks.
// FUNCTION: 0x00435DE0
void Fn::FUN_00435DE0(Data *arg)
{
    Target *t = target;
    unk4b8 = 0;
    State *i = &t->inner->state;
    if (!t->flag)
    {
        if (i->text[0])
        {
            FUN_00435360(0, 0, i->text, 1, t->text[0] ? t->text : 0);
            return;
        }
        if (i->state == 0 || i->state == 1)
        {
            Run(-220);
            return;
        }
    }

    if (!arg)
    {
        int *p = t->other ? t->other : t->list;
        FUN_00433210(p, t, (Callback)FUN_00432080);
        return;
    }

    Data *d = (Data *)((unsigned)arg & ((unsigned)(arg->kind != 2) - 1));
    unsigned int ch = (unsigned char)t->text[0];
    FUN_00435360(d->a, d->b, d->c, d->flag, (unsigned char)ch ? t->text : 0);
}

// From src/ThirdParty_Fesl/0x00435FE0_FUN_00435FE0.cpp
// Filters an optional object pointer, copies it into the embedded FeslObject,
// then updates the trailing data.
// FUNCTION: 0x00435FE0
void FeslObject::FUN_00435FE0(const FeslObject *param)
{
    FeslObject *value;
    if (param != 0)
    {
        unsigned p = (unsigned)param;
        value = (FeslObject *)(p & ((*(const int *)param != 4) - 1));
    }
    else
    {
        value = (FeslObject *)0;
    }
    ((FeslObject *)((char *)this + 0x10))->FUN_00431D70(*value);
    FUN_00435560((const char *)this + 0x4c0);
}

// From src/ThirdParty_Fesl/0x00437050_FUN_00437050.cpp
// Sends a request using the object's field and the current Fesl context.
// FUNCTION: 0x00437050
void __fastcall FUN_00437050(char *self)
{
    if (FUN_0041E260())
    {
        void *p = FUN_0041E260();
        if (VCALL(p, 2, int(__thiscall *)(void *))(p) == 5 ||
            VCALL((p = FUN_0041E260()), 2, int(__thiscall *)(void *))(p) == 4)
        {
            Buffer buffer;
            FeslFields fields;
            fields.FUN_00424460((unsigned char *)&buffer, 256);
            FeslParam param;
            self += 4;
            for (int i = 0; i < 3; ++i)
                ((int *)&param)[i] = 0;
            void *ptr = self;
            void *a = VCALL(DAT_00C1D9E4, 18, void *(__thiscall *)(void *))(DAT_00C1D9E4);
            void *b = VCALL(a, 10, void *(__thiscall *)(void *))(a);
            param.value = VCALL(b, 2, __int64(__thiscall *)(void *))(b);
            param.flag = 1;
            void *c = VCALL(DAT_00C1D9E4, 24, void *(__thiscall *)(void *))(DAT_00C1D9E4);
            VCALL(c, 14, void(__thiscall *)(void *, FeslFields *, __int64 *, void **, int))(c, &fields, &param.value,
                                                                                            &ptr, 1);
            c = VCALL(DAT_00C1D9E4, 24, void *(__thiscall *)(void *))(DAT_00C1D9E4);
            c = VCALL(c, 0, void *(__thiscall *)(void *))(c);
            VCALL(c, 3, void(__thiscall *)(void *, FeslFields *))(c, &fields);
            fields.FUN_004244C0();
        }
    }
}
