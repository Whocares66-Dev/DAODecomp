#include "OC3Ent/Face/FxAnim.h"

void __fastcall FUN_00A0CCF0(OC3Ent::Face::FxArray<OC3Ent::Face::FxAnim::NamedValue>* arr);

// Destroys an FxArray<FxAnim::NamedValue> by tail-calling its clear helper.
// FUNCTION: 0x00A0D010
template<>
OC3Ent::Face::FxArray<OC3Ent::Face::FxAnim::NamedValue>::~FxArray()
{
    FUN_00A0CCF0(this);
}
