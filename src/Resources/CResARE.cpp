#define DAO_GFF_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#include "../../include/CResARE.h"
#include <string.h>

// From src/Resources/0x0067A4C0_CResARE_CResARE.cpp
// FUNCTION: 0x0067A4C0
CResARE::CResARE(void* arg) : CResGFF(0x7dc, L"ARE ", arg) {
    strncpy((char*)this + 0x58, "ARE ", 4);
}
