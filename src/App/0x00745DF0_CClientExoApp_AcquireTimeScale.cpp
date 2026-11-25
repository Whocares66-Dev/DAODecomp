// Candidate for 0x00745DF0 CClientExoApp::AcquireTimeScale.

#include <vector>
#include "CClientExoApp.h"



// FUNCTION: 0x00745DF0
void CClientExoApp::AcquireTimeScale(unsigned int creatureId)
{
    timeScaleHolds.push_back(creatureId);
}
