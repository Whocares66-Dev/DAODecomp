#include "OC3Ent/Face/FxArray.h"

void __fastcall FUN_00A0EAB0(OC3Ent::Face::FxArray<void>* arr);

// Destroys an FxArray of 16-byte elements by tail-calling its clear helper.
// FUNCTION: 0x00A0F000
template<>
OC3Ent::Face::FxArray<void>::~FxArray()
{
    FUN_00A0EAB0(this);
}
