#include <vector>
template<> std::vector<unsigned int>::vector(unsigned int);
template<> void std::vector<unsigned int>::resize(unsigned int);
template<> void std::vector<unsigned int>::push_back(const unsigned int&);
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
 ECDynArray() : std::vector<T>(0) {}
 static T s_default;
 static __forceinline T& At(std::vector<T>& values, unsigned i) {
     if (i < values.size()) return values[i];
     return s_default;
 }
 __forceinline T& operator[](unsigned int i) {
  return At(*this, i);
 }
};
}

class MapObject;

class MapPathSearch {
public:
    MapObject* map;
    std::vector<unsigned int> resultTrails;
    std::vector<unsigned int> open;
    std::vector<unsigned int> closed;
    std::vector<unsigned int> cost;
    std::vector<unsigned int> predecessor;
    std::vector<unsigned int> reachedByTrail;

    MapPathSearch(MapObject* mapObject, unsigned int goalIndex, unsigned int startIndex);
    ~MapPathSearch();
    void Initialize(unsigned int startIndex);
    unsigned char PopLowestCost(unsigned int* outIndex);
    void RelaxNeighbours(unsigned int index);
};

unsigned char MapPathSearch::PopLowestCost(unsigned int* outIndex) {
    bool found = false;
    unsigned int bestIndex = 0;
    unsigned int bestCost = 0;
    for (unsigned int i = 0; i < open.size(); ++i) {
        if (ECBase::ECDynArray<unsigned int>::At(open, i) != 0) {
            if (!found) {
                found = true;
                bestIndex = i;
                bestCost = ECBase::ECDynArray<unsigned int>::At(cost, i);
            } else if (ECBase::ECDynArray<unsigned int>::At(cost, i) < bestCost) {
                bestIndex = i;
                bestCost = ECBase::ECDynArray<unsigned int>::At(cost, i);
            }
        }
    }
    if (found) {
        ECBase::ECDynArray<unsigned int>::At(open, bestIndex) = 0;
        *outIndex = bestIndex;
    }
    return found;
}

// FUNCTION: 0x007C70B0
MapPathSearch::MapPathSearch(MapObject* mapObject, unsigned int goalIndex, unsigned int startIndex) : map(mapObject), resultTrails(0), open(0), closed(0), cost(0), predecessor(0), reachedByTrail(0) {
    Initialize(startIndex);
    unsigned int index = startIndex;
    while (PopLowestCost(&index)) {
        ECBase::ECDynArray<unsigned int>::At(closed, index) = 1;
        if (index == goalIndex) break;
        RelaxNeighbours(index);
    }
    resultTrails.resize(0);
    if (index == goalIndex && index != startIndex) {
        do {
            resultTrails.push_back(ECBase::ECDynArray<unsigned int>::At(reachedByTrail, index));
            index = ECBase::ECDynArray<unsigned int>::At(predecessor, index);
        } while (index != startIndex);
    }
}
