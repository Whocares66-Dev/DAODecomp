#include <stddef.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(size_t n) { return GMemory::Alloc(n); }

class GStream { public: char pad[0x15]; char unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34; void FUN_00915C40(int); };
struct Key { unsigned value; __forceinline Key(unsigned v) : value(v) {} __forceinline Key(const Key& k) : value(k.value) {} };
class ResourceTableOwner { public: void FUN_0091BB70(Key, GFxResource*); };
class GFxEditTextCharacterDef : public GFxResource { public: char pad[0x4c]; GFxEditTextCharacterDef() throw(); void FUN_009230A0(void*, unsigned); };
struct Context { char pad[0x1c]; char unk1C[0xc]; ResourceTableOwner* unk28; char pad2C[4]; GStream unk30; char pad68[0x2e4-0x68]; int unk2E4; char pad2E8[0x28]; GStream* unk310; };
void FUN_009105E0(char*, const char*, ...);
// Reads an edit text character definition and registers it.
// FUNCTION: 0x00924A40
void __stdcall FUN_00924A40(Context* ctx, unsigned* arg) {
 GStream* s = ctx->unk310;
 if (!s) s = &ctx->unk30;
 s->unk15 = 0;
 if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
 unsigned short id = (s->unk34[s->unk28+1] << 8) | s->unk34[s->unk28];
 s->unk28 += 2;
 GFxEditTextCharacterDef* p = new GFxEditTextCharacterDef;
 FUN_009105E0(ctx->unk1C, "EditTextChar, id = %d\n", id);
 p->FUN_009230A0(ctx, *arg);
 if (!ctx->unk2E4) { ctx->unk28->FUN_0091BB70(Key(id), p); }
 if (p) p->Release();
}



