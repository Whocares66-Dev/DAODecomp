// Candidate for 0x004980A0 TiXmlString::~TiXmlString.

#include "TiXmlString.h"  // verified class header (tools/adopt.py)
void __cdecl Free(void* p);



// FUNCTION: 0x008D6280
TiXmlString::~TiXmlString() {
    if (rep_ != nullrep_) {
        Free(rep_);
    }
}
