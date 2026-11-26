#include <windows.h>
#include <string.h>
#include <math.h>

class GMemory { public: static void __stdcall Free(void*); };
struct GStringData { unsigned length; int unk4; LONG refCount; unsigned char text[1]; };
struct Obj;
struct ObjVT { void (__fastcall *f0)(Obj*); void (__fastcall *f1)(Obj*, int); };
struct Obj { int unk0, unk4; ObjVT* vt; };
struct Args { GStringData** first; Obj** second; };
struct Target { GStringData* key; Obj* obj; void Assign(Args*);
    __forceinline Target(GStringData* k, Obj* o) : key(k) {
        InterlockedExchangeAdd(&key->refCount, 1);
        if (o) o->vt->f0(o);
        obj = o;
    } };
struct Value { int next; Target data; Value(const Value&); __forceinline Value(int n, GStringData* k, Obj* o) : next(n), data(k, o) {} };
struct Table { unsigned count, mask; Value entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashTable { Table* table; void FUN_00926F50(unsigned); void FUN_00928310(Args*, unsigned); };
// Inserts an entry into a chained hash table.

struct RefObj { void* unk0; void* unk4; RefObj* unk8; int unkC; void FUN_009802B0(); };
void __fastcall FUN_009808A0(int*);
struct Store { RefObj* FUN_00980310(const char*, unsigned, int); };
struct Context { char pad[0x10]; char inner[0x22c]; Store store; };
struct ContextOwner { Context* context; unsigned char unk4; bool FUN_0092A6D0(RefObj**, const char*); };
__forceinline RefObj* lookup(char* base, const char* text) { return ((Store*)(base + 0x22c))->FUN_00980310(text, strlen(text), 0); }
// Compares an interned string with an existing string, optionally ignoring case.

// Returns the byte at +0x131 scaled by 1/16 as a float.
class ScaleformStandIn {
public:
    int pad0[0x4C];          // +0x000 .. +0x12F
    unsigned char pad1;      // +0x130
    unsigned char byte131;   // +0x131
    float Scaled();
};

struct Object { int pad[0x4D]; unsigned char value; };

// Sets or clears bit 0x20 of the flag byte at +0x133.
class GFxUnnamed {
public:
    char pad0[0x133];
    unsigned char flags133;
    void SetFlag20(bool on);
};

struct FUN_0092A860
{
    int pad0[0x4c];
    unsigned char pad130[3];
    unsigned char unk133;
    void Update(unsigned value);
};

// Update the high bit at object offset 0x133 based on the argument.

struct ScaleformObject {
    struct Target { void Refresh(); };
    int pad[0x48];
    Target target;
    int pad124[5];
    short angle;
    void SetAngle(float angle);
};

struct Inner { void Update(); };
struct S { int pad[0x120 / 4]; Inner inner; char pad2[0x18]; short value; void FUN(float x); };

// From src/ThirdParty_Scaleform/0x00928310_FUN_00928310.cpp
// FUNCTION: 0x00928310
void HashTable::FUN_00928310(Args* args, unsigned hash) {
    struct Locals { Value* entry; unsigned mask; } local;
    *(volatile unsigned*)&local.mask = 0;
    if (!table) FUN_00926F50(8);
    else if (table->count * 5 > (table->mask + 1) * 4) FUN_00926F50((table->mask + 1) * 2);
    Table* t = (Table* volatile&)table;
    unsigned index = (volatile unsigned&)hash; index &= t->mask;
    ++t->count;
    local.entry = &table->entries[index];
    if (local.entry->next == -2) {
        GStringData* key = *args->first;
        InterlockedExchangeAdd(&key->refCount, 1);
        Obj** h = args->second;
        if (*h) (*h)->vt->f0(*h);
        Obj* obj = *h;
        local.entry->Value::Value(-1, key, obj);
        if (obj) obj->vt->f1(obj, 0);
        if (InterlockedExchangeAdd(&key->refCount, -1) - 1 == 0) GMemory::Free(key);
    } else {
        unsigned empty = index;
        local.mask = table->mask; unsigned mask = local.mask;
        do { empty = (empty + 1) & mask; } while (table->entries[empty].next != -2);
        Value* dest = &table->entries[empty];
        Target* data = &local.entry->data;
        GStringData* key = data->key;
        unsigned length = key->length & 0x7fffffff;
        const unsigned char* __restrict text = key->text;
        if ((FUN_0090F100(text, length, 0x1505) & local.mask) == index) {
            if (dest) dest->Value::Value(*local.entry);
            data->Assign(args);
            local.entry->next = empty;
        } else {
            unsigned mask2 = table->mask;
            key = data->key;
            length = key->length & 0x7fffffff;
            text = key->text;
            unsigned home = FUN_0090F100(text, length, 0x1505) & mask2;
            Value* prev = &table->entries[home];
            while (prev->next != index) prev = &table->entries[prev->next];
            if (dest) dest->Value::Value(*local.entry);
            prev->next = empty;
            data->Assign(args);
            local.entry->next = -1;
        }
    }
}

// From src/ThirdParty_Scaleform/0x0092A6D0_FUN_0092A6D0.cpp
// FUNCTION: 0x0092A6D0
bool ContextOwner::FUN_0092A6D0(RefObj** value, const char* text) {
    bool sensitive = unk4 > 6;
    RefObj* p = lookup(context->inner, text);
    ++p->unkC;
    bool result;
    if (sensitive) result = p == *value;
    else {
        if (!p->unk8) FUN_009808A0((int*)p);
        if (!(*value)->unk8) FUN_009808A0((int*)*value);
        result = p->unk8 == (*value)->unk8;
    }
    if (--p->unkC == 0) p->FUN_009802B0();
    return result;
}

// From src/ThirdParty_Scaleform/0x0092A760_FUN_0092A760.cpp
// FUNCTION: 0x0092A760
float __fastcall FUN_0092A760(unsigned char* param_1)
{
    return param_1[0x130] * 0.0625;
}

// From src/ThirdParty_Scaleform/0x0092A780_FUN_0092A780.cpp
// FUNCTION: 0x0092A780
float ScaleformStandIn::Scaled()
{
    float f = (float)byte131;
    return f * 0.0625;
}

// From src/ThirdParty_Scaleform/0x0092A7C0_FUN_0092A7C0.cpp
// FUNCTION: 0x0092A7C0
float __fastcall FUN_0092A7C0(Object* object)
{
    return (float)object->value * 0.0625f;
}

// From src/ThirdParty_Scaleform/0x0092A820_FUN_0092A820.cpp
// FUNCTION: 0x0092A820
void GFxUnnamed::SetFlag20(bool on)
{
    if (on) {
        flags133 |= 0x20;
        return;
    }
    flags133 &= 0xdf;
}

// From src/ThirdParty_Scaleform/0x0092A860_FUN_0092A860.cpp
// FUNCTION: 0x0092A860
void FUN_0092A860::Update(unsigned value)
{
    if (value > 1)
        unk133 |= 0x80;
    else
        unk133 &= 0x7f;
}

// From src/ThirdParty_Scaleform/0x0092A880_FUN_0092A880.cpp
// FUNCTION: 0x0092A880
void ScaleformObject::SetAngle(float angle)
{
    float wrapped = (float)fmod((double)angle, 360.0);
    int scaled = (int)(wrapped * 10.0);
    this->angle = (short)scaled;
    target.Refresh();
}

// From src/ThirdParty_Scaleform/0x0092A8C0_FUN_0092A8C0.cpp
// FUNCTION: 0x0092A8C0
float __fastcall FUN_0092A8C0(void* param_1)
{
    return (float)*(short*)((char*)param_1 + 0x138) / 10.0f;
}

// From src/ThirdParty_Scaleform/0x0092A8E0_FUN_0092A8E0.cpp
// FUNCTION: 0x0092A8E0
void S::FUN(float x) {
    value = (short)(x * 20.0f);
    inner.Update();
}
