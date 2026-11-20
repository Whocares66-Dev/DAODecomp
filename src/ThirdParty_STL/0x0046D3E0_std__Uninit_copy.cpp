#include <algorithm>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Physics {
struct Contact { NxShape *unk00, *unk04; NxVec3 unk08, unk14; };
}
// FUNCTION: 0x0046D3E0 std::_Uninit_copy<Physics::Contact *>
template Physics::Contact* std::_Uninit_copy(Physics::Contact*, Physics::Contact*, Physics::Contact*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
