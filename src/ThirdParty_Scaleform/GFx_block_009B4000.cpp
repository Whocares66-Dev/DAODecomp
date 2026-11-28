#include <string.h>
#include <ctype.h>

extern void *PTR_DAT_00C1A930[];

namespace GMemory
{
void __stdcall Free(void *);
}
struct RefThing
{
    int *FUN_00419080();
};
struct Entry
{
    int *ptr;
    RefThing *value;
};
struct ArrayData
{
    Entry *data;
    unsigned count, capacity;
    void FUN_00924580(unsigned);
};
struct State
{
    char pad[0x67c];
    ArrayData array;
    void FUN_009B4050(RefThing *);
};
void __fastcall FUN_009B3F90(State *);
// Adds a reference to the array unless it is already present.

class ScaleformStringRef
{
  public:
    int **unk0;
    int GetLengthCached();
    void FUN_009806C0(int **, int, int);
};
// Returns a substring or the shared empty string.

struct Owner
{
    int *unk10;
};
int *FUN_009803E0();
typedef int *(__thiscall *CreateFn)(void *, const char *, int);
// Returns a retained string object, allocating it when the requested length is
// positive.

struct Ref
{
    int pad[2];
    struct VTable
    {
        void *first;
        void(__fastcall *release)(Ref *, int);
    } *vt;
};
struct SourceValue
{
    void FUN_00939640(Ref **, int);
};
struct Source
{
    int pad[30];
    SourceValue *value;
};
struct Target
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
    virtual void f3c(SourceValue **, Ref *);
};
struct FUN_009B4C10_Class
{
    int pad[4];
    Target target;
    void FUN_009B4C10(Source *source);
};
// Passes a source value and its retrieved reference to the target.

// Clears a table of 139 refcounted pointers: each slot's refcount is dropped,
// the object is freed through FUN_009802B0 when it reaches zero, and the slot
// is set to null.

struct RefCountedObj
{
    char pad0[0xc];
    int refCount;
};

void __fastcall FUN_009802B0(RefCountedObj *obj);

struct Inner
{
    void FUN_00980930();
};
struct Outer
{
    int pad[139];
    Inner inner;
    void FUN_009B5C80();
    Outer *FUN_009B5D30();
};
// Cleans up the embedded object at +0x22C, then this object, and returns this.

struct GLock
{
    ~GLock();
};
struct FUN_0091DA20
{
    int unk0[2];
    ~FUN_0091DA20();
};
void FUN_009B5D00();

struct RefCounted
{
    int pad[17];
    int refCount;
};
struct FUN_009B5D70
{
    RefCounted *unk0;
    FUN_009B5D70(RefCounted *value);
};
// Stores the pointer and increments its reference count.

struct Value;
class GASObject
{
  public:
    bool FUN_0099CD30(Value *, unsigned *);
};
class FUN_009B6000_Obj
{
  public:
    void FUN_009B6000(int, unsigned char *);
};
class GASArrayObject : public GASObject
{
  public:
    bool FUN_009B6310(Value *, char ***);
};
int FUN_009B5DE0(char ***);
class GASValue
{
  public:
    unsigned int tag;
    int a, b, c;
    void FUN_00983360();
};
// Looks up a numeric key as an array index, otherwise delegates to GASObject.

// From src/ThirdParty_Scaleform/0x009B4050_FUN_009B4050.cpp
// FUNCTION: 0x009B4050
void State::FUN_009B4050(RefThing *value)
{
    FUN_009B3F90(this);
    unsigned count = array.count;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *e = &array.data[i];
        if (e->value && !*((char *)e->ptr + 4))
        {
            int *p = e->ptr;
            if (p && --*p == 0)
                GMemory::Free(p);
            e->ptr = 0;
            e->value = 0;
        }
        if (e->value == value)
            return;
    }
    int *p = value ? value->FUN_00419080() : 0;
    ArrayData *a = &array;
    unsigned n = a->count + 1;
    a->FUN_00924580(n);
    Entry *e = &a->data[n - 1];
    if (p)
        ++*p;
    int *old = e->ptr;
    if (old && --*old == 0)
        GMemory::Free(old);
    e->ptr = p;
    e->value = value;
    if (p && --*p == 0)
        GMemory::Free(p);
}

// From src/ThirdParty_Scaleform/0x009B4790_FUN_009B4790.cpp
// FUNCTION: 0x009B4790
int **FUN_009B4790(int **out, ScaleformStringRef *str, int start, int count)
{
    if (count == 0)
    {
        *out = (int *)((char *)str->unk0[1] + 0x14);
        ++(*out)[3];
        return out;
    }
    if (start < 0)
        start = 0;
    int length = str->GetLengthCached();
    if (start >= length)
    {
        *out = (int *)((char *)str->unk0[1] + 0x14);
        ++(*out)[3];
        return out;
    }
    if (count < 0 || start + count > length)
        count = length - start;
    str->FUN_009806C0(out, start, start + count);
    return out;
}

// From src/ThirdParty_Scaleform/0x009B4810_FUN_009B4810.cpp
// FUNCTION: 0x009B4810
int *FUN_009B4810(int **out, Owner *owner, char *text, char *end)
{
    int n;
    if (!end)
        n = strlen(text);
    else
        n = end - text;
    if (n > 0)
    {
        char *base = (char *)*(int *)owner + 0x10;
        int *result = ((CreateFn)FUN_009803E0)(base + 0x22c, text, n);
        ++result[3];
        *out = result;
        return (int *)out;
    }
    int *result = (int *)*(int *)((char *)*(int *)owner + 0x10);
    ++result[3];
    *out = result;
    return (int *)out;
}

// From src/ThirdParty_Scaleform/0x009B4C10_FUN_009B4C10.cpp
// FUNCTION: 0x009B4C10
void FUN_009B4C10_Class::FUN_009B4C10(Source *source)
{
    Ref *ref;
    source->value->FUN_00939640(&ref, 3);
    target.f3c(&source->value, ref);
    if (ref)
        ref->vt->release(ref, 0);
}

// From src/ThirdParty_Scaleform/0x009B5C70_FUN_009B5C70.cpp
// FUNCTION: 0x009B5C70
void *FUN_009B5C70(int index)
{
    return PTR_DAT_00C1A930[index];
}

// From src/ThirdParty_Scaleform/0x009B5D00_FUN_009B5D00.cpp
// FUNCTION: 0x009B5D00
void __fastcall FUN_009B5D00(RefCountedObj **slots)
{
    for (unsigned int i = 0; i < 0x8b; ++i)
    {
        RefCountedObj *obj = slots[i];
        if (--obj->refCount == 0)
            FUN_009802B0(obj);
        slots[i] = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009B5D30_FUN_009B5D30.cpp
// FUNCTION: 0x009B5D30
Outer *Outer::FUN_009B5D30()
{
    inner.FUN_00980930();
    FUN_009B5C80();
    return this;
}

// From src/ThirdParty_Scaleform/0x009B5D50_FUN_009B5D50.cpp
// FUNCTION: 0x009B5D50
FUN_0091DA20::~FUN_0091DA20()
{
    FUN_009B5D00();
    reinterpret_cast<GLock *>(reinterpret_cast<char *>(this) + 556)->~GLock();
}

// From src/ThirdParty_Scaleform/0x009B5D70_FUN_009B5D70.cpp
// FUNCTION: 0x009B5D70
FUN_009B5D70::FUN_009B5D70(RefCounted *value)
{
    unk0 = value;
    ++value->refCount;
}

// From src/ThirdParty_Scaleform/0x009B6310_FUN_009B6310.cpp
// FUNCTION: 0x009B6310
bool GASArrayObject::FUN_009B6310(Value *value, char ***key)
{
    if (((unsigned *)*key)[5] > 0 && isdigit(***key))
    {
        int index = FUN_009B5DE0(key);
        if (index >= 0)
        {
            GASValue result;
            *(unsigned char *)&result.tag = 0;
            ((FUN_009B6000_Obj *)((char *)this - 16))->FUN_009B6000(index, (unsigned char *)&result.tag);
            if (*(unsigned char *)&result.tag >= 5)
                result.FUN_00983360();
            return true;
        }
        return false;
    }
    return GASObject::FUN_0099CD30(value, (unsigned *)key);
}
