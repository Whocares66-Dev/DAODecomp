#include "gfx/GMemory.h"
#include <stddef.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct GFxCharacterHandle
{
    int refs;
    void *owner;
    ~GFxCharacterHandle();
};
struct GASObject;
struct Interface
{
    void(__fastcall *add)(GASObject *);
    void(__fastcall *release)(GASObject *, int);
};
struct Ctx;
struct GASValue;
struct GASObject
{
    int unk0, unk4;
    Interface *ops;
    bool SetMemberRaw(Ctx *ctx, int *a, GASValue *v, unsigned char *p);
};
struct Object_971140;
struct Value_971140
{
    unsigned char type;
    char pad1, pad2, pad3;
    unsigned char data;
    char pad5, pad6, pad7;
    int b, c;
    void FUN_00983360();
};
struct GASValue : Value_971140
{
    GASValue *FUN_00983020(GASValue *dst, unsigned int flags);
    void FUN_00984200(Object_971140 *);
};
struct State_970A70;
struct Input;
struct Log;
struct Rect;
struct Data;
class Value_970A70;
class GFxASCharacter
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vfunction16();
    virtual State_970A70 *vfunction17();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual Input *v22();
    virtual Log *vfunction24();
    char pad[0x66];
    unsigned char unk6A;
    char pad6B[0x21];
    unsigned short unk8c;
    char pad8e[0xe];
    union {
        void *unk9C;
        Rect *unk9c;
    };
    bool SetStandardMember(int, Value_970A70 *, int);
    bool GetStandardMember(int, GASValue *, int);
};
class GFxButtonCharacter : public GFxASCharacter
{
  public:
    bool SetStandardMember(int, Value_970A70 *, int);
    void FUN_0092A680(char);
    void FUN_0096EBF0(Data *);
    bool vfunction62(int, GASValue *, int);
};

// From src/ThirdParty_Scaleform/0x0095B880_FUN_0095B880.cpp
struct GASStringNode
{
    unsigned unk0[3];
    unsigned refCount;
    unsigned hash;
};

struct GASString
{
    GASStringNode *node;
};

struct State_95B880
{
    GASObject *unk0;
    GASObject *unk4;
    unsigned char flags;
    void FUN_00980BA0(GASObject *, unsigned char);
    void FUN_00980E50(const State_95B880 &);
};
void __fastcall FUN_00980BF0(State_95B880 *);

struct Value_95B880
{
    GASObject *object;
    GFxCharacterHandle *ref;
    State_95B880 state;
};

struct Args
{
    const GASString &key;
    const Value_95B880 &value;

    __forceinline Args(const GASString &key, const Value_95B880 &value) : key(key), value(value)
    {
    }
};

struct Table
{
    void *buckets;
    __forceinline void *operator new(unsigned size)
    {
        return GMemory::Alloc(size);
    }
    __forceinline Table() : buckets(0)
    {
    }
    void FUN_00958600(const Args &, unsigned hash);
};

struct FUN_0095B880_t
{
    char pad0[0x9ec];
    Table *table;
    void FUN_0095B880(const GASString &, GFxCharacterHandle *, GASObject *, const State_95B880 &);
};

// Retains the object and character reference and inserts the copied state under
// the string key.
// FUNCTION: 0x0095B880
void FUN_0095B880_t::FUN_0095B880(const GASString &key, GFxCharacterHandle *ref, GASObject *object,
                                  const State_95B880 &other)
{
    if (!table)
        table = new Table;
    Value_95B880 value;
    value.object = 0;
    value.ref = 0;
    value.state.FUN_00980BA0(0, 0);
    if (object)
        object->ops->add(object);
    if (value.object)
        value.object->ops->release(value.object, 0);
    value.object = object;

    if (ref)
        ++ref->refs;
    if (value.ref)
    {
        GFxCharacterHandle *old = value.ref;
        --old->refs;
        if (old->refs <= 0)
        {
            old->~GFxCharacterHandle();
            GMemory::Free(old);
        }
    }
    value.ref = ref;
    value.state.FUN_00980E50(other);

    unsigned hash = key.node->hash;
    table->FUN_00958600(Args(key, value), hash);

    FUN_00980BF0(&value.state);
    if (value.ref)
    {
        GFxCharacterHandle *old = value.ref;
        --old->refs;
        if (old->refs <= 0)
        {
            old->~GFxCharacterHandle();
            GMemory::Free(old);
        }
    }
    if (value.object)
        value.object->ops->release(value.object, 0);
}

// From src/ThirdParty_Scaleform/0x0096EE10_FUN_0096EE10.cpp
struct Env
{
    char pad[0x124];
    int unk124;
};
struct Ctx
{
    Env *env;
};

void __fastcall FUN_00980BF0(GASValue *state);
void __fastcall FUN_00983360(GASValue *v);

struct Holder
{
    char pad0[0x10];
    GASObject obj;
    char pad1[0x38 - 0x10 - sizeof(GASObject)];
    struct Sub
    {
        int x;
        void FUN_00980E50(GASValue *v);
    } unk38;
    bool Run(Ctx *ctx, GASValue *p2);
};

// FUNCTION: 0x0096EE10
bool Holder::Run(Ctx *ctx, GASValue *p2)
{
    GASValue v;
    unk38.FUN_00980E50(p2->FUN_00983020(&v, 0));
    FUN_00980BF0(&v);
    *(unsigned char *)&p2 = 3;
    v.type = 10;
    obj.SetMemberRaw(ctx, &ctx->env->unk124, &v, (unsigned char *)&p2);
    if (v.type >= 5)
        FUN_00983360(&v);
    return true;
}

// From src/ThirdParty_Scaleform/0x00970A70_FUN_00970A70.cpp
struct LogData
{
    char pad[0x294];
    char unk294;
};
struct Log
{
    char pad[0x78];
    LogData *unk78;
    unsigned char unk7C;
};
struct State_970A70
{
    char pad[0x9ca];
    char unk9CA;
};
struct Argument
{
};
struct Data
{
    float x, y, w, h;
};
float FUN_00920110(float);
class FUN_009A6860_Class
{
  public:
    char pad[0x10];
    virtual int dummy();
    void FUN_009A6860(Log *, double *);
};
class Value_970A70
{
  public:
    char FUN_00982F20(Log *);
    FUN_009A6860_Class *FUN_00983120(Log *);
};
// Handles button properties and updates its bounds.
// FUNCTION: 0x00970A70
bool GFxButtonCharacter::SetStandardMember(int id, Value_970A70 *value, int arg)
{
    if (GFxASCharacter::SetStandardMember(id, value, arg))
        goto success;
    if (id != 0x24)
    {
        if (id == 0x45 && vfunction24()->unk78->unk294 == 1)
        {
            FUN_0092A680(value->FUN_00982F20(vfunction24()));
            return true;
        }
        return false;
    }
    else
    {
        if (vfunction24()->unk7C >= 8)
        {
            Log *log = vfunction24();
            FUN_009A6860_Class *obj = value->FUN_00983120(log);
            if (obj && (*(int(__thiscall **)(void *))(*(int *)((char *)obj + 0x10) + 8))((char *)obj + 0x10) == 0x11)
            {
                double rect[4];
                Data data;
                obj->FUN_009A6860(log, rect);
                data.x = FUN_00920110((float)rect[0]);
                data.y = FUN_00920110((float)rect[1]);
                data.w = FUN_00920110((float)(rect[2] - rect[0]));
                data.h = FUN_00920110((float)(rect[3] - rect[1]));
                FUN_0096EBF0(&data);
                return true;
            }
            bool old = unk9C != 0;
            GMemory::Free(unk9C);
            unk6A &= 0xfe;
            unk9C = 0;
            vfunction17()->unk9CA = 1;
            if (old)
                vfunction16();
            goto success;
        }
    }
    return false;
success:
    return true;
}

// From src/ThirdParty_Scaleform/0x00971140_FUN_00971140.cpp
static __declspec(noinline) float FUN_00915B20(float x)
{
    union {
        double d;
        unsigned __int64 bits;
    } u;
    u.d = x;
    unsigned __int64 sign = u.bits & 0x8000000000000000ui64;
    u.bits &= 0x7fffffffffffffffi64;
    u.d = u.d / 20.0;
    u.bits |= sign;
    return (float)u.d;
}
struct Input
{
    char pad[0x78];
    struct State_971140 *unk78;
    unsigned char unk7c;
};
struct State_971140
{
    char pad[0x294];
    unsigned char unk294;
};
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object_971140 *, int);
};
struct Object_971140
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct GASRectangleObject
{
    int unk0, unk4, unk8;
    char pad[0x24];
    GASRectangleObject(Input *) throw();
    void FUN_009A60A0(Input *, double *);
    __forceinline void *operator new(size_t n) throw()
    {
        GASRectangleObject *p = (GASRectangleObject *)GMemory::Alloc(n);
        if (p)
        {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
        }
        return p;
    }
};

struct Rect
{
    float x, y, w, h;
};
// Retrieves a button character property, including its rectangle and a flag.
// FUNCTION: 0x00971140
bool GFxButtonCharacter::vfunction62(int id, GASValue *value, int arg)
{
    if (GFxASCharacter::GetStandardMember(id, value, arg))
        return true;
    switch (id)
    {
    case 0x45:
        if (v22()->unk78->unk294 == 1)
        {
            unsigned char b = (unk8c >> 11) & 1;
            value->FUN_00983360();
            value->data = b;
            value->type = 2;
            return true;
        }
        break;
    case 0x24:
        if (v22()->unk7c >= 8)
        {
            if (unk9c)
            {
                Input *input = v22();
                GASRectangleObject *obj = new GASRectangleObject(input);
                Rect *r = unk9c;
                double rect[4];
                double y = FUN_00915B20(r->y);
                double right = FUN_00915B20(unk9c->w + unk9c->x);
                double bottom = FUN_00915B20(unk9c->h + unk9c->y);
                double x = FUN_00915B20(unk9c->x);
                rect[0] = x;
                rect[1] = y;
                rect[2] = right;
                rect[3] = bottom;
                obj->FUN_009A60A0(input, rect);
                value->FUN_00984200((Object_971140 *)obj);
                if (obj)
                    ((Object_971140 *)obj)->unk8->release((Object_971140 *)obj, 0);
            }
            else
            {
                value->FUN_00983360();
                value->type = 0;
            }
            return true;
        }
        break;
    }
    return false;
}
