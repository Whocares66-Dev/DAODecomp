#include <vector>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
namespace std {
// FUNCTION: 0x00648F90 std::vector<Math::CollisionOutputParameter>::resize
template<> void vector<Math::CollisionOutputParameter>::resize(unsigned int n) {
    unsigned int count;
    if (_Myfirst == 0) count = 0;
    else count = (unsigned int)(_Mylast - _Myfirst);
    if (n <= count) return;
    reserve(n);
}
}
void (std::vector<Math::CollisionOutputParameter>::*collisionOutputResize)(unsigned int) =
    &std::vector<Math::CollisionOutputParameter>::resize;
