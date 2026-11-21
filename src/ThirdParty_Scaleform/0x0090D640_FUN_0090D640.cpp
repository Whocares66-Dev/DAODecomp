// Candidate for 0x0090D640 FUN_0090D640. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GFxResource.h"  // verified class header (tools/adopt.py)


// Releases both resource pointers in the pair.
// FUNCTION: 0x0090D640
void __fastcall FUN_0090D640(GFxResource** param)
{
    if (param[0] != 0)
        param[0]->Release();
    if (param[1] != 0)
        param[1]->Release();
}
