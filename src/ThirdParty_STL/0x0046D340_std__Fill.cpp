#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <algorithm>
namespace Physics { struct Contact { NxShape *unk00, *unk04; NxVec3 unk08, unk14; }; }
// FUNCTION: 0x0046D340 std::_Fill<Physics::Contact *>
template void std::_Fill(Physics::Contact*, Physics::Contact*, const Physics::Contact&);
