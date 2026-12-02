#pragma once
#include "GRefCountBase.h"

class GFxFontCompactor : public GRefCountBase<GFxFontCompactor>
{
  public:
    // Raw view for the units that still address it by offset; the class itself
    // (constructor, destructor, methods) is gfx/GFxFontCompactor.h.
    int unk10, unk14;
    volatile int unk18, unk1C, unk20, unk24, unk28, unk2C, unk30;
    volatile int unk34, unk38, unk3C, unk40, unk44;
    volatile int unk48, unk4C, unk50, unk54, unk58;
    volatile int unk5C, unk60, unk64, unk68, unk6C, unk70;
    volatile int unk74, unk78, unk7C, unk80, unk84;
};
