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

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf1C()
{}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf20()
{}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf24()
{}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf28()
{}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf2C()
{}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf30()
{}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf34()
{}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void TiXmlDocument::vf38()
{}
