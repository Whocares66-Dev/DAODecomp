#include <memory>
class MapLocationConnection {
public:
    MapLocationConnection(const MapLocationConnection&) throw();
    virtual ~MapLocationConnection();
    unsigned int otherPinIndex, trailIndex, cost;
};
// FUNCTION: 0x007F69E0 std::_Uninit_copy<MapLocationConnection*,MapLocationConnection*,std::allocator<MapLocationConnection>>
template MapLocationConnection* std::_Uninit_copy(MapLocationConnection*, MapLocationConnection*, MapLocationConnection*, std::allocator<MapLocationConnection>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
