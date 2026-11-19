// Candidate for 0x00700150 WorldMap::GetGuiStatus. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class WorldMap {
public:
    int pad0[0x98 / 4];
    SmartData::Attribute guiStatus;
    int GetGuiStatus();
};

// FUNCTION: 0x00700150
int WorldMap::GetGuiStatus() {
    return guiStatus.Get();
}
