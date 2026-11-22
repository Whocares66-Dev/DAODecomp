#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class GRefCountBaseImpl;
struct RefOps { void (__thiscall *addRef)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };

class GFxTextParagraphFormat : public GRefCountBaseImpl {};
struct FormatRef {
 GFxTextParagraphFormat* p;
 __forceinline FormatRef(GFxTextParagraphFormat* q) : p(q) { if(p) reinterpret_cast<RefOps*>(p->unk8)->addRef(p); }
 __forceinline ~FormatRef() throw() { if(p) reinterpret_cast<RefOps*>(p->unk8)->release(p,0); }
 __forceinline void assign(GFxTextParagraphFormat*& out) const throw() { if(p) reinterpret_cast<RefOps*>(p->unk8)->addRef(p); if(out) reinterpret_cast<RefOps*>(out->unk8)->release(out,0); out=p; }
};
struct Value { int next; unsigned bucket; GFxTextParagraphFormat* format; void FUN_009869A0(const Value*); };
struct Table { unsigned count, mask; Value entries[1]; };

struct TableRef { Table* p; void FUN_00989D30(unsigned); void FUN_0098B390(GFxTextParagraphFormat* const*, unsigned); };
// Inserts a paragraph format into the hash table.
// FUNCTION: 0x0098B390
void TableRef::FUN_0098B390(GFxTextParagraphFormat* const* value, unsigned hash) {
    volatile int unused = 0;
    if (!p) FUN_00989D30(8);
    else if (p->count * 5 > p->mask * 4 + 4) FUN_00989D30(p->mask * 2 + 2);
    unsigned& bucket = hash;
    bucket &= p->mask;
    ++p->count;
    Table* table = p;
    Value* entry = &table->entries[bucket];
    if (entry->next == -2) {
        GFxTextParagraphFormat* v = *value;
        if (v) reinterpret_cast<RefOps*>(v->unk8)->addRef(v);
        entry->next = -1;
        if (v) reinterpret_cast<RefOps*>(v->unk8)->addRef(v);
        entry->format = v;
        if (v) reinterpret_cast<RefOps*>(v->unk8)->release(v, 0);
    } else {
        unsigned freeIndex = bucket;
        do { freeIndex = (freeIndex + 1) & table->mask; } while (table->entries[freeIndex].next != -2);
        Value* freeEntry = &table->entries[freeIndex];
        if (entry->bucket == bucket) {
            if (freeEntry) freeEntry->FUN_009869A0(entry);
            { FormatRef v(*value); v.assign(entry->format); }
            entry->next = freeIndex;
        } else {
            Value* prev = &table->entries[entry->bucket];
            while (prev->next != bucket) prev = &table->entries[prev->next];
            if (freeEntry) freeEntry->FUN_009869A0(entry);
            prev->next = freeIndex;
            { FormatRef v(*value); v.assign(entry->format); }
            entry->next = -1;
        }
    }
    entry->bucket = bucket;
}


