#include "Resources.h"
#include "CResIFO.h"

// From src/Resources/0x005FE2E0_CResIFO_CResIFO.cpp
// FUNCTION: 0x005FE2E0
CResIFO::CResIFO(ResRef *arg) : CResGFF(0x7de, L"IFO ", arg)
{
    strncpy((char *)this + 0x58, "IFO ", 4);
}

CResIFO::~CResIFO()
{
}
