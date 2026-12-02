#include "gfx/GFxCharacter.h"

struct GFxData
{
    struct Item
    {
        int a, b, c;
        char d;
    };
    Item items[5];
    unsigned char flags;
    void FUN_00998690(const GFxData *other);
};
// Copies the fields selected by the source flags.

struct FUN_0090F140
{
    void *ptr;
    unsigned size;
    void *unk8;
    void *unkC;
    void Clear();
};
struct GFxTextFormat
{
    int unk0;
    int unk4;
    void (**unk8)();
};
struct GFxTextAllocator
{
    void FUN_00989900(FUN_0090F140 *, unsigned, unsigned);
    GFxTextFormat *FUN_0098D5D0(int, int);
};
struct Holder
{
    void FUN_00920010(void *, unsigned);
    void FUN_00920070(void *, unsigned, void *);
};
struct FUN_009989B0_Data
{
    char pad[16];
    GFxTextAllocator *allocator;
    char pad14[0x139];
    unsigned char flags;
};
extern wchar_t DAT_00ADEF14;
struct FUN_009989B0
{
    char pad[16];
    FUN_009989B0_Data *data;
    Holder *holder;
    void run(unsigned, unsigned, bool);
};
// Extracts a range of text and optionally its format for the holder.

struct ScaleformUnknown
{
    int vptr;
    unsigned unk04;
    int pad08[12];
    unsigned unk38;
    bool FUN_009850D0();
    int FUN_00985120();
};

struct ScaleformUnknownHolder
{
    int pad00[7];
    ScaleformUnknown embedded;
};

struct ScaleformUnknownOuter
{
    int pad00[7];
    ScaleformUnknownHolder *volatile unk1C;
    unsigned FUN_00998C40(unsigned param_1);
};

struct FUN_009DBEF0_t
{
    int *Find(int);
};
struct FUN_00990BB0_This
{
    void FUN_00990BB0(int *);
};
FUN_009DBEF0_t *__fastcall FUN_009940B0(FUN_00990BB0_This *);
struct Link
{
    int pad[4];
    FUN_00990BB0_This *p;
};
struct State
{
    int pad[5];
    Link *link;
    int pad18[12];
    unsigned char unk48;
    char pad49[0x57];
    int unkA0[10];
    unsigned char unkC8;
};
// Clears queued entries through the associated Scaleform object.

// Copies four floats from src into this and stores a 16-bit value after them.

struct Vec4Short
{
    float x;
    float y;
    float z;
    float w;
    unsigned short s;

    void Set(const Vec4Short *src, unsigned short v);
};

void FUN_00998DA0();

class FUN_00998E30
{
  public:
    int pad0[14];
    int unk38;
    void Set(int value);
};

// Forwards a value into the field at +0x38, then refreshes through
// FUN_00998DA0.

struct Part
{
    char pad[0x18];
    float x, y;
    unsigned FUN_009AF500();
};
struct FUN_009966E0_owner
{
    char pad[0x2c];
    Part part;
    char pad4c[8];
    unsigned width;
    int *FUN_009966E0();
};
struct Point
{
    float x, y;
    __forceinline Point(float a, float b) : x(a), y(b)
    {
    }
    __forceinline Point()
    {
    }
};
__forceinline Point adjust(Point p, Part *part, float *q)
{
    Point r;
    r.x = (part->x - q[0]) + p.x;
    r.y = (part->y - q[1]) + p.y;
    return r;
}
struct FUN_009992E0_owner
{
    char pad[0x10];
    FUN_009966E0_owner *obj;
    char FUN_00998FE0(unsigned, float *, int *, int *, char);
    char FUN_009992E0(unsigned, float *, int *, int *, char);
};
// Adjusts a rectangle using the associated object's offsets.

struct ScaleformObject
{
    char pad0[0x14];
    ScaleformObject *child;
    char pad18[0x14];
    struct
    {
        char pad0[0xc];
        int unk38;
        unsigned short count;
        __forceinline void decrement()
        {
            count += 0xffff;
        }
    } unk2C;
    float value;
    int unk44;
    char pad48[0x1c];
    union {
        unsigned short flags;
        struct
        {
            unsigned char flagByte;
            unsigned char unk65;
        };
    };
    __declspec(noinline) void FUN_00998740(bool first, bool second);
    void FUN_009995F0(int a, int b, int c);
    void FUN_00999770(int param);
};
void ScaleformObject::FUN_00998740(bool first, bool second)
{
    if ((flagByte & 1) == 0 && first)
        flags |= 8;
    else
        flags &= 0xfff7;
    value = 0.0f;
    if (second)
        flags |= 0x10;
}
// Updates nested state and forwards its data.

struct ThisObject
{
    unsigned char pad0[0x64];
    unsigned char flags;
    void FUN_00999880(unsigned, unsigned char);
    void FUN_0099A040(unsigned value);
};

// Reads a flag byte at +0x64 and forwards it with the argument.

// Returns the enclosing object for virtual type codes 2 through 5.

struct StrNode
{
    int a, b, c;
    int refCount;
    void FUN_009802B0();
    void Release()
    {
        if (--refCount == 0)
            FUN_009802B0();
    }
};
struct Ctx
{
    int FUN_00983980(StrNode **s, int a, int b);
};
struct Obj
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool v4(int a, int r, int c, StrNode *d);
    bool Run(int a1, Ctx *a2, int a3, StrNode *a4);
};

// From src/ThirdParty_Scaleform/0x00998690_FUN_00998690.cpp
// FUNCTION: 0x00998690
void GFxData::FUN_00998690(const GFxData *other)
{
    if (other->flags & 1)
    {
        flags |= 1;
        items[0].a = other->items[0].a;
        items[0].b = other->items[0].b;
        items[0].c = other->items[0].c;
        items[0].d = other->items[0].d;
    }
    if (other->flags & 2)
    {
        flags |= 2;
        items[1].a = other->items[1].a;
        items[1].b = other->items[1].b;
        items[1].c = other->items[1].c;
        items[1].d = other->items[1].d;
    }
    if (other->flags & 4)
    {
        flags |= 4;
        items[2].a = other->items[2].a;
        items[2].b = other->items[2].b;
        items[2].c = other->items[2].c;
        items[2].d = other->items[2].d;
    }
    if (other->flags & 8)
    {
        flags |= 8;
        items[3].a = other->items[3].a;
        items[3].b = other->items[3].b;
        items[3].c = other->items[3].c;
        items[3].d = other->items[3].d;
    }
    if (other->flags & 16)
    {
        flags |= 16;
        items[4].a = other->items[4].a;
        items[4].b = other->items[4].b;
        items[4].c = other->items[4].c;
        items[4].d = other->items[4].d;
    }
}

// From src/ThirdParty_Scaleform/0x00998C80_FUN_00998C80.cpp
// FUNCTION: 0x00998C80
void __fastcall FUN_00998C80(State *self)
{
    self->unk48 = 0;
    FUN_009DBEF0_t *table = FUN_009940B0(self->link->p);
    for (unsigned i = 0; i < self->unkC8; ++i)
    {
        int *entry = table->Find(self->unkA0[i]);
        entry[0] = 0;
        entry[1] = 0;
        self->link->p->FUN_00990BB0(entry);
    }
    self->unkC8 = 0;
}

// From src/ThirdParty_Scaleform/0x00998CF0_FUN_00998CF0.cpp
// FUNCTION: 0x00998CF0
void Vec4Short::Set(const Vec4Short *src, unsigned short v)
{
    float fy = src->y;
    float fz = src->z;
    float fw = src->w;
    x = src->x;
    s = v;
    y = fy;
    z = fz;
    w = fw;
}

// From src/ThirdParty_Scaleform/0x0099A040_FUN_0099A040.cpp
// FUNCTION: 0x0099A040
void ThisObject::FUN_0099A040(unsigned value)
{
    unsigned char shifted = flags;
    shifted >>= 1;
    unsigned result = shifted & 0xffffff01;
    FUN_00999880(value, result);
}

// From src/ThirdParty_Scaleform/0x0099AD70_FUN_0099AD70.cpp
// FUNCTION: 0x0099AD70
GFxASCharacter *GASObjectInterface::ToASCharacter()
{
    switch (GetObjectType())
    {
    case Object_Sprite:
    case Object_Button:
    case Object_TextField:
    case Object_Video:
        return static_cast<GFxASCharacter *>(this);
    default:
        return 0;
    }
}
