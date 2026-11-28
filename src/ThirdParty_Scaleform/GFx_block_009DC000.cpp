#include <intrin.h>

extern "C" double __cdecl floor(double);
int __fastcall FUN_0095E830(void *object, void *unused, int value);

struct FUN_009DC040_Arg
{
    int unk0;
    int unk4;
};
void FUN_009DBE70(FUN_009DC040_Arg *, int, int, int);

// Forwards three values and the object's +4 field to FUN_009DBE70.

struct FUN_009DC060_Data
{
    unsigned unk0, unk4, unk8;
    union {
        unsigned char unkC;
        struct
        {
            unsigned char kind : 3;
        };
    };
    __forceinline unsigned GetKind() const
    {
        return unkC & 7;
    }
    void FUN_009DC060(const FUN_009DC060_Data *src);
};
// Copies fields selected by source flags, merging the nonzero low three flag
// bits.

struct Output
{
    int words[9];
    unsigned char tail;
};

struct FUN_009DC280
{
    int pad[3];
    int values[9];
    unsigned char tail;

    void Copy(Output *out);
};

struct Header
{
    int unk0;
    unsigned int limit;
};
struct Cursor
{
    Header *unk0;
    int unk4;
    unsigned int index;
    int pad0c[3];
    int unk18;
    int unk1c;
    void FUN_009DC2D0(int unused);
};
__declspec(noinline) char __fastcall FUN_009DC020(Cursor *p)
{
    return !(p->index < p->unk0->limit && p->unk1c != 0);
}
__declspec(noinline) void __fastcall FUN_009DC0B0(Cursor *p);
// Forwards to the cursor helpers, invoking the second when the predicate is
// false.

#pragma intrinsic(_ReadWriteBarrier)
struct Data
{
    int a, b, c;
    char d;
    void FUN_009DC060(const Data *);
};
struct Entry
{
    int pad[3];
    unsigned start, length;
    int pad2;
    Data data;
};
struct Array
{
    Entry *entries;
    unsigned count;
};
struct State
{
    int a, b, c, d, e, f, g, h, i;
    char j;
    __forceinline State &operator=(const State &s)
    {
        a = s.a;
        b = s.b;
        c = s.c;
        d = s.d;
        e = s.e;
        f = s.f;
        g = s.g;
        h = s.h;
        i = s.i;
        j = s.j;
        return *this;
    }
};
struct Stub9DBE60
{
    Array *unk0;
    unsigned unk4, unk8;
    State unkC;
    bool Check() const;
    void FUN_009DC2F0();
};
// Updates the current state from entries covering the current position.

struct FUN_009DC410
{
    volatile int unk00;
    volatile int unk04;
    volatile int unk08;
    volatile int unk0C;
    volatile int unk10;
    volatile int unk14;
    volatile int unk18;
    volatile int unk1C;
    volatile int unk20;
    int pad24[3];
    volatile unsigned char unk30;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    volatile int unk34;
    FUN_009DC410 *FUN_009DC410_fn(int a, int b, int c);
};
void __fastcall FUN_009DC0B0(FUN_009DC410 *);

struct S
{
    volatile int unk0;
    int unk4;
    volatile int unk8, unkC, unk10;
    int unk14;
    volatile int unk18, unk1C, unk20;
    int pad24[3];
    volatile unsigned char unk30;
    S *FUN_009DC460(int, int, int);
    void FUN_009DC2F0();
};
// Initializes three input fields, resets state, and invokes the setup routine.

struct Receiver
{
    void FUN_009DC460(void *a, void *b, void *c);
    Receiver *FUN_009DC4C0(Receiver *p, void *a, void *b);
};

// From src/ThirdParty_Scaleform/0x009DC040_FUN_009DC040.cpp
// FUNCTION: 0x009DC040
void FUN_009DC040(FUN_009DC040_Arg *a, int b, int c)
{
    FUN_009DBE70(a, a->unk4, b, c);
}

// From src/ThirdParty_Scaleform/0x009DC280_FUN_009DC280.cpp
// FUNCTION: 0x009DC280
void FUN_009DC280::Copy(Output *out)
{
    out->words[0] = values[0];
    out->words[1] = values[1];
    out->words[2] = values[2];
    out->words[3] = values[3];
    out->words[4] = values[4];
    out->words[5] = values[5];
    out->words[6] = values[6];
    out->words[7] = values[7];
    out->words[8] = values[8];
    out->tail = tail;
}

// From src/ThirdParty_Scaleform/0x009DC2D0_FUN_009DC2D0.cpp
// FUNCTION: 0x009DC2D0
void Cursor::FUN_009DC2D0(int unused)
{
    if (!FUN_009DC020(this))
        FUN_009DC0B0(this);
}

// From src/ThirdParty_Scaleform/0x009DC2F0_FUN_009DC2F0.cpp
// FUNCTION: 0x009DC2F0
void Stub9DBE60::FUN_009DC2F0()
{
    if (!Check())
    {
        State s;
        s.a = -1;
        s.c = -1;
        unsigned n = unk0->count;
        s.b = 0;
        s.d = 0;
        s.e = 0;
        s.f = 0;
        s.j = false;
        unsigned i = 0;
        for (; i < n; ++i)
        {
            Entry *p = &unk0->entries[i];
            unsigned length = p->length;
            unsigned position = unk4;
            if (length > 0 && position >= p->start && position < p->start + length)
                ((Data *)&s.g)->FUN_009DC060(&p->data);
        }
        unkC = s;
        unkC.e = 1;
    }
    else
    {
        unkC.j = 0;
        unkC.e = 0;
    }
    unkC.d = unk4;
    unkC.f = 0;
}

// From src/ThirdParty_Scaleform/0x009DC410_FUN_009DC410.cpp
// FUNCTION: 0x009DC410
FUN_009DC410 *FUN_009DC410::FUN_009DC410_fn(int a, int b, int c)
{
    unk00 = a;
    unk04 = b;
    unk08 = 0;
    unk0C = -1;
    unk14 = -1;
    unk10 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk30 = 0;
    unk34 = c;
    FUN_009DC0B0(this);
    return this;
}

// From src/ThirdParty_Scaleform/0x009DC460_FUN_009DC460.cpp
// FUNCTION: 0x009DC460
S *S::FUN_009DC460(int p1, int p2, int p3)
{
    int x = p1;
    int y = p2;
    int z = p3;
    unk0 = x;
    unk4 = y;
    unk8 = z;
    unkC = -1;
    unk10 = 0;
    unk14 = -1;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk30 = 0;
    FUN_009DC2F0();
    return this;
}

// From src/ThirdParty_Scaleform/0x009DC4A0_FUN_009DC4A0.cpp
// FUNCTION: 0x009DC4A0
Receiver *Receiver::FUN_009DC4C0(Receiver *p, void *a, void *b)
{
    p->FUN_009DC460(this, a, b);
    return p;
}

// From src/ThirdParty_Scaleform/0x009DC6D0_FUN_009DC6D0.cpp
// FUNCTION: 0x009DC6D0
unsigned *__fastcall FUN_009DC6D0(unsigned *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    ((unsigned char *)p)[24] = 0;
    ((unsigned char *)p)[25] = 0;
    return p;
}

// From src/ThirdParty_Scaleform/0x009DC6F0_FUN_009DC6F0.cpp
// FUNCTION: 0x009DC6F0
void *__fastcall FUN_009DC6F0(unsigned char *p, void *, float a, float b, float c)
{
    float scale = (float)(1.0 / (a + b * 2.0 + c * 2.0));
    a *= scale;
    b *= scale;
    c *= scale;
    unsigned i = 0;
    do
    {

        p[i] = (unsigned char)floor((float)((float)i * a));
        p[i + 256] = (unsigned char)floor((float)((float)i * b));
        unsigned char z = (unsigned char)floor((float)((float)i * c));
        ++i;
        p[i + 511] = z;
    } while (i < 256);
    return p;
}

// From src/ThirdParty_Scaleform/0x009DC840_FUN_009DC840.cpp
// FUNCTION: 0x009DC840
bool __fastcall FUN_009DC840(unsigned *p, void *, unsigned w, unsigned h, unsigned *x, unsigned *y)
{
    if (p[2] + w <= p[0] && p[3] + h <= p[1])
    {
        *x = p[2];
        *y = p[3];
        p[2] += w;
        if (h > p[4])
            p[4] = h;
        return true;
    }
    p[3] += p[4];
    if (p[3] + h <= p[1])
    {
        *x = 0;
        *y = p[3];
        p[2] = w;
        p[4] = h;
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009DC8C0_FUN_009DC8C0.cpp
// FUNCTION: 0x009DC8C0
int __fastcall FUN_009DC8C0(void *object, void *unused, int value)
{
    short *state = (short *)((char *)object + 0x28);
    if (*state == 0)
        FUN_0095E830(object, unused, value);
    if (*state <= 0)
        return 0;
    return *state;
}
