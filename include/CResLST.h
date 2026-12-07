#pragma once

#include "CResGFF.h"

class CResLST : public CResGFF
{
  public:
    CResLST(const CResRef *arg);
    // no destructor of its own: ~CSAreaList calls CResGFF::~CResGFF (0x00A36130)
    // directly
};
