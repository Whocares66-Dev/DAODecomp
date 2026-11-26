#include "OC3Ent/Face/FxClampedLinearLinkFn.h"

// Returns the link function's description string at +0x24 (vftable slot 4).
// FUNCTION: 0x00A11390
const OC3Ent::Face::FxString& OC3Ent::Face::FxClampedLinearLinkFn::vf10() const
{
    return description;
}
