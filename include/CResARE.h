#pragma once
class ResRef;

#include "CResGFF.h"

// No members of its own (constructor 0x0067A4C0: vftable 0x00B0D978 and
// CResGFF's type field at +0x58 only).
class CResARE : public CResGFF
{
  public:
    CResARE(const ResRef *arg);
};
