#include "GFxResource.h"  // verified class header (tools/adopt.py)
class GFxSpriteDef { public: GFxResource resource; int unkC; int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C; unsigned char unk30; static int vftable; GFxSpriteDef(int parameter); };
// FUNCTION: 0x0096C670
GFxSpriteDef::GFxSpriteDef(int parameter) : resource() {
    unkC = 0x40000;
    *(volatile int*)this = (int)&GFxSpriteDef::vftable;
    unk10 = parameter; unk14 = 0; unk18 = 0; unk1C = 0;
    unk20 = 0; unk24 = 0; unk28 = 0; unk2C = 0; unk30 = 0;
}
