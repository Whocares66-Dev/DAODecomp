#include "GFxResource.h"  // verified class header (tools/adopt.py)
int** __fastcall FUN_0090F280(int**) throw();
class __declspec(novtable) GFxCharacterDef : public GFxResource {
public:
 volatile int unkC;
 GFxCharacterDef() : unkC(0x40000) {}
};
class GFxEditTextCharacterDef : public GFxCharacterDef {
public:
 virtual ~GFxEditTextCharacterDef() throw();
 virtual UInt GetResourceTypeCode() const;
 int unk10, unk14, unk18;
 float unk1C, unk20, unk24, unk28, unk2C;
 unsigned char unk30, unk31, unk32, unk33;
 int unk34;
 float unk38, unk3C, unk40, unk44;
 int* unk48; int* unk4C; short unk50; int unk54;
 GFxEditTextCharacterDef();
};
// Initializes an edit text character definition.
// FUNCTION: 0x009249B0
GFxEditTextCharacterDef::GFxEditTextCharacterDef() : unk10(0), unk14(0), unk18(0) {
 *(volatile float*)&unk2C=1.0f; unk38=0.0f; unk34=0; unk3C=0.0f; unk40=0.0f; unk44=0.0f;
 FUN_0090F280(&unk48); FUN_0090F280(&unk4C);
 unk50=0; unk54=0; unk32=0; unk31=0; unk30=0; unk33=255;
 *(volatile float*)&unk1C=0.0f; *(volatile float*)&unk20=0.0f; float zero=0.0f; float x=zero+zero; unk24=x; unk28=x;
}









