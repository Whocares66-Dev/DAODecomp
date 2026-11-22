#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class GLock { public: void Lock(); void Unlock(); };
class GEvent { public: void SetEvent(); };
struct Context;
struct HashKey { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual unsigned f4(unsigned); };
struct Key { HashKey* unk0; unsigned unk4; };
struct Entry { int unk0; GRefCountBaseImpl* unk4; int unk8, unkC; };
struct Hdr { int unk0; unsigned mask; int a, b; };
struct HashTable { Hdr* unk0; int FUN_0090B250(Key*, unsigned); __forceinline Entry* Find(Key* key) { if (unk0) { unsigned hash = key->unk0 ? key->unk0->f4(key->unk4) : 0; unsigned idx = unk0->mask & hash; int i = FUN_0090B250(key, idx); if (i >= 0) return (Entry*)(unk0 + i + 1); } return 0; } };
struct Context { char pad[0x14]; GLock lock; char pad15[0x13]; HashTable table; };
class FUN_0090BC40_Class { public: char pad[0x10]; Context* unk10; int unk14; GRefCountBaseImpl* unk18; Key unk1C; char pad24[4]; GEvent event; void FUN_0090BC40(GRefCountBaseImpl*); };
// Stores a referenced object in the context's hash table and signals the event.
// FUNCTION: 0x0090BC40
void FUN_0090BC40_Class::FUN_0090BC40(GRefCountBaseImpl* p) {
 GLock* lock = &unk10->lock;
 lock->Lock();
 p->AddRef();
 unk18 = p;
 HashTable* table = &unk10->table;
 unk14 = 1;
 Entry* entry = table->Find(&unk1C);
 entry->unk4 = p;
 entry->unk0 = 0;
 p->unk8 = reinterpret_cast<int>(unk10);
 event.SetEvent();
 lock->Unlock();
}

