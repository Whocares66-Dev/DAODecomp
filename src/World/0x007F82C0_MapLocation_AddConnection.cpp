// Candidate for 0x007F82C0 MapLocation::AddConnection.

struct MapLocationConnection {
    unsigned int otherPinIndex;
    unsigned int trailIndex;
    unsigned int cost;
    unsigned int pad;
    MapLocationConnection(unsigned int otherPin, unsigned int route, unsigned int cost);
    ~MapLocationConnection() { pad = 0; }
};

namespace std {
template<class T> struct vector {
    char pad[0x10];
    void push_back(const T& v);
};
}

class MapLocation {
public:
    char pad0[0x1BC];
    std::vector<MapLocationConnection> connections;
    void AddConnection(int a, int b, int c);
};

// FUNCTION: 0x007F82C0
void MapLocation::AddConnection(int a, int b, int c)
{
    connections.push_back(MapLocationConnection(a, b, c));
}
