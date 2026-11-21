#include <string>
#include <algorithm>
#include <vector>
#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)

template<> std::wstring& std::wstring::operator=(const std::wstring&);
template<> std::vector<MapTrailPoint>& std::vector<MapTrailPoint>::operator=(const std::vector<MapTrailPoint>&);
class MapTrail {
public:
    int unk0;
    std::wstring primaryPinTag;
    std::wstring secondPinTag;
    std::vector<MapTrailPoint> points;
    MapTrail& operator=(const MapTrail& rhs) {
        primaryPinTag = rhs.primaryPinTag;
        secondPinTag = rhs.secondPinTag;
        points = rhs.points;
        return *this;
    }
};
// FUNCTION: 0x007C73D0 std::_Copy_backward_opt<MapTrail*,MapTrail*>
template MapTrail* __cdecl std::_Copy_backward_opt<MapTrail*, MapTrail*, std::random_access_iterator_tag>(MapTrail*, MapTrail*, MapTrail*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
