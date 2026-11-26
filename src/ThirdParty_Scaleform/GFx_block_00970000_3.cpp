#include "gfx/GRefCount.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include <math.h>

struct ButtonRecord { char pad[0x44]; unsigned char flags; char pad2[3]; };
struct ButtonData { char pad[0x14]; ButtonRecord* records; unsigned count; };
class GFxButtonCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(int, float);
 char pad[0x94]; ButtonData* unk98; char pad9c[4]; GFxButtonCharacter** unkA0; char padA4[0x10]; int unkB4;
 void FUN_0097DD20();
 void FUN_009705A0(int, float);
};
// Advances eligible button children for the current state.

class GFxButtonCharacterDef;
struct Array14 { void* data; int a, b; void FUN_0096F3B0(int); ~Array14() throw() { FUN_0096F3B0(0); if (data) GMemory::Free(data); } };
struct Array20 { void* data; int a, b; void FUN_0096F930(int); ~Array20() throw() { FUN_0096F930(0); if (data) GMemory::Free(data); } };
struct Item { void FUN_0096FA10(); };
class GFxButtonCharacterDef : public GFxResource { public: char pad[0x8]; Array14 a; Array20 b; Item* item; void* unk30; virtual ~GFxButtonCharacterDef() throw(); virtual UInt GetResourceTypeCode() const; };
// Destroys button data and its owned arrays.

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[4]; };
class GASButtonObject { public: int pad[4]; int vfunction13(int*, int*, char*, char*); };
class GASEnvironment;
extern int DAT_00B4DB6C;
struct Val { unsigned char t; unsigned char p1, p2, p3; unsigned char b; int x, y; void FUN_00983360(); };
class GASButtonProto : public GASPrototype<GASButtonObject, GASEnvironment>, public GASButtonObject {
public:
    static int vftable;
    static int vftable_at_10;
    GASButtonProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

struct Node { Node* next; Node* prev; int unk8; Node* link; };
struct Guard { bool Check(Node*); };
struct Owner { int pad[470]; Node sentinel; bool Move(Guard*, Node*); };

// Tests the node before moving its link into this object's list.

struct Key {
    unsigned a, b;
};

struct Value {
    unsigned a, b, c, d;
};

struct KeyValue {
    Key key;
    Value value;
};

struct Entry {
    int next;
    KeyValue pair;
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

struct HashTable {
    Table* table;
    void FUN_009733C0(unsigned size);
    void FUN_00973AA0(const KeyValue& pair, unsigned hash);
};

void __fastcall FUN_00972C10(HashTable*);

__forceinline unsigned GetHash(const Key& key)
{
    return (key.a >> 6) ^ key.b ^ key.a;
}

// Resizes the hash table and reinserts each occupied key-value pair.

// From src/ThirdParty_Scaleform/0x009705A0_FUN_009705A0.cpp
// FUNCTION: 0x009705A0
void GFxButtonCharacter::FUN_009705A0(int arg, float time) {
 FUN_0097DD20();
 for (unsigned i = 0; i < unk98->count; ++i) {
  GFxButtonCharacter* child = unkA0[i];
  ButtonRecord* rec = &unk98->records[i];
  if (child) {
   if (unkB4 == 0) { if (rec->flags & 8) goto invoke; }
   else if (unkB4 == 1) { if (rec->flags & 2) goto invoke; }
   else if (unkB4 == 2) { if (rec->flags & 4) goto invoke; }
   continue;
 invoke: child->v26(arg, time);
  }
 }
}

// From src/ThirdParty_Scaleform/0x00972260_FUN_00972260.cpp
// FUNCTION: 0x00972260
GFxButtonCharacterDef::~GFxButtonCharacterDef() throw() { Item* p = item; if (p) { p->FUN_0096FA10(); GMemory::Free(p); } GMemory::Free(unk30); }

// From src/ThirdParty_Scaleform/0x009722C0_FUN_009722C0.cpp
// FUNCTION: 0x009722C0
GASButtonProto::GASButtonProto(int* a, int b, int c)
    : GASPrototype<GASButtonObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASButtonProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASButtonProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B4DB6C, b);
    *(char*)&c = 3;
    Val v;
    v.t = 2;
    v.b = 1;
    vfunction13(a, (int*)(*a + 0x1d4), (char*)&v, (char*)&c);
    if (v.t >= 5) v.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x00972E30_FUN_00972E30.cpp
// FUNCTION: 0x00972E30
bool Owner::Move(Guard* guard, Node* node) {
    if (guard->Check(node)) {
        Node* p = node->link;
        Node* head = &sentinel;
        p->next->prev = p->prev;
        p->prev->next = p->next;
        p->next = head->next;
        p->prev = head;
        head->next->prev = p;
        head->next = p;
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009733C0_FUN_009733C0.cpp
// FUNCTION: 0x009733C0
void HashTable::FUN_009733C0(unsigned size)
{
    if (size <= 0) {
        FUN_00972C10(this);
        return;
    }

    unsigned capacity;
    if (size < 8) {
        capacity = 8;
    } else {
        float exponent = (float)log((float)(size - 1));
        exponent = (float)(exponent / 0.6931471824645996);
        exponent = (float)(exponent + 1.0);
        capacity = 1u << (unsigned)exponent;
    }

    HashTable replacement;
    replacement.table = 0;
    replacement.table = (Table*)GMemory::Alloc(8 + capacity * sizeof(Entry));
    replacement.table->count = 0;
    replacement.table->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
        replacement.table->entries[i].next = -2;

    if (table) {
        unsigned mask = table->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &table->entries[i];
            if (entry->next != -2) {
                replacement.FUN_00973AA0(entry->pair, GetHash(entry->pair.key));
                entry->next = -2;
            }
        }
        GMemory::Free(table);
    }
    table = replacement.table;
}
