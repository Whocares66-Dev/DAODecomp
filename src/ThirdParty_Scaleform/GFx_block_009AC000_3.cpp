#include "gfx/GRefCount.h"
#include <string.h>
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include <windows.h>
#include "GRenderer.h" // verified class header (tools/adopt.py)
#include "gfx/GMatrix2D.h"

struct GASStringNode
{
    int pad0[3];
    unsigned refCount;

    void FUN_009802B0();

    __forceinline void Release()
    {
        --refCount;
        if (refCount == 0)
            FUN_009802B0();
    }
};

struct GASStringManager
{
    GASStringNode *FUN_00980310(const char *name, int length, unsigned flags);
};

struct StringInternView
{
    char pad0[0x22c];
    GASStringManager strings;

    __forceinline GASStringNode *Intern(const char *name)
    {
        return strings.FUN_00980310(name, strlen(name), 0);
    }
};

struct GASStringContext
{
    GASGlobalContext *global;
};

struct GASFnCall;
typedef void (*NativeFunction)(const GASFnCall &);

struct GASCFunctionObject
{
    int unk0;
    unsigned unk4, unk8;
    int padC[10];

    GASCFunctionObject(GASStringContext *, int, NativeFunction) throw();

    static __forceinline void *operator new(unsigned size) throw()
    {
        GASCFunctionObject *object = static_cast<GASCFunctionObject *>(GMemory::Alloc(size));
        if (object)
        {
            object->unk4 = 0x56471e89;
            object->unk8 = 0x9fe1234a;
        }
        return object;
    }
};

struct State
{
    GASCFunctionObject *function;
    void *unk4;
    unsigned char unk8;

    void FUN_00980BD0(GASCFunctionObject *, unsigned char);
};

void __fastcall FUN_00980BF0(State *);

struct GASValue
{
    unsigned char type;
    int unk4[3];

    void FUN_00982C80(State *);
    void FUN_00983360();
};

struct GASObject
{
    void vfunction13(GASStringContext *, GASStringNode **, GASValue *, unsigned char *);
};

struct Pair
{
    const char *name;
    NativeFunction function;
};

// Registers the native functions in a null-terminated table as prototype
// members.

template <class T, class E> class GASPrototype
{
  public:
    GASPrototype(int *, int, int);
    int pad[3];
};
class GASStyleSheetObject
{
  public:
    int pad[4];
};
class GASEnvironment;
extern int DAT_00B508E0;
class GASStyleSheetProto : public GASPrototype<GASStyleSheetObject, GASEnvironment>, public GASStyleSheetObject
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASStyleSheetProto(int *, int, int);
    void FUN_009AC430(int *, int *, int);
};

class Object;
class RefPtr
{
  public:
    int *p;
    void Release();
    __forceinline char *Get() const
    {
        return (char *)p + 12;
    }
};
typedef RefPtr RCPtr;
int **__fastcall FUN_0090F280(int **);
class GFxCharacter : public GRefCountBaseImpl
{
  public:
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual int vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual bool vf140();
    void FUN_0097B3D0(RCPtr *);
};

class Object
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool vf28(void *);
    virtual void vf2C();
    virtual void vf30();
    virtual bool vf34(char *);
    virtual bool vf38(char *);
    virtual bool vf3C(char *);
    void FUN_009AE860();
    void FUN_009AE7B0(bool);
    GFxCharacter *FUN_009AE890(void *, GFxCharacter *, GFxCharacter *, GFxCharacter *);
};
// Selects an object and updates its associated state.

struct Entry
{
    int unk0;
    struct Ref *unk4;
    int unk8;
    int unkC;
};
struct Ref
{
    int unk0;
    int unk4;
    LONG unk8;
};
struct Table
{
    int unk0;
    int unk4;
    Entry entries[1];
};
// Releases occupied entries and their table.

void FUN_009AF720(GMatrix2D *, const GRectF *, GRectF *);
extern short DAT_00B4F58C[];
struct Color
{
    unsigned char r, g, b, a;
    Color(unsigned char v, short &target, short value)
    {
        target = value;
        b = v;
        g = v;
        r = v;
        a = v;
    }
    Color(const Color &c)
    {
        b = c.b;
        g = c.g;
        r = c.r;
        a = c.a;
    }
};
struct Vertices
{
    short a, b, c, d, e, f, g, h;
};

typedef struct
{
    char pad[0x14];
    GRenderer *renderer;
} RenderContext;
// Transforms a rectangle and draws it using the renderer.

// From src/ThirdParty_Scaleform/0x009AC430_FUN_009AC430.cpp
// FUNCTION: 0x009AC430
void __fastcall FUN_009AC430(char *self, void *, GASStringContext *context, const Pair *entries, int arg)
{
    int i = 0;
    if (entries[i].name)
    {
        GASStringContext *savedContext = context;
        GASObject &object = *reinterpret_cast<GASObject *>(self + 0x10);
        do
        {
            unsigned char flags = 1;
            GASCFunctionObject *function = new GASCFunctionObject(savedContext, arg, entries[i].function);
            State state;
            state.FUN_00980BD0(function, 0);
            GASValue value;
            value.FUN_00982C80(&state);

            const char *name = entries[i].name;
            GASStringNode *entry = reinterpret_cast<StringInternView *>(&savedContext->global->m10)->Intern(name);
            ++entry->refCount;
            object.vfunction13(savedContext, &entry, &value, &flags);
            entry->Release();
            if (value.type >= 5)
                value.FUN_00983360();
            FUN_00980BF0(&state);
            ++i;
        } while (entries[i].name);
    }
}

// From
// src/ThirdParty_Scaleform/0x009AE500_GASStyleSheetProto_GASStyleSheetProto.cpp
// FUNCTION: 0x009AE500
GASStyleSheetProto::GASStyleSheetProto(int *a, int b, int c)
    : GASPrototype<GASStyleSheetObject, GASEnvironment>(a, b, c)
{
    *(int *)this = (int)&GASStyleSheetProto::vftable;
    *(int *)((char *)this + 0x10) = (int)&GASStyleSheetProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B508E0, b);
}

// From src/ThirdParty_Scaleform/0x009AE890_FUN_009AE890.cpp
// FUNCTION: 0x009AE890
GFxCharacter *Object::FUN_009AE890(void *arg, GFxCharacter *a, GFxCharacter *b, GFxCharacter *c)
{
    if (vf28(arg))
    {
        if (a && a->vf94() == 4)
        {
            if (!b)
            {
                if (c)
                {
                    RCPtr path;
                    FUN_0090F280(&path.p);
                    c->FUN_0097B3D0(&path);
                    if (vf34(path.Get()))
                    {
                        path.Release();
                        return a;
                    }
                    if (vf38(path.Get()))
                    {
                        path.Release();
                        return a;
                    }
                    if (vf3C(path.Get()))
                    {
                        path.Release();
                        return a;
                    }
                    path.Release();
                }
                FUN_009AE860();
                goto no;
            }
            b->vf94();
            FUN_009AE860();
        }
    no:
        FUN_009AE7B0(b && b->vf94() == 4 && b->vf140());
    }
    return b;
}

// From src/ThirdParty_Scaleform/0x009AEAE0_FUN_009AEAE0.cpp
// FUNCTION: 0x009AEAE0
void __fastcall FUN_009AEAE0(Table **table)
{
    if (*table)
    {
        unsigned mask = (*table)->unk4;
        for (unsigned i = 0; i <= mask; ++i)
        {
            Entry *entry = &((Table *)*(Table **)table)->entries[i];
            if (entry->unk0 != -2)
            {
                Ref *ref = entry->unk4;
                if (InterlockedExchangeAdd(&ref->unk8, -1) - 1 == 0)
                    GMemory::Free(ref);
                entry->unk0 = -2;
            }
        }
        GMemory::Free(*table);
        *table = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009AF8E0_FUN_009AF8E0.cpp
// FUNCTION: 0x009AF8E0
bool FUN_009AF8E0(RenderContext **context, GMatrix2D *matrix, const GRectF *rect, void *arg)
{
    GRenderer *renderer = (*context)->renderer;
    reinterpret_cast<void(__thiscall *)(GRenderer *, void *)>((*reinterpret_cast<void ***>(renderer))[0x68 / 4])(
        renderer, arg);
    GMatrix2D m(*matrix);
    GRectF r;
    FUN_009AF720(&m, rect, &r);
    renderer->SetMatrix(m);
    Vertices vertices;
    vertices.a = (short)r.Left;
    vertices.b = (short)r.Top;
    vertices.c = (short)r.Right;
    vertices.d = vertices.b;
    vertices.e = vertices.a;
    vertices.f = (short)r.Bottom;
    vertices.h = vertices.f;
    reinterpret_cast<void(__thiscall *)(GRenderer *, Color)>((*reinterpret_cast<void ***>(renderer))[0x58 / 4])(
        renderer, Color(255, vertices.g, vertices.c));
    reinterpret_cast<void(__thiscall *)(GRenderer *, void *, int, int, int)>(
        (*reinterpret_cast<void ***>(renderer))[0x38 / 4])(renderer, &vertices, 4, 1, 0);
    reinterpret_cast<void(__thiscall *)(GRenderer *, void *, int, int, int)>(
        (*reinterpret_cast<void ***>(renderer))[0x3C / 4])(renderer, DAT_00B4F58C, 6, 1, 0);
    renderer->DrawIndexedTriList(0, 0, 6, 0, 2);
    reinterpret_cast<void(__thiscall *)(GRenderer *, void *, int, int, int)>(
        (*reinterpret_cast<void ***>(renderer))[0x38 / 4])(renderer, 0, 0, 0, 0);
    reinterpret_cast<void(__thiscall *)(GRenderer *, void *, int, int, int)>(
        (*reinterpret_cast<void ***>(renderer))[0x3C / 4])(renderer, 0, 0, 0, 0);
    renderer->EndSubmitMask();
    return true;
}
