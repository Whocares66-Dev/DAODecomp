#include "../../include/GFxTextEditorKit.h"

// From src/ThirdParty_Scaleform/0x009987B0_FUN_009987B0.cpp
// FUNCTION: 0x009987B0
GFxTextEditorKit::~GFxTextEditorKit() throw()
{
}

// From src/ThirdParty_Scaleform/0x00998E40_FUN_00998E40.cpp
// FUNCTION: 0x00998E40
GFxTextEditorKit::GFxTextEditorKit(Arg* p) throw() {
 if (p) p->vt[0](p);
 unk10=p; unk14=0; unk18=0; unk1C=0; unk3C=0; unk40=0.0f; unk64=0; unk20=0; unk24=0xff000000; unk44=0.0f; unk48=-1.0f; unk2C=0.0f; unk30=0.0f; float z=0.0f; float v=z+z; unk34=v; unk38=v; unk54=0xff000000; unk58=0xffffffff; unk60=0xffffffff; unk5C=0xff808080;
}

// From src/ThirdParty_Scaleform/0x0099A960_FUN_0099A960.cpp
// FUNCTION: 0x0099A960
void GFxTextEditorKit::FUN_0099A960(unsigned int mask)
{
    if ((mask & 0x102) != 0) {
        if (Flag0() && !Flag1())
            return;
        FUN_00999880(0, SelectionFlag());
    } else {
        unsigned int length = unk10->unk10->FUN_009884B0();
        if (unk20 > length) {
            length = unk10->unk10->FUN_009884B0();
            FUN_00999880(length, SelectionFlag());
        }
    }
}

