#include <windows.h>
#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class GASStyleSheetProto
{
  public:
    static void getStyleNames(void *);
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
};
class GASStyleSheetObject : public GASObject
{
};

struct RefData
{
    unsigned size;
    int unk4;
    LONG refs;
    char text[1];
};

int **__fastcall FUN_0090F280(int **);
void __fastcall FUN_0090FC30(RefData **);

struct String
{
    RefData *data;
    void FUN_0090F450(unsigned);
    void FUN_0090F880(const String *);
};

struct GASStringNode
{
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

struct GASString
{
    GASStringNode *node;
};

struct GASStringManager
{
    GASStringNode *FUN_009803E0(const char *, unsigned);
};

struct GASStringContext
{
    int pad0[0x22c / 4];
    GASStringManager manager;
};

struct Movie
{
    char pad0[0x18];
    GASString unk18;
    char pad1C[0x274];
    GASObject *constructor;

    __forceinline GASStringContext *GetStringContext()
    {
        return reinterpret_cast<GASStringContext *>(reinterpret_cast<char *>(this) + 0x10);
    }
};

struct Context
{
    char pad0[0x78];
    Movie *movie;
};

struct GASArrayObject
{
    int unk0, unk4;
    struct Dispatch
    {
        void *retain;
        void(__fastcall *release)(GASArrayObject *, int);
    } *unk8;
    void FUN_009B6F70(const GASValue *);
};

GASArrayObject *__fastcall FUN_0093ACF0(Context *, void *, GASObject *, const GASString &, int, int);

__forceinline GASArrayObject *MakeArray(Context *env, const GASString &name)
{
    Movie *movie = reinterpret_cast<Movie *>(reinterpret_cast<unsigned &>(env->movie));
    GASObject *constructor = movie->constructor;
    return FUN_0093ACF0(env, constructor, constructor, name, 0, -1);
}

struct Value
{
    unsigned char type;
    int data[3];
    void FUN_00984200(GASArrayObject *);
};

struct Args
{
    int unk0;
    Value *result;
    GASObjectInterface *object;
    int padC[3];
    Context *env;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char *, int, int);
};

struct Entry
{
    int next;
    int kind;
    String name;
    int unkC, unk10;
};

struct Table
{
    int unk0;
    unsigned limit;
    Entry entries[1];
};

struct Iterator;
struct StyleHash
{
    Table *items;
    __declspec(noalias) Iterator *FUN_009ADD30(Iterator *);
};

struct Iterator
{
    StyleHash *owner;
    unsigned index;
    __declspec(noalias) void FUN_009A9120();
};

struct StyleManager
{
    StyleHash *GetStyles();
};

// From src/ThirdParty_Scaleform/0x009ADD70_GASStyleSheetProto_getStyleNames.cpp
// FUNCTION: 0x009ADD70
void GASStyleSheetProto::getStyleNames(void *volatile self)
{
    Args *args = static_cast<Args *>(self);
    if (!args->FUN_00982E20(0x1f))
    {
        args->FUN_00982E40("StyleSheet", 0, 0);
        return;
    }

    GASObjectInterface *object = args->object;
    if (!object)
        return;
    GASStyleSheetObject *sheet = static_cast<GASStyleSheetObject *>(object);
    if (!sheet)
        return;

    Context *context = args->env;
    Movie *movie = context->movie;
    GASArrayObject *array = MakeArray(args->env, movie->unk18);
    Movie **currentMovie = &args->env->movie;
    String name;
    FUN_0090F280(reinterpret_cast<int **>(&name.data));

    StyleManager *styles = reinterpret_cast<StyleManager *>(reinterpret_cast<char *>(sheet) + 0x30);
    Iterator it;
    StyleHash *table = styles->GetStyles();
    table->FUN_009ADD30(&it);

    StyleHash *owner;
    unsigned index;
    while (styles->GetStyles(),
           (owner = it.owner) && owner->items && (_ReadWriteBarrier(), (index = it.index) <= owner->items->limit))
    {
        FUN_0090FC30(&name.data);
        if (owner->items->entries[index].kind == 1)
            name.FUN_0090F450('.');
        name.FUN_0090F880(&owner->items->entries[index].name);

        RefData *text = name.data;
        GASStringContext *strings = (*currentMovie)->GetStringContext();
        unsigned length = text->size & 0x7fffffff;
        GASStringNode *node = strings->manager.FUN_009803E0(text->text, length);
        ++node->refs;
        GASValue value;
        value.type = 5;
        value.data0 = reinterpret_cast<int>(node);
        ++node->refs;
        array->FUN_009B6F70(&value);
        if (value.type >= 5)
            value.FUN_00983360();
        if (--node->refs == 0)
            node->FUN_009802B0();

        it.FUN_009A9120();
        args = static_cast<Args *>(self);
    }

    args->result->FUN_00984200(array);
    RefData *data = name.data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
        GMemory::Free(data);
    if (array)
        array->unk8->release(array, 0);
}

typedef struct
{
    int pad[9];
    bool unk24;
} State;
typedef void(__thiscall *VirtualFunction)(void *, bool);
typedef struct
{
    VirtualFunction slots[26];
} VTable;
typedef struct
{
    VTable *vtable;
    int pad[4];
    State *unk14;
} Object;

// Toggles the state when it equals the argument, then invokes virtual slot
// 0x64.
// From src/ThirdParty_Scaleform/0x009AE7B0_FUN_009AE7B0.cpp
// FUNCTION: 0x009AE7B0
void __fastcall FUN_009AE7B0(Object *self, void *, bool value)
{
    if (self->unk14->unk24 == value)
    {
        self->unk14->unk24 = !self->unk14->unk24;
        self->vtable->slots[25](self, value);
    }
}

typedef void(__thiscall *Callback)(void *, int *, int *, int *);
static struct
{
    int pad0[4];
    void *iface;
    // Calls the embedded interface twice with successive fields and input blocks.
    // From src/ThirdParty_Scaleform/0x009C6730_FUN_009C6730.cpp
    // FUNCTION: 0x009C6730
    void FUN_009C6730(int **object, int *values)
    {
        (*(Callback **)&iface)[13](&iface, (int *)object, (int *)((char *)*object + 0x1d8), values);
        (*(Callback **)&iface)[13](&iface, (int *)object, (int *)((char *)*object + 0x1dc), values + 4);
    }
} instance;
void use_instance(int **object, int *values)
{
    instance.FUN_009C6730(object, values);
}

// best attempt, score 27 (0 = match), Claude Sonnet (subscription): score 27:
// same size, only difference is scheduling of 'mov ebx,[esi+0xc]; test ebx,ebx'
// (original +0x1b after the dx load, ours hoisted to +0x4 before edi load).
// Tried: old local placed at every position between/after the field copies,
// local copies of unk10/unk14, if(old=...) form, __forceinline Clear() helper,
// void*/unsigned short member types: scheduler always hoists the load.
// Else-branch zero matched via unkC = mem ? Init(...) : 0. Layout: +4 u16, +8
// int, +0xC ptr to 0x28-byte FUN_009CF450 (freed via FUN_009CEB60 +
// GMemory::Free), +0x10 u16, +0x14 float. Suspect source differs in how unkC is
// read (maybe inlined from another function).
#include "gfx/GMemory.h"
#include "gfx/GMatrix2D.h"
struct Data;
void __fastcall FUN_009CEB60(Data *p);
struct FUN_009CF450
{
    unsigned char unk0;
    unsigned char pad1[7];
    int unk8;
    int unkC;
    GMatrix2D matrix;
    FUN_009CF450 *Init(unsigned char *);
};
struct FUN_009CFA20
{
    int unk0;
    short unk4;
    int unk8;
    FUN_009CF450 *unkC;
    volatile short unk10;
    short pad12;
    float unk14;
    FUN_009CFA20 *Assign(FUN_009CFA20 *o);
};
// Copies the fields from another record, recreating the owned sub-record.
// From src/ThirdParty_Scaleform/0x009CFA20_FUN_009CFA20.cpp
// FUNCTION: 0x009CFA20
FUN_009CFA20 *FUN_009CFA20::Assign(FUN_009CFA20 *o)
{
    unk4 = o->unk4;
    unk8 = o->unk8;
    unk10 = o->unk10;
    FUN_009CF450 *old = unkC;
    unk14 = o->unk14;
    if (old)
    {
        FUN_009CEB60((Data *)old);
        GMemory::Free(old);
        unkC = 0;
    }
    if (o->unkC)
    {
        void *mem = GMemory::Alloc(0x28);
        unkC = mem ? ((FUN_009CF450 *)mem)->Init((unsigned char *)o->unkC) : 0;
    }
    return this;
}
