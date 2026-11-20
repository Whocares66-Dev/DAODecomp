#include <windows.h>

struct RefCounted { int unk0; int unk4; LONG unk8; };
struct Result { int unk0; RefCounted* unk4; RefCounted* unk8; };

// Copies two references and increments their reference counts.
// FUNCTION: 0x00917570
Result* __fastcall FUN_00917570(Result* self, void*, int value, RefCounted** first, RefCounted** second)
{
    self->unk0 = value;
    self->unk4 = *first;
    InterlockedExchangeAdd(&self->unk4->unk8, 1);
    self->unk8 = *second;
    InterlockedExchangeAdd(&self->unk8->unk8, 1);
    return self;
}
