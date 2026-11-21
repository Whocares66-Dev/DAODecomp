#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct RefData { int pad0[2]; LONG count; };
struct Pair { int unk0; GRefCountBaseImpl* unk4; };
struct Result { RefData* unk0; int unk4; GRefCountBaseImpl* unk8; };
struct Input { RefData** unk0; Pair* unk4; };
// Copies a reference and a pair, incrementing their reference counts as needed.
// FUNCTION: 0x00918110
Result* __fastcall FUN_00918110(Result* self, void*, Input* input) {
    self->unk0 = *input->unk0;
    InterlockedExchangeAdd(&self->unk0->count, 1);
    Pair* pair = input->unk4;
    self->unk4 = pair->unk0;
    self->unk8 = pair->unk4;
    if (!self->unk4 && self->unk8) self->unk8->AddRef();
    return self;
}

