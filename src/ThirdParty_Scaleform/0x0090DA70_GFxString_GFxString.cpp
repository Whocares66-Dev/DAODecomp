// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxString.h"

// The inline copy constructor, in the out-of-line copy other code calls. The copy below is compiled without
// inlining, so it calls the constructor, which emits it here.
// FUNCTION: 0x0090DA70 GFxString::GFxString
#pragma inline_depth(0)
GFxString GFxString_Copy(const GFxString& text)
{
    return text;
}
#pragma inline_depth()
