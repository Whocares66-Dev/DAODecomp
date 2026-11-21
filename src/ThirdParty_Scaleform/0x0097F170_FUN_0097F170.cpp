#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Tail { int a,b,c; void FUN_00924FF0(const Tail&); };
struct CopyData { int a,b,c,d,e; Tail tail; CopyData* FUN_0097EC80(const CopyData&); };
struct FUN_0097ECC0_Type { int value; int words[4]; Tail tail; FUN_0097ECC0_Type(const int*,int); };
struct Storage { unsigned count, mask; CopyData entries[1]; };
struct FUN_0097F560Owner { Storage* storage; void FUN_0097F560(); void FUN_0097F170(const int*, unsigned); };
// Inserts an entry into the hash table, relocating an existing entry when needed.
// FUNCTION: 0x0097F170
void FUN_0097F560Owner::FUN_0097F170(const int* p, unsigned hash) {
 FUN_0097F560();
 Storage* s=storage;
 unsigned index=*(volatile unsigned*)&hash;
 index &= s->mask;
 ++s->count;
 s=storage;
 CopyData* entry=&s->entries[index];
 if(entry->a == -2) { ((FUN_0097ECC0_Type*)entry)->FUN_0097ECC0_Type::FUN_0097ECC0_Type(p,-1); return; }
 unsigned mask=s->mask, freeIndex=index;
 do { freeIndex=(freeIndex+1)&mask; } while(s->entries[freeIndex].a != -2);
 hash=(unsigned)&s->entries[freeIndex];
 unsigned h=entry->c;
 if(entry->b & 0x20000) h ^= (short)entry->d;
 if((h & mask)==index) {
  if(hash) ((CopyData*)hash)->FUN_0097EC80(*entry);
  entry->b=p[0]; entry->c=p[1]; entry->d=p[2]; entry->e=p[3]; entry->tail.FUN_00924FF0(*(const Tail*)(p+4));
  entry->a=freeIndex;
 } else { _ReadWriteBarrier();
  h=entry->c;
  if(entry->b & 0x20000) h ^= (short)entry->d;
  CopyData* prev=&s->entries[h & mask];
  while(prev->a != index) prev=&s->entries[prev->a];
  if(hash) ((CopyData*)hash)->FUN_0097EC80(*entry);
  prev->a=freeIndex;
  entry->b=p[0]; entry->c=p[1]; entry->d=p[2]; entry->e=p[3]; entry->tail.FUN_00924FF0(*(const Tail*)(p+4));
  entry->a=-1;
 }
}



