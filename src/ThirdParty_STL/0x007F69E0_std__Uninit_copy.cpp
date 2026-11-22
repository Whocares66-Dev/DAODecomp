#include <memory>
#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)
MapLocationConnection::MapLocationConnection(const MapLocationConnection& other)
{
    otherPinIndex = other.otherPinIndex;
    trailIndex = other.trailIndex;
    cost = other.cost;
}
// FUNCTION: 0x007F69E0 std::_Uninit_copy<MapLocationConnection*,MapLocationConnection*,std::allocator<MapLocationConnection>>
template MapLocationConnection* std::_Uninit_copy(MapLocationConnection*, MapLocationConnection*, MapLocationConnection*, std::allocator<MapLocationConnection>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
