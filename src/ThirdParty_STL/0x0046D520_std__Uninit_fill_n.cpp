#include <algorithm>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Physics { struct Contact { NxShape *unk00, *unk04; NxVec3 unk08, unk14; }; }
// FUNCTION: 0x0046D520 std::_Uninit_fill_n<Physics::Contact *>
template void std::_Uninit_fill_n(Physics::Contact*, unsigned int, const Physics::Contact&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
