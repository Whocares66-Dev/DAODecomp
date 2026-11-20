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

struct MapTrailPoint;
class MapTrail {
public:
    MapTrail();
    MapTrail(const MapTrail&);
    virtual ~MapTrail();
    std::wstring primaryPinTag;
    std::wstring secondPinTag;
    std::vector<MapTrailPoint> points;
};

// FUNCTION: 0x007C59D0 std::_Uninit_fill_n<MapTrail*,unsigned int,MapTrail>
template void std::_Uninit_fill_n<MapTrail*, unsigned int, MapTrail>(MapTrail*, unsigned int, const MapTrail&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
