#include <algorithm>

struct FillElem12 {
    float x, y, z;
    FillElem12& operator=(const FillElem12& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// FUNCTION: 0x00A476F0 std::_Fill<FillElem12*,FillElem12>
template void std::_Fill<FillElem12*, FillElem12>(FillElem12*, FillElem12*, const FillElem12&);
