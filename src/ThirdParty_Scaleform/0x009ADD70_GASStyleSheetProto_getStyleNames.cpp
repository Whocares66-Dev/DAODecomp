#include <windows.h>
#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class GASStyleSheetProto {
public:
    static void getStyleNames(void*);
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface {};
class GASStyleSheetObject : public GASObject {};

struct RefData {
    unsigned size;
    int unk4;
    LONG refs;
    char text[1];
};

int** __fastcall FUN_0090F280(int**);
void __fastcall FUN_0090FC30(RefData**);

struct String {
    RefData* data;
    void FUN_0090F450(unsigned);
    void FUN_0090F880(const String*);
};

struct GASStringNode {
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

struct GASString { GASStringNode* node; };

struct GASStringManager {
    GASStringNode* FUN_009803E0(const char*, unsigned);
};

struct GASStringContext {
    int pad0[0x22c / 4];
    GASStringManager manager;
};

struct Movie {
    char pad0[0x18];
    GASString unk18;
    char pad1C[0x274];
    GASObject* constructor;

    __forceinline GASStringContext* GetStringContext() {
        return reinterpret_cast<GASStringContext*>(reinterpret_cast<char*>(this) + 0x10);
    }
};

struct Context {
    char pad0[0x78];
    Movie* movie;
};

struct GASArrayObject {
    int unk0, unk4;
    struct Dispatch {
        void* retain;
        void (__fastcall *release)(GASArrayObject*, int);
    } *unk8;
    void FUN_009B6F70(const GASValue*);
};

GASArrayObject* __fastcall FUN_0093ACF0(Context*, void*, GASObject*, const GASString&, int, int);

__forceinline GASArrayObject* MakeArray(Context* env, const GASString& name) {
    Movie* movie = reinterpret_cast<Movie*>(reinterpret_cast<unsigned&>(env->movie));
    GASObject* constructor = movie->constructor;
    return FUN_0093ACF0(env, constructor, constructor, name, 0, -1);
}

struct Value {
    unsigned char type;
    int data[3];
    void FUN_00984200(GASArrayObject*);
};

struct Args {
    int unk0;
    Value* result;
    GASObjectInterface* object;
    int padC[3];
    Context* env;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*, int, int);
};

struct Entry {
    int next;
    int kind;
    String name;
    int unkC, unk10;
};

struct Table {
    int unk0;
    unsigned limit;
    Entry entries[1];
};

struct Iterator;
struct StyleHash {
    Table* items;
    __declspec(noalias) Iterator* FUN_009ADD30(Iterator*);
};

struct Iterator {
    StyleHash* owner;
    unsigned index;
    __declspec(noalias) void FUN_009A9120();
};

struct StyleManager {
    StyleHash* GetStyles();
};

namespace GMemory { void __stdcall Free(void*); }

// FUNCTION: 0x009ADD70
void GASStyleSheetProto::getStyleNames(void* volatile self) {
    Args* args = static_cast<Args*>(self);
    if (!args->FUN_00982E20(0x1f)) {
        args->FUN_00982E40("StyleSheet", 0, 0);
        return;
    }

    GASObjectInterface* object = args->object;
    if (!object)
        return;
    GASStyleSheetObject* sheet = static_cast<GASStyleSheetObject*>(object);
    if (!sheet)
        return;

    Context* context = args->env;
    Movie* movie = context->movie;
    GASArrayObject* array = MakeArray(args->env, movie->unk18);
    Movie** currentMovie = &args->env->movie;
    String name;
    FUN_0090F280(reinterpret_cast<int**>(&name.data));

    StyleManager* styles = reinterpret_cast<StyleManager*>(reinterpret_cast<char*>(sheet) + 0x30);
    Iterator it;
    StyleHash* table = styles->GetStyles();
    table->FUN_009ADD30(&it);

    StyleHash* owner;
    unsigned index;
    while (styles->GetStyles(), (owner = it.owner) && owner->items &&
           (_ReadWriteBarrier(), (index = it.index) <= owner->items->limit)) {
        FUN_0090FC30(&name.data);
        if (owner->items->entries[index].kind == 1)
            name.FUN_0090F450('.');
        name.FUN_0090F880(&owner->items->entries[index].name);

        RefData* text = name.data;
        GASStringContext* strings = (*currentMovie)->GetStringContext();
        unsigned length = text->size & 0x7fffffff;
        GASStringNode* node = strings->manager.FUN_009803E0(text->text, length);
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
        args = static_cast<Args*>(self);
    }

    args->result->FUN_00984200(array);
    RefData* data = name.data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
        GMemory::Free(data);
    if (array)
        array->unk8->release(array, 0);
}
