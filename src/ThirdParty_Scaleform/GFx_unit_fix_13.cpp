#include <math.h>
#include <string.h>
#include <intrin.h>

// From src/ThirdParty_Scaleform/0x009BFA00_FUN_009BFA00.cpp
struct Input;
struct State;
struct GASPointObject;
struct Value_9BFA00
{
    char type;
    double FUN_00983A20(Input *);
};
struct Object;
struct GASValue
{
    unsigned char type;
    int pad[3];
    double ToNumber(void *ctx);
    void DropRefs();
    void FUN_00984200(Object *);
};
struct State
{
    int unk0;
    GASValue *result;
    char pad[16];
    Input *input;
    int count;
    Value_9BFA00 *FUN_00983430(unsigned);
};
struct Entry
{
    char pad[32];
    float x, y;
    char pad2[8];
};
struct Target
{
    void **vtable;
    char pad[0x8f4];
    Entry entries[4];
};
Target *__fastcall FUN_00930D10(Input *);
Value_9BFA00 *__fastcall FUN_00983430(State *, void *, unsigned);
double FUN_00920130(double);
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(GASPointObject *, int);
};
struct GASPointObject
{
    int unk0, unk4;
    union {
        RefTarget *unk8;
        unsigned signature;
    };
    char pad[36];
    static void *operator new(unsigned n) throw()
    {
        GASPointObject *p = (GASPointObject *)GMemory::Alloc(n);
        if (p)
        {
            p->unk4 = 0x56471e89;
            p->signature = 0x9fe1234a;
        }
        return p;
    }
    GASPointObject(Input *) throw();
    GASPointObject(int arg);
    void SetProperties(Input *, double *);
};
__forceinline void *operator new(unsigned, void *p)
{
    return p;
}
// Creates a point from a selected entry and stores it as the result.
// FUNCTION: 0x009BFA00
void FUN_009BFA00(State *state)
{

    {
        GASValue *result = state->result;
        result->DropRefs();
        result->type = 0;
    }
    Target *target = FUN_00930D10(state->input);
    unsigned index = 0;
    if (state->count > 0)
        index = (unsigned)state->FUN_00983430(0)->FUN_00983A20(state->input);
    if (index < ((unsigned(__thiscall *)(Target *))target->vtable[49])(target))
    {
        Entry *entry;
        if (index >= 4)
            entry = 0;
        else
            entry = &target->entries[index];
        struct
        {
            float x, y;
        } pt = {entry->x, entry->y};
        GASPointObject *obj = new GASPointObject(state->input);
        double coords[2];
        coords[0] = FUN_00920130(floor(pt.x + 0.5));
        coords[1] = FUN_00920130(floor(pt.y + 0.5));
        obj->SetProperties(state->input, coords);
        state->result->FUN_00984200((Object *)obj);
        if (obj)
            obj->unk8->unk4(obj, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009C0730_FUN_009C0730.cpp
struct GASStringNode
{
    int pad[3];
    int refs;
    void ReleaseNode();
};
struct Holder_9C0730
{
    int pad[3];
    GASStringNode *rc;
};
struct GFxASCharacter
{
    Holder_9C0730 *GetCharacterHandle();
};

struct Base1
{
    virtual void v0();
    char pad[0x30];
};
struct Base2
{
    virtual void v0();
    virtual void Handle(int a1, int a2, int a3, GFxASCharacter *a4);
};
struct D : Base1, Base2
{
    void Callee(int a, int b, int c, GASStringNode **p, int d, int e);
    virtual void Handle(int a1, int a2, int a3, GFxASCharacter *a4);
};

// FUNCTION: 0x009C0730
void D::Handle(int a1, int a2, int a3, GFxASCharacter *a4)
{
    if (a4)
    {
        GASStringNode *p = a4->GetCharacterHandle()->rc;
        p->refs++;
        GASStringNode *q = p;
        Callee(a1, a2, 0x5e, &q, a3, 0);
        if (--p->refs == 0)
            p->ReleaseNode();
    }
    else
    {
        Callee(a1, a2, 0x5e, 0, a3, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009C3870_FUN_009C3870.cpp
namespace GMemory
{
void __stdcall Free(void *);
}
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
};
struct RefThing
{
    int *FUN_00419080();
};
struct Input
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
    virtual RefThing *f16();
    GFxCharacterHandle *FUN_0097DC20();
};
struct FUN_009C3870_t
{
    char pad[0x30];
    int *unk30;
    RefThing *unk34;
    GFxCharacterHandle *unk38;
    void FUN_009C3870(Input *);
};
// Updates and releases the associated reference-counted objects.
// FUNCTION: 0x009C3870
void FUN_009C3870_t::FUN_009C3870(Input *p)
{
    if (p)
    {
        GFxCharacterHandle *n = p->FUN_0097DC20();
        if (n)
            ++n->refs;
        GFxCharacterHandle *old = unk38;
        if (old && --old->refs <= 0)
        {
            old->~GFxCharacterHandle();
            GMemory::Free(old);
        }
        unk38 = n;
        unk34 = p->f16();
        if (unk34)
        {
            int *q = unk34->FUN_00419080();
            int *old30 = unk30;
            if (old30 && --*old30 == 0)
                GMemory::Free(old30);
            unk30 = q;
        }
        else
        {
            int *old30 = unk30;
            if (old30 && --*old30 == 0)
                GMemory::Free(old30);
            unk30 = 0;
        }
    }
    else
    {
        unk34 = 0;
        int *old30 = unk30;
        if (old30 && --*old30 == 0)
            GMemory::Free(old30);
        unk30 = 0;
        GFxCharacterHandle *old = unk38;
        if (old && --old->refs <= 0)
        {
            old->~GFxCharacterHandle();
            GMemory::Free(old);
        }
        unk38 = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009C3950_FUN_009C3950.cpp
struct Q;
struct Dispatch
{
    void(__fastcall *acquire)(void *);
    void(__fastcall *release)(void *, int);
};
struct Q
{
    int unk0, unk4;
    Dispatch *table;
};
struct RefHolder
{
    int unk0;
    Q *obj;
    Q **FUN_00980F50(Q **);
};
struct ScaleformOwner
{
    Q *FUN_0097B360(Q *);
};
struct Value
{
    Q *FUN_00983120(void *);
};
struct GMatrix2D
{
    float v0, v1, v2, v3, v4, v5;
};
struct Outer
{
    GMatrix2D *FUN_009C4CB0(GMatrix2D *, void *);
};
struct Data
{
    int words[8];
};
float FUN_00920110(float);
namespace Renderer
{
struct ScaleformRenderer
{
    void FUN_0096EB80(const float *);
    void FUN_0096EBB0(const Data &);
};
} // namespace Renderer
struct GASObject
{
    bool SetMember(void *, void *, Value *, void *);
};
struct GASTransformObject : GASObject
{
    char pad0[0x20];
    RefHolder holder;
    ScaleformOwner *owner;
    GASTransformObject(int value, int zero);
    bool FUN_009C3950(void *, const char ***, Value *, void *);
};
struct TypeTable
{
    int(__thiscall *f0)(void *);
    int(__thiscall *f1)(void *);
    int(__thiscall *type)(void *);
};
struct Obj
{
    void **vtable;
    int unk4;
    Dispatch *table;
    int unkC;
    TypeTable *type;
    int pad[7];
    Data data;
};
static __forceinline void Acquire(Q *p)
{
    p->table->acquire(p);
}
static __forceinline void Release(Q *p)
{
    p->table->release(p, 0);
}
// Sets the color transform or matrix, or forwards the property to GASObject.
// FUNCTION: 0x009C3950
bool GASTransformObject::FUN_009C3950(void *ctx, const char ***name, Value *value, void *arg4)
{
    const char *s = **name;
    if (!strcmp(s, "pixelBounds"))
        return true;
    if (!strcmp(s, "colorTransform"))
    {
        Q *out;
        holder.FUN_00980F50(&out);
        Q *p = out;
        _ReadWriteBarrier();
        if (p)
        {
            Acquire(p);
            Release(p);
            Q *target = owner->FUN_0097B360(p);
            if (target)
            {
                target->table->acquire(target);
                Obj *obj = (Obj *)value->FUN_00983120(ctx);
                if (obj)
                {
                    obj->table->acquire(obj);
                    if (obj->type->type(&obj->type) == 0x12)
                    {
                        ((Renderer::ScaleformRenderer *)target)->FUN_0096EBB0(obj->data);
                        ((void(__thiscall *)(Q *, int))((void **)target->unk0)[6])(target, 0);
                    }
                    obj->table->release(obj, 0);
                }
                target->table->release(target, 0);
            }
            Release(p);
        }
        return true;
    }
    if (!strcmp(s, "matrix"))
    {
        Q *out;
        holder.FUN_00980F50(&out);
        Q *p = out;
        _ReadWriteBarrier();
        if (p)
            do
            {
                Acquire(p);
                Release(p);
                Q *target = owner->FUN_0097B360(p);
                if (!target)
                {
                    Release(p);
                    break;
                }
                {
                    target->table->acquire(target);
                    Obj *obj = (Obj *)value->FUN_00983120(ctx);
                    if (obj)
                    {
                        obj->table->acquire(obj);
                        if (obj->type->type(&obj->type) == 15)
                        {
                            GMatrix2D m;
                            ((Outer *)obj)->FUN_009C4CB0(&m, ctx);
                            m.v2 = FUN_00920110(m.v2);
                            m.v5 = FUN_00920110(m.v5);
                            ((Renderer::ScaleformRenderer *)target)->FUN_0096EB80(&m.v0);
                        }
                        _ReadWriteBarrier();
                        obj->table->release(obj, 0);
                    }
                    target->table->release(target, 0);
                    _ReadWriteBarrier();
                }
                Release(p);
            } while (false);
        return true;
    }
    return GASObject::SetMember(ctx, name, value, arg4);
}

// From src/ThirdParty_Scaleform/0x009C4780_FUN_009C4780.cpp
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASColorCtorFunction
{
  public:
    GASTransformObject *vfunction13(int value);
};
// Allocates and constructs a color object.
// FUNCTION: 0x009C4780
GASTransformObject *GASColorCtorFunction::vfunction13(int value)
{
    void *p = GMemory::Alloc(0x48);
    if (p)
    {
        ((unsigned int *)p)[1] = 0x56471e89;
        ((unsigned int *)p)[2] = 0x9fe1234a;
        return new (p) GASTransformObject(value, 0);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009C6B20_FUN_009C6B20.cpp
struct Obj78
{
    char pad[0x1d8];
    int a;
    int b;
};
struct Ctx
{
    char pad[0x78];
    Obj78 *p78;
};
struct Sink
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void Get(Obj78 **self, void *field, GASValue *out);
};
struct Holder
{
    char pad[0x10];
    Sink sink;
    void Run(Ctx *c, double *out);
};

// FUNCTION: 0x009C6B20
void Holder::Run(Ctx *c, double *out)
{
    GASValue v[2];
    Obj78 **pp = &c->p78;
    Sink *s = &sink;
    v[0].type = 0;
    v[1].type = 0;
    s->Get(pp, &(*pp)->pad[0x1d8], &v[0]);
    s->Get(pp, &(*pp)->pad[0x1dc], &v[1]);
    double x = v[0].ToNumber(c);
    double y = v[1].ToNumber(c);
    out[0] = x;
    out[1] = y;
    GASValue *p = v + 2;
    int i = 1;
    do
    {
        --p;
        if (p->type >= 5)
            p->DropRefs();
        --i;
    } while (i >= 0);
}

// From src/ThirdParty_Scaleform/0x009C7C60_FUN_009C7C60.cpp
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASPointCtorFunction
{
  public:
    GASPointObject *vfunction13(int arg);
};
// FUNCTION: 0x009C7C60
GASPointObject *GASPointCtorFunction::vfunction13(int arg)
{
    GASPointObject *p = (GASPointObject *)GMemory::Alloc(0x30);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return ::new (p) GASPointObject(arg);
    }
    return 0;
}
