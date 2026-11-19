// Candidate for 0x005D57E0 CClientExoApp::GetWorldMap.

class WorldMap;

class CCModule {
public:
    char pad0[0x48c];
    WorldMap* worldMap;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    WorldMap* GetWorldMap();
};

// FUNCTION: 0x005D57E0
WorldMap* CClientExoApp::GetWorldMap()
{
    WorldMap* result = 0;
    if (GetModule() != 0) {
        result = GetModule()->worldMap;
    }
    return result;
}
