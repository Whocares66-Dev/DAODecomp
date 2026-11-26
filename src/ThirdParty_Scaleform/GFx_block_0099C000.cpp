#include <string.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

__forceinline void* operator new(unsigned, void* p) {
    return p;
}

struct SharedData {
    int unk0, unk4, unk8, refs;
    unsigned hash;
};

struct Payload {
    unsigned char unk0, unk1;
    unsigned short unk2;
    unsigned unk4, unk8, unkC;

    void FUN_00982A50(const Payload&);

    __forceinline Payload(const Payload& other) {
        FUN_00982A50(other);
        unk1 = other.unk1;
    }
};

struct Ptr {
    SharedData* p;

    __forceinline Ptr(const Ptr& other) : p(other.p) {
        ++p->refs;
        _ReadWriteBarrier();
    }
};

struct Value {
    Ptr ref;
    Payload payload;

    Value& operator=(const Value&);
    __forceinline Value(const Value& other) : ref(other.ref), payload(other.payload) {}
};

struct Obj {
    unsigned next;
    Value value;

    Obj(const Obj&);
    __forceinline Obj(const Value& v) : next(-1), value(v) {}
};

struct Table {
    unsigned count, mask;
    Obj entries[1];
};

struct Hash {
    Table* table;

    void FUN_0099BD00(unsigned);
    void FUN_0099C120(const Value&, volatile unsigned);
};

// Inserts a value into its hash bucket and repairs the chain if an entry is displaced.

struct HNode { int pad[4]; unsigned hash; };
struct Output { void FUN_00983480(const unsigned char* data); };
struct HashSet {
    void* table;
    unsigned FindIndex(HNode* const* key, unsigned index);
    bool FUN_0099C240(HNode* const* key, Output* out);
};
struct EntryRecord { int pad0; unsigned char data[20]; };
// Looks up a hashed entry and optionally copies its value to the output.

// Hash-set lookup: computes the key's hash on demand, finds its entry and returns the address of the entry's value, or 0.

struct HashKeyObj {
    int pad0[2];
    int flag8;        // +0x08: hash not yet computed when 0
    int pad1;
    unsigned hash;    // +0x10
    void FUN_009808A0();   // computes the hash (called with this = the key)
};

struct HashSetEntry {
    int pad0;
    void* value;      // +0x04
    int pad1[7];      // entries are 36 bytes
};

struct HashSetBlock {
    int pad0;
    __forceinline unsigned MaskHash(HashKeyObj** key) { return (*key)->hash & mask; }
    unsigned mask;    // +0x04
    int pad1;
};

struct HashSetT {
    HashSetBlock* table;  // +0x00
    int FUN_0099BAE0(void* const& key, unsigned hash);
    void* FUN_0099C900(HashKeyObj** key);
};

struct GASValue {
    unsigned char type;
    unsigned char b;
    int pad4;
    double d;
    GASValue() : type(0), b(0) {}
    void FUN_00983360();
};

struct GASMemberPair {
    void* name;
    GASValue* value;
};

struct GASObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool FindMember(void* a, void* b, GASValue* out);
    char pad[4];
    struct Table { void FUN_0099C9C0(GASMemberPair* p); } tbl;
    bool Set(void* a, void* b, unsigned char flag);
};

// Looks up a member through virtual slot 7, then stores it in the table at +8.

struct Node { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual char* f14(); char pad[0x18]; unsigned unk1C; };
struct Container { char pad[0xc]; Node* unkC; };
struct Text { unsigned flags; int pad[2]; char text[1]; };
struct Data { char pad[8]; unsigned unk8; Text* unkC; char pad10[4]; Container* unk14; };
struct Arg { char* text; unsigned flags; };
int __stdcall FUN_0090F000(char*, char*);
struct Wrapper { Data* data; int FUN_0099DF80(Arg*); };
// Compares the requested flags and text with the wrapped data.

struct ScaleformObject {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(); virtual const unsigned char* f38();
    int pad04[6]; unsigned unk1C;
};
struct ScaleformOwner { int pad0[3]; ScaleformObject* unk0C; };
struct ScaleformString { unsigned flags; int pad04[2]; unsigned char text[1]; };
struct ScaleformKey { int pad0[2]; unsigned unk08; ScaleformString* unk0C; int unk10; ScaleformOwner* unk14; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
// Hashes the key text and combines its flags with the owner's flags.

struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
struct State { char pad0[0x14]; Ref* unk14; Ref* unk18; Ref* unk1C; Ref* unk20; };
// Updates four references and returns a mask of changes to the last three.

struct HashItem { const char* text; unsigned flags; };
class HashTable {
public:
    struct Data { unsigned unk0; unsigned mask; };
    Data* table;
    int FUN_0099EAD0(HashItem* item, unsigned value);
    int FUN_0099EB30(HashItem* item);
};
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
// Looks up a string item using a seeded hash and masked hash value.

__forceinline unsigned Scan(int* p) {
    unsigned limit=p[1], n=0;
    int* q=p+2;
    do { if (*q != -2) break; ++n; q+=3; } while(n<=limit);
    return n;
}
struct FUN_0099EE00 { int* items; int* Function(int* out); };
// Finds the first occupied 12-byte entry and returns its owner and index.

struct Temp { unsigned unk0; unsigned FUN_0099E000(unsigned value); };
struct Owner {
    void FUN_0099F3F0(unsigned* param, unsigned value);
    void FUN_0099F4F0(unsigned* param);
};

// From src/ThirdParty_Scaleform/0x0099C120_FUN_0099C120.cpp
// FUNCTION: 0x0099C120
void Hash::FUN_0099C120(const Value& value, volatile unsigned hash) {
    if (!table) {
        FUN_0099BD00(8);
    } else if (table->count * 5 > table->mask * 4 + 4) {
        FUN_0099BD00(table->mask * 2 + 2);
    }

    Table* initial = *(Table* volatile*)&table;
    unsigned index = hash;
    index &= initial->mask;
    ++initial->count;

    Table* t = table;
    Obj* entry = &t->entries[index];
    if (entry->next == -2) {
        new (entry) Obj(value);
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);

    Obj* freeEntry = &t->entries[freeIndex];
    unsigned home = entry->value.ref.p->hash & t->mask;
    if (home == index) {
        new (freeEntry) Obj(*entry);
        entry->value = value;
        entry->next = freeIndex;
    } else {
        Obj* prev = &t->entries[entry->value.ref.p->hash & t->mask];
        while (prev->next != index) {
            prev = &t->entries[prev->next];
        }
        new (freeEntry) Obj(*entry);
        prev->next = freeIndex;
        entry->value = value;
        entry->next = -1;
    }
}

// From src/ThirdParty_Scaleform/0x0099C240_FUN_0099C240.cpp
// FUNCTION: 0x0099C240
bool HashSet::FUN_0099C240(HNode* const* key, Output* out)
{
    void* entries = table;
    if (entries != 0) {
        
        int found = FindIndex(key, (*key)->hash & *(unsigned*)((char*)entries + 4));
        if (found >= 0) {
            EntryRecord* record = (EntryRecord*)((char*)entries + 12 + found * 24);
            if (record == 0) return false;
            if (out != 0) {
                const unsigned char* data = record->data;
                out->FUN_00983480(data);
                ((unsigned char*)out)[1] = data[1];
            }
            return true;
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0099C900_FUN_0099C900.cpp
// FUNCTION: 0x0099C900
void* HashSetT::FUN_0099C900(HashKeyObj** key) {
    void* k;
    HashKeyObj* obj = *key;
    if ((obj->flag8 == 0) ? (k = key, true) : (k = key, false))
        obj->FUN_009808A0();
    HashSetBlock* blk = table;
    if (blk != 0) {
        int idx = FUN_0099BAE0(k, blk->MaskHash(key));
        if (idx >= 0) {
            HashSetEntry* e = (HashSetEntry*)((char*)table + 0xc) + idx;
            if (e != 0)
                return &e->value;
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0099D290_FUN_0099D290.cpp
// FUNCTION: 0x0099D290
bool GASObject::Set(void* a, void* b, unsigned char flag)
{
    GASValue v;
    if (FindMember(a, b, &v)) {
        v.b = flag;
        GASMemberPair p;
        p.name = b;
        p.value = &v;
        tbl.FUN_0099C9C0(&p);
        if (v.type >= 5) v.FUN_00983360();
        return true;
    }
    if (v.type >= 5) v.FUN_00983360();
    return false;
}

// From src/ThirdParty_Scaleform/0x0099DF80_FUN_0099DF80.cpp
// FUNCTION: 0x0099DF80
int Wrapper::FUN_0099DF80(Arg* arg) {
 Data* p = data;
 unsigned flags = arg->flags;
 if (((((flags & 0x300) ? 0x300 : 0) | (flags & 0x10) | 3) & (p->unk14->unkC->unk1C | p->unk8)) == (flags & 0x313)) {
  char* text;
  if ((p->unkC->flags & 0x7fffffff) == 0) text = p->unk14->unkC->f14();
  else text = p->unkC->text;
  if (FUN_0090F000(text, arg->text) == 0) return 1;
 }
 return 0;
}

// From src/ThirdParty_Scaleform/0x0099E000_FUN_0099E000.cpp
// FUNCTION: 0x0099E000
unsigned __stdcall FUN_0099E000(ScaleformKey* key) {
    const unsigned char* text;
    if ((key->unk0C->flags & 0x7fffffff) == 0)
        text = key->unk14->unk0C->f38();
    else
        text = key->unk0C->text;
    unsigned bits = key->unk08;
    unsigned flags = key->unk14->unk0C->unk1C;
    bits = (bits | flags) & 3;
    return FUN_0090F100(text, strlen((const char*)text), 0x1505) ^ ((flags | bits) & 3);
}

// From src/ThirdParty_Scaleform/0x0099E0F0_FUN_0099E0F0.cpp
// FUNCTION: 0x0099E0F0
unsigned char __fastcall FUN_0099E0F0(State* self, int, Ref* a, Ref* b, Ref* c, Ref* d) {
    unsigned char result = 0;
    if (self->unk14 != a) { if (a) a->unk8->add(a); if (self->unk14) self->unk14->unk8->release(self->unk14, 0); self->unk14 = a; }
    if (self->unk18 != b) { result = 1; if (b) b->unk8->add(b); if (self->unk18) self->unk18->unk8->release(self->unk18, 0); self->unk18 = b; }
    if (self->unk1C != c) { result |= 2; if (c) c->unk8->add(c); if (self->unk1C) self->unk1C->unk8->release(self->unk1C, 0); self->unk1C = c; }
    if (self->unk20 != d) { result |= 3; if (d) d->unk8->add(d); if (self->unk20) self->unk20->unk8->release(self->unk20, 0); self->unk20 = d; }
    return result;
}

// From src/ThirdParty_Scaleform/0x0099E950_FUN_0099E950.cpp
// FUNCTION: 0x0099E950
int* __fastcall FUN_0099E950(int* param) {
    int** value = (int**)((char*)param + 0x20);
    ++**value;
    return *value;
}

// From src/ThirdParty_Scaleform/0x0099EB30_FUN_0099EB30.cpp
// FUNCTION: 0x0099EB30
int HashTable::FUN_0099EB30(HashItem* item) {
    if (table == 0) return -1;
    const char* text = item->text;
    unsigned length = (unsigned)strlen(text);
    unsigned flags = item->flags;
    unsigned hash = FUN_0090F100((const unsigned char*)text, length, 0x1505);
    return FUN_0099EAD0(item, ((flags & 3) ^ hash) & table->mask);
}

// From src/ThirdParty_Scaleform/0x0099EE00_FUN_0099EE00.cpp
// FUNCTION: 0x0099EE00
int* FUN_0099EE00::Function(int* out) {
    int* p = items;
    FUN_0099EE00* owner;
    unsigned n;
    if (!p) { owner=0; n=0; }
    else {
        n=Scan(p);
        owner=this;
    }
    out[1]=n; out[0]=(int)owner; return out;
}

// From src/ThirdParty_Scaleform/0x0099F4F0_FUN_0099F4F0.cpp
// FUNCTION: 0x0099F4F0
void Owner::FUN_0099F4F0(unsigned* param) {
    Temp temp;
    unsigned value = temp.FUN_0099E000(*param);
    FUN_0099F3F0(param, value);
}
