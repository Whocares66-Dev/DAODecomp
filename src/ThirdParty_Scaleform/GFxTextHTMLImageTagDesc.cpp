#include "../../include/GFxTextHTMLImageTagDesc.h"

__forceinline GFxTextImageDesc::GFxTextImageDesc() throw() {
 unk10=0; unk14=0; *(volatile int*)&unk18=0; unk1C=0; unk20=0; unk24=0;
 matrix.SetIdentity();
}

int** __fastcall FUN_0090F280(int** p) throw();

// From src/ThirdParty_Scaleform/0x00985990_FUN_00985990.cpp
// FUNCTION: 0x00985990
GFxTextHTMLImageTagDesc::GFxTextHTMLImageTagDesc() {
 FUN_0090F280((int**)&unk40);
 FUN_0090F280((int**)&unk44);
 unk48=0; unk4C=0; unk54=0; unk50=-1;
}
