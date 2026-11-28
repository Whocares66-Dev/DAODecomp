#include <intrin.h>

struct Object;

struct GASValue
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int unk4, unk8, unkC;
    GASValue *FUN_00982B90(Object *);
};

struct RefVtable
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};

struct Object
{
    int unk0;
    int unk4;
    RefVtable *unk8;
};

struct Context
{
    int pad0[4];
    int unk10[6];
    int pad28[0x268 / 4];
    Object *unk290;
};

int __fastcall FUN_0093ACF0(void *, void *, Object *, int, int, int);

struct FUN_0093CC80_Context
{
    int pad0[2];
    GASValue *unk8;
    GASValue *unkC;
    int pad10[2];
    GASValue **unk18;
    unsigned unk1C;
    int pad20[0x58 / 4];
    Context *unk78;

    GASValue *FUN_0093CC80(GASValue *, unsigned);
};

// Looks up a stack value and constructs the corresponding object value.
// FUNCTION: 0x0093CC80
GASValue *FUN_0093CC80_Context::FUN_0093CC80(GASValue *out, unsigned index)
{
    GASValue *p = 0;
    unsigned count = unk8 - unkC;
    unsigned pages = unk1C;
    --pages;
    pages <<= 5;
    count += pages;
    if (index <= count)
    {
        unsigned n = count - index;
        p = unk18[n >> 5] + (n & 31);
    }

    int type;
    unsigned char v = p->type;
    switch (v)
    {
    case 2:
        type = 5;
        break;
    case 5:
        type = 3;
        break;
    default:
        switch (v)
        {
        case 3:
            type = 4;
            break;
        default:
            if (v == 4)
            {
                type = 4;
                break;
            }
            out->type = 0;
            return out;
        }
    }

    _ReadWriteBarrier();
    unsigned n = unk8 - unkC;
    n += (unk1C * 32) - 32;
    _ReadWriteBarrier();
    Context *c = unk78;
    Object *x = c->unk290;
    n -= index;
    Object *obj = (Object *)FUN_0093ACF0(this, c, x, (int)&c->unk10[type], 1, n);
    out->FUN_00982B90(obj);
    if (obj)
        obj->unk8->release(obj, 0);
    return out;
}
