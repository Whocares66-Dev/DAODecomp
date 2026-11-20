#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    struct EdgeRecord { int d[4]; bool operator==(const EdgeRecord& o) const { return d[0] == o.d[0]; } bool operator<(const EdgeRecord& o) const { return d[0] < o.d[0]; } };
};
}
// FUNCTION: 0x00A4F730 std::_Uninit_fill_n<std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>*>
void* g_0_1 = (void*)(void(*)(std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>*,unsigned int,const std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>&,std::allocator<std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord> >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>*,unsigned int,std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>,std::allocator<std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord> > >;
