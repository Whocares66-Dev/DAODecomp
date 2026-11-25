// Candidate for 0x005DC190 CClientExoApp::Clone.

#include "CClientExoApp.h"


// FUNCTION: 0x005DC190
void* CClientExoApp::Clone()
{
    return new CClientExoApp(*this);
}
