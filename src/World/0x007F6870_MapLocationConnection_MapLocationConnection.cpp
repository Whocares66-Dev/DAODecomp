// Candidate for 0x007F6870 MapLocationConnection::MapLocationConnection.

class MapLocationConnection {
public:
    MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost);
    virtual ~MapLocationConnection();
    unsigned int otherPinIndex;  // +0x4
    unsigned int trailIndex;     // +0x8
    unsigned int cost;           // +0xC
};

// FUNCTION: 0x007F6870
MapLocationConnection::MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost)
{
    otherPinIndex = otherPin;
    trailIndex = route;
    this->cost = cost;
}
