#include <process.h>
#include <intrin.h>
#include <math.h>
#include <new>

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct RefObj
{
    int a, b, c, ref;
    unsigned hash;
    void FUN_009802B0();
};
struct Obj;
typedef void(__fastcall *ReleaseFn)(Obj *, int);
struct Vt
{
    int unk0;
    ReleaseFn release;
};
struct Obj
{
    int a, b;
    Vt *vt;
};
struct Value
{
    RefObj *node;
    int unk8;
    Obj *obj;
};
struct Entry
{
    int key;
    Value value;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct Holder
{
    Table *table;
    void FUN_00926670(unsigned size);
    void FUN_009272E0(RefObj **, unsigned);
};
void __fastcall FUN_00924890(Holder *);

struct GFxEditTextCharacterDef;
struct GFxLogConstants
{
    int value;
    GFxLogConstants(const GFxLogConstants &o) throw() : value(o.value)
    {
    }
};
struct GFxEditTextCharacter
{
    GFxEditTextCharacter(GFxEditTextCharacterDef *, int, int *, GFxLogConstants) throw();
};
struct GFxEditTextCharacterDef
{
    GFxEditTextCharacter *vfunction9(int *param_1, GFxLogConstants param_2, int param_3);
};
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
// From src/ThirdParty_Scaleform/0x0092F870_FUN_0092F870.cpp
// FUNCTION: 0x0092F870
GFxEditTextCharacter *GFxEditTextCharacterDef::vfunction9(int *param_1, GFxLogConstants param_2, int param_3)
{
    GFxEditTextCharacter *p = (GFxEditTextCharacter *)GMemory::Alloc(0xf4);
    if (p)
    {
        ((unsigned *)p)[1] = 0x56471e89;
        ((unsigned *)p)[2] = 0x9fe1234a;
        return new (p) GFxEditTextCharacter(this, param_3, param_1, param_2);
    }
    return 0;
}

namespace GMemory
{
void __stdcall Free(void *);
}
typedef struct
{
    int count;
    char unk4;
} Ref;
__forceinline void Release(Ref *p)
{
    if (p && --p->count == 0)
        GMemory::Free(p);
}

typedef struct
{
    void(__thiscall *first)(void *);
    void(__fastcall *second)(void *, int);
} Ops;
typedef struct
{
    void **vtable;
    int unk4;
    Ops *unk8;
    char padC[0x18];
    int unk24;
} Object;
typedef struct
{
    char pad0[0xac4];
    Ref *unkAC4;
    Object *unkAC8;
    void FUN_00951460(Object *, int);
    void FUN_009534E0(Object *);
} Context;
// Updates the associated object and its references.
// From src/ThirdParty_Scaleform/0x009534E0_FUN_009534E0.cpp
// FUNCTION: 0x009534E0
void Context::FUN_009534E0(Object *value)
{
    if (unkAC8 && !unkAC4->unk4)
    {
        Release(unkAC4);
        unkAC4 = 0;
        unkAC8 = 0;
    }
    Object *old = unkAC8;
    if (old)
    {
        old->unk8->first(old);
        old->unk8->first(old);
        old->unk8->second(old, 0);
    }
    if (old != value)
    {
        if (old && old->unk24 && !((bool(__thiscall *)(Object *, Object *, int))old->vtable[50])(old, value, 2))
        {
            old->unk8->second(old, 0);
            return;
        }
        FUN_00951460(value, 2);
        if (value)
            ((void(__thiscall *)(Object *))value->vtable[49])(value);
    }
    if (old)
        old->unk8->second(old, 0);
}
