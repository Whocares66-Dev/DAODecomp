#include "OC3Ent/Face/FxFaceGraphNodeLink.h"

void __fastcall FUN_00A14080(OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeLink>* arr);

// Destroys an FxArray<FxFaceGraphNodeLink> by tail-calling its clear helper.
// FUNCTION: 0x00A14660
template<>
OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeLink>::~FxArray()
{
    FUN_00A14080(this);
}
