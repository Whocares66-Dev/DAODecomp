// Candidate for 0x00701240 WorldMap::HandleMessage_WorldMapSwapMapsMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class WorldMap {
public:
    void SwapMaps();
    bool HandleMessage_WorldMapSwapMapsMessage(int message);
};

// FUNCTION: 0x00701240
bool WorldMap::HandleMessage_WorldMapSwapMapsMessage(int message) {
    SwapMaps();
    return true;
}
