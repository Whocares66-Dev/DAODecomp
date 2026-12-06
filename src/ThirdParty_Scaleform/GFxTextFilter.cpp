// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxTextFilter.h"
#include <math.h>

// Initializes the text filter defaults.
// FUNCTION: 0x009432D0
GFxTextFilter::GFxTextFilter()
{
    SetDefaultShadow();
}
