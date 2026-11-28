struct Obj
{
    void FUN_009A0E20(unsigned char);
};
struct Array
{
    Obj **data;
    unsigned size;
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
    unsigned size;
};
int __cdecl FUN_00985880(const wchar_t *, const char *, int);
// Applies normal or bold styling to each object based on the supplied entry.
// From src/ThirdParty_Scaleform/0x009AA4E0_FUN_009AA4E0.cpp
// FUNCTION: 0x009AA4E0
void __stdcall FUN_009AA4E0(Array *objects, Entries *entries)
{
    unsigned index = 0;
    if (entries->data[0].type == 2)
    {
        index = 1;
        if (entries->size < 2)
            return;
    }
    Entry *entry = &entries->data[index];
    int type = entry->type;
    if (type != 0 && (type != 1 || entry->length <= 2))
        return;
    unsigned length = entry->length;
    const wchar_t *text = entry->text;
    if (type == 1)
    {
        text += 1;
        length -= 2;
    }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985880(text, "normal", n) == 0)
    {
        for (unsigned i = 0; i < objects->size; ++i)
            objects->data[i]->FUN_009A0E20(0);
    }
    else
    {
        if (length >= 4)
            length = 4;
        if (FUN_00985880(text, "bold", length) == 0)
        {
            for (unsigned i = 0; i < objects->size; ++i)
                objects->data[i]->FUN_009A0E20(1);
        }
    }
}

#include <windows.h>
#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct Data
{
    unsigned length, capacity;
    volatile LONG refs;
    char text[1];
};
struct StringData
{
    Data *data;
    void *FUN_0090F320(const char *, unsigned);
};
static struct
{
    int FUN_009ABC60(int, StringData *);
    // Creates a reference-counted string and passes it to the wrapped operation.
    // From src/ThirdParty_Scaleform/0x009ABCF0_FUN_009ABCF0.cpp
    // FUNCTION: 0x009ABCF0
    int FUN_009ABCF0(int arg, const char *str, unsigned len)
    {
        if (len == -1)
            len = strlen(str);
        StringData s;
        s.FUN_0090F320(str, len);
        int result = FUN_009ABC60(arg, &s);
        Data *data = s.data;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
            GMemory::Free(data);
        return result;
    }
} object;
int use(int a, const char *s, unsigned n)
{
    return object.FUN_009ABCF0(a, s, n);
}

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
// From src/ThirdParty_Scaleform/0x009AF0B0_FUN_009AF0B0.cpp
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

#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned capacity;
    void Clear();
};
class GTextureImplNode
{
    char pad[0x14];
    bool unk14;
    char pad15[3];
    union {
        void *unk18;
        GArrayDataBase<void *> *array;
    };

  public:
    void FUN_00A277B0(void *p);
};
// Removes a pointer from the single entry or array of entries.
// From src/ThirdParty_Scaleform/0x00A277B0_FUN_00A277B0.cpp
// FUNCTION: 0x00A277B0
void GTextureImplNode::FUN_00A277B0(void *p)
{
    if (unk14)
    {
        for (unsigned i = 0; i < array->size; ++i)
        {
            GArrayDataBase<void *> *a = array;
            if (array->data[i] == p)
            {
                if (a->size == 1)
                {
                    unsigned cap = a->capacity;
                    a->size = 0;
                    unsigned flags = cap >> 30;
                    if (!(flags ? (((unsigned char)(flags >> 1) & 1) && ((cap & 0x3fffffff) > 0) || (flags & 1))
                                : false))
                    {
                        a->capacity = cap & 0xc0000000;
                        if (a->data)
                            GMemory::Free(a->data);
                        a->data = 0;
                    }
                }
                else
                {
                    memmove(a->data + i, a->data + i + 1, (a->size - i - 1) * sizeof(void *));
                    --a->size;
                }
                a = array;
                if (a->size == 1)
                {
                    void *one = a->data[0];
                    if (array)
                    {
                        a->Clear();
                        GMemory::Free(a);
                    }
                    unk18 = one;
                    unk14 = false;
                }
            }
        }
    }
    else if (unk18 == p)
        unk18 = 0;
}
