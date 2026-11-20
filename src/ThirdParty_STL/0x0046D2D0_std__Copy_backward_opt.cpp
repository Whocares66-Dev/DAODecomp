#include <algorithm>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Physics {
struct Contact {
    NxShape *unk00, *unk04;
    NxVec3 unk08, unk14;
};
}
// FUNCTION: 0x0046D2D0 std::_Copy_backward_opt<Physics::Contact *>
template Physics::Contact* std::_Copy_backward_opt(Physics::Contact*, Physics::Contact*, Physics::Contact*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);


