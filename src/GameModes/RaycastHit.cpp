#include "World/RaycastHit.h"

// From src/GameModes/0x0070B4F0_World_RaycastHit_operator.cpp
// FUNCTION: 0x0070B4F0
World::RaycastHit& World::RaycastHit::operator=(const RaycastHit& src)
{
    unk0 = src.unk0;
    unk4 = src.unk4;
    unk8 = src.unk8;
    unk10 = src.unk10;
    unk14 = src.unk14;
    unk18 = src.unk18;
    unk1C = src.unk1C;
    unk20 = src.unk20;
    unk24 = src.unk24;
    unk28 = src.unk28;
    return *this;
}
