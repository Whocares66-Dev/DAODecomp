#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


typedef struct { void (__thiscall *add)(void*); void (__fastcall *release)(void*, int); } Callbacks;
typedef struct { int unk0, unk4; Callbacks* unk8; } Data;
typedef struct { unsigned char unk0, unk1; char pad2[2]; Data* unk4; int unk8; GFxResource* unkC; float unk10, unk14, unk18, unk1C, unk20, unk24; } Value;
// Copies the value and updates the referenced objects' counts.
// FUNCTION: 0x009CEDB0
Value* __fastcall FUN_009CEDB0(Value* self, int, const Value* other) {
 if (other->unk0 & 0x10) { Data* p = other->unk4; if (p) p->unk8->add(p); }
 if ((self->unk0 & 0x10) && self->unk4) self->unk4->unk8->release(self->unk4, 0);
 self->unk0 = other->unk0;
 self->unk1 = other->unk1;
 self->unk4 = other->unk4;
 if (!other->unk8 && other->unkC) ((GRefCountBaseImpl*)other->unkC)->AddRef();
 if (!self->unk8 && self->unkC) self->unkC->Release();
 self->unk8 = other->unk8;
 self->unkC = other->unkC;
 self->unk10 = other->unk10; self->unk14 = other->unk14; self->unk18 = other->unk18;
 self->unk1C = other->unk1C; self->unk20 = other->unk20; self->unk24 = other->unk24;
 return self;
}


