#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"

void __fastcall FUN_00A140E0(OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>* arr);

// Destroys an FxArray<FxFaceGraphNodeUserProperty> (folded with FxArray<FxAnimCurve>) by tail-calling its clear helper.
// FUNCTION: 0x00A14670
template<>
OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>::~FxArray()
{
    FUN_00A140E0(this);
}
