#include <intrin.h>
#include <string.h>
#include <new>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct Parser;
struct ParserState {
 char* current; char* next; char* end; int value; char flag;
 void FUN_00986310();
};
int __stdcall FUN_0090E7B0(char**);
struct Parser {
 int state; ParserState cursor;
 void FUN_00986F40();
 void FUN_00987050();
 void FUN_00987180(void*, void*);
 bool FUN_009889E0(void*, void*);
};
// Parses entries until a value or the end of the input.

typedef struct { void (__thiscall *AddRef)(void*); } RefInterface;
typedef struct { int unk0; int unk4; RefInterface* unk8; } RefObject;
typedef struct { int unk0; int unk4; } Pair;
typedef struct { Pair value; RefObject* unk8; } Entry;
typedef struct {
    Entry* data;
    unsigned size;
    void FUN_00986B80(unsigned);
    void FUN_00989790(unsigned, const Entry*);
} Array;
// Inserts an entry and retains its referenced object.

class Target {
public:
    void FUN_00989790(unsigned int a, void* b);
};

// Forwards its argument and the incremented value at +4 to the object at +0.
class Holder {
public:
    Target* target;
    unsigned int val;
    void FUN_00989B00(void* p);
};

struct Target_009898A0;
struct Ref_0098A030 {
    char pad0[8];
    struct Vtable { void* unk0; void (__fastcall *unk4)(Ref_0098A030*, int); } *unk8;
};
struct Entry_0098A030 { int pad0[3]; int unkC; };
struct Container_0098A030 { int unk0; unsigned unk4; };
struct Target_009898A0 {
    int pad0[3];
    Ref_0098A030* unkC;
    int pad10[3];
    Container_0098A030* unk1C;
    unsigned unk20;
    Entry_0098A030* FUN_00987770();
};
class Owner_009898A0 {
public:
    Target_009898A0* FUN_009898A0(Target_009898A0*, int);
    int FUN_0098A030(int);
};
// Returns the current entry's value and releases the temporary iterator.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GRefCountBaseImpl;
struct RefOps { void (__thiscall *addRef)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };

class GFxTextFormat : public GRefCountBaseImpl {};
struct Value { Value(const Value&); int next; unsigned bucket; GFxTextFormat* format; };
struct Table { unsigned count, mask; Value entries[1]; };
Value* __fastcall FUN_009869A0(Value*, void*, const Value*);
struct TableRef { Table* p; void FUN_00989BD0(unsigned); void FUN_0098AC40(GFxTextFormat* const*, unsigned); };
// Inserts a text format into the hash table, relocating a displaced entry when needed.

// From src/ThirdParty_Scaleform/0x009889E0_FUN_009889E0.cpp
// FUNCTION: 0x009889E0
bool Parser::FUN_009889E0(void* volatile a, void* b) {
 if (state == 1) return false;
 if (state == 8) FUN_00987050();
 bool result = false;
 if (state == 7) {
  ParserState* c = &cursor;
  do {
   if (c->current >= c->end) break;
   FUN_00987180(a,b);
   FUN_00986F40();
   if (c->current < c->end) {
    if (cursor.value == 0x3d) {
     char* next = c->next;
     c->current = next;
     if (c->flag && *next == '&') {
      c->FUN_00986310();
     } else {
      _ReadWriteBarrier();
      if (next < c->end) {
      c->value = FUN_0090E7B0(&c->next);
      }
     }
     FUN_00986F40();
     state = 8;
     result = true;
    } else FUN_00987050();
   }
   _ReadWriteBarrier();
  } while (state == 7);
 }
 if (cursor.current >= cursor.end) state = 1;
 return result;
}

// From src/ThirdParty_Scaleform/0x00989790_FUN_00989790.cpp
// FUNCTION: 0x00989790
void Array::FUN_00989790(unsigned index, const Entry* entry) {
    FUN_00986B80(size + 1);
    if (index < size - 1)
        memmove(data + index + 1, data + index, (size - index - 1) * sizeof(Entry));
    Entry* p = data + index;
    if (p) {
        int b = entry->value.unk4;
        int a = entry->value.unk0;
        p->value.unk0 = a;
        p->value.unk4 = b;
        RefObject* ref = entry->unk8;
        if (ref) ref->unk8->AddRef(ref);
        p->unk8 = entry->unk8;
    }
}

// From src/ThirdParty_Scaleform/0x00989B00_FUN_00989B00.cpp
// FUNCTION: 0x00989B00
void Holder::FUN_00989B00(void* p)
{
    target->FUN_00989790(val + 1, p);
}

// From src/ThirdParty_Scaleform/0x0098A030_FUN_0098A030.cpp
// FUNCTION: 0x0098A030
int Owner_009898A0::FUN_0098A030(int arg)
{
    Target_009898A0 tmp;
    FUN_009898A0(&tmp, arg);
    int result = 0;
    if (tmp.unk20 < tmp.unk1C->unk4) {
        int value = tmp.FUN_00987770()->unkC;
        if (value) result = value;
    }
    if (tmp.unkC) tmp.unkC->unk8->unk4(tmp.unkC, 0);
    return result;
}

// From src/ThirdParty_Scaleform/0x0098AC40_FUN_0098AC40.cpp
// FUNCTION: 0x0098AC40
void TableRef::FUN_0098AC40(GFxTextFormat* const* value, unsigned hash) {
    if (!p) FUN_00989BD0(8);
    else if (p->count * 5 > p->mask * 4 + 4) FUN_00989BD0(p->mask * 2 + 2);
    hash &= p->mask;
    ++p->count;
    Value* entry = &p->entries[hash];
    if (entry->next == -2) {
        entry->next = -1;
        if (*value) (*value)->AddRef();
        entry->format = *value; _ReadWriteBarrier(); entry->bucket = hash;
        return;
    }
    unsigned freeIndex = hash;
    do { freeIndex = (freeIndex + 1) & p->mask; } while (p->entries[freeIndex].next != -2);
    Value* freeEntry = &p->entries[freeIndex];
    unsigned oldBucket = entry->bucket;
    if (oldBucket == hash) {
        if (freeEntry) freeEntry->Value::Value(*entry);
        GFxTextFormat* v = *value;
        if (v) v->AddRef();
        if (entry->format) entry->format->Release();
        entry->format = v;
        entry->next = freeIndex;
        entry->bucket = hash;
    } else {
        Value* prev = &p->entries[oldBucket];
        while (prev->next != hash) prev = &p->entries[prev->next];
        if (freeEntry) freeEntry->Value::Value(*entry);
        prev->next = freeIndex;
        GFxTextFormat* v = *value;
        if (v) v->AddRef();
        if (entry->format) entry->format->Release();
        entry->format = v; _ReadWriteBarrier();
        entry->bucket = hash;
        entry->next = -1;
    }
}
