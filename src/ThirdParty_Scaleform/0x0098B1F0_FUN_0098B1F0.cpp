#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct RefOps { void (__thiscall *addRef)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };

struct GFxTextFormat : GRefCountBaseImpl {};
struct Value { int next; unsigned bucket; GFxTextFormat* format; };
struct Table { unsigned count, mask; Value entries[1]; };
Value* __fastcall FUN_009869A0(Value*, void*, const Value*);
struct TempRef {
 GFxTextFormat* p;
 __forceinline TempRef(GFxTextFormat* q) : p(q) { if(p) reinterpret_cast<RefOps*>(p->unk8)->addRef(p); }
 __forceinline ~TempRef() throw() { if(p) reinterpret_cast<RefOps*>(p->unk8)->release(p,0); }
 __forceinline void Assign(GFxTextFormat*& to) const throw() { if(p) reinterpret_cast<RefOps*>(p->unk8)->addRef(p); if(to) reinterpret_cast<RefOps*>(to->unk8)->release(to,0); to=p; }
};
struct TableRef { Table* p; void FUN_00989BD0(unsigned); void FUN_0098B1F0(GFxTextFormat* const*, unsigned); };
// Inserts a text format into the hash table.
// FUNCTION: 0x0098B1F0
void TableRef::FUN_0098B1F0(GFxTextFormat* const* value, unsigned hash) {
    volatile unsigned unused = 0;
    if (!p) FUN_00989BD0(8);
    else if (p->count * 5 > p->mask * 4 + 4) FUN_00989BD0(p->mask * 2 + 2);
    hash &= p->mask;
    ++p->count;
    Value* entry = &p->entries[hash];
    if (entry->next == -2) {
        GFxTextFormat* v = *value;
        if (v) reinterpret_cast<RefOps*>(v->unk8)->addRef(v);
        entry->next = -1;
        if (v) reinterpret_cast<RefOps*>(v->unk8)->addRef(v);
        entry->format = v;
        if (v) reinterpret_cast<RefOps*>(v->unk8)->release(v, 0);
    } else {
        unsigned freeIndex = hash;
        do { freeIndex = (freeIndex + 1) & p->mask; } while (p->entries[freeIndex].next != -2);
        unsigned oldBucket = entry->bucket; Table* table = p;
        Value* dest = &p->entries[freeIndex];
        if (oldBucket == hash) {
            if (dest) ((Value* (__thiscall *)(Value*, const Value*))FUN_009869A0)(dest, entry);
            { TempRef v(*value); v.Assign(entry->format); }
            entry->next = freeIndex;
        } else {
            Value* prev = &table->entries[oldBucket];
            while (prev->next != hash) prev = &table->entries[prev->next];
            if (dest) ((Value* (__thiscall *)(Value*, const Value*))FUN_009869A0)(dest, entry);
            prev->next = freeIndex;
            { TempRef v(*value); v.Assign(entry->format); }
            entry->next = -1;
        }
    }
    entry->bucket = hash;
}
