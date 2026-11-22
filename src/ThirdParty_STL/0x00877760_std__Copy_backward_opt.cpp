#include <algorithm>
#include "Math/VectorUA4f.h"
#include "D3DDriver/D3DUmbraRenderer.h"

struct Color4 { unsigned c0,c1,c2,c3; };
typedef D3DDriver::DebugLine DL;
// FUNCTION: 0x00877760 std::_Copy_backward_opt
// Copy DebugLine elements backward, assigning the two vector members and color words.
namespace std {
template<> DL* _Copy_backward_opt<DL*, DL*>(DL* first, DL* last, DL* dest, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) {
    while (first != last) {
        --last;
        --dest;
        reinterpret_cast<Math::VectorUA4f*>(&dest->from)->Math::VectorUA4f::VectorUA4f(&last->from);
        reinterpret_cast<Math::VectorUA4f*>(&dest->to)->Math::VectorUA4f::VectorUA4f(&last->to);
        *reinterpret_cast<Color4*>(&dest->c0) = *reinterpret_cast<const Color4*>(&last->c0);
    }
    return dest;
}
}



