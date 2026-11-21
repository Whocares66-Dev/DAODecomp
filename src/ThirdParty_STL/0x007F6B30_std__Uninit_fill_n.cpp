#include <memory>
class MapLocationConnection {
public:
    MapLocationConnection(const MapLocationConnection& other) throw();
    int pad[4];
};
// FUNCTION: 0x007F6B30 std::_Uninit_fill_n
template void std::_Uninit_fill_n(MapLocationConnection*, unsigned int, const MapLocationConnection&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
