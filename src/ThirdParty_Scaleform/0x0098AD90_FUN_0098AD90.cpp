#include "GRefCountBaseImpl.h"
// VC8 SDK and CRT declare different signatures for these intrinsics.
#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <new>
struct RefOps
{
    void(__thiscall *addRef)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
};
struct Value
{
    Value(const Value &);
    int next;
    unsigned bucket;
    GFxTextParagraphFormat *format;
};
struct Table
{
    unsigned count, mask;
    Value entries[1];
};
Value *__fastcall FUN_009869A0(Value *, void *, const Value *);
struct TableRef
{
    Table *p;
    void FUN_00989D30(unsigned);
    void FUN_0098AD90(GFxTextParagraphFormat *const *, unsigned);
};
// Inserts a text format into the hash table, relocating a displaced entry when
// needed.
// FUNCTION: 0x0098AD90
void TableRef::FUN_0098AD90(GFxTextParagraphFormat *const *value, unsigned hash)
{
    if (!p)
        FUN_00989D30(8);
    else if (p->count * 5 > p->mask * 4 + 4)
        FUN_00989D30(p->mask * 2 + 2);
    hash &= p->mask;
    ++p->count;
    Value *entry = &p->entries[hash];
    if (entry->next == -2)
    {
        entry->next = -1;
        if (*value)
            (*value)->AddRef();
        entry->format = *value;
        _ReadWriteBarrier();
        entry->bucket = hash;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & p->mask;
    } while (p->entries[freeIndex].next != -2);
    Value *freeEntry = &p->entries[freeIndex];
    unsigned oldBucket = entry->bucket;
    if (oldBucket == hash)
    {
        if (freeEntry)
            freeEntry->Value::Value(*entry);
        GFxTextParagraphFormat *v = *value;
        if (v)
            v->AddRef();
        if (entry->format)
            entry->format->Release();
        entry->format = v;
        entry->next = freeIndex;
        entry->bucket = hash;
    }
    else
    {
        Value *prev = &p->entries[oldBucket];
        while (prev->next != hash)
            prev = &p->entries[prev->next];
        if (freeEntry)
            freeEntry->Value::Value(*entry);
        prev->next = freeIndex;
        GFxTextParagraphFormat *v = *value;
        if (v)
            v->AddRef();
        if (entry->format)
            entry->format->Release();
        entry->format = v;
        _ReadWriteBarrier();
        entry->bucket = hash;
        entry->next = -1;
    }
}
