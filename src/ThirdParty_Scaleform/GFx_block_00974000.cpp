#include "TwoDimArrayCache/Entry.h"  // verified class header (tools/adopt.py)
#include <intrin.h>

struct EntryArray { int unk0; unsigned count; };
struct EntryOwner { EntryArray* entries; int arg0; unsigned count; char padC[16]; int unk1C; };
struct Cursor { EntryOwner* owner; unsigned index;
 __forceinline Cursor(EntryOwner* o) { if (!o->entries) { owner = 0; index = 0; return; } unsigned n = o->entries->count; unsigned i = 0; int* p = (int*)((char*)o->entries + 8); do { if (*p != -2) break; ++i; p += 7; } while (i <= n); owner = o; index = i; }
 __forceinline bool valid() { return owner && owner->entries && index <= owner->entries->count; }
 __forceinline int* get() { return (int*)((char*)owner->entries + index * 28); } void Advance(); };
struct Context { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void setup(int); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void draw(int,unsigned,int,int,int,int,void*); };
struct ContextHolder { char pad[20]; Context* context; };
struct Item { int pad[2]; EntryOwner* owner; void* parent; };
struct State { int* p; char flag; };
// Draws entries in two passes using the associated rendering context.

struct Key { unsigned a,b; };
__forceinline unsigned GetHash(const Key& key) { return (key.a >> 6) ^ key.b ^ key.a; }
struct Value { unsigned a,b,c,d; };
struct Input { Key* key; Value* value; };
struct Entry { unsigned next; Key key; Value value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct HashTable {
 Table* table;
 void FUN_009733C0(unsigned);
 void FUN_00974270(Input*, unsigned);
};
// Inserts a key and value into the hash table.

class GLock { public: void Lock(); void Unlock(); };
typedef struct { void FUN_00974AE0(int); } Resource;
typedef struct { void* next; void* prev; Resource* resource; void* owner; } Node;
typedef struct { char pad0[0x2c]; Node* freeList; char pad30[0x9fc-0x30]; GLock lock; void FUN_00974D90(Node*); } Owner;
// Releases a node's resource and moves owned nodes to the free list.

struct ScaleformOwner {
    void FUN_00974E10(unsigned* param_1, unsigned param_2);
    void FUN_00974450(void* local, unsigned hash);
};
struct LocalPair { unsigned* first; unsigned second; };

struct Info { unsigned flags; int b, c, d; };

struct Obj {
    virtual void v0();
    virtual void GetInfo(Info* out);
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30();
    virtual void v31(int* p);
};

struct Holder {
    Obj* obj;
    int unk4, unk8, unkC, unk10;
    bool flag;
    void Release();
    void Set(Obj* o);
};

// Replaces the held object; if it reports flags 0x60000, notifies it through slot 0x7c.

class GMatrix2D {
public:
    float M[2][3];
    bool IsValid() const;
};

struct FUN_00977FE0_Context {
    void FUN_00977F00(void* values, float* last);
    void FUN_00977FE0(float param1, float param2, float param3, float param4, float* param5);
};
// Copies the scalar arguments into a local block and forwards it.

// From src/ThirdParty_Scaleform/0x00974170_FUN_00974170.cpp
// FUNCTION: 0x00974170
void __fastcall FUN_00974170(void* self, void*, Item* item, ContextHolder** holder, int arg3, int arg4) {
 if (item && item->parent == self && item->owner && item->owner->count > 0) {
  EntryOwner* owner = item->owner;
  Context* ctx = (*holder)->context;
  ctx->setup(arg4);
  State state = { &owner->unk1C, 0 };
  for (unsigned pass = 0; pass < 2; ++pass) {
   Cursor cur(owner);
   while (cur.valid()) {
    int* p = cur.get();
    if ((unsigned)p[4] == pass) ctx->draw(owner->arg0, owner->count, p[5], p[7], p[8], arg3, &state);
    cur.Advance();
   }
  }
 }
}

// From src/ThirdParty_Scaleform/0x00974270_FUN_00974270.cpp
// FUNCTION: 0x00974270
void HashTable::FUN_00974270(Input* input, unsigned hash) {
 if (!table) FUN_009733C0(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_009733C0(table->mask * 2 + 2);
 hash &= table->mask;
 ++table->count;
 Table* t = table;
 Entry* entry = &t->entries[hash];
 if (entry->next == 0xfffffffe) {
  Key key = *input->key;
  Value value = *input->value;
  *(volatile unsigned*)&entry->next = 0xffffffff;
  *(volatile unsigned*)&entry->key.b = key.b;
  entry->value = value;
  entry->key.a = key.a;
  return;
 }
 unsigned freeIndex = hash;
 do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != 0xfffffffe);
 Entry* freeEntry = &t->entries[freeIndex];
 unsigned home = GetHash(entry->key) & t->mask;
 if (home == hash) {
  if (freeEntry) { freeEntry->next=entry->next; freeEntry->key=entry->key; freeEntry->value=entry->value; }
  entry->key = *input->key;
  entry->value = *input->value;
  *(volatile unsigned*)&entry->next = freeIndex;
 } else {
  home = GetHash(entry->key) & t->mask;
  Entry* prev = &t->entries[home];
  while (prev->next != hash) prev = &t->entries[prev->next];
  if (freeEntry) { freeEntry->next=entry->next; freeEntry->key=entry->key; freeEntry->value=entry->value; }
  prev->next = freeIndex;
  entry->key = *input->key;
  entry->value = *input->value;
  *(volatile unsigned*)&entry->next = 0xffffffff;
 }
}

// From src/ThirdParty_Scaleform/0x00974D90_FUN_00974D90.cpp
// FUNCTION: 0x00974D90
void Owner::FUN_00974D90(Node* node) {
    lock.Lock();
    if (node) {
        if (node->owner != this) {
            if (node->resource) node->resource->FUN_00974AE0(1);
            node->resource = 0;
            lock.Unlock();
            return;
        }
        if (node->resource) node->resource->FUN_00974AE0(1);
        ((Node*)node->next)->prev = node->prev;
        ((Node*)node->prev)->next = node->next;
        node->prev = freeList;
        freeList = node;
    }
    lock.Unlock();
}

// From src/ThirdParty_Scaleform/0x00974E10_FUN_00974E10.cpp
// FUNCTION: 0x00974E10
void ScaleformOwner::FUN_00974E10(unsigned* param_1, unsigned param_2) {
    LocalPair local = { param_1, param_2 };
    unsigned hash = ((unsigned char*)param_1)[7] ^ ((unsigned char*)param_1)[6];
    hash ^= (unsigned short)param_1[1];
    hash ^= param_1[0] >> 6;
    hash ^= param_1[0];
    FUN_00974450(&local, hash);
}

// From src/ThirdParty_Scaleform/0x00974FC0_FUN_00974FC0.cpp
// FUNCTION: 0x00974FC0
void Holder::Set(Obj* o)
{
    if (obj != o) {
        if (obj)
            Release();
        obj = o;
        flag = false;
        Info info;
        o->GetInfo(&info);
        if (info.flags & 0x60000) {
            flag = true;
            obj->v31(&unkC);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009778F0_GMatrix2D_IsValid.cpp
// FUNCTION: 0x009778F0
bool GMatrix2D::IsValid() const
{
    return -3.4028234663852886e+38 <= M[0][0] && M[0][0] <= 3.4028234663852886e+38 &&
        -3.4028234663852886e+38 <= M[0][1] && M[0][1] <= 3.4028234663852886e+38 &&
        -3.4028234663852886e+38 <= M[0][2] && M[0][2] <= 3.4028234663852886e+38 &&
        -3.4028234663852886e+38 <= M[1][0] && M[1][0] <= 3.4028234663852886e+38 &&
        -3.4028234663852886e+38 <= M[1][1] && M[1][1] <= 3.4028234663852886e+38 &&
        -3.4028234663852886e+38 <= M[1][2] && M[1][2] <= 3.4028234663852886e+38;
}

// From src/ThirdParty_Scaleform/0x00977FE0_FUN_00977FE0.cpp
// FUNCTION: 0x00977FE0
void FUN_00977FE0_Context::FUN_00977FE0(float param1, float param2, float param3, float param4, float* param5)
{
    float values[6];
    values[0] = param1;
    values[1] = param2;
    values[2] = param3;
    values[4] = param3;
    values[3] = param2;
    values[5] = param4;
    FUN_00977F00(values, param5);
}
