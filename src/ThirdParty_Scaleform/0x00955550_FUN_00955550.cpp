#include <windows.h>
#include <new>
namespace GMemory
{
void *__stdcall Alloc(unsigned int);
void __stdcall Free(void *);
} // namespace GMemory
struct Data
{
    int a, b;
    volatile LONG refs;
    char text[1];
};
struct Object
{
    Data *data;
    Object(const char *s) throw()
    {
        FUN_0090F2A0(s);
    }
    Object *FUN_0090F2A0(const char *) throw();
    __forceinline ~Object() throw()
    {
        Data *p = data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
};
struct RefObj
{
    char pad[12];
    int count;
    void FUN_009802B0() throw();
    __forceinline void Release() throw()
    {
        --count;
        if (count == 0)
            FUN_009802B0();
    }
};
struct FUN_009804B0Receiver;
struct Ref
{
    RefObj *p;
    Ref() throw()
    {
    }
    __forceinline const Ref &Assign(FUN_009804B0Receiver *, const char *) throw();
    ~Ref() throw()
    {
        p->Release();
    }
};
struct FUN_009804B0Receiver
{
    RefObj *FUN_009804B0(const char *) throw();
};
__forceinline const Ref &Ref::Assign(FUN_009804B0Receiver *r, const char *a) throw()
{
    p = r->FUN_009804B0(a);
    ++p->count;
    return *this;
}
struct Inner;
struct Outer
{
    char pad[0x1a8];
    int unk1A8;
};
struct Inner
{
    Outer *ToOuter();
};
struct Result;
struct GFxASCharacter
{
    char pad[0x6c];
    Inner inner;
    Result *FUN_0097DC20() throw();
};
struct FUN_0097B320_t;
int **__fastcall FUN_0090F280(int **) throw();
struct RCPtr
{
    int *p;
    RCPtr() throw()
    {
        FUN_0090F280(&p);
    }
};
struct GASValue
{
    char pad[16];
    __forceinline GASValue() throw()
    {
        pad[0] = 0;
    }
    void FUN_00984200(Object *);
};
struct ZeroField
{
    int value;
    __forceinline ZeroField() throw() : value(0)
    {
    }
};
struct Link
{
    static __forceinline void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(n);
    }
    int unk0, unk4, unk8;
    RCPtr unkC;
    int unk10;
    FUN_0097B320_t *unk14;
    char unk18;
    char pad19[3];
    GASValue value;
    GASValue unk2C;
    GASValue unk3C;
    ZeroField unk4C;
    char unk50;
    char pad51[15];
    int unk60;
    char unk64;
    void FUN_0094F360(int, FUN_0097B320_t *, int, const Object &, int, unsigned char) throw();
    __forceinline Link(Result *result, const Object &s, int d) throw()
        : unkC(), unk14(0), value(), unk2C(), unk3C(), unk4C(), unk50(0), unk60(0)
    {
        FUN_0094F360(!(s.data->text), (FUN_0097B320_t *)result, -1, s, d, 0);
    }
};
struct FUN_0094F470_t
{
    static __forceinline void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(0x68);
    }
    FUN_0094F470_t(int, const Object &, int, bool, char) throw();
};
struct ScaleformOwner
{
    int FUN_0094D400(const Ref &) throw();
};
struct LinkHolder
{
    char pad0[0x24];
    void *unk24;
    char pad28[0x9ac];
    char *unk9D4;
    void FUN_00954470(Link *);
    void FUN_00955550(char *, char *, void *, int, Object *);
};
struct FUN_00934930_t
{
    GFxASCharacter *FUN_00934930(const Ref &, int) throw();
};
unsigned __fastcall FUN_0097B170(void *);
long __cdecl FUN_0094D430(char *, char **, int);
// Creates and registers a link from a character or parsed identifier.
// FUNCTION: 0x00955550
void LinkHolder::FUN_00955550(char *a, char *b, void *c, int d, Object *e)
{
    GFxASCharacter *ch;
    RefObj *local = 0;
    char *manager = unk9D4;
    ch = c ? ((FUN_00934930_t *)c)->FUN_00934930(Ref().Assign((FUN_009804B0Receiver *)(manager + 0x23c), a), 0)
           : (GFxASCharacter *)((ScaleformOwner *)this)
                 ->FUN_0094D400(Ref().Assign((FUN_009804B0Receiver *)(manager + 0x23c), a));
    Link *link;
    int id;
    if (ch)
    {
        Outer *outer = ch->inner.ToOuter();
        if (outer && (id = outer->unk1A8) != -1)
            goto numeric;
        link = new Link(ch->FUN_0097DC20(), Object(b), d);
    }
    else
    {
        {
            char *end = "";
            union {
                bool flag;
                int bits;
            } sensitive;
            sensitive.flag = FUN_0097B170(unk24) > 6;
            id = FUN_0094D430(a, &end, sensitive.bits);
            if (*end || id == -1)
                return;
        }
    numeric:
        link = (Link *)new FUN_0094F470_t(id, Object(b), d, false, 0);
    }
    if (link)
    {
        link->value.FUN_00984200(e);
        FUN_00954470(link);
    }
}
