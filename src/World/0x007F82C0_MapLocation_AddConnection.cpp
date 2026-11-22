// Candidate for 0x007F82C0 MapLocation::AddConnection.

#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)

inline MapLocationConnection::~MapLocationConnection() {}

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


