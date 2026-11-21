#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct RefEntry;
typedef void (__fastcall *ReleaseFn)(RefEntry*, int);
struct RefVTable { void* unk0; ReleaseFn release; };
struct RefEntry { int unk0; int unk4; RefVTable* unk8; };
// Releases eight references and destroys the reference-counted base.
// FUNCTION: 0x0091DC20
void __fastcall FUN_0091DC20(GRefCountBaseImpl* self) {
    RefEntry** p = (RefEntry**)((char*)self + 0x10);
    { RefEntry* entry = p[7]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[6]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[5]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[4]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[3]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[2]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[1]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[0]; if (entry) entry->unk8->release(entry, 0); }
    self->GRefCountBaseImpl::~GRefCountBaseImpl();
}

