#include <memory>
#include <new>
#include <intrin.h>
namespace std {
template<> class allocator<unsigned int> {
public:
    typedef unsigned int size_type;
    typedef unsigned int* pointer;
    static pointer allocate(size_type _Count);
};
}
// FUNCTION: 0x0048D0B0 std::allocator<unsigned int>::allocate
std::allocator<unsigned int>::pointer std::allocator<unsigned int>::allocate(size_type _Count) {
    if (_Count <= 0)
        _Count = 0;
    else if (((size_type)(-1) / _Count) < sizeof (unsigned int))
        throw std::bad_alloc(NULL);
    pointer _Ptr = (pointer)::operator new(_Count * sizeof (unsigned int));
    _ReadWriteBarrier();
    return _Ptr;
}
