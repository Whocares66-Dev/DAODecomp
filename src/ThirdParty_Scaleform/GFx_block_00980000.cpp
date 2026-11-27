#include "gfx/GMemory.h"
#include <math.h>
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxObjectProto.h"

struct EntryValue { char pad0[16]; unsigned hash; };
struct Entry { int next; EntryValue* value; };
struct Table { unsigned count, mask; Entry entries[1]; };
void __fastcall FUN_0090B3D0(Table**);
struct FUN_00980080_Class { Table* table; void FUN_00980180(unsigned); void FUN_00980080(EntryValue* const&, unsigned); };
// Resizes the table and reinserts its occupied entries.

struct RefObj { int pad[3]; int refs; };
struct SmallObject { void FUN_0090EA90(void*, void*, unsigned int); };
struct Factory { int* FUN_00980540(void*, void*, void*, void*); };
struct ScaleformThing {
    int* vtable;
    int* FUN_00980650(int* out, unsigned int value);
};
// Builds a reference-counted result from the supplied value.

struct Node { char pad[12]; int refs; };
struct Buffer { char pad[20]; Node node; Node* FUN_009803E0(char*, int); };
struct State { char* start; Buffer* buffer; };
int __stdcall FUN_0090E7B0(char**);
struct Object { State* state; Node** FUN_009806C0(Node**, int, int); };
// Selects a range of characters and returns a reference-counted node.

struct RefCounted { int pad[3]; int refs; };
struct Owner {
    void** table;
    RefCounted* FUN_00980540(void*, void*, void*, void*);
    RefCounted** FUN_00980870(RefCounted** out, void*** input);
};
// Copies the result of combining the two referenced entries and increments its reference count.

struct HandleTarget { int unk0, unk4, unk8, unkC; };
struct RefObject { int unk0; char* unk4; HandleTarget* unk8; void FUN_009808A0(); };
struct Handle { HandleTarget* value; __forceinline Handle(HandleTarget* p) : value(p) { ++p->unkC; } };
struct Wrapper { RefObject* object; Handle FUN_00980B30(); };
// Retrieves an object handle and increments its reference count.

// Stand-in for the unidentified Scaleform object layout: only the compared word is known.
struct CompareThing { int value; bool operator!=(const CompareThing& other) const; };
bool CompareThing::operator!=(const CompareThing& other) const { return value != other.value; }

struct Inner { int pad[12]; int unk30; };
struct X { Inner* p; bool FUN_00980D10(); int FUN_00980ED0(int); };

struct Result {
    unsigned char value;
    void FUN_00982B90(int);
};
struct Container {
    int pad0[33];
    int* unk84;
    int* unk88;
    int pad8C[2];
    int** unk94;
    unsigned unk98;
};
// Retrieves an element from a segmented collection or marks the result empty.

// From src/ThirdParty_Scaleform/0x00980870_FUN_00980870.cpp
// FUNCTION: 0x00980870
RefCounted** Owner::FUN_00980870(RefCounted** out, void*** input) {
    void** table = this->table;
    Owner* target = (Owner*)table[1];
    RefCounted* value = target->FUN_00980540(table[0], table[5], (*input)[0], (*input)[5]);
    ++value->refs;
    *out = value;
    return out;
}

// From src/ThirdParty_Scaleform/0x00980C30_FUN_00980C30.cpp
// FUNCTION: 0x00980C30
void __fastcall FUN_00980C30(int* self, void*, unsigned char value)
{
    int* obj = (int*)self[1];
    unsigned char* flags = (unsigned char*)&self[2];
    if (obj && (*flags & 1) != value) {
        if (!(*flags & 1))
            ((void (__fastcall *)(int*, int))((void**)obj[2])[1])(obj, 0);
        else
            ((void (__fastcall *)(int*))((void**)obj[2])[0])(obj);
    }
    if (value) *flags |= 1;
    else *flags &= ~1;
}

// From src/ThirdParty_Scaleform/0x00980CF0_FUN_00980CF0.cpp
// FUNCTION: 0x00980CF0 CompareThing::operator!=

// From src/ThirdParty_Scaleform/0x00980ED0_FUN_00980ED0.cpp
// FUNCTION: 0x00980ED0
int X::FUN_00980ED0(int param) {
 if (param == 0) return p == 0;
 if (FUN_00980D10() && p->unk30 == param) return true;
 return false;
}

// From src/ThirdParty_Scaleform/0x00980FA0_FUN_00980FA0.cpp
// FUNCTION: 0x00980FA0
Result* __fastcall FUN_00980FA0(Container* self, void*, Result* result, unsigned index) {
    if ((unsigned)((self->unk84 - self->unk88) + (self->unk98 - 1) * 32) < index) {
        result->value = 1;
        return result;
    }
    int* element = 0;
    unsigned size = (((volatile Container*)self)->unk84 - self->unk88) + (self->unk98 - 1) * 32;
    if (index <= size) {
        unsigned pos = size - index;
        element = &self->unk94[pos >> 5][pos & 31];
    }
    result->FUN_00982B90(*element);
    return result;
}
