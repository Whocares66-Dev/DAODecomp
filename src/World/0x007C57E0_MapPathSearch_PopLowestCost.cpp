#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class MapObject;
class MapPathSearch {
public:
    MapObject* map;
    ECBase::ECDynArray<unsigned int> resultTrails, open, closed, cost, predecessor, reachedByTrail;
    unsigned char PopLowestCost(unsigned int* outIndex);
};

// FUNCTION: 0x007C57E0
unsigned char MapPathSearch::PopLowestCost(unsigned int* outIndex) {
    bool found = false;
    unsigned int bestIndex = 0;
    unsigned int bestCost = 0;
    for (unsigned int i = 0; i < open.size(); ++i) {
        if (open[i] != 0) {
            if (!found) {
                found = true;
                bestIndex = i;
                bestCost = cost[i];
            } else if (cost[i] < bestCost) {
                bestIndex = i;
                bestCost = cost[i];
            }
        }
    }
    if (found) {
        open[bestIndex] = 0;
        *outIndex = bestIndex;
    }
    return found;
}
