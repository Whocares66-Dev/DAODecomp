#include <string.h>
namespace Physics
{
struct Fesl43C7MemoryReadStream
{
    char *vfunction8(const char *);
};
} // namespace Physics
// The callers at 00433849, 004338BB, 00438EF6 and 0043CFDC pass
// the allocator subobject (buffer + 0xC) in ECX. The allocator ignores this
// pointer, so its earlier free __stdcall definition also matched the callee.
struct FeslAllocator
{
    Physics::Fesl43C7MemoryReadStream state;
    void FUN_0041CEC0(void *, int);
};
namespace Fesl
{
struct FeslDateTime
{
    int data[4];
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl
struct Fesl43C7Input
{
    char pad[0x3c];
    char text[0x24];
    int a, b;
    Fesl::FeslDateTime date;
};
struct Fesl43C7Owner
{
    char pad[0x60];
    int a, b;
    Fesl::FeslDateTime date;
    Fesl43C7Owner *FUN_0043C190(const Fesl43C7Input *);
};
struct Range
{
    char *first;
    char *last;
};
struct FeslBuffer
{
    char *begin;
    char *current;
    char *end;
    FeslAllocator alloc;
    void FUN_00433270(const char *, const char *);
};
struct Fesl43C7Record
{
    Range range;
    char pad[8];
    Fesl43C7Owner owner;
};
struct Fesl43C7Context
{
    char pad[0x40];
    Fesl43C7Record *first;
    Fesl43C7Record *end;
    char pad48[8];
    unsigned char flag;
};
extern Fesl43C7Record *__cdecl FUN_004388A0(Fesl43C7Record *, Fesl43C7Record *, FeslBuffer *, unsigned char);
extern bool __cdecl FUN_00438210(const FeslBuffer *, const Fesl43C7Record *);

struct CallbackTarget;
typedef void (CallbackTarget::*Method)(int, int);
struct FeslObject;
typedef void (FeslObject::*Callback)(int, int);
struct FeslContainer
{
    void FUN_00437E20(Callback, int, int);
};
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void Init();
};
struct Fesl43C7Class
{
    void FUN_00438470(int, CallbackTarget *, Method, int, int);
    void FUN_00438420(int, CallbackTarget *, Method, unsigned);
};
struct FeslInterface;
struct FeslInterfaceTable
{
    Fesl43C7Class *(__thiscall *vf0)(FeslInterface *);
    void *unused[10];
    void(__thiscall *vf2C)(FeslInterface *, FeslFields *, void *, void *, int, int);
};
struct FeslInterface
{
    FeslInterfaceTable *lpVtbl;
};
struct Service
{
    virtual void vf0();
    virtual void vf4();
    virtual int vf8();
};
Service *FUN_0041E260();
struct ManagerPart
{
    int FUN_00437650(int);
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual int v68();
    char pad[0xa0 - 4];
    FeslContainer container;
};
struct Manager
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual ManagerPart *v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual FeslInterface *v60();
};
extern Manager *DAT_00C1D9E4;
__forceinline Fesl43C7Class *GetDispatcher(FeslInterface *p)
{
    return p->lpVtbl->vf0(p);
}

struct CallbackTarget
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual bool v1C();
    char pad[0x24 - 4];
    int unk24[9];
    int unk48;
    void FUN_0043E340(int, int);
};
struct FeslObject
{
    void FUN_00432060(int, int);
};

// From src/ThirdParty_Fesl/0x0043CF10_FUN_0043CF10.cpp
// Finds a record by the input text and copies its payload.
// FUNCTION: 0x0043CF10
void __fastcall FUN_0043CF10(Fesl43C7Context *self, void *, Fesl43C7Input *input)
{
    Physics::Fesl43C7MemoryReadStream tmp;
    char *name = tmp.vfunction8("EASTL basic_string");
    const char *text = input->text;
    FeslBuffer key;
    key.begin = 0;
    key.current = 0;
    key.end = 0;
    key.alloc.state.vfunction8(name);
    key.FUN_00433270(text, text + strlen(text));
    Fesl43C7Record *end = self->end;
    Fesl43C7Record *found = FUN_004388A0(self->first, end, &key, self->flag);
    struct
    {
        Fesl43C7Record *first;
        Fesl43C7Record *last;
    } range;
    if (found != end && !FUN_00438210(&key, found))
    {
        range.first = found;
        range.last = found + 1;
    }
    else
    {
        range.first = end;
        range.last = end;
    }
    if (range.first != range.last)
        end = range.first;
    if (end != self->end)
    {
        Fesl43C7Owner *owner = &end->owner;
        owner->FUN_0043C190(input);
        owner->a = input->a;
        owner->b = input->b;
        owner->date = input->date;
    }
    int size = key.end - key.begin;
    if (size > 1 && key.begin)
        key.alloc.FUN_0041CEC0(key.begin, size);
}

// From src/ThirdParty_Fesl/0x0043F5A0_FUN_0043F5A0.cpp
// Dispatches a Fesl request or reports an error.
// FUNCTION: 0x0043F5A0
void __fastcall FUN_0043F5A0(CallbackTarget *self)
{
    if (!FUN_0041E260())
        goto failure;
    if (FUN_0041E260()->vf8() == 5 || FUN_0041E260()->vf8() == 4)
        goto success;
failure: {
    ManagerPart *mgr = DAT_00C1D9E4->v3C();
    int status = mgr->FUN_00437650(-707);
    ManagerPart *part = DAT_00C1D9E4->v3C();
    part->container.FUN_00437E20(&FeslObject::FUN_00432060, (int)self, status);
    return;
}
success: {
    if (!self->v1C())
    {
        Fesl43C7Class *p = GetDispatcher(DAT_00C1D9E4->v60());
        ManagerPart *mgr = DAT_00C1D9E4->v3C();
        p->FUN_00438420(mgr->FUN_00437650(-717), self, &CallbackTarget::FUN_0043E340, 0);
        return;
    }
    int buffer[64];
    FeslFields fields;
    fields.FUN_00424460((unsigned char *)buffer, 256);
    int *ptr = self->unk24;
    ManagerPart *part = DAT_00C1D9E4->v3C();
    FeslInterface *iface = DAT_00C1D9E4->v60();
    void(__thiscall * &request)(FeslInterface *, FeslFields *, void *, void *, int, int) = iface->lpVtbl->vf2C;
    request(iface, &fields, &self->unk48, &ptr, 1, part->v68());
    GetDispatcher(DAT_00C1D9E4->v60())->FUN_00438470((int)&fields, self, &CallbackTarget::FUN_0043E340, 0, 10000);
    fields.Init();
}
}
