// Candidate for 0x005E7C70 CClientOptions::Clone.

#include "SmartData/SmartObject.h"
#include "CClientOptions.h"



// FUNCTION: 0x005E7C70
SmartData::SmartObject* CClientOptions::Clone()
{
    return new CClientOptions(*this);
}
