#include "ArrivalPoint.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace SmartData {
template <class T>
class Attribute {
public:
    T Get();
    int pad[4];
};
}

namespace Math {

}



class CCModule {
public:
    bool ForScript_DoAreaTransition(ArrivalPoint* point);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class WorldMap {
public:
    char pad0[0xa8];
    SmartData::Attribute<unsigned int> guiTravelStatus;
    char pad1[0xc8 - 0xb8];
    std::wstring encounterArea;
    std::wstring encounterWaypoint;
    unsigned char transitionBegun;
    void RaisePreTransitionEvent();
    void ForScript_WorldMapCompleteRandomEncounter();
    bool HandleMessage_WorldMapPreTransitionMessage(int message);
};

// FUNCTION: 0x00700B90
bool WorldMap::HandleMessage_WorldMapPreTransitionMessage(int message)
{
    transitionBegun = 1;
    if (guiTravelStatus.Get() == 1) {
        ArrivalPoint local;
        local.areaTag = encounterArea;
        local.waypointTag = encounterWaypoint;
        if (g_clientExoApp->GetModule() == 0 ||
            !g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&local)) {
            ForScript_WorldMapCompleteRandomEncounter();
        }
    } else {
        if (guiTravelStatus.Get() == 2) {
            RaisePreTransitionEvent();
        }
    }
    return true;
}
