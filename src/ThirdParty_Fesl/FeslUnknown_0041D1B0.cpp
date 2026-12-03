// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041D1B0.h"

// Emit the shared inline destructor for independent byte verification.
// FUNCTION: 0x0041D1B0 Fesl::Serializable::~Serializable
#pragma inline_depth(0)
void DestroyFeslUnknown_0041D1B0(Fesl::Serializable *object)
{
    object->Fesl::Serializable::~Serializable();
}
#pragma inline_depth()
