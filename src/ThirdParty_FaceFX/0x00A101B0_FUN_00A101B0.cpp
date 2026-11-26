#include "OC3Ent/Face/FxName.h"

// Destroys an FxName (or wrapper with FxName at +0) by tail-calling FxName::~FxName.
// FUNCTION: 0x00A101B0
void __fastcall FUN_00A101B0(OC3Ent::Face::FxName* name)
{
    name->OC3Ent::Face::FxName::~FxName();
}
