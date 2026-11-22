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
#include "Elem16.h"  // verified class header (tools/adopt.py)

namespace std {
template<> void _Destroy_range(Elem16*, Elem16*, allocator<Elem16>&, _Nonscalar_ptr_iterator_tag);
}
namespace stdext {
template<> Elem16* unchecked_copy(Elem16*, Elem16*, Elem16*);
}
// FUNCTION: 0x00575500 std::vector<Elem16>::erase
template std::vector<Elem16>::iterator std::vector<Elem16>::erase(iterator, iterator);

