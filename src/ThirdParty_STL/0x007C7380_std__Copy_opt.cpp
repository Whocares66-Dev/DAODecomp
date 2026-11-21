#include <algorithm>
#include <iterator>
#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)

namespace std {
struct wstring {
    int raw[7];
    wstring& operator=(const wstring& other);
};
template<class T> struct vector {
    int raw[3];
    vector& operator=(const vector& other);
};
}



struct MapTrail {
    int unk0;
    std::wstring primaryPinTag;
    std::wstring secondPinTag;
    std::vector<MapTrailPoint> unk3c;
    int unk48;
    MapTrail& operator=(const MapTrail& other) {
        primaryPinTag = other.primaryPinTag;
        secondPinTag = other.secondPinTag;
        unk3c = other.unk3c;
        return *this;
    }
};

// FUNCTION: 0x007C7380 std::_Copy_opt<MapTrail*,MapTrail*>
template MapTrail* std::_Copy_opt(MapTrail*, MapTrail*, MapTrail*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
