#include <algorithm>
struct MapLocationConnection { virtual ~MapLocationConnection(); unsigned int otherPinIndex, trailIndex, cost; };
// FUNCTION: 0x007F6CB0 stdext::_Unchecked_move_backward<MapLocationConnection*,MapLocationConnection*>
void* g_0 = (void*)(MapLocationConnection*(*)(MapLocationConnection*,MapLocationConnection*,MapLocationConnection*))&stdext::_Unchecked_move_backward<MapLocationConnection*,MapLocationConnection*>;
