#include "gfx/GRefCount.h"
#include <windows.h>
#undef LoadBitmap
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>
#include <new>
#include "GFxResource.h"
void *FUN_00416D80(unsigned);
struct RefObj
{
    char *text;
    int a, b;
    int refs;
    void FUN_009802B0();
};
struct Object
{
    RefObj *value;
    Object *FUN_0090F2A0(const char *);
    Object *FUN_009806C0(Object *, int, int);
    bool FUN_0091F920(const char *);
};
struct Handle
{
    RefObj *value;
};
struct Wrapper
{
    RefObj *object;
    Handle FUN_00980B30();
};
struct Image;
struct Log;
GFxResource *FUN_00914E70(const char *, Image *, Log *);
struct GFxHolder;
void FUN_00933510(GFxHolder *, const char *, ...);
struct Provider
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void *get(int);
};
struct Source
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
    virtual void f15();
    virtual void *f16();
    virtual void f17();
    virtual GFxResource *f18();
};
struct GFxHolder
{
    char pad[0x74];
    Source *source;
};
struct State
{
    char pad[0xc0];
    char *p;
};
State *__fastcall FUN_00930D10(GFxHolder *);
struct ResourcePair
{
    GFxResource *resource;
    int x;
};
struct Library : GFxResource
{
    bool FUN_0091AB00(ResourcePair *, Object *);
};
struct GASBitmapData
{
    char pad[0x34];
    GASBitmapData(int) throw();
    static GASBitmapData *LoadBitmap(GFxHolder *, Wrapper *);
    void FUN_009A5020(GFxHolder *, GFxResource *);
};
static __forceinline void releaseText(RefObj *p)
{
    if (--p->refs == 0)
        p->FUN_009802B0();
}
static __forceinline void releaseObj(void *p)
{
    if (p)
    {
        void **vt = *(void ***)((char *)p + 8);
        ((void(__fastcall *)(void *, int))vt[1])(p, 0);
    }
}
// Loads a bitmap resource by name.
static __forceinline GASBitmapData *loadBitmap(GFxHolder *holder, Wrapper *name)
{
    GASBitmapData *result = 0;
    Library *lib = (Library *)holder->source->f18();
    if (!lib)
        goto finish;
    ((GFxResource *)lib)->AddRef();
    const char *text = name->object->text;
    bool isImage = false;
    if (*text == 'i' || *text == 'I')
    {
        Handle h = name->FUN_00980B30();
        {
            Object s;
            bool eq = strcmp(((Object *)&h)->FUN_009806C0(&s, 0, 6)->value->text, "img://") == 0;
            releaseText(s.value);
            if (eq)
                isImage = true;
            else
            {
                Object s2;
                bool eq2 = ((Object *)&h)->FUN_009806C0(&s2, 0, 8)->FUN_0091F920("imgps://");
                releaseText(s2.value);
                if (eq2)
                    isImage = true;
            }
        }
        releaseText(h.value);
    }
    if (isImage)
    {
        State *state = FUN_00930D10(holder);
        char **bag = &state->p;
        _ReadWriteBarrier();
        char *obj = *bag;
        Provider *provider = obj ? (Provider *)(obj + 0x10) : 0;
        void *log = provider->get(4);
        void *image = provider->get(5);
        GFxResource *resource = FUN_00914E70(text, (Image *)image, (Log *)log);
        releaseObj(image);
        releaseObj(log);
        if (resource)
        {
            void *mem = GMemory::Alloc(0x34);
            if (mem)
            {
                ((int *)mem)[1] = 0x56471e89;
                ((int *)mem)[2] = 0x9fe1234a;
                result = new (mem) GASBitmapData((int)holder);
            }
            else
                result = 0;
            result->FUN_009A5020(holder, resource);
            resource->Release();
        }
        else
        {
            FUN_00933510(holder,
                         "GASBitmapData::LoadBitmap: LoadMovieImageCallback failed "
                         "to load image \"%s\"\n",
                         text);
        }
    }
    else
    {
        Object tmp;
        ResourcePair pair = {0, 0};
        tmp.FUN_0090F2A0(name->object->text);
        bool failed = !lib->FUN_0091AB00(&pair, &tmp);
        RefObj *p = tmp.value;
        if (InterlockedExchangeAdd((LONG *)((char *)p + 8), -1) - 1 == 0)
            GMemory::Free(p);
        if (failed)
        {
            if (pair.resource)
                pair.resource->Release();
            lib->Release();
            return 0;
        }
        if ((pair.resource->GetResourceTypeCode() & 0xff00) != 0x100)
        {
            if (pair.resource)
                pair.resource->Release();
            lib->Release();
            return 0;
        }
        GFxResource *resource = pair.resource;
        if (resource)
        {
            void *mem = FUN_00416D80(0x34);
            if (mem)
                result = new (mem) GASBitmapData((int)holder);
            else
                result = 0;
            result->FUN_009A5020(holder, resource);
        }
        if (pair.resource)
            pair.resource->Release();
    }
    lib->Release();
finish:
    return result;
}

// Loads a bitmap resource by name, including img:// and imgps:// callbacks.
// FUNCTION: 0x009A5920
GASBitmapData *GASBitmapData::LoadBitmap(GFxHolder *holder, Wrapper *name)
{
    return loadBitmap(holder, name);
}
