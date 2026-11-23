// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxString.h"

// The inline case-insensitive comparison of two strings, in the out-of-line copy other code calls: taking its
// address emits it here.
// FUNCTION: 0x00984D90 GFxString::CompareNoCase
int (GFxString::*GFxString_CompareNoCaseString)(const GFxString&) const = &GFxString::CompareNoCase;
