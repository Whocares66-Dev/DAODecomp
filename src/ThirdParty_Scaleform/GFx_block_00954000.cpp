#include <intrin.h>
#include "GFxLoadQueueEntryMT.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <float.h>
#include <stdarg.h>

typedef void(__fastcall *ReleaseFn)(void *, int) throw();
class GFxLoadQueueEntryMT_LoadCSS : public GFxLoadQueueEntryMT
{
  public:
    void *unk14;
    void *unk18;
    virtual ~GFxLoadQueueEntryMT_LoadCSS() throw();
};
// Releases the two CSS resources and destroys the load queue entry.

struct GASEnvironment;
struct RefObj
{
    const char *text;
    int unk4, unk8;
    int refs;
    void FUN_009802B0();
};
__forceinline void Release(RefObj *p)
{
    if (--p->refs == 0)
        p->FUN_009802B0();
}
struct ScaleformStringRef
{
    RefObj *p;
    int GetLengthCached();
};
struct RefHolder
{
    RefObj *p;
    void Assign(RefObj **);
};
struct GASValue
{
    unsigned char type;
    bool FUN_00982F20(GASEnvironment *) const;
    double FUN_00983A20(GASEnvironment *) const;
    RefObj **FUN_00983980(RefObj **, GASEnvironment *, int) const;
};
struct ExternalValue
{
    unsigned type;
    int unk4;
    union {
        bool b;
        double d;
        const char *str;
        unsigned short *wstr;
    };
};
struct FUN_009539F0_Object
{
    int unk0[2];
    RefHolder *items;
    unsigned capacity;
    int unk10[2];
    unsigned count;
    void FUN_009539F0(unsigned);
};
struct GMemoryBuffer
{
    void *Resize(unsigned);
};
namespace GUTF8Util
{
void __stdcall DecodeString(unsigned short *, const char *, int);
}
struct FUN_00954910_Object
{
    int unk0[0x9d8 / 4];
    FUN_009539F0_Object *buffer;
    void FUN_00954910(GASEnvironment *, const GASValue *, ExternalValue *);
};
__forceinline unsigned GetType(const GASValue *value)
{
    switch (value->type)
    {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
        return 1;
    case 3:
    case 4:
        return 3;
    default:
        return 4;
    }
}
// Converts a GAS value to an external representation, retaining converted
// strings in a buffer.

struct Ref
{
    int pad[2];
    struct Ops *ops;
};
struct Ops
{
    void *unused;
    void(__fastcall *release)(Ref *, int);
};
struct Entry
{
    int unk0;
    Ref *unk4;
};
struct Array
{
    Entry *entries;
    unsigned count;
    void FUN_00951750(int);
    void FUN_00955100(unsigned);
};

__forceinline void ReleaseRef(Ref **p)
{
    if (*p)
        (*p)->ops->release(*p, 0);
}
// Removes an entry and releases its associated reference.

struct GArrayDataBase
{
    void *data;
    unsigned int size;
    void Resize(unsigned int newSize);
};
struct Item
{
    char pad0[0x34];
    unsigned int sequence;
};
struct ScaleformObject
{
    char pad0[0xAA4];
    GArrayDataBase entries;
    unsigned int unkAAC;
    unsigned int counter;
    unsigned int Add(Item *param_1);
};

// A growable array of 4-byte items at +0xa80 (data pointer, then count).
struct PtrArray
{
    int *data;
    unsigned count;
    void FUN_0096B5A0(unsigned index); // removes the item at index (ret 4)
};

// Owner class; the array lives at +0xa80. Class name not known from the packet.
struct Owner
{
    char pad0[0xa80];
    PtrArray arr;
    void FUN_00956140(int value);
};

// Removes the first item equal to value from the array (no-op if none).

// Scaleform: when the pointer at +8 is set, passes it to FUN_00956780 on the
// object at +4.

// Stand-in for the object at +4: the callee takes it in ecx (this) and one
// stack argument, ret 4.
struct GFxUnkTarget
{
    void FUN_00956780(void *arg);
};

// Stand-in owner: +4 is the target, +8 the argument.
struct GFxUnkOwner
{
    char pad0[4];
    GFxUnkTarget *unk4;
    void *unk8;

    void FUN_00956810();
};

struct FUN_00927540_t
{
    FUN_00927540_t *next;
};
struct FUN_00956780_t
{
    struct Bucket
    {
        FUN_00927540_t *head;
        FUN_00927540_t *tail;
        int count;
    } buckets[7];
    int generation;
    void FUN_00956780(FUN_00927540_t *);
};
struct FUN_00956830_t
{
    int generation;
    FUN_00956780_t *owner;
    FUN_00927540_t *previous;
    int index;
    FUN_00927540_t *FUN_00956830();
};
// Removes the next item from the current nonempty bucket.

struct Obj
{
    int unk0, unk4, unk8, unkC;
    Obj(int value);
};
__declspec(noinline) Obj::Obj(int value)
{
    unk4 = value;
    unk0 = 0;
    unkC = 0;
    unk8 = 0;
}
struct FUN_009568F0 : Obj
{
    int unk10;
    FUN_009568F0(int value, int field);
};

struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
};
struct GFxSharedStateData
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
    virtual void *f23();
};
class GFxMovieRoot
{
  public:
    char pad[0x24];
    GFxSharedStateData *unk24;
    char pad28[0x9d8 - 0x28];
    struct
    {
        int pad[6];
        int unk18;
    } *unk9D8;
    char pad9dc[0x10];
    int unk9EC;
    void *FUN_009560D0(const char *);
    unsigned char FUN_0094E9A0(const char *, void *, Value *, const char *, va_list *);
    void FUN_00954910(void *, Value *, void *);
    unsigned char Invoke(const char *, void *, const char *, ...);
};
typedef void(__thiscall *FirstCallback)(void *);
typedef void(__fastcall *SecondCallback)(void *, int);
extern unsigned char __cdecl FUN_0093DC70(int, int, void *, void *, int, int);
unsigned char __fastcall FUN_00966570(char *obj, int, int a, int b, int c, int d);

// From src/ThirdParty_Scaleform/0x00954910_FUN_00954910.cpp
// FUNCTION: 0x00954910
void FUN_00954910_Object::FUN_00954910(GASEnvironment *env, const GASValue *value, ExternalValue *out)
{
    unsigned t = out->type;
    if (t & 16)
    {
        t &= ~16;
    }
    else
        t = GetType(value);
    switch (t)
    {
    case 0:
        out->type = 0;
        return;
    case 2: {
        bool b = value->FUN_00982F20(env);
        out->type = 2;
        out->b = b;
        return;
    }
    case 1:
        out->type = 1;
        return;
    case 3:
        out->d = value->FUN_00983A20(env);
        out->type = 3;
        return;
    case 4: {
        unsigned i = buffer->count++;
        if (buffer->capacity < buffer->count)
            buffer->FUN_009539F0(buffer->count);
        RefObj *s;
        RefHolder *slot = &buffer->items[i];
        slot->Assign(value->FUN_00983980(&s, env, -1));
        Release(s);
        const char *text = buffer->items[i].p->text;
        out->type = 4;
        out->str = text;
        return;
    }
    case 5: {
        ScaleformStringRef s;
        value->FUN_00983980(&s.p, env, -1);
        unsigned short *dst = (unsigned short *)((GMemoryBuffer *)buffer)->Resize(s.GetLengthCached() * 2 + 2);
        GUTF8Util::DecodeString(dst, s.p->text, -1);
        out->type = 5;
        out->wstr = dst;
        Release(s.p);
        return;
    }
    }
}

// From src/ThirdParty_Scaleform/0x00956140_FUN_00956140.cpp
// FUNCTION: 0x00956140
void Owner::FUN_00956140(int value)
{
    unsigned i = 0;
    unsigned n = arr.count;
    if (!(i < n))
        return;
    int *p = arr.data;
    do
    {
        if (*p == value)
        {
            arr.FUN_0096B5A0(i);
            return;
        }
        ++i;
        ++p;
    } while (i < n);
}
