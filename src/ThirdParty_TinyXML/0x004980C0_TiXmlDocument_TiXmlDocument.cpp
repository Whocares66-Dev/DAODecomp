#include "NXU/TiXmlBase.h"
#include "TiXmlDocument.h"
#include "TiXmlString.h"  // verified class header (tools/adopt.py)
void __cdecl Free(void* p);

inline TiXmlString::~TiXmlString() {
    if (rep_ != nullrep_) {
        Free(rep_);
    }
}




// FUNCTION: 0x004980C0
TiXmlDocument::~TiXmlDocument() throw()
{
}
