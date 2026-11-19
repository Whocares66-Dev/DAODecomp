// Candidate for 0x007F6860 MapLocationConnection::MapLocationConnection. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MapLocationConnection {
public:
    MapLocationConnection();
    virtual ~MapLocationConnection();
    unsigned int otherPinIndex;  // +0x4
    unsigned int trailIndex;     // +0x8
    unsigned int cost;           // +0xC
};

// FUNCTION: 0x007F6860
MapLocationConnection::MapLocationConnection()
{
}
