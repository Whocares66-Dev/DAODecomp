#include <string.h>
#include <intrin.h>

namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
struct State
{
    char pad[0x58];
    float *data;
    unsigned value;
};
// Allocates a buffer if needed and copies 19 words into it.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory
__forceinline bool HasFlag(unsigned v, unsigned bit)
{
    return ((v >> bit) & 1) ? true : false;
}
typedef struct
{
    void *data;
    unsigned unk4;
    unsigned unk8;
    void FUN_009D0D60(unsigned);
} Unnamed;
// Adjusts storage capacity, allocating, resizing, or freeing its buffer.

extern float DAT_ADEF1C;
extern float DAT_AE7104;
struct Record
{
    int f0, f4, f8;
    float fc;
    int f10, f14;
    float f18, f1c, f20, f24, f28;
    int f2c, f30, f34, f38, f3c;
    unsigned char f40;
    int f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68;
    Record();
};
// Initializes a 0x6C-byte Scaleform data record.

namespace GMemory
{
void __stdcall Free(void *);
}
class FUN_009D0C90
{
  public:
    void Dispose();
};
// Releases the embedded containers and their allocated buffers.

namespace GMemory
{
void __stdcall Free(void *);
}
void __fastcall FUN_009D0CD0(unsigned *, void *, unsigned);
// Resizes the allocation when its requested size leaves the permitted range.

namespace GMemory
{
void __stdcall Free(void *);
}
void __fastcall FUN_00922A50(unsigned *, void *, unsigned);
__forceinline void ReserveZero(unsigned *self)
{
    unsigned flags = self[2] >> 30;
    if (flags)
    {
        if ((unsigned char)(self[2] >> 31) & 1)
        {
            if (0 < (self[2] & 0x3fffffff))
                return;
        }
        if (flags & 1)
            return;
    }
    self[2] &= 0xc0000000;
    _ReadWriteBarrier();
    if (self[0])
        GMemory::Free((void *)self[0]);
    self[0] = 0;
}
// Resizes the array and zero-initializes newly added elements.

namespace GMemory
{
void __stdcall Free(void *);
}
void __fastcall FUN_009D0DF0(unsigned *, void *, unsigned);
// Updates the count and adjusts or frees the backing allocation.

// Scaleform stand-in: resets a 0x54-byte record (state word at +0, float
// defaults at +0x28/+0x34/+0x38) and returns this.

struct FUN_009E3730_type
{

    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int FUN_009E3610(int);
    void FUN_009E33E0(int);
    FUN_009E3730_type *FUN_009E3730(int a, int b);
};

struct FUN_009D1C70_type
{
    int unk0;
    volatile int unk4;
    volatile int unk8;
    volatile int unkC;
    volatile int unk10;
    volatile int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    volatile float unk28;
    char unk2C;
    char unk2D;
    char unk2E;
    char unk2F;
    volatile char unk30;
    char unk31;
    char unk32;
    char unk33;
    volatile float unk34;
    volatile float unk38;
    FUN_009E3730_type unk3C;
    int unk4C;
    int unk50;

    FUN_009D1C70_type *FUN_009D1C70();
};

struct GArrayDataBase
{
    int a, b, c;
    void Clear();
};
struct Res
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void Release(void *slot, int mode);
};
struct Ref
{
    Res *p;
    int x;
};
__forceinline void Rel(Ref &r, int m)
{
    if (r.p)
        r.p->Release(&r, m);
    r.p = 0;
    r.x = 0;
}
struct Inner
{
    char pad0[0x14];
    GArrayDataBase arr;
    Ref ref;
};
namespace GMemory
{
void __stdcall Free(void *ptr);
}
void __fastcall FUN_009E33D0(void *param_1);

struct Holder
{
    char pad0[4];
    GArrayDataBase arr4;
    Ref ref10;
    GArrayDataBase arr18;
    Inner *inner;
    char pad28[0x3c - 0x28];
    char sub3c[0x10];
    Ref ref4c;
    void Destroy();
};

namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_009D1C40_Data
{
    int unk00, unk04, unk08, unk0C, unk10;
    void *unk14;
    unsigned unk18, unk1C;
    void *unk20[2];
};
FUN_009D1C40_Data *__fastcall FUN_009D1C40(FUN_009D1C40_Data *);
struct GFxArrayData
{
    FUN_009D1C40_Data *data;
    unsigned unk4, capacity;
    void FUN_00979560(unsigned);
    void FUN_009D38E0(unsigned);
};
// Resizes the array and initializes or destroys its elements.
__forceinline bool Scaleform_CanClear(unsigned c)
{
    unsigned flags = c >> 30;
    if (flags)
    {
        if (((flags >> 1) & 1) ? true : false)
        {
            if ((c & 0x3fffffff) > 0)
                return false;
        }
        if ((flags & 1) ? true : false)
            return false;
    }
    return true;
}
__forceinline void Scaleform_Release(void **pair)
{
    if (pair[0])
    {
        void *obj = pair[0];
        typedef void(__thiscall * Release)(void *, void *, int);
        ((Release *)(*(void **)obj))[16](obj, pair, 2);
    }
    pair[0] = 0;
    pair[1] = 0;
}
__forceinline void Scaleform_Destroy(FUN_009D1C40_Data *p)
{
    Scaleform_Release(p->unk20);
    p->unk18 = 0;
    if (Scaleform_CanClear(p->unk1C))
    {
        p->unk1C &= 0xc0000000;
        if (p->unk14)
            GMemory::Free(p->unk14);
        p->unk14 = 0;
    }
    else if (p->unk14)
        GMemory::Free(p->unk14);
}

// From src/ThirdParty_Scaleform/0x009D07F0_FUN_009D07F0.cpp
// FUNCTION: 0x009D07F0
void __fastcall FUN_009D07F0(State *self, void *, const float *source, unsigned value)
{
    if (!self->data)
        self->data = (float *)GMemory::Alloc(0x4c);
    unsigned i = 0;
    do
    {
        self->data[i] = source[i];
        self->data[i + 1] = source[i + 1];
        self->data[i + 2] = source[i + 2];
        self->data[i + 3] = source[i + 3];
        self->data[i + 4] = source[i + 4];
        self->data[i + 5] = source[i + 5];
        self->data[i + 6] = source[i + 6];
        self->data[i + 7] = source[i + 7];
        i += 8;
    } while (i < 12);
    do
    {
        self->data[i] = source[i];
        ++i;
    } while (i < 19);
    self->value = value;
}

// From src/ThirdParty_Scaleform/0x009D0D60_FUN_009D0D60.cpp
// FUNCTION: 0x009D0D60
void Unnamed::FUN_009D0D60(unsigned n)
{
    unsigned flags = unk8 >> 30;
    if (flags && ((HasFlag(flags, 1) && n < (unk8 & 0x3fffffff)) || (HasFlag(flags, 0) && !n)))
        return;
    unk8 = (unk8 & 0xc0000000) | n;
    if (!n)
    {
        if (data)
            GMemory::Free(data);
        data = 0;
        return;
    }

    if (data)
    {
        data = GMemory::Realloc(data, n * 0x54);
        return;
    }
    data = GMemory::Alloc(n * 0x54);
    memset(data, 0, n * 0x54);
}

// From src/ThirdParty_Scaleform/0x009D0E80_FUN_009D0E80.cpp
// FUNCTION: 0x009D0E80
Record::Record()
{
    fc = DAT_ADEF1C;
    f0 = 3;
    _ReadWriteBarrier();
    f18 = 0.0f;
    f4 = 2;
    _ReadWriteBarrier();
    f1c = 0.0f;
    f8 = 2;
    _ReadWriteBarrier();
    f20 = 0.5f;
    f10 = 0;
    _ReadWriteBarrier();
    f24 = 0.5f;
    f14 = 0;
    _ReadWriteBarrier();
    f28 = 1.0f;
    f2c = 0;
    f30 = 0;
    f34 = 0;
    f38 = 0;
    f3c = 0x40;
    f40 = 0;
    f44 = 0;
    f48 = 0;
    f4c = 0;
    f50 = 0;
    f54 = 0x40;
    f58 = 0;
    f5c = 0;
    f60 = 0;
    f64 = 0;
    f68 = 0x40;
}

// From src/ThirdParty_Scaleform/0x009D11F0_FUN_009D11F0.cpp
// FUNCTION: 0x009D11F0
void __fastcall FUN_009D11F0(char *p)
{
    ((FUN_009D0C90 *)(p + 0x1f0))->Dispose();
    ((FUN_009D0C90 *)(p + 0x1dc))->Dispose();
    ((FUN_009D0C90 *)(p + 0x1c8))->Dispose();
    ((FUN_009D0C90 *)(p + 0x1b4))->Dispose();
    ((FUN_009D0C90 *)(p + 0x1a0))->Dispose();
    ((FUN_009D0C90 *)(p + 0x18c))->Dispose();
    ((FUN_009D0C90 *)(p + 0x178))->Dispose();
    ((FUN_009D0C90 *)(p + 0x164))->Dispose();
    ((FUN_009D0C90 *)(p + 0x150))->Dispose();
    if (*(void **)(p + 0x14c))
        GMemory::Free(*(void **)(p + 0x14c));
    if (*(void **)(p + 0x140))
        GMemory::Free(*(void **)(p + 0x140));
    ((FUN_009D0C90 *)(p + 0x11c))->Dispose();
    if (*(void **)(p + 0x118))
        GMemory::Free(*(void **)(p + 0x118));
    if (*(void **)(p + 0xec))
        GMemory::Free(*(void **)(p + 0xec));
    ((FUN_009D0C90 *)(p + 0xd0))->Dispose();
    if (*(void **)(p + 0xcc))
        GMemory::Free(*(void **)(p + 0xcc));
    if (*(void **)(p + 0xc0))
        GMemory::Free(*(void **)(p + 0xc0));
    if (*(void **)(p + 0xb4))
        GMemory::Free(*(void **)(p + 0xb4));
    if (*(void **)(p + 0xa8))
        GMemory::Free(*(void **)(p + 0xa8));
    ((FUN_009D0C90 *)(p + 0x8c))->Dispose();
    if (*(void **)(p + 0x88))
        GMemory::Free(*(void **)(p + 0x88));
    ((FUN_009D0C90 *)(p + 0x6c))->Dispose();
    ((FUN_009D0C90 *)(p + 0x58))->Dispose();
    ((FUN_009D0C90 *)(p + 0x44))->Dispose();
    ((FUN_009D0C90 *)(p + 0x30))->Dispose();
    if (*(void **)(p + 0x2c))
        GMemory::Free(*(void **)(p + 0x2c));
    if (*(void **)(p + 0x20))
        GMemory::Free(*(void **)(p + 0x20));
    if (*(void **)(p + 0x14))
        GMemory::Free(*(void **)(p + 0x14));
}

// From src/ThirdParty_Scaleform/0x009D1820_FUN_009D1820.cpp
// FUNCTION: 0x009D1820
void __fastcall FUN_009D1820(unsigned *self, void *, unsigned count)
{
    unsigned flags = ((volatile unsigned *)self)[2];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = count;
    if (!count)
    {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || capacity <= count) && !(mode & 1))
        {
            self[2] = flags & 0xc0000000;
            if (self[0])
                GMemory::Free((void *)self[0]);
            self[0] = 0;
        }
    }
    else if (count > capacity || count <= (capacity >>= 1))
    {
        FUN_009D0CD0(self, (void *)capacity, count + (count >> 2));
    }
}

// From src/ThirdParty_Scaleform/0x009D1890_FUN_009D1890.cpp
// FUNCTION: 0x009D1890
void __fastcall FUN_009D1890(unsigned *self, void *, unsigned count)
{
    unsigned flags = self[2];
    unsigned old = self[1];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = count;
    if (!count)
    {
        ReserveZero(self);
    }
    else if (count > capacity || count <= capacity / 2)
    {
        ((void(__thiscall *)(unsigned *, unsigned))FUN_00922A50)(self, count + (count >> 2));
    }
    for (unsigned i = old; i < count; ++i)
    {
        unsigned *p = (unsigned *)(self[0] + i * 20);
        if (p)
        {
            p[3] = 0;
            p[2] = 0;
            p[1] = 0;
            p[0] = 0;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D19D0_FUN_009D19D0.cpp
// FUNCTION: 0x009D19D0
void __fastcall FUN_009D19D0(unsigned *self, void *, unsigned count)
{
    unsigned flags = ((volatile unsigned *)self)[2];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = count;
    if (!count)
    {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || capacity <= count) && !(mode & 1))
        {
            self[2] = flags & 0xc0000000;
            if (self[0])
                GMemory::Free((void *)self[0]);
            self[0] = 0;
        }
    }
    else if (count > capacity || count <= (capacity >>= 1))
    {
        FUN_009D0DF0(self, (void *)capacity, count + (count >> 2));
    }
}

// From src/ThirdParty_Scaleform/0x009D1C70_FUN_009D1C70.cpp
// FUNCTION: 0x009D1C70
FUN_009D1C70_type *FUN_009D1C70_type::FUN_009D1C70()
{
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    _ReadWriteBarrier();
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk3C.FUN_009E3730(0, 0);
    unk4C = 0;
    unk50 = 0;
    unk28 = -4.0f;
    unk24 = 0;
    unk34 = 0.0f;
    unk30 = 0;
    _ReadWriteBarrier();
    unk2C = 0;
    unk38 = 0.0f;
    unk2F = 0;
    unk2D = 0;
    unk2E = 0;
    unk0 = -1;
    return this;
}

// From src/ThirdParty_Scaleform/0x009D37A0_FUN_009D37A0.cpp
// FUNCTION: 0x009D37A0
void Holder::Destroy()
{
    Rel(ref4c, 1);
    Rel(ref10, 1);
    Inner *i = inner;
    if (i)
    {
        Rel(i->ref, 2);
        i->arr.Clear();
        GMemory::Free(i);
    }
    FUN_009E33D0(sub3c);
    arr18.Clear();
    arr4.Clear();
}

// From src/ThirdParty_Scaleform/0x009D38E0_FUN_009D38E0.cpp
// FUNCTION: 0x009D38E0
void GFxArrayData::FUN_009D38E0(unsigned n)
{
    unsigned old = unk4;
    unk4 = n;
    if (n < old)
    {
        unsigned offset = n * 40;
        unsigned count = old - n;
        do
        {
            Scaleform_Destroy((FUN_009D1C40_Data *)((char *)data + offset));
            offset += 40;
        } while (--count);
    }
    unsigned c = capacity;
    unsigned size = c & 0x3fffffff;
    if (!n)
    {
        if (Scaleform_CanClear(c))
        {
            capacity = c & 0xc0000000;
            if (data)
                GMemory::Free(data);
            data = 0;
        }
    }
    else if (unk4 > size || unk4 <= (size >> 1))
        FUN_00979560(unk4 + (unk4 >> 2));
    for (unsigned i = old; i < n; ++i)
    {
        FUN_009D1C40_Data *p = &data[i];
        if (p)
            FUN_009D1C40(p);
    }
}
