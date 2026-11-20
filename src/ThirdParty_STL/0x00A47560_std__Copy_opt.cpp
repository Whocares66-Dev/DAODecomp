#include <algorithm>
// Copies a range of 12-byte records (three floats, assigned member by member) forward; returns dest past the copied records.
struct Vec3Rec {
    float x;
    float y;
    float z;
    Vec3Rec& operator=(const Vec3Rec& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
// FUNCTION: 0x00A47560 std::_Copy_opt<?*,?*>
template Vec3Rec* std::_Copy_opt(Vec3Rec*, Vec3Rec*, Vec3Rec*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
