#pragma pack(push, 4)
inline void *operator new(unsigned, void *p)
{
    return p;
}
struct GMemory
{
    static void *__stdcall Alloc(unsigned);
};
struct Object;
struct GASValue
{
    int type;
    int pad;
    volatile double number;
    void FUN_00984200(Object *);
};
struct RCPtr
{
    int *p;
};
struct FUN_0094F470_t
{
    char pad[0x1c];
    GASValue value;
    FUN_0094F470_t(int, const RCPtr &, int, bool, char);
};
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
    Movie *FUN_0094E080(int);
    void FUN_00954470(FUN_0094F470_t *);
};
struct Context
{
    LookupData *lookup;
    char pad[12];
    RCPtr ptr;
};
struct FUN_009AED90_t
{
    char pad[20];
    Context *context;
    bool FUN_009AED90();
};
namespace
{
struct StatusWindowLoader
{
    int unk0;
    int unk4;
    struct Dispatch
    {
        void *a;
        void(__fastcall *release)(StatusWindowLoader *, int);
    } *unk8;
    char pad[48];
    StatusWindowLoader(int, int *, int);
};
} // namespace
// Checks the status window state and creates its loader when absent.
// FUNCTION: 0x009AED90
bool FUN_009AED90_t::FUN_009AED90()
{
    if (!context->lookup || !context->lookup->FUN_0094E080(0))
        return false;
    GASValue state;
    state.type = 0;
    if (!context->lookup->Get(&state, "_global.gfx_ime_status_window_state"))
    {
        state.number = 0.0;
        state.type = 3;
    }
    if (state.number < 0.0)
        return false;
    if (!context->lookup->FUN_0094E080(0x270d))
    {
        GASValue value;
        value.number = 1.0;
        value.type = 3;
        context->lookup->Set("_global.gfx_ime_status_window_state", &value, 1);
        void *mem = GMemory::Alloc(0x68);
        FUN_0094F470_t *p = mem ? new (mem) FUN_0094F470_t(0x270d, context->ptr, 0, false, 1) : 0;
        void *loaderMem = GMemory::Alloc(0x3c);
        StatusWindowLoader *loader;
        if (loaderMem)
        {
            loader = (StatusWindowLoader *)loaderMem;
            loader->unk4 = 0x56471e89;
            loader->unk8 = (StatusWindowLoader::Dispatch *)0x9fe1234a;
            int x = context->lookup->FUN_0094E080(0)->f5c();
            loader = new (loader) StatusWindowLoader((int)this, (int *)context, x);
        }
        else
            loader = 0;
        p->value.FUN_00984200((Object *)loader);
        context->lookup->FUN_00954470(p);
        if (loader)
            loader->unk8->release(loader, 0);
    }
    return true;
}
