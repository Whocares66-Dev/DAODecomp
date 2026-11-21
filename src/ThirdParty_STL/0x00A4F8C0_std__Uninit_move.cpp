#include <vector>
namespace Pathfinding { class MapAbstractionBuilder { public: struct EdgeRecord { int x; }; }; }
typedef std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord> V;
// FUNCTION: 0x00A4F8C0 std::_Uninit_move
void* force_it = (void*)(V*(*)(V*, V*, V*, std::allocator<V>&, std::_Swap_move_tag, std::_Range_checked_iterator_tag))&std::_Uninit_move<V*, V*, std::allocator<V> >;
