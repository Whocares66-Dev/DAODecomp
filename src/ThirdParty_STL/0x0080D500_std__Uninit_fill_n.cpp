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
#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x0080D500 std::_Uninit_fill_n<MapTrailPoint*,unsigned int,MapTrailPoint>
void* force_it = (void*)(void(*)(MapTrailPoint*, unsigned int, const MapTrailPoint&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<MapTrailPoint*, unsigned int, MapTrailPoint>;
