#include <memory>
class MapTrailPoint { public: virtual ~MapTrailPoint(); float x, y; MapTrailPoint(const MapTrailPoint& o) : x(o.x), y(o.y) {} };
// FUNCTION: 0x007C66A0 std::_Uninit_copy
 template MapTrailPoint* std::_Uninit_copy(MapTrailPoint*, MapTrailPoint*, MapTrailPoint*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
