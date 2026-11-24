#pragma once
#include <vector>
#include "MapLocationConnection.h"

template<> void std::vector<unsigned int>::_Tidy() throw();
template<> std::vector<unsigned int>::vector(unsigned int);
template<> void std::vector<unsigned int>::resize(unsigned int);
template<> void std::vector<unsigned int>::push_back(const unsigned int&);

#include "ECBase/ECDynArray.h"

class MapLocation {
public:
    unsigned int GetConnectionCount();
    bool GetConnection(unsigned int, void*);
};
class Stub {
public:
    void* GetAddress_0xC();
};
class MapObject {
public:
    int pad0[0xD0 / 4];
    Stub locations;
    MapLocation* PinAt(unsigned int);
};

// Non-polymorphic, 0x64 bytes. Each array occupies 0x10 bytes.
class MapPathSearch {
public:
    MapObject* map;
    ECBase::ECDynArray<unsigned int> resultTrails;
    ECBase::ECDynArray<unsigned int> open;
    ECBase::ECDynArray<unsigned int> closed;
    ECBase::ECDynArray<unsigned int> cost;
    ECBase::ECDynArray<unsigned int> predecessor;
    ECBase::ECDynArray<unsigned int> reachedByTrail;

    MapPathSearch(MapObject* mapObject, unsigned int goalIndex, unsigned int startIndex);
    ~MapPathSearch();
    void Initialize(unsigned int startIndex);
    unsigned char PopLowestCost(unsigned int* outIndex);
    bool TryGetResultTrail(unsigned int index, unsigned int* out);  // 0x007C58F0: *out = resultTrails[index] when in range
    void RelaxNeighbours(unsigned int index);
};
