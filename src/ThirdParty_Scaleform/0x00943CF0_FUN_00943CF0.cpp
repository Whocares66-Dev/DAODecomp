#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct GFxLogConstants { int value; GFxLogConstants(const GFxLogConstants& x) throw() : value(x.value) {} };
class GFxStaticTextCharacterDef;
class GFxStaticTextCharacter {
public:
    int unk0, unk4, unk8;
    char padC[0x158];
    static void* operator new(size_t n) throw() {
        GFxStaticTextCharacter* p = (GFxStaticTextCharacter*)GMemory::Alloc(n);
        if (p) { p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a; }
        return p;
    }
    GFxStaticTextCharacter(GFxStaticTextCharacterDef*, int, int*, GFxLogConstants) throw();
};
class GFxStaticTextCharacterDef { public: GFxStaticTextCharacter* FUN_00943CF0(int*, GFxLogConstants, int); };
// Allocates and constructs a static text character.
// FUNCTION: 0x00943CF0
GFxStaticTextCharacter* GFxStaticTextCharacterDef::FUN_00943CF0(int* a, GFxLogConstants b, int c) {
    return new GFxStaticTextCharacter(this, c, a, b);
}
