// Candidate for 0x00700160 WorldMap::GetTravelState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    void Get();
};
}

class WorldMap {
public:
    int pad0[0x2a];
    void GetTravelState();
};

// FUNCTION: 0x00700160
void WorldMap::GetTravelState() {
    reinterpret_cast<SmartData::Attribute*>(reinterpret_cast<char*>(this) + 0xa8)->Get();
}
