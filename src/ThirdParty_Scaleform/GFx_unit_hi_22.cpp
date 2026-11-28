namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    int count;
    char flag;
};
struct Item;
struct Ops
{
    void(__thiscall *acquire)(Item *);
    void(__fastcall *release)(Item *, int);
};
struct Object;
struct ObjectOps
{
    void *pad[20];
    bool(__thiscall *check)(Object *, void *, void *, int);
};
struct Object
{
    ObjectOps *ops;
};
struct Item
{
    int pad[2];
    Ops *ops;
    int unkC;
    Object object;
};
struct Entry
{
    Ref *ref;
    Item *item;
};
struct Array
{
    Entry *entries;
    unsigned size;
};
class GASNumberObject;
class GASEnvironment;
template <class T, class E> class GASPrototype
{
  public:
    char pad[0x58];
    Array *entries;
    bool FUN_009B35B0(void *, GASPrototype *);
};
// Searches the prototype entries for a matching object.
// From src/ThirdParty_Scaleform/0x009B35B0_FUN_009B35B0.cpp
// FUNCTION: 0x009B35B0
template <> bool GASPrototype<GASNumberObject, GASEnvironment>::FUN_009B35B0(void *a, GASPrototype *b)
{
    if (this == b)
        return true;
    if (entries)
    {
        unsigned count = entries->size;
        for (unsigned i = 0; i < count; ++i)
        {
            Entry *e = &entries->entries[i];
            if (e->item && !e->ref->flag)
            {
                Ref *ref = e->ref;
                if (ref && --ref->count == 0)
                    GMemory::Free(ref);
                e->ref = 0;
                e->item = 0;
            }
            Item *p = e->item;
            if (p)
            {
                p->ops->acquire(p);
                p->ops->acquire(p);
                p->ops->release(p, 0);
                if (p->object.ops->check(&p->object, a, b, 1))
                {
                    p->ops->release(p, 0);
                    return true;
                }
                p->ops->release(p, 0);
            }
        }
    }
    return false;
}

#include <string.h>
#include <intrin.h>
struct TextRef
{
    const char **value;
    bool FUN_0091F920(const char *);
};
struct GASValue;
struct Value
{
    unsigned char type;
    char pad[3];
    unsigned char b;
    void FUN_00983360();
    void FUN_00983480(const GASValue &) throw();
    __forceinline void SetBool(bool x);
    __forceinline void SetTri(unsigned char v)
    {
        if (v)
        {
            bool x;
            if (v == 1)
                x = true;
            else
                x = false;
            SetBool(x);
        }
        else
        {
            FUN_00983360();
            type = 0;
        }
    }
};
struct ScaleformUnknown
{
    void FUN_0091F9F0(bool);
};
struct Result;
struct Source;
struct Target
{
    void FUN_00983EA0(Source *);
};
struct ScaleformTarget
{
    char pad[0xae4];
    unsigned char a, b, c, d;
    Result *FUN_0094EB00();
};
ScaleformTarget *__fastcall FUN_00930D10(char *);
void FUN_009BE990();
void FUN_009BEA70();
struct GASValue
{
    unsigned char type;
    int data[3];
    void FUN_00983360();
    GASValue(int *) throw();
    ~GASValue() throw()
    {
        if (type >= 5)
            ((Value *)this)->FUN_00983360();
    }
};
__forceinline void Value::SetBool(bool x)
{
    ((GASValue *)this)->FUN_00983360();
    b = x;
    type = 2;
}
__forceinline void assign(Value *out, const GASValue &v)
{
    out->FUN_00983480(v);
    if (v.type >= 5)
        ((Value *)&v)->FUN_00983360();
}
struct GASObject
{
    bool FUN_009C7860(char *, TextRef *, Value *);
};
struct GASSelectionCtorFunction : GASObject
{
    bool Get(char *, TextRef *, Value *);
};
// Retrieves selection-related properties, falling back to GASObject.
// From src/ThirdParty_Scaleform/0x009BECA0_FUN_009BECA0.cpp
// FUNCTION: 0x009BECA0
bool GASSelectionCtorFunction::Get(char *env, TextRef *name, Value *out)
{
    if (*(unsigned char *)(*(char **)(env + 0x78) + 0x294) == 1)
    {
        ScaleformTarget *target = FUN_00930D10(env);
        if (strcmp(*name->value, "captureFocus") == 0)
        {
            out->FUN_00983480(GASValue((int *)FUN_009BE990));
            return true;
        }
        if (strcmp(*name->value, "disableFocusAutoRelease") == 0)
        {
            unsigned char v = target->a;
            out->SetTri(v);
            return true;
        }
        if (name->FUN_0091F920("alwaysEnableArrowKeys"))
        {
            unsigned char v = target->b;
            if (v)
            {
                ((ScaleformUnknown *)out)->FUN_0091F9F0(v == 1);
                return true;
            }
            out->FUN_00983360();
            out->type = 0;
            return true;
        }
        if (name->FUN_0091F920("disableFocusRolloverEvent"))
        {
            unsigned char v = target->c;
            if (v)
            {
                ((ScaleformUnknown *)out)->FUN_0091F9F0(v == 1);
                return true;
            }
            out->FUN_00983360();
            out->type = 0;
            return true;
        }
        if (name->FUN_0091F920("disableFocusKeys"))
        {
            unsigned char v = target->d;
            if (v)
            {
                ((ScaleformUnknown *)out)->FUN_0091F9F0(v == 1);
                return true;
            }
            out->FUN_00983360();
            out->type = 0;
            return true;
        }
        if (name->FUN_0091F920("modalClip"))
        {
            ((Target *)out)->FUN_00983EA0((Source *)target->FUN_0094EB00());
            return true;
        }
        if (name->FUN_0091F920("moveFocus"))
        {
            out->FUN_00983480(GASValue((int *)FUN_009BEA70));
            return true;
        }
    }
    return GASObject::FUN_009C7860(env, name, out);
}
