// Candidate for 0x007F6890 MapLocationConnection::MapLocationConnection_copy.

class MapLocationConnection {
public:
    MapLocationConnection(const MapLocationConnection& other);
    virtual ~MapLocationConnection();
    unsigned int otherPinIndex;  // +0x4
    unsigned int trailIndex;     // +0x8
    unsigned int cost;           // +0xC
};

// FUNCTION: 0x007F6890
MapLocationConnection::MapLocationConnection(const MapLocationConnection& other)
{
    otherPinIndex = other.otherPinIndex;
    trailIndex = other.trailIndex;
    cost = other.cost;
}
