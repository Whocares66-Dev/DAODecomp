#include "GFxResource.h"
#include <math.h>
#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>

class GFxButtonCharacter {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual char* vf16();
    char pad04[0x8b];
    char unk8F;
    char pad90[0x10];
    void*** unkA0;
    unsigned unkA4;
    int unkA8;
    int unkAC, unkB0, unkB4;
    void FUN_00970540();
};
// Clears state and updates each child before marking the associated object.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class __declspec(novtable) GFxCharacterDef : public GFxResource {
public:
    int field_0xc;
    int field_0x10;
    GFxCharacterDef() : field_0xc(0x40000) { _ReadWriteBarrier(); }
};
class GFxButtonCharacterDef : public GFxCharacterDef { public: virtual ~GFxButtonCharacterDef(); virtual UInt GetResourceTypeCode() const; int field_0x14; int field_0x18; int field_0x1c; int field_0x20; int field_0x24; int field_0x28; int field_0x2c; int field_0x30; GFxButtonCharacterDef(); };
// Initializes the button character definition and its resource base.

struct Rect { float a,b,c,d; };
struct Flags { char pad[7]; unsigned char flags, x, y, z, w; };
class FUN_009726A0_Class {
public:
 char pad[0x44]; unsigned width, margin;
 unsigned FUN_00972670(unsigned);
 bool FUN_009726A0(Rect*, unsigned, float, Flags*, float);
};
// Computes whether the scaled range fits the available width.

struct Entry { int value; int pad[6]; };
struct EntryArray { unsigned unk0; unsigned count; Entry entries[1]; };
struct EntryOwner { EntryArray* entries; };
struct Cursor {
 EntryOwner* owner; unsigned index;
 __forceinline bool valid() { return index <= owner->entries->count; }
 __forceinline void increment() { ++index; }
 __forceinline int value() { return owner->entries->entries[index].value; }
 void Advance();
};
// Advances past entries whose value is -2, bounded by the array count.

struct Node { int pad[508]; Node* next; };
struct Buffer { Node* head; int unk4; int unk8; int unkC; };
void __stdcall Free(void* ptr);

// Clears the buffer and frees its linked nodes.

struct Block { int pad0; Block* next; int pad8[0x9ec / 4 - 2]; Block* link; };
struct Pool { Block* first; Block* current; unsigned count; Block* freeList; void* Get(); };

struct Elem { int flag; int pad[6]; };
struct Data { int unk0; int count; Elem elems[1]; };
struct Holder { Data* data; };
void __stdcall GMemory_Free(void* ptr);

// Marks every element invalid, frees the array and clears the pointer.

struct Link { Link* next; Link* prev; };
struct Item { int pad[3]; Link* link; };
struct Owner { int pad[11]; Link head; void FUN_00972E00(Item* item); };

// Hash table lookup: walks the collision chain from slot `index`, returns the slot of the matching key or -1.
struct HashKey {
    unsigned int a;
    unsigned int b;
    __forceinline bool operator==(const HashKey& o) const { return a == o.a && b == o.b; }
    __forceinline unsigned int Hash() const { return (a >> 6) ^ b ^ a; }
};

struct HashEntry {
    unsigned int next;
    HashKey key;
    unsigned int pad[4];
};

struct HashTable {
    unsigned int unk0;
    unsigned int mask;
    HashEntry entries[1];
    __forceinline HashEntry* At(unsigned int i) { return &entries[i]; }
};

struct HashOwner {
    HashTable* table;
    unsigned int FUN_009737B0(const HashKey* key, unsigned int index);
};

struct FUN_00973DE0_Type {
    int unk00, unk04, unk08;
    int pad0c;
    int unk10, unk14; volatile int unk18, unk1c, unk20, unk24, unk28, unk2c;
    int pad30[3];
    unsigned char unk3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54, unk58;
    void FUN_009B0550();
    FUN_00973DE0_Type(int first, int count, int value);
};
// Forwards initialization after setting up range fields.

// From src/ThirdParty_Scaleform/0x00970540_FUN_00970540.cpp
// FUNCTION: 0x00970540
void GFxButtonCharacter::FUN_00970540() {
    unsigned count = unkA4;
    unsigned i = 0;
    unkAC = 0; unkB0 = 0; unkB4 = 0; unk8F = 0;
    if (i < count) do {
        void** child = unkA0[i];
        ((void (__thiscall *)(void**))((void**)child[0])[25])(child);
    } while (++i < count);
    vf16()[0x9ca] = 1;
}

// From src/ThirdParty_Scaleform/0x00972210_FUN_00972210.cpp
// FUNCTION: 0x00972210
GFxButtonCharacterDef::GFxButtonCharacterDef() : GFxCharacterDef(), field_0x14(0), field_0x18(0), field_0x1c(0), field_0x20(0), field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0) {}

// From src/ThirdParty_Scaleform/0x009726A0_FUN_009726A0.cpp
// FUNCTION: 0x009726A0
bool FUN_009726A0_Class::FUN_009726A0(Rect* r, unsigned n, float scale, Flags* f, float factor) {
 if (f->x || f->y || f->w) return true;
 unsigned v = (unsigned)(n * scale + 0.5);
 if (!(f->flags & 1)) v = FUN_00972670(v);
 float size = (float)v;
 float hi = (float)ceil((float)(r->d * size * 0.0009765625));
 float lo = (float)floor((float)(r->b * size * 0.0009765625));
 unsigned count = (unsigned)hi - (unsigned)lo + 1;
 return (float)count < (float)(width - margin * 2) * factor;
}

// From src/ThirdParty_Scaleform/0x009729C0_FUN_009729C0.cpp
// FUNCTION: 0x009729C0
void Cursor::Advance() {
 if (valid()) {
  increment();
  while (valid() && value() == -2) increment();
 }
}

// From src/ThirdParty_Scaleform/0x00972AB0_FUN_00972AB0.cpp
// FUNCTION: 0x00972AB0
void __fastcall FUN_00972AB0(Buffer* self) {
    Node* node = self->head;
    while (node) {
        Node* next = node->next;
        Free(node);
        node = next;
    }
    self->head = 0;
    self->unk4 = 0;
    self->unk8 = 0x7f;
    self->unkC = 0;
}

// From src/ThirdParty_Scaleform/0x00972BA0_FUN_00972BA0.cpp
// FUNCTION: 0x00972BA0
void* Pool::Get() {
    Block* p = freeList;
    if (p) { freeList = p->next; return p; }
    if (count < 0x7f) {
        void* result = (char*)current + count * 0x14;
        ++count;
        return result;
    }
    p = (Block*)GMemory::Alloc(0x9f0);
    p->link = 0;
    if (current) {
        Block* old = current;
        old->link = p;
        current = p;
        _ReadWriteBarrier();
        count = 1;
        return p;
    }
    first = p;
    current = p;
    count = 1;
    return p;
}

// From src/ThirdParty_Scaleform/0x00972C10_FUN_00972C10.cpp
// FUNCTION: 0x00972C10
void __fastcall FUN_00972C10(Holder* h)
{
    if (h->data) {
        unsigned c = h->data->count;
        for (unsigned i = 0; i <= c; i++) {
            if (h->data->elems[i].flag != -2)
                h->data->elems[i].flag = -2;
        }
        GMemory_Free(h->data);
        h->data = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00972E00_FUN_00972E00.cpp
// FUNCTION: 0x00972E00
void Owner::FUN_00972E00(Item* item) {
    Link* node = item->link;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    Link* sentinel = &head;
    node->next = sentinel->next;
    node->prev = sentinel;
    sentinel->next->prev = node;
    sentinel->next = node;
}

// From src/ThirdParty_Scaleform/0x009737B0_FUN_009737B0.cpp
// FUNCTION: 0x009737B0
unsigned int HashOwner::FUN_009737B0(const HashKey* key, unsigned int index)
{
    unsigned int cur = index;
    HashTable* t = table;
    HashEntry* e = t->At(index);
    if (e->next != 0xFFFFFFFE && (e->key.Hash() & t->mask) == index) {
        for (;;) {
            if ((e->key.Hash() & t->mask) == index && e->key == *key)
                return cur;
            cur = e->next;
            if (cur == 0xFFFFFFFF)
                break;
            e = t->At(cur);
        }
    }
    return 0xFFFFFFFF;
}

// From src/ThirdParty_Scaleform/0x00973DE0_FUN_00973DE0.cpp
// FUNCTION: 0x00973DE0
FUN_00973DE0_Type::FUN_00973DE0_Type(int first, int count, int value) {
    int minusOne = -1;    unk1c = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    _ReadWriteBarrier();
    unk18 = minusOne;
    unk20 = minusOne;
    unk3c = 0;
    unk14 = 0;
    unk10 = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4c = 0;
    unk50 = 0;
    unk54 = 0;
    unk58 = 0;
    unk00 = first;
    unk04 = first + count * 8;
    unk08 = value;
    FUN_009B0550();
}
