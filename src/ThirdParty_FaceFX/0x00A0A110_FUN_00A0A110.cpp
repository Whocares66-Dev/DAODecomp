#include "OC3Ent/Face/FxAnimGroup.h"

// Destroys an FxAnimGroup by tail-calling OC3Ent::Face::FxAnimGroup::~FxAnimGroup.
// FUNCTION: 0x00A0A110
void __fastcall FUN_00A0A110(OC3Ent::Face::FxAnimGroup* group)
{
    group->OC3Ent::Face::FxAnimGroup::~FxAnimGroup();
}
