#include "CResARE.h"
#include <string.h>

// From src/Resources/0x0067A4C0_CResARE_CResARE.cpp
// FUNCTION: 0x0067A4C0
CResARE::CResARE(void *arg) : CResGFF(0x7dc, L"ARE ", (ResRef *)arg)
{
    strncpy((char *)&fileType58, "ARE ", 4);
}
