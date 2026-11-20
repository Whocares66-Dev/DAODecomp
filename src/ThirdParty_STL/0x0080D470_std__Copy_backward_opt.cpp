#include <algorithm>
class MapTrailPoint {
public:
    virtual ~MapTrailPoint();
    float x;
    float y;
};
// FUNCTION: 0x0080D470 std::_Copy_backward_opt<MapTrailPoint*,MapTrailPoint*>
template MapTrailPoint* __cdecl std::_Copy_backward_opt<MapTrailPoint*, MapTrailPoint*>(MapTrailPoint*, MapTrailPoint*, MapTrailPoint*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);


