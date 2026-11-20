class GFxResource { public: static int vftable; int vptr; int unk4, unk8, unkC; GFxResource() { *(volatile int*)this = (int)&GFxResource::vftable; unk4 = 1; unk8 = 0; unkC = 0x40000; } };
class GFxSpriteDef { public: GFxResource resource; int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C; unsigned char unk30; static int vftable; GFxSpriteDef(int parameter); };
// FUNCTION: 0x0096C670
GFxSpriteDef::GFxSpriteDef(int parameter) : resource() {
    *(volatile int*)this = (int)&GFxSpriteDef::vftable;
    unk10 = parameter; unk14 = 0; unk18 = 0; unk1C = 0;
    unk20 = 0; unk24 = 0; unk28 = 0; unk2C = 0; unk30 = 0;
}
