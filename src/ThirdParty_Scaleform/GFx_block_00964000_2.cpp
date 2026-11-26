
typedef void (__thiscall *FirstCallback)(void*);
typedef void (__fastcall *SecondCallback)(void*, int);
extern unsigned char __cdecl FUN_0093DC70(int, int, void*, void*, int, int);

struct Result {
    Result* Init(int** param_1);
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct FUN_00964E30_this {
    int pad0[0x13c / 4];
    int* unk13C;
    int pad140[(0x1c4 - 0x140) / 4];
    Result* result;
    void FUN_00964E30(float value);
};
// Lazily creates a result, stores the supplied value, and points its data field at that value.

struct LookupData {
    int FUN_0094E080(int key);
};

struct Target {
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
};

struct GFxSprite {
    char pad0[0x24];
    Target* target;
    char pad1[0x9c - 0x28];
    LookupData* lookup;
    char pad2[0x1c8 - 0xa0];
    unsigned char flags;
    void vfunction22();
};

// Forwards to the target's virtual (slot 21) unless flags say otherwise.

struct Context {
    char pad0[0x8c];
    unsigned short flags;
    char pad8e[0x12a];
    void* unk1B8;
    int FUN_00965460();
    void FUN_009665D0(void*);
    void FUN_00965490(void* value);
};

struct FUN_00965B00_State { unsigned char pad[0x38]; unsigned char unk38; unsigned char unk39; };

struct ScaleformValue {
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
};
struct ScaleformTarget {
    char unk0;
    void FUN_00983360();
    void FUN_00984200(void*);
};
struct ScaleformArgs {
    int unk0;
    ScaleformTarget* unk4;
    ScaleformValue* unk8;
};
// Updates the destination from a type 11 value, or clears it.

typedef struct {
    char pad0[0x10];
    int unk10;
    char pad14[4];
    char unk18;
} EntryLayout;
typedef int (__thiscall *Query)(void*);
typedef struct { Query* vtable; } InterfaceLayout;
typedef struct {
    char pad0[0x98];
    InterfaceLayout* unk98;
    char pad9C[0x110];
    EntryLayout* unk1AC;
} ObjectLayout;
// Returns the cached value when available, otherwise queries the interface.

struct FUN_00965DE0_Context;
struct Callback { virtual void unused(); virtual void invoke(FUN_00965DE0_Context*); };
struct Collection { Callback** items; unsigned count; };
struct Provider {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void f8(); virtual void f9(); virtual void f10();
 virtual bool get(Collection*, int);
};
struct Hooks { void (__fastcall *begin)(FUN_00965DE0_Context*); void (__fastcall *end)(FUN_00965DE0_Context*, int); };
struct FUN_00965DE0_Context {
 int pad0[2]; Hooks* hooks; int padC[35]; Provider* provider; int pad9C[7]; char* flags;
 void FUN_00965DE0(int);
};
// Invokes callbacks for an unprocessed index and marks it processed.

struct Pair { int a; int b; };
struct Item {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual Pair* GetPair(Pair* out);
};
struct ItemList { Item** data; int count; };
struct Source {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void GetItems(ItemList* out, int index);
};
struct Holder {
    char pad[0x98];
    Source* source;
    // Searches backwards through the source's groups for the item whose pair equals (a, b).
    Item* FUN_00965F90(int* index, int a, int b);
};

// Searches backwards through groups for an item whose returned pair equals (a, b).

// Forwards two constructor arguments into the InitVisitor fields.
class InitVisitor {
public:
    virtual ~InitVisitor();
    int field_4;
    int field_8;
    InitVisitor(int first, int second);
};

struct Block { int words[8]; };
struct Ref { int unk0[2]; void (__thiscall **unk8)(Ref*); };
typedef struct {
    Block unk0;
    float unk20, unk24, unk28, unk2c, unk30, unk34;
    int unk38;
    float unk3c;
    int unk40, unk44;
    short unk48;
    char unk4a, unk4b;
    Ref* unk4c;
    void* FUN_00966170(const void* source);
} Data;
__forceinline void retain(Ref* p) { if (p) p->unk8[0](p); }
// Copies the fields and retains the referenced object.

// From src/ThirdParty_Scaleform/0x00964E30_FUN_00964E30.cpp
// FUNCTION: 0x00964E30
void FUN_00964E30_this::FUN_00964E30(float value) {
    if (result == 0) {
        Result* p = (Result*)GMemory::Alloc(0x14);
        result = p != 0 ? p->Init(&unk13C) : 0;
    }
    *(float*)((char*)result + 4) = value;
    *((unsigned char*)result + 0x10) |= 2;
    *(void**)((char*)result + 0xc) = (char*)result + 4;
}

// From src/ThirdParty_Scaleform/0x00964F00_FUN_00964F00.cpp
// FUNCTION: 0x00964F00
void GFxSprite::vfunction22()
{
    Target* t = target;
    if (t) {
        unsigned char f = flags;
        if (!(f & 0x10) || !(f & 0x20)) {
            if (f & 4)
                lookup->FUN_0094E080(0);
            else
                t->v21();
        }
    }
}

// From src/ThirdParty_Scaleform/0x00965490_FUN_00965490.cpp
// FUNCTION: 0x00965490
void Context::FUN_00965490(void* value)
{
    if (FUN_00965460()) {
        FUN_009665D0(0);
    }
    unk1B8 = value;
    if (value) {
        flags |= 0x8000;
    } else {
        flags &= 0x7fff;
    }
}

// From src/ThirdParty_Scaleform/0x00965B00_FUN_00965B00.cpp
// FUNCTION: 0x00965B00
void __fastcall FUN_00965B00(FUN_00965B00_State* p)
{
    p->unk39 = 0;
    p->unk38 = 0;
}

// From src/ThirdParty_Scaleform/0x00965C20_FUN_00965C20.cpp
// FUNCTION: 0x00965C20
void FUN_00965C20(ScaleformArgs* args) {
    if (args->unk8 && args->unk8->vf08() == 11) {
        args->unk4->FUN_00984200(args->unk8 ? (char*)args->unk8 - 16 : 0);
    } else {
        ScaleformTarget* target = args->unk4;
        target->FUN_00983360();
        target->unk0 = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00965D30_FUN_00965D30.cpp
// FUNCTION: 0x00965D30
int __fastcall FUN_00965D30(ObjectLayout* self) {
    EntryLayout* entry = self->unk1AC;
    if (entry && !entry->unk18)
        return entry->unk10;
    return self->unk98->vtable[9](self->unk98);
}

// From src/ThirdParty_Scaleform/0x00965DE0_FUN_00965DE0.cpp
// FUNCTION: 0x00965DE0
void FUN_00965DE0_Context::FUN_00965DE0(int index) {
 if (!flags[index]) {
  hooks->begin(this);
  Collection list = {0, 0};
  if (provider->get(&list, index) && list.count > 0) {
   for (unsigned i = 0; i < list.count; ++i) list.items[i]->invoke(this);
   flags[index] = 1;
  }
  hooks->end(this, 0);
 }
}

// From src/ThirdParty_Scaleform/0x00965F90_FUN_00965F90.cpp
// FUNCTION: 0x00965F90
Item* Holder::FUN_00965F90(int* index, int a, int b)
{
    int i = *index - 1;
    if (i < 0) goto missing;
outer: {
        ItemList list;
        source->GetItems(&list, i);
        int j = list.count - 1;
        if (j >= 0) {
            do {
                Item* it = list.data[j];
                Pair tmp;
                Pair* p = it->GetPair(&tmp);
                if (p->b == b && p->a == a) {
                    *index = i;
                    return it;
                }
            } while (--j >= 0);
        }
        if (--i >= 0) goto outer;
    }
missing:
    *index = i;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00966150_FUN_00966150.cpp
// FUNCTION: 0x00966150
InitVisitor::InitVisitor(int first, int second)
{
    field_4 = first;
    field_8 = second;
}

// From src/ThirdParty_Scaleform/0x00966170_FUN_00966170.cpp
// FUNCTION: 0x00966170
void* Data::FUN_00966170(const void* source) {
    const Data* src = (const Data*)source;
    Data* self = this;
    self->unk0 = src->unk0;
    self->unk20 = src->unk20; self->unk24 = src->unk24;
    self->unk28 = src->unk28; self->unk2c = src->unk2c;
    self->unk30 = src->unk30; self->unk34 = src->unk34;
    self->unk38 = src->unk38; self->unk3c = src->unk3c;
    self->unk40 = src->unk40; self->unk44 = src->unk44;
    self->unk48 = src->unk48; self->unk4a = src->unk4a; self->unk4b = src->unk4b;
    retain(src->unk4c);
    self->unk4c = src->unk4c;
    return self;
}

// From src/ThirdParty_Scaleform/0x00966570_FUN_00966570.cpp
// FUNCTION: 0x00966570
unsigned char __fastcall FUN_00966570(char* obj, int, int a, int b, int c, int d) {
    void* p;
    if (obj) { (**(FirstCallback**)(obj + 8))(obj); p = obj + 0x6c; } else { p = 0; }
    unsigned char result = FUN_0093DC70(a, b, p, obj + 0xc4, c, d);
    if (obj) (*(SecondCallback**)(obj + 8))[1](obj, 0);
    return result;
}
