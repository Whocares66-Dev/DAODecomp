#include "NXU/TiXmlBase.h"
#include "TiXmlDocument.h"
#include "TiXmlString.h" // verified class header (tools/adopt.py)

void __cdecl Free(void *p);

inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
    {
        Free(rep_);
    }
}

namespace NXU
{

class TiXmlDocument
{
  public:
    TiXmlDocument();
    void CopyTo(TiXmlDocument *target);
    TiXmlDocument *Clone();
    char pad0[0x48];
};

} // namespace NXU

// From src/ThirdParty_TinyXML/0x004980C0_TiXmlDocument_TiXmlDocument.cpp
// FUNCTION: 0x004980C0
TiXmlDocument::~TiXmlDocument() throw()
{
}

// From src/ThirdParty_TinyXML/0x004B6460_FUN_004B6460.cpp
// FUNCTION: 0x004B6460
NXU::TiXmlDocument *NXU::TiXmlDocument::Clone()
{
    NXU::TiXmlDocument *clone = new NXU::TiXmlDocument();
    if (!clone)
    {
        return 0;
    }
    this->CopyTo(clone);
    return clone;
}
