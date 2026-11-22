#include <vector>
#include "MapLocationConnection.h"
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 __forceinline T& operator[](unsigned int i) {
  if (i < size()) return std::vector<T>::operator[](i);
  return s_default;
 }
};
}
class MapLocation { public: unsigned int GetConnectionCount(); bool GetConnection(unsigned int, void*); };
class MapObject { public: MapLocation* PinAt(unsigned int); };
class MapPathSearch { public:
 MapObject* map;
 ECBase::ECDynArray<unsigned int> resultTrails, open, closed, cost, predecessor, reachedByTrail;
 void RelaxNeighbours(unsigned int index);
};
// FUNCTION: 0x007C6480
void MapPathSearch::RelaxNeighbours(unsigned int index) {
 MapLocation* loc = map->PinAt(index);
 if (loc) {
  for (unsigned int i = 0; i < loc->GetConnectionCount(); ++i) {
   MapLocationConnection conn;
   loc->GetConnection(i, &conn);
   unsigned int other = conn.otherPinIndex;
   if (!closed[other]) {
    unsigned int newCost = cost[index] + conn.cost;
    if (!open[other] || newCost < cost[other]) {
     predecessor[other] = index;
     cost[other] = newCost;
     unsigned int trail = conn.trailIndex;
     reachedByTrail[other] = trail;
     open[other] = 1;
    }
   }
  }
 }
}

