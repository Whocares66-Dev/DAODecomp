#include "Pathfinding/MapAbstraction.h"
namespace ECMemory { void __cdecl operator_delete(void*) throw(); }

namespace std {
template<> vector<unsigned int>::vector(unsigned int, const unsigned int&);
template<> void vector<unsigned int>::push_back(const unsigned int&);
template<> vector<unsigned int>::iterator vector<unsigned int>::insert(iterator, const unsigned int&);
}
namespace Pathfinding {
__forceinline void Append(std::vector<unsigned>& values, const unsigned& value) {
    unsigned size = Storage(values).first == 0 ? 0 : Storage(values).last - Storage(values).first;
    unsigned capacity = Storage(values).first ? Storage(values).end - Storage(values).first : 0;
    if (size < capacity) {
        unsigned* p = Storage(values).last;
        *p = value;
        Storage(values).last = p + 1;
    } else values.insert(values.end(), value);
}
class VisitedSet;
class MapAbstractionBuilder {
public:
 int pad[14]; int blockSide; int pad3[2]; Grid* gridPtr;
 int CountConnectedEntrances(MapAbstraction*,unsigned,unsigned,VisitedSet* volatile);
 void BuildSuperLevel(MapAbstraction*,void*,void*,std::vector<unsigned>*);
 void BuildSuperLevelFromComponents(void*,void*);
};
}
using namespace Pathfinding;
// FUNCTION: 0x00A51C60
void MapAbstractionBuilder::BuildSuperLevelFromComponents(void* a, void* b)
{
 std::vector<unsigned> entrances;
 std::vector<unsigned> counts;
 unsigned maxIndex = 0;
 MapAbstraction abstraction(gridPtr,blockSide,*(std::vector<void*>*)a,*(std::vector<unsigned char>*)b);
 union { unsigned packed; struct { unsigned short block, entrance; } parts; } entry;
 entry.packed = 0;
 unsigned visitedCount = abstraction.blockColumns * abstraction.blockRows;
 std::vector<unsigned> visited(visitedCount,entry.packed);
 for (int block=0; block<abstraction.blockColumns*abstraction.blockRows; ++block) {
  for (int entrance=0; entrance<abstraction.EntranceCount(block); ++entrance) {
   if (!((visited[block] >> entrance) & 1)) {
    entry.parts.block = (unsigned short)block; entry.parts.entrance = (unsigned short)entrance;
    entrances.push_back(entry.packed);
    int count = CountConnectedEntrances(&abstraction,block,entrance,(VisitedSet*)&visited);
    Append(counts, count);
    if ((int)counts.back() > (int)counts[maxIndex]) maxIndex=counts.size()-1;
   }
  }
 }
 BuildSuperLevel(&abstraction,a,b,&entrances);
}
