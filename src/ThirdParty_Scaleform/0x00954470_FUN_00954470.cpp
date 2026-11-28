#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *) throw();
}
struct Data
{
    unsigned flags;
    int unk4;
    LONG refs;
    char text[1];
};
struct Object
{
    Data *data;
    Object()
    {
    }
    __forceinline ~Object() throw()
    {
        Data *d = data;
        if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
            GMemory::Free(d);
    }
    unsigned FUN_0090EEA0() throw();
    Object *FUN_0090FB90(Object *, unsigned, unsigned) throw();
    Object FUN_0090FCC0() throw();
    bool FUN_0091F8C0(const char *) throw();
};
struct Link
{
    int pad[3];
    Object text;
};
struct Result;
struct Resource
{
    void *v0;
    void(__fastcall *v1)(Result *, int);
};
struct Result
{
    int pad[2];
    Resource *resource;
};
struct Manager;
struct Ref
{
    Result *ptr;
    Ref() throw()
    {
    }
    __forceinline Ref &resolve(Manager &, int) throw();
    __forceinline Ref(Result *p) throw() : ptr(p)
    {
    }
    __forceinline ~Ref() throw()
    {
        if (ptr)
            ptr->resource->v1(ptr, 0);
    }
    operator bool() const
    {
        return ptr != 0;
    }
};
struct Manager
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Result *get(int);
};
struct LinkHolder
{
    int pad[4];
    Manager manager;
    void FUN_0094D510(int *);
    void FUN_00954080(Link *);
    void FUN_00954470(Link *);
    __forceinline bool CanUse(Link *, bool) throw();
};
__forceinline Ref &Ref::resolve(Manager &m, int i) throw()
{
    ptr = m.get(i);
    return *this;
}
__forceinline bool LinkHolder::CanUse(Link *link, bool image) throw()
{
    return link->text.FUN_0090EEA0() > 0 && !image && Ref().resolve(manager, 0x16);
}
// Routes a link according to its image prefix and resource availability.
// FUNCTION: 0x00954470
void LinkHolder::FUN_00954470(Link *link)
{
    if (!link)
        return;
    bool image = false;
    if (link->text.FUN_0090EEA0() > 0 && (link->text.data->text[0] == 'i' || link->text.data->text[0] == 'I'))
    {
        Object lower = link->text.FUN_0090FCC0();
        if (lower.FUN_0090FB90(&Object(), 0, 6)->FUN_0091F8C0("img://") ||
            lower.FUN_0090FB90(&Object(), 0, 8)->FUN_0091F8C0("imgps://"))
            image = true;
    }
    bool use = CanUse(link, image);
    if (use)
        FUN_00954080(link);
    else
        FUN_0094D510((int *)link);
}
