#include "ECBase/ECString.h"
#include <string.h>

class CResGFF
{
  public:
    virtual ~CResGFF()
    {
    }
    int pad[0x15];
    CResGFF(unsigned short resType, const ECBase::ECString &fileType, void *name);
};

class CResARE : public CResGFF
{
  public:
    CResARE(void *arg);
    virtual ~CResARE()
    {
    }
    int pad[0x17];
};

// From src/Resources/0x0067A4C0_CResARE_CResARE.cpp
// FUNCTION: 0x0067A4C0
CResARE::CResARE(void *arg) : CResGFF(0x7dc, L"ARE ", arg)
{
    strncpy((char *)this + 0x58, "ARE ", 4);
}
