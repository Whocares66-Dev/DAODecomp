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
// From src/ThirdParty_Scaleform/0x009A5920_FUN_009A5920.cpp
// FUNCTION: 0x009A5920
GASBitmapData *GASBitmapData::LoadBitmap(GFxHolder *holder, Wrapper *name)
{
    return loadBitmap(holder, name);
}

#include "gfx/GMemory.h"
#include <windows.h>

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

struct StringData
{
    unsigned sizeAndFlags;
    unsigned unk4;
    LONG refs;
    char text[1];

    __forceinline void Release()
    {
        if (InterlockedExchangeAdd(&refs, -1) - 1 == 0)
            GMemory::Free(this);
    }
};

struct String
{
    StringData *data;
    void FUN_0090F450(unsigned character);
    void FUN_0090F560(const wchar_t *text, unsigned length);
};

String *__fastcall FUN_0090F280(String *str);

class ScaleformObject
{
  public:
    void FUN_009A0C20(const char *text, unsigned length);
};

struct Entry
{
    int type;
    const wchar_t *text;
    unsigned length;
};

struct Entries
{
    Entry *data;
    unsigned count;

    __forceinline const Entry &operator[](unsigned index) const
    {
        return data[index];
    }
};

struct Objects
{
    ScaleformObject **data;
    unsigned count;
};

template <class Char> struct TextStyleParserHandler
{
    void FUN_009A96E0(Objects *, Entries *);
};

// Builds a comma-separated font family list and applies it to each text format.
template <>
// From src/ThirdParty_Scaleform/0x009A96E0_FUN_009A96E0.cpp
// FUNCTION: 0x009A96E0
void TextStyleParserHandler<wchar_t>::FUN_009A96E0(Objects *objects, Entries *entries)
{
    unsigned count = entries->count;
    String families;
    unsigned i = 0;
    FUN_0090F280(&families);

    while (i < count)
    {
        if ((families.data->sizeAndFlags & 0x7fffffff) > 0)
            families.FUN_0090F450(',');

        if ((*entries)[i].type == 2)
        {
            ++i;
            if (count < i + 1)
            {
                families.data->Release();
                return;
            }
        }

        int type = (*entries)[i].type;
        if (type != 0 && (type != 1 || (*entries)[i].length <= 2))
        {
            families.data->Release();
            return;
        }
        const wchar_t *text = (*entries)[i].text;
        unsigned length = (*entries)[i].length;
        if (type == 1)
        {
            ++text;
            length -= 2;
        }
        families.FUN_0090F560(text, length);

        while (i < count && (*entries)[i++].type != 5)
        {
            // Skip the remaining tokens up to the next separator.
        }
    }

    for (unsigned j = 0; j < objects->count; ++j)
    {
        ScaleformObject **data = objects->data;
        const char *text = families.data->text;
        _WriteBarrier();
        data[j]->FUN_009A0C20(text, -1);
    }
    families.data->Release();
}

#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

int **__fastcall FUN_0090F280(int **);
struct Value
{
    char pad[0x2c];
    Value &FUN_00925AC0(const Value &) throw();
};
struct Obj
{
    char pad[0x2c];
    Obj *FUN_009A0710(const Obj &) throw();
};
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    int *unk10, *unk14;
    int unk18, unk1C;
    unsigned unk20;
    unsigned short unk24, unk26;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        FUN_0090F280(&unk10);
        FUN_0090F280(&unk14);
        unk18 = 0;
        unk1C = 0;
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
    virtual ~GFxTextFormat() throw();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    int unk10;
    unsigned short unk14, unk16, unk18, unk1A, unk1C;
    unsigned unk20, unk24;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    __forceinline GFxTextParagraphFormat() throw()
    {
        unk10 = 0;
        unk14 = 0;
        unk16 = 0;
        unk18 = 0;
        unk1A = 0;
        unk1C = 0;
        unk20 = 0;
        unk24 = 0;
        unk28 = 0;
        unk2A = 0;
    }
    void FUN_009A0320();
    virtual ~GFxTextParagraphFormat() throw()
    {
        FUN_009A0320();
    }
};
// Initializes text and paragraph format values.
// From src/ThirdParty_Scaleform/0x009AB7B0_FUN_009AB7B0.cpp
// FUNCTION: 0x009AB7B0
void __fastcall FUN_009AB7B0(Value *p)
{
    {
        GFxTextFormat f;
        p->FUN_00925AC0(*(Value *)&f);
    }
    {
        GFxTextParagraphFormat f;
        ((Obj *)((char *)p + 0x2c))->FUN_009A0710(*(Obj *)&f);
    }
}

#include "gfx/GMemory.h"
struct Item
{
    int pad[4];
    Item *FUN_00982A50(const void *source);
};
template <class T> struct GArrayDataBase
{
    int *data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned newSize);
};
struct Owner
{
    char pad0[0x34];
    GArrayDataBase<int> items;
    void FUN_009B6F70(const void *source);
};
// From src/ThirdParty_Scaleform/0x009B6F70_FUN_009B6F70.cpp
// FUNCTION: 0x009B6F70
void Owner::FUN_009B6F70(const void *source)
{
    Item *item = (Item *)GMemory::Alloc(0x10);
    unsigned result;
    if (item)
    {
        result = (unsigned)item->FUN_00982A50(source);
    }
    else
    {
        result = 0;
    }
    GArrayDataBase<int> *array = &items;
    unsigned newSize = array->size + 1;
    array->Resize(newSize);
    array->data[newSize - 1] = result;
}
