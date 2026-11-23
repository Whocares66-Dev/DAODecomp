// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxString.h"

// The inline comparison with C text, in the out-of-line copy other code calls: taking its address emits it here.
// FUNCTION: 0x0091F8C0 GFxString::operator==
bool (GFxString::*GFxString_EqualsText)(const char*) const = &GFxString::operator==;
