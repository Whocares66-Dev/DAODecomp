namespace GMemory { void* __stdcall Alloc(unsigned int); }
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxSprite;
struct GFxLogConstants { int value; GFxLogConstants(const GFxLogConstants& x) : value(x.value) {} GFxLogConstants(GFxSprite*, const GFxLogConstants&); };
struct GFxSprite { int unk0, unk4, unk8; GFxSprite(void*, int, int, int*, GFxLogConstants, int) throw(); };
inline GFxLogConstants::GFxLogConstants(GFxSprite* s, const GFxLogConstants& x) { s->unk4 = 0x56471e89; s->unk8 = 0x9fe1234a; value = x.value; }
struct GFxSpriteDef { GFxSprite* FUN_0096D530(int*, GFxLogConstants, int); };
// Allocates and constructs a sprite using the supplied definition and arguments.
// FUNCTION: 0x0096D530
GFxSprite* GFxSpriteDef::FUN_0096D530(int* p, GFxLogConstants a, int b) {
 GFxSprite* s = (GFxSprite*)GMemory::Alloc(0x1d0);
 if (s) { __assume(s != 0); return new(s) GFxSprite(this, b, ((int (__thiscall *)(int*))(*(int**)p)[16])(p), p, GFxLogConstants(s,a), 0); }
 return 0;
}


