// Candidate for 0x00413E10 Eclipse::PlatformWin32::IsSSESupported. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CpuFeatures.h"
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)

#include "Eclipse/PlatformWin32.h"


// FUNCTION: 0x00413E10
bool Eclipse::PlatformWin32::IsSSESupported()
{
    unsigned char* flag = (unsigned char*)CpuFeatures::Get();
    return *flag ? true : false;
}
