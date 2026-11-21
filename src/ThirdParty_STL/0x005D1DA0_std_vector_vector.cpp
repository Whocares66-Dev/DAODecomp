#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
struct Guard {
    Guard() {}
    ~Guard();
};

namespace Math {

}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void resize(unsigned int n);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}

// FUNCTION: 0x005D1DA0
std::vector<Math::CollisionOutputParameter>::vector(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        resize(count);
    }
}
