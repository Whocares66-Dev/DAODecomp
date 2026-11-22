#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
namespace GMemory { void __stdcall Free(void*); }
struct RefObj { void* unk0; void* unk4; void* unk8; int unkC; void FUN_009802B0(); };
struct Text { const char* value; };
struct Owner { char pad[0x14]; RefObj root; RefObj* FUN_009803E0(Text, unsigned); };
struct Item { const char* name; Owner* owner; int unk8; int refs; };
struct StringData { unsigned size; int unk4; volatile LONG refs; char text[1]; };
struct RCPtr { StringData* p; void FUN_0090F970(const char*); };
int** __fastcall FUN_0090F280(int**);
// Character paths belong to GFxCharacter, not its reference-counting base.
class GFxCharacter { public: void FUN_0097B3D0(RCPtr*); };
struct Result { int unk0; int unk4; Item* item; RefObj* ref; Result* FUN_0097B880(Item**, GFxCharacter*, int); };
// Initializes references and resolves a path to a referenced object.
// FUNCTION: 0x0097B880
Result* Result::FUN_0097B880(Item** source, GFxCharacter* parent, int value) {
 item = *source; ++item->refs;
 ref = &(*source)->owner->root; ++ref->unkC;
 unk4 = value; unk0 = 1;
 RCPtr str; FUN_0090F280((int**)&str);
 if (parent) { parent->FUN_0097B3D0(&str); str.FUN_0090F970("."); }
 str.FUN_0090F970(item->name);
 Owner* owner = (*source)->owner;
 StringData* d = str.p; unsigned len = d->size & 0x7fffffff; Text text = {d->text}; RefObj* p = owner->FUN_009803E0(text, len);
 p->unkC += 2;
 RefObj* old = ref; if (--old->unkC == 0) old->FUN_009802B0();
 ref = p;
 if (--p->unkC == 0) p->FUN_009802B0();
 StringData* data = str.p;
 if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) GMemory::Free(data);
 return this;
}


