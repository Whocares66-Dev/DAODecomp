#include <string.h>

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



