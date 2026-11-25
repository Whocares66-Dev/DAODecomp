// Candidate for 0x005D57E0 CClientExoApp::GetWorldMap.

class WorldMap;

#include "CCModule.h"


#include "CClientExoApp.h"


// FUNCTION: 0x005D57E0
WorldMap* CClientExoApp::GetWorldMap()
{
    WorldMap* result = 0;
    if (GetModule() != 0) {
        result = GetModule()->worldMap;
    }
    return result;
}
