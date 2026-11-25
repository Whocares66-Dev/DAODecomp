// Candidate for 0x005DC190 CClientExoApp::Clone.

#include "CClientExoApp.h"


// FUNCTION: 0x005DC190
SmartData::SmartObject* CClientExoApp::Clone()
{
    return new CClientExoApp(*this);
}
