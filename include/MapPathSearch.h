#pragma once
#include <vector>
#include "MapLocationConnection.h"

template<> void std::vector<unsigned int>::_Tidy() throw();
template<> std::vector<unsigned int>::vector(unsigned int);
template<> void std::vector<unsigned int>::resize(unsigned int);
template<> void std::vector<unsigned int>::push_back(const unsigned int&);

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
    static T s_default;
    static __forceinline T& At(std::vector<T>& values, unsigned int i) {
        if (i < values.size()) return values[i];
        return s_default;
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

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
    void RelaxNeighbours(unsigned int index);
};
