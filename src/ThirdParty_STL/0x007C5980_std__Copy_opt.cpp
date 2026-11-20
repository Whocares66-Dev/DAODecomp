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

class MapTrailPoint { public: virtual ~MapTrailPoint(); float x; float y; };
// FUNCTION: 0x007C5980 std::_Copy_opt<MapTrailPoint*,MapTrailPoint*>
void* g_0_0 = (void*)(MapTrailPoint*(*)(MapTrailPoint*, MapTrailPoint*, MapTrailPoint*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Copy_opt<MapTrailPoint*, MapTrailPoint*>;
