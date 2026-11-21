#include "GFxResource.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct GLock { void Lock(); void Unlock(); };

struct Entry { int key; GFxResource* value; };
struct Table { int unk0; unsigned count; Entry entries[1]; };
struct RangeOwner;
struct PairOut { RangeOwner* first; unsigned second; __forceinline void Next(); };
struct RangeOwner { Table* data; void Get(PairOut*); };
void RangeOwner::Get(PairOut* out) {
 unsigned count=0; Table* p=data;
 if(!p) {out->first=0;out->second=0;return;}
 unsigned limit=p->count;
 Entry* e=p->entries;
 while(count <= limit && e->key == -2) { ++e; ++count; }
 out->first=this;out->second=count;
}__forceinline bool Done(RangeOwner* first, unsigned second) { if (!first || !first->data) return true; _ReadWriteBarrier(); if (second > first->data->count) return true; return false; }
__forceinline void PairOut::Next() {
 Table* t=first->data;
 if(second <= t->count) { ++second; while(second <= t->count && t->entries[second].key == -2) ++second; }
}void __fastcall FUN_0090B3D0(Table**);
struct Owner { char pad0[0x10]; struct Container* container; GLock lock; };
struct Container { char pad0[0x14]; RangeOwner range; };
// Releases all resources in the table and clears it under the lock.
// FUNCTION: 0x0090C070
void __fastcall FUN_0090C070(Owner* __restrict self)
{
    GLock* lock = &self->lock;
    struct Locals { PairOut it; } local;
    
    lock->Lock();
    if (self->container) {

        self->container->range.Get(&local.it);
        PairOut cursor=local.it;
        
        int empty = -2;
        while (!Done(cursor.first, cursor.second)) {
            cursor.first->data->entries[cursor.second].value->Release();
            cursor.Next();
        }
        FUN_0090B3D0(&self->container->range.data);
    }
    lock->Unlock();
}










