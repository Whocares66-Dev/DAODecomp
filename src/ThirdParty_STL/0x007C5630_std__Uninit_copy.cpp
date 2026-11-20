#include <memory>
namespace std {
struct wstring { int raw[7]; wstring(); wstring(const wstring&); ~wstring(); };
template<class T> struct vector { int raw[4]; vector(); vector(const vector&); ~vector(); };
}
struct MapTrailPoint;
class MapTrail {
public:
    MapTrail(const MapTrail&);
    virtual ~MapTrail();
    std::wstring primaryPinTag;
    std::wstring secondPinTag;
    std::vector<MapTrailPoint> points;
};
// FUNCTION: 0x007C5630 std::_Uninit_copy<MapTrail*,MapTrail*>
template MapTrail* std::_Uninit_copy(MapTrail*, MapTrail*, MapTrail*, std::allocator<MapTrail>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
