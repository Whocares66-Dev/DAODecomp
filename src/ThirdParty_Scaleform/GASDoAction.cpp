#include "gfx/GRefCount.h"
#include "GASDoAction.h"

struct GAS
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
    virtual char *f5c();
    void FUN_00967090(GASActionBuffer *, int);
};

typedef ActionData BufferData;

struct Loader;

struct RefVtable
{
    void *unk0;
    void(__fastcall *release)(GASActionBuffer *, int);
};
struct FUN_00917220
{
    unsigned char *current;
    unsigned remaining;
};
void *__fastcall FUN_00917640(FUN_00917220 *, unsigned, unsigned);

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned);
};

struct Context
{
    void FUN_00967090(GASActionBuffer *, int);
    char pad0[0x10];
    FUN_00917220 allocator;
    char pad18[0x74 - 0x18];
    int unk74;
};

struct Loader
{
    char pad0[0x1c];
    int unk1C[3];
    Context *unk28;
    char pad2C[0x2e4 - 0x2c];
    int unk2E4;
    char pad2E8[4];
    GArrayDataBase<GASDoAction *> unk2EC[3];
    void *unk310;
};

void __cdecl FUN_009105E0(void *, const char *, int);
void __cdecl FUN_00933CF0(void *, const char *, int);

// From src/ThirdParty_Scaleform/0x00933300_FUN_00933300.cpp
// FUNCTION: 0x00933300 GASDoAction::`scalar deleting destructor'
GASDoAction *Make()
{
    return new GASDoAction;
}

// From src/ThirdParty_Scaleform/0x00937F50_FUN_00937F50.cpp
// FUNCTION: 0x00937F50
void GASDoAction::NoOp_4(void *p)
{
    GAS *gas = (GAS *)p;
    if (unk4 && unk4->size >= 1 && *unk4->text)
    {
        GASActionBuffer *p = (GASActionBuffer *)GMemory::Alloc(0x28);
        if (p)
        {
            GRefCountBaseImpl::InitNewRefCountMem(p);
            ActionData *data = unk4;
            char *ctx = gas->f5c();
            p = ::new (p) GASActionBuffer((GASStringContext *)(ctx + 0x78), (GASActionBufferData *)data);
        }
        else
            p = 0;
        gas->FUN_00967090(p, 4);
        if (p)
            p->Release();
    }
}

// From src/ThirdParty_Scaleform/0x00937FD0_FUN_00937FD0.cpp
// FUNCTION: 0x00937FD0
void GASDoAction::vf08(void *context, int arg)
{
    if (unk4 && unk4->size >= 1 && *unk4->text)
    {
        GASActionBuffer *p = (GASActionBuffer *)GMemory::Alloc(0x28);
        if (p)
        {
            GRefCountBaseImpl::InitNewRefCountMem(p);
            BufferData *data = unk4;
            void *root = ((void *(__thiscall *)(void *))(*(void ***)context)[23])(context);
            p = ::new (p) GASActionBuffer((GASStringContext *)((char *)root + 0x78), (GASActionBufferData *)data);
        }
        else
            p = 0;
        ((Context *)context)->FUN_00967090(p, arg);
        if (p)
            p->Release();
    }
}

// From src/ThirdParty_Scaleform/0x009380D0_FUN_009380D0.cpp
// FUNCTION: 0x009380D0
void __stdcall GASDoAction::FUN_009380D0(Loader *loader, int *tag)
{
    FUN_009105E0(&loader->unk1C, "tag %d: DoActionLoader\n", *tag);
    FUN_00933CF0(&loader->unk1C, "-- actions in frame %d\n", loader->unk28->unk74);
    FUN_00917220 *a = &loader->unk28->allocator;
    void *mem;
    if (a->remaining >= 8)
    {
        mem = a->current;
        a->current += 8;
        a->remaining -= 8;
    }
    else
        mem = FUN_00917640(a, a->remaining, 8);
    GASDoAction *action = mem ? ::new (mem) GASDoAction : 0;
    void *p = loader->unk310;
    if (!p)
        p = (char *)loader + 0x30;
    action->FUN_00937ED0(p);
    GArrayDataBase<GASDoAction *> *array = &loader->unk2EC[loader->unk2E4];
    unsigned n = array->size + 1;
    array->Resize(n);
    array->data[n - 1] = action;
}
