#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

void _invalid_parameter_noinfo();
Math::VectorUA4f* __cdecl _Copy_opt(Math::VectorUA4f* first, Math::VectorUA4f* last, Math::VectorUA4f* dest);

namespace ECBase {
template<class T> class ECDynArray {
public:
    void clear();
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x004F2F90
template<> void ECBase::ECDynArray<Math::VectorUA4f>::clear()
{
    Math::VectorUA4f* end = last;
    if (!(first <= last)) {
        _invalid_parameter_noinfo();
    }
    Math::VectorUA4f* begin = first;
    if (begin > last) {
        _invalid_parameter_noinfo();
    }
    if (begin != end) {
        last = _Copy_opt(end, last, begin);
    }
}
