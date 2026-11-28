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
class GASObject;
class GASEnvironment;
template <class T, class E> class GASPrototype
{
  public:
    char pad[0x48];
    Array *entries;
    bool FUN_009C7880(void *, GASPrototype *);
};
// Searches the prototype entries for a matching object.
// From src/ThirdParty_Scaleform/0x009C7880_FUN_009C7880.cpp
// FUNCTION: 0x009C7880
template <> bool GASPrototype<GASObject, GASEnvironment>::FUN_009C7880(void *a, GASPrototype *b)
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
#pragma intrinsic(_ReadWriteBarrier)
struct Node
{
    const char *text;
    void *unk4;
    void *unk8;
    int refs;
    void FUN_009802B0();
};
struct TextRef
{
    Node *node;
    bool FUN_0091F920(const char *);
    ~TextRef() throw()
    {
        Node *q = node;
        int *refs = &q->refs;
        --*refs;
        _ReadWriteBarrier();
        if (*refs == 0)
            q->FUN_009802B0();
    }
};
struct Wrapper
{
    void *root;
    bool FUN_009BD2B0(Node **, const char *);
};
struct Context
{
    int pad[0x78 / 4];
    Wrapper wrapper;
    unsigned char mode;
};
#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    union {
        int i;
        bool b;
        Node *p;
        double d;
        int raw[3];
    } data;
    Value(int i)
    {
        type = 4;
        data.i = i;
    }
    Value(bool b)
    {
        type = 2;
        data.b = b;
    }
    Value(const TextRef &p)
    {
        type = 5;
        data.p = p.node;
        ++data.p->refs;
    }
    ~Value() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
    void FUN_00983360();
    void FUN_00983480(const Value *) throw();
};
#pragma pack(pop)
struct Metrics
{
    int x, y, a, b, c, d, e, f, g, h;
    float i, j;
    int k;
    Metrics()
    {
        j = 1.0f;
        i = 1.0f;
        x = 0;
        y = 0;
        b = 0;
        a = 0;
        d = 1;
        c = 1;
        h = 0;
        g = 0;
        f = 0;
        e = 0;
        k = 0;
    }
};
struct Device
{
    void **vtable;
    int pad[3];
    void **sub;
};
Device *__fastcall FUN_00930D10(Context *);
TextRef __cdecl FUN_009CA210(Context *);
class GASObject
{
  public:
    bool vfunction7(Context *, TextRef *, Value *);
};
class GASCapabilitiesCtorFunction : public GASObject
{
  public:
    bool FUN_009CA6F0(Context *, TextRef *, Value *);
};
// Looks up capability properties and forwards unknown properties to GASObject.
// From src/ThirdParty_Scaleform/0x009CA6F0_FUN_009CA6F0.cpp
// FUNCTION: 0x009CA6F0
bool GASCapabilitiesCtorFunction::FUN_009CA6F0(Context *ctx, TextRef *name, Value *out)
{
    TextRef *key = name;
    if (ctx->mode > 6)
    {
        if (strcmp(key->node->text, "screenResolutionX") == 0)
        {
        resolutionx: {
            Metrics m;
            Device *d = FUN_00930D10(ctx);
            ((void(__thiscall *)(Device *, Metrics *))d->vtable[21])(d, &m);
            out->FUN_00983480(&Value(m.x));
            return true;
        }
        }
        if (strcmp(key->node->text, "screenResolutionY") == 0)
        {
        resolutiony: {
            Metrics m;
            Device *d = FUN_00930D10(ctx);
            ((void(__thiscall *)(Device *, Metrics *))d->vtable[21])(d, &m);
            out->FUN_00983480(&Value(m.y));
            return true;
        }
        }
        if (key->FUN_0091F920("hasIME"))
        {
        checkime: {
            Device *d = FUN_00930D10(ctx);
            d = (Device *)((char *)d + 0x10);
            void *p = ((void *(__thiscall *)(void *, int))d->vtable[3])(d, 0x1a);
            if (p)
            {
                void **vt = *(void ***)((char *)p + 8);
                ((void(__fastcall *)(void *, int))vt[1])(p, 0);
            }
            out->FUN_00983480(&Value(p != 0));
            return true;
        }
        }
        if (key->FUN_0091F920("serverString"))
        {
        checkserver: {
            out->FUN_00983480(&Value(FUN_009CA210(ctx)));
            return true;
        }
        }
    }
    else
    {
        if (ctx->wrapper.FUN_009BD2B0(&key->node, "screenResolutionX"))
        {
            {
                Metrics m;
                Device *d = FUN_00930D10(ctx);
                ((void(__thiscall *)(Device *, Metrics *))d->vtable[21])(d, &m);
                out->FUN_00983480(&Value(m.x));
                return true;
            }
        }
        if (ctx->wrapper.FUN_009BD2B0(&key->node, "screenResolutionY"))
        {
            {
                Metrics m;
                Device *d = FUN_00930D10(ctx);
                ((void(__thiscall *)(Device *, Metrics *))d->vtable[21])(d, &m);
                out->FUN_00983480(&Value(m.y));
                return true;
            }
        }
        if (ctx->wrapper.FUN_009BD2B0(&key->node, "hasIME"))
        {
            {
                Device *d = FUN_00930D10(ctx);
                d = (Device *)((char *)d + 0x10);
                void *p = ((void *(__thiscall *)(void *, int))d->vtable[3])(d, 0x1a);
                if (p)
                {
                    void **vt = *(void ***)((char *)p + 8);
                    ((void(__fastcall *)(void *, int))vt[1])(p, 0);
                }
                out->FUN_00983480(&Value(p != 0));
                return true;
            }
        }
        if (ctx->wrapper.FUN_009BD2B0(&key->node, "serverString"))
        {
            {
                out->FUN_00983480(&Value(FUN_009CA210(ctx)));
                return true;
            }
        }
    }
    return GASObject::vfunction7(ctx, key, out);
}
