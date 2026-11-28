#include <stddef.h>
__forceinline void *operator new(size_t, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Object
{
    virtual void f0();
    virtual void Release();
};
#pragma pack(push, 4)
struct GASValue
{
    int type;
    int pad;
    double number;
    void FUN_00984200(Object *);
};
#pragma pack(pop)
struct RCPtr
{
    int x;
};
struct FUN_0094F470_t
{
    char pad[0x1c];
    GASValue value;
    char tail[0x3c];
    FUN_0094F470_t(int, const RCPtr &, int, bool, char) throw();
    void *operator new(size_t n) throw()
    {
        return GMemory::Alloc(n);
    }
};
struct LookupData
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
    virtual void Set(const char *, GASValue *, int);
    virtual bool Get(GASValue *, const char *);
    int FUN_0094E080(int);
    void FUN_00954470(FUN_0094F470_t *);
};
struct Context
{
    LookupData *lookup;
    char pad[0x10];
    RCPtr ptr;
};
struct FUN_009AF0B0_t;
struct ReleaseTable
{
    void *unused;
    void(__fastcall *release)(void *, int);
};
namespace _anon_2DF6E4B4
{
struct LangBarLoader : Object
{
    int a;
    ReleaseTable *b;
    char pad[0x30];
    LangBarLoader(FUN_009AF0B0_t *, Context *, int) throw();
    void *operator new(size_t n) throw()
    {
        return GMemory::Alloc(n);
    }
};
} // namespace _anon_2DF6E4B4
struct Movie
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
    virtual int f5c();
};
struct FUN_009AF0B0_t
{
    char pad[0x14];
    Context *ctx;
    bool FUN_009AF0B0();
};
// Checks the language bar state and creates its loader when needed.
// FUNCTION: 0x009AF0B0
bool FUN_009AF0B0_t::FUN_009AF0B0()
{
    if (!ctx->lookup || !ctx->lookup->FUN_0094E080(0))
        return false;
    GASValue v;
    v.type = 0;
    if (!ctx->lookup->Get(&v, "_global.gfx_ime_lang_bar_state"))
    {
        v.type = 3;
        v.number = 0.0;
    }
    if (*(volatile double *)&v.number < 0.0)
        return false;
    if (!ctx->lookup->FUN_0094E080(0x270e))
    {
        GASValue one;
        one.type = 3;
        one.number = 1.0;
        ctx->lookup->Set("_global.gfx_ime_lang_bar_state", &one, 1);
        FUN_0094F470_t *clip = new FUN_0094F470_t(0x270e, ctx->ptr, 0, false, 1);
        _anon_2DF6E4B4::LangBarLoader *loader = (_anon_2DF6E4B4::LangBarLoader *)GMemory::Alloc(0x3c);
        if (loader)
        {
            loader->a = 0x56471e89;
            loader->b = (ReleaseTable *)0x9fe1234a;
            loader =
                ::new (loader) _anon_2DF6E4B4::LangBarLoader(this, ctx, ((Movie *)ctx->lookup->FUN_0094E080(0))->f5c());
        }
        else
        {
            loader = 0;
        }
        clip->value.FUN_00984200(loader);
        ctx->lookup->FUN_00954470(clip);
        if (loader)
            loader->b->release(loader, 0);
    }
    return true;
}
