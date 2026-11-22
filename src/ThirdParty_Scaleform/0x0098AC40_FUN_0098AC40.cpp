extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class GRefCountBaseImpl;
struct RefOps { void (__thiscall *addRef)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };

class GFxTextFormat : public GRefCountBaseImpl {};
struct Value { Value(const Value&); int next; unsigned bucket; GFxTextFormat* format; };
struct Table { unsigned count, mask; Value entries[1]; };
Value* __fastcall FUN_009869A0(Value*, void*, const Value*);
struct TableRef { Table* p; void FUN_00989BD0(unsigned); void FUN_0098AC40(GFxTextFormat* const*, unsigned); };
// Inserts a text format into the hash table, relocating a displaced entry when needed.
// FUNCTION: 0x0098AC40
void TableRef::FUN_0098AC40(GFxTextFormat* const* value, unsigned hash) {
    if (!p) FUN_00989BD0(8);
    else if (p->count * 5 > p->mask * 4 + 4) FUN_00989BD0(p->mask * 2 + 2);
    hash &= p->mask;
    ++p->count;
    Value* entry = &p->entries[hash];
    if (entry->next == -2) {
        entry->next = -1;
        if (*value) reinterpret_cast<RefOps*>((*value)->unk8)->addRef(*value);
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
        if (v) reinterpret_cast<RefOps*>(v->unk8)->addRef(v);
        if (entry->format) reinterpret_cast<RefOps*>(entry->format->unk8)->release(entry->format, 0);
        entry->format = v;
        entry->next = freeIndex;
        entry->bucket = hash;
    } else {
        Value* prev = &p->entries[oldBucket];
        while (prev->next != hash) prev = &p->entries[prev->next];
        if (freeEntry) freeEntry->Value::Value(*entry);
        prev->next = freeIndex;
        GFxTextFormat* v = *value;
        if (v) reinterpret_cast<RefOps*>(v->unk8)->addRef(v);
        if (entry->format) reinterpret_cast<RefOps*>(entry->format->unk8)->release(entry->format, 0);
        entry->format = v; _ReadWriteBarrier();
        entry->bucket = hash;
        entry->next = -1;
    }
}





