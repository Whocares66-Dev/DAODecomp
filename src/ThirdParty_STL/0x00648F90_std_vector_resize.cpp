#include <vector>
namespace Math { struct CollisionOutputParameter { int data[16]; }; }
namespace std {
template<> void vector<Math::CollisionOutputParameter>::resize(unsigned int n) {
    unsigned int count;
    if (_Myfirst == 0) count = 0;
    else count = (unsigned int)(_Mylast - _Myfirst);
    if (n <= count) return;
    reserve(n);
}
}
// FUNCTION: 0x00648F90 std::vector<Math::CollisionOutputParameter>::resize
template class std::vector<Math::CollisionOutputParameter>;
