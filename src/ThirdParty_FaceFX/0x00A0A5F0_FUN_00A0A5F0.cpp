#include "OC3Ent/Face/FxAnimGroup.h"
#include "OC3Ent/Face/FxArray.h"

void __fastcall FUN_00A0A240(OC3Ent::Face::FxArray<OC3Ent::Face::FxAnimGroup>* arr);

// Destroys an FxArray<FxAnimGroup> by tail-calling its clear helper.
// FUNCTION: 0x00A0A5F0
void __fastcall FUN_00A0A5F0(OC3Ent::Face::FxArray<OC3Ent::Face::FxAnimGroup>* arr)
{
    FUN_00A0A240(arr);
}
