#include <string.h>
#include <math.h>

float FUN_00920110(float);
struct Event
{
    int type;
    unsigned char flags;
    char pad[3];
    union {
        float x;
        int key;
    };
    union {
        float y;
        int byteval;
    };
    union {
        float wheel;
        unsigned code;
    };
    int button;
    unsigned index;
};
struct GFxMovieRoot;
struct RefTable;
struct Handler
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
    virtual int Handle(GFxMovieRoot *, Event *);
    int unk4;
    RefTable *ref;
};
struct RefTable
{
    void *unk0;
    void(__fastcall *Release)(Handler *, int);
};
struct Dispatch
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual Handler *Find(int);
};
struct ScaleformObject
{
    void FUN_009B3CD0(int, unsigned char);
    void FUN_009B3D10(int, unsigned char, unsigned char);
    void FUN_009B3D60(int, unsigned char, unsigned char);
};
struct GFxMovieRoot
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
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual bool f46();
    char pad4[12];
    Dispatch dispatch;
    char pad14[0x5c];
    float sx, sy, ox, oy;
    char pad80[0x78];
    struct
    {
        void FUN_0094DBF0(unsigned, const float *);
        void FUN_0094DC30(unsigned, float *, unsigned short, unsigned char);
        void FUN_0094DC90(unsigned, float *, int);
        void FUN_0094DE70(unsigned short, unsigned char, unsigned char);
        void FUN_0094DE90(unsigned short, unsigned char, unsigned char);
        void FUN_0094DEB0(unsigned);
        char pad[0x8c0];
    } queue;
    unsigned count;
    char pad9bc[0x14];
    ScaleformObject *state;
    void FUN_0094EAB0(bool);
    int FUN_009D64C0(Event *);
    int FUN_009503F0(Event *);
};
// Dispatches input events to the movie's input queue.

float FUN_00915B20(float param_1);

struct MouseEntry
{
    char padh[0x910];
    unsigned int id; // +0x910
    int unk4;
    float x; // +0x918
    float y; // +0x91c
    char pad[0x30 - 0x10];
};

struct FakeRoot
{
    char pad0[0x70];
    float scaleX;
    float scaleY;
    float offX;
    float offY;
    char pad1[0x910 - 0x80];
    unsigned int mid;
    int munk;
    float mx;
    float my;
    char pad2[0x9b8 - 0x920];
    unsigned int count;

    __forceinline void Conv(float &x, float &y)
    {
        x = (FUN_00915B20(x) - offX) / scaleX;
        y = (FUN_00915B20(y) - offY) / scaleY;
    }
    void FUN_009507D0(unsigned int index, float *outX, float *outY, unsigned int *outId);
};

// Converts the pixel position of entry `index` to movie coordinates and returns
// its id.

template <class T> struct GRect
{
    T x1, y1, x2, y2;
};
class GMatrix2D
{
  public:
    float m[6];
    void SetIdentity();
    void EncloseTransform(GRect<float> *, const GRect<float> *);
};
class TransformNode
{
  public:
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
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual GRect<float> *GetBounds(GRect<float> *);
    void FUN_0097B090(GMatrix2D *);
};
__forceinline float GAbs(float x)
{
    return x >= 0.0f ? x : -x;
}
// Compares the transformed bounds of two nodes.

namespace GMemory
{
void __stdcall Free(void *);
}
struct RefThing;
struct RefOps
{
    void(__thiscall *add)(RefThing *);
    void(__fastcall *release)(RefThing *, int);
};
struct RefThing
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c();
    virtual void f90();
    virtual void f94();
    virtual void f98();
    virtual void f9c();
    virtual void fa0();
    virtual void fa4();
    virtual void fa8();
    virtual void fac();
    virtual void fb0();
    virtual void fb4();
    virtual void fb8();
    virtual void fbc();
    virtual void fc0(int, RefThing *, int);
    int unk4;
    RefOps *unk8;
    char padC[0x18];
    int unk24;
    int *FUN_00419080();
};
struct RefCount
{
    int count;
    char alive;
};
struct LookupResult
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual int f5c();
};
void __cdecl FUN_009BEE80(int, RefThing *, RefThing *);
struct LookupData
{
    char pad0[0xac4];
    RefCount *unkAC4;
    RefThing *unkAC8;
    LookupResult *FUN_0094E080(int);
    void FUN_00951460(RefThing *, int);
};
// Updates the referenced object and notifies listeners of the change.

typedef struct
{
    void(__fastcall *add)(void *);
    void(__fastcall *release)(void *, int);
} RefVtable;
typedef struct
{
    int unk0, unk4;
    RefVtable *unk8;
} RefLayout;
typedef struct
{
    int unk0[8];
    float unk20, unk24, unk28, unk2C, unk30, unk34;
    int unk38;
    float unk3C;
    int unk40, unk44;
    short unk48;
    char unk4A, unk4B;
    RefLayout *unk4C;
} Data;
// Copies fields and updates the referenced object.

struct ColorTarget
{
    void FUN_00916630(const unsigned char *color);
};

struct BackgroundState
{
    int pad00[7];
    int fallback; // +0x1c
    int pad20[4];
    ColorTarget embedded; // +0x30
    int pad34[183];
    ColorTarget *target; // +0x310
};

struct Color
{
    unsigned char pad[4];
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    void FUN_00951620(BackgroundState *state);
};

extern const char DAT_00B4C714[];
void FUN_009105e0(BackgroundState *, const char *, unsigned, unsigned, unsigned);

// Forwards a color to the target and logs the background color.

struct HKey
{
    char pad[0x10];
    unsigned hash;
};
struct HEntry
{
    int next;
    HKey *key;
    int pad[5];
};
struct HTable
{
    int unk0;
    unsigned mask;
    HEntry entries[1];
};
struct HHolder
{
    HTable *table;
    int FindIndex(HKey *const *k, int idx) const;
};

// Finds the index of the hash-table entry in bucket idx whose key equals *k; -1
// if none.

struct FUN_009533A0_object
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual int v94();
};
struct FUN_009533A0_param
{
    int unk0, unk4;
    float unk8, unkC, unk10, unk14;
    unsigned short unk18;
    char unk1A, unk1B;
};
struct FUN_009533A0_class
{
    char pad0[0x9ca];
    char unk9CA;
    char pad9CB[0xab4 - 0x9cb];
    char unkAB4, unkAB5;
    char padAB6[2];
    FUN_009533A0_object **unkAB8;
    int unkABC;
    char padAC0[0x10];
    unsigned short unkAD0;
    char padAD2[2];
    float unkAD4, unkAD8, unkADC, unkAE0;
    void FUN_00951320(FUN_009533A0_object *, int, int);
    void FUN_009533A0(FUN_009533A0_param *);
};
// Applies the selected entry and its associated parameters.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct RefObj
{
    int pad[3];
    int unkC;
    unsigned unk10;
    void FUN_009802B0();
};
struct Entry
{
    int value;
    RefObj *object;
    int pad;
};
struct Header
{
    unsigned count;
    unsigned mask;
    Entry entries[1];
};
struct Owner
{
    Header *entries;
    void FUN_009536D0();
    void FUN_00955160(RefObj **, unsigned);
    void FUN_00953890(unsigned);
};
// Resizes the table and reinserts its occupied entries.

// From src/ThirdParty_Scaleform/0x009503F0_FUN_009503F0.cpp
// FUNCTION: 0x009503F0
int GFxMovieRoot::FUN_009503F0(Event *e)
{
    if (!f46() && e->type != 8)
        return 0;
    if (state && e->flags)
    {
        state->FUN_009B3CD0(0x90, (e->flags >> 4) & 1);
        state->FUN_009B3CD0(0x14, (e->flags >> 3) & 1);
        state->FUN_009B3CD0(0x91, (e->flags >> 5) & 1);
    }
    int type = e->type;
    if (type == 8)
    {
        FUN_0094EAB0(true);
        return 1;
    }
    float p[2];
    p[0] = FUN_00920110(sx * e->x + ox);
    p[1] = FUN_00920110(sy * e->y + oy);
    switch (type)
    {
    case 1:
        if (e->index < count)
        {
            queue.FUN_0094DBF0(e->index, p);
            return 3;
        }
        break;
    case 3:
        if (e->index < count)
        {
            queue.FUN_0094DC30(e->index, p, 1 << e->button, 0x80);
            return 3;
        }
        break;
    case 2:
        if (e->index < count)
        {
            queue.FUN_0094DC30(e->index, p, 1 << e->button, 0);
            return 3;
        }
        break;
    case 4:
        if (e->index < count)
        {
            queue.FUN_0094DC90(e->index, p, (int)e->wheel);
            return 3;
        }
        break;
    case 5:
        if (state)
            state->FUN_009B3D10(e->key, (unsigned char)e->byteval, e->flags);
        queue.FUN_0094DE70((unsigned short)e->key, (unsigned char)e->byteval, e->flags);
        if (e->code >= 32 && e->code != 127)
            queue.FUN_0094DEB0(e->code);
        return 3;
    case 6:
        if (state)
            state->FUN_009B3D60(e->key, (unsigned char)e->byteval, e->flags);
        queue.FUN_0094DE90((unsigned short)e->key, (unsigned char)e->byteval, e->flags);
        return 3;

    case 13:
        queue.FUN_0094DEB0(e->key);
        return 3;
    case 14: {
        Handler *h = dispatch.Find(26);
        if (h)
        {
            int r = h->Handle(this, e);
            h->ref->Release(h, 0);
            return r;
        }
        return FUN_009D64C0(e);
    }
    case 9:
        FUN_0094EAB0(false);
        break;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00950B90_FUN_00950B90.cpp
// FUNCTION: 0x00950B90
int __stdcall FUN_00950B90(TransformNode *a, TransformNode *b)
{
    GMatrix2D m1, m2;
    m1.SetIdentity();
    a->FUN_0097B090(&m1);
    m2.SetIdentity();
    b->FUN_0097B090(&m2);
    GRect<float> r1, r2;
    {
        GRect<float> temp;
        m1.EncloseTransform(&r1, a->GetBounds(&temp));
        m2.EncloseTransform(&r2, b->GetBounds(&temp));
    }
    struct Point
    {
        float x, y;
    };
    Point c2, c1;
    c1.x = (r1.x1 + r1.x2) * 0.5;
    c1.y = (r1.y1 + r1.y2) * 0.5;
    c2.x = (r2.x1 + r2.x2) * 0.5;
    c2.y = (r2.y1 + r2.y2) * 0.5;
    if (!(GAbs(r1.y1 - r2.y1) <= 20.0f) && !(GAbs(r1.y2 - r2.y2) <= 20.0f) && !(GAbs(c1.y - c2.y) <= 20.0f))
    {
        return c1.y < c2.y;
    }
    return c1.x < c2.x;
}

// From src/ThirdParty_Scaleform/0x00951460_FUN_00951460.cpp
// FUNCTION: 0x00951460
void LookupData::FUN_00951460(RefThing *value, int arg)
{

    if (unkAC8 && !unkAC4->alive)
    {
        {
            RefCount *q = unkAC4;
            if (q && --q->count == 0)
                GMemory::Free(q);
        }
        unkAC4 = 0;
        unkAC8 = 0;
    }
    RefThing *old = unkAC8;
    if (old)
    {
        old->unk8->add(old);
        old->unk8->add(old);
        old->unk8->release(old, 0);
    }
    if (old != value)
    {
        if (old && old->unk24)
            old->fc0(0, value, arg);
        unkAC8 = value;
        {
            RefCount *p = value ? (RefCount *)value->FUN_00419080() : 0;
            if (!value)
            {
                {
                    RefCount *q = unkAC4;
                    if (q && --q->count == 0)
                        GMemory::Free(q);
                }
                unkAC4 = 0;
            }
            else
            {
                {
                    RefCount *q = unkAC4;
                    if (q && --q->count == 0)
                        GMemory::Free(q);
                }
                unkAC4 = p;
                value->fc0(1, old, arg);
            }
        }

        FUN_009BEE80(FUN_0094E080(0)->f5c(), old, value);
    }
    if (old)
        old->unk8->release(old, 0);
}

// From src/ThirdParty_Scaleform/0x00951580_FUN_00951580.cpp
// FUNCTION: 0x00951580
Data *__fastcall FUN_00951580(Data *self, void *, const Data *src)
{
    memcpy(self->unk0, src->unk0, 32);
    self->unk20 = src->unk20;
    self->unk24 = src->unk24;
    self->unk28 = src->unk28;
    self->unk2C = src->unk2C;
    self->unk30 = src->unk30;
    self->unk34 = src->unk34;
    self->unk38 = src->unk38;
    self->unk3C = src->unk3C;
    self->unk40 = src->unk40;
    self->unk44 = src->unk44;
    self->unk48 = src->unk48;
    self->unk4A = src->unk4A;
    self->unk4B = src->unk4B;
    RefLayout *ref = src->unk4C;
    if (ref)
        ref->unk8->add(ref);
    if (self->unk4C)
        self->unk4C->unk8->release(self->unk4C, 0);
    self->unk4C = src->unk4C;
    return self;
}

// From src/ThirdParty_Scaleform/0x00951620_FUN_00951620.cpp
// FUNCTION: 0x00951620
void Color::FUN_00951620(BackgroundState *state)
{
    ColorTarget *target = state->target;
    if (!target)
        target = &state->embedded;
    target->FUN_00916630(&red);
    FUN_009105e0((BackgroundState *)((char *)state + 0x1c), DAT_00B4C714, blue, green, red);
}

// From src/ThirdParty_Scaleform/0x009520E0_FUN_009520E0.cpp
// FUNCTION: 0x009520E0
int HHolder::FindIndex(HKey *const *k, int idx) const
{
    HTable *t = table;
    int cur = idx;
    HEntry *e = &t->entries[cur];
    if (e->next != -2 && (int)(e->key->hash & t->mask) == idx)
    {
        for (;;)
        {
            if ((int)(e->key->hash & t->mask) == idx && e->key == *k)
                return cur;
            cur = e->next;
            if (cur == -1)
                return -1;
            e = &t->entries[cur];
        }
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x009533A0_FUN_009533A0.cpp
// FUNCTION: 0x009533A0
void FUN_009533A0_class::FUN_009533A0(FUN_009533A0_param *p)
{
    if (p && p->unk1B && unkAB5 && p->unk4 >= 0 && p->unk4 < unkABC)
    {
        FUN_009533A0_object *obj = unkAB8[p->unk4];
        unkAD0 = p->unk18;
        float a = p->unkC, b = p->unk10, c = p->unk14;
        unkAD4 = p->unk8;
        unkAD8 = a;
        unkADC = b;
        unkAE0 = c;
        FUN_00951320(obj, 0, 2);
        if (obj && obj->v94() == 4)
        {
            unkAB4 = 0;
        }
        else
        {
            unkAB4 = 1;
        }
        unk9CA = 1;
    }
}
