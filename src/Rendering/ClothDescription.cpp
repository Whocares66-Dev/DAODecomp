
#include "GraphicsStructures/ClothDescription.h"

__forceinline void GraphicsStructures::ClothDescription::SetDefaults()
{
    unk00 = 0.0f;
    unk04 = 0.0f;
    unk08 = 0.0f;
    unk10 = 0.0f;
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk1c = 1.0f;
    unk20 = 0.01f;
    unk4c = 5;
    unk24 = 1.0f;
    unk28 = 1.0f;
    unk2c = 1.0f;
    unk30 = 0.5f;
    unk34 = 0.5f;
    unk38 = 1.0f;
    unk3c = 1.5f;
    unk40 = 0.2f;
    unk44 = 0.2f;
    unk48 = 1.5f;
    unk50 = 0.0f;
    unk54 = 0.0f;
    unk58 = 0.0f;
    unk68 = 2;
    unk6c = 0;
    unk60 = 0.3999999761581421f;
    unk70 = 0;
    unk74 = 0;
    unk64 = -1.0f;
    unk78 = 1;
    unk7c = 0;
    unk80 = 1.0f;
    unk84 = 0.0f;
    unk88 = 0.0f;
    unk90 = 0.0f;
    unk94 = 0.0f;
    unk98 = 0.0f;
    unk9c = 0.0f;
    unkA0 = 0.0f;
    unkA4 = 0.0f;
    unkA8 = 0.0f;
    unkAC = 0.0f;
    unkB0 = 0.0f;
    unkB4 = 0.0f;
    unkC0 = 0.0f;
    unkC4 = 0.0f;
    unkC8 = 0.0f;
    unkD4 = 1;
    unkD5 = 1;
    unkD0 = 10000.0f;
    unkD6 = 1;
}

// FUNCTION: 0x0058E460
GraphicsStructures::ClothDescription::ClothDescription() : attachments((SetDefaults(), 0)), unkE8(0)
{
}
