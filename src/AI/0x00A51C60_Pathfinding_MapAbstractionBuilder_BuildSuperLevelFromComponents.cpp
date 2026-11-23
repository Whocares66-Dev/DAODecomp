#include "Pathfinding/MapAbstraction.h"
namespace ECMemory { void __cdecl operator_delete(void*) throw(); }
namespace std {
template<> inline void vector<unsigned>::_Tidy() throw() {
    if (first) ECMemory::operator_delete(first);
    first = 0;
    last = 0;
    end = 0;
}
}
namespace Pathfinding {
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
 std::vector<unsigned> visited(abstraction.blockColumns * abstraction.blockRows,entry.packed,0);
 for (int block=0; block<abstraction.blockColumns*abstraction.blockRows; ++block) {
  for (int entrance=0; entrance<abstraction.EntranceCount(block); ++entrance) {
   if (!((visited[block] >> entrance) & 1)) {
    entry.parts.block = (unsigned short)block; entry.parts.entrance = (unsigned short)entrance;
    entrances.push_back(entry.packed);
    int count = CountConnectedEntrances(&abstraction,block,entrance,(VisitedSet*)&visited);
    counts.append(count);
    if ((int)counts.back() > (int)counts[maxIndex]) maxIndex=counts.size()-1;
   }
  }
 }
 BuildSuperLevel(&abstraction,a,b,&entrances);
}
