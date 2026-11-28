#include <intrin.h>
#include <string.h>

int FUN_00985290(int, int, int);

struct Buffer
{
    int pad0[6];
    void *data;
    unsigned int capacity;
    unsigned int used;
    void Write(unsigned int value);
};
namespace GMemory
{
void *__stdcall Realloc(void *ptr, unsigned int newSize);
}
void __stdcall FUN_0090EA90(void *dest, unsigned int *written, unsigned int value);

namespace GMemory
{
void *__stdcall Realloc(void *ptr, unsigned int newSize);
}

class FUN_00985840_Class
{
  public:
    int pad[6];
    void *data;
    unsigned int capacity;
    unsigned int count;
    void Append(unsigned short value);
};

// Appends one 16-bit value, growing the buffer by six elements when needed.

#pragma intrinsic(_ReadWriteBarrier)
struct Ref;
struct RefVtable
{
    void(__thiscall *addRef)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefVtable *unk8;
};
struct State
{
    int pad0[6];
    Ref *unk18;
    int pad1C[3];
    unsigned short unk28, unk2A;
};
// Assigns a reference and marks the state dirty.

struct ScaleformObject
{
    int value;
    int FUN_00984D90(const ScaleformObject *);
};
struct Unnamed00984DB0
{
    bool FUN_00984DB0(const Unnamed00984DB0 &);
};
struct FUN_00985930_Type
{
    bool FUN_00985930(const FUN_00985930_Type &) const;
};
struct FUN_0091FB50_type
{
    char pad0[16];
    ScaleformObject unk10, unk14;
    Unnamed00984DB0 *unk18;
    FUN_00985930_Type *unk1C;
    int unk20;
    unsigned short unk24, unk26;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    bool Test() const;
    int FUN_00985BA0(const FUN_0091FB50_type &other);
};
// Compares the fields and optional referenced objects.

namespace GMemory
{
void *__stdcall Alloc(unsigned int);
void *__stdcall Realloc(void *, unsigned int);
void __stdcall Free(void *);
} // namespace GMemory
struct Data
{
    void *ptr;
    unsigned int unk4;
    unsigned int unk8;
};
// Resizes the buffer subject to its stored flags.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory
// Resizes the allocation according to the flags in its capacity field.

struct RefOps
{
    void(__thiscall *addRef)(void *);
};
struct RefObject
{
    int unk0, unk4;
    RefOps *unk8;
};
struct Pair
{
    int a, b;
};
struct FUN_00986030_Data
{
    Pair unk0;
    RefObject *unk8;
    FUN_00986030_Data(const FUN_00986030_Data &other);
};
// Copies two values and retains the referenced object.

struct IndexCollection
{
    int unk0;
    int count;
};

struct IndexRef
{
    IndexCollection *collection;
    int index;
};

// Checks whether this index is outside its collection.

struct Obj;
struct ObjVt
{
    void(__thiscall *AddRef)(Obj *self);
    void(__fastcall *Release)(Obj *self, int flags);
};
struct Obj
{
    int unk0;
    int unk4;
    ObjVt *vt;
};
struct Ptr
{
    Obj *p;
};
struct Table
{
    int unk0;
    unsigned mask;
};
struct Hasher
{
    unsigned Hash(Obj *o);
};
struct HashSet
{
    Table *table;
    int FUN_00985640(const Ptr *key, unsigned hash);
    int Find(const Ptr *key);
};

// From src/ThirdParty_Scaleform/0x00985BA0_FUN_00985BA0.cpp
// FUNCTION: 0x00985BA0
int FUN_0091FB50_type::FUN_00985BA0(const FUN_0091FB50_type &other)
{
    unsigned short y = other.unk2A;
    unsigned short x = unk2A;
    if (x != y || unk28 != other.unk28 || unk20 != other.unk20 || unk26 != other.unk26)
        return false;
    unsigned char a = (x >> 2) & 1, b = (y >> 2) & 1;
    if (a != b)
        return false;
    if (a && unk10.FUN_00984D90(&other.unk10))
        return false;
    if (unk24 != other.unk24)
        return false;
    a = (unk2A >> 11) & 1;
    b = (other.unk2A >> 11) & 1;
    if (a != b)
        return false;
    if (a && unk1C != other.unk1C && (!unk1C || !other.unk1C || !unk1C->FUN_00985930(*other.unk1C)))
        return false;
    if (Test() != other.Test())
        return false;
    if (Test() && unk14.FUN_00984D90(&other.unk14))
        return false;
    Unnamed00984DB0 *p = unk18;
    if ((p && other.unk18 && p->FUN_00984DB0(*other.unk18)) || p == other.unk18)
        return 1;

    return 0;
}

// From src/ThirdParty_Scaleform/0x00985E80_FUN_00985E80.cpp
// FUNCTION: 0x00985E80
void __fastcall FUN_00985E80(Data *self, void *, unsigned int n)
{
    unsigned int value = self->unk8;
    unsigned int flags = value >> 30;
    if (flags)
    {
        if ((unsigned char)(flags >> 1) & 1)
        {
            if (n < (value & 0x3fffffff))
                return;
        }
        if ((flags & 1) && !n)
            return;
    }
    self->unk8 = (value & 0xc0000000) | n;
    void *p = self->ptr;
    if (!n)
    {
        if (p)
            GMemory::Free(p);
        self->ptr = 0;
    }
    else if (p)
    {
        self->ptr = GMemory::Realloc(p, n * 4);
    }
    else
    {
        unsigned int size = n * 4;
        self->ptr = GMemory::Alloc(size);
        memset(self->ptr, 0, size);
    }
}

// From src/ThirdParty_Scaleform/0x00985F50_FUN_00985F50.cpp
// FUNCTION: 0x00985F50
void __fastcall FUN_00985F50(unsigned *self, void *, unsigned count)
{
    unsigned value = self[2];
    unsigned flags = value >> 30;
    if (flags)
    {
        if (((unsigned char)(flags >> 1)) & 1)
        {
            if (count < (value & 0x3fffffff))
                return;
        }
        if ((flags & 1) && !count)
            return;
    }
    self[2] = (value & 0xc0000000) | count;
    if (!count)
    {
        if (*(void **)self)
            GMemory::Free(*(void **)self);
        *(void **)self = 0;
    }
    else if (*(void **)self)
    {
        *(void **)self = GMemory::Realloc(*(void **)self, count * 12);
    }
    else
    {
        unsigned size = count * 12;
        *(void **)self = GMemory::Alloc(size);
        memset(*(void **)self, 0, size);
    }
}

// From src/ThirdParty_Scaleform/0x00986000_FUN_00986000.cpp
// FUNCTION: 0x00986000
int FUN_00986000(int param_1, int param_2, int param_3)
{
    int result = FUN_00985290(param_1, param_2, param_3);
    if (result != *(int *)(param_1 + 4))
        return result;
    return result + -1;
}

// From src/ThirdParty_Scaleform/0x00986030_FUN_00986030.cpp
// FUNCTION: 0x00986030
FUN_00986030_Data::FUN_00986030_Data(const FUN_00986030_Data &other)
{
    int a = other.unk0.a;
    int b = other.unk0.b;
    unk0.a = a;
    unk0.b = b;
    RefObject *p = other.unk8;
    if (p)
        p->unk8->addRef(p);
    unk8 = other.unk8;
}

// From src/ThirdParty_Scaleform/0x00986060_FUN_00986060.cpp
// FUNCTION: 0x00986060
int __fastcall FUN_00986060(IndexRef *ref)
{
    if (ref->index < 0 || (unsigned)ref->index >= (unsigned)ref->collection->count)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00986110_FUN_00986110.cpp
// FUNCTION: 0x00986110
int HashSet::Find(const Ptr *key)
{
    if (!table)
        return -1;
    Hasher hf;
    Obj *o = key->p;
    if (o)
        o->vt->AddRef(o);
    unsigned hv = hf.Hash(o);
    unsigned h = table->mask & hv;
    if (o)
        o->vt->Release(o, 0);
    return FUN_00985640(key, h);
}
