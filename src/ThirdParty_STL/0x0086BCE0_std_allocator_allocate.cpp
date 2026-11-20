#include <memory>
#include <new>
#include <intrin.h>
namespace std {
template<> class allocator<unsigned long long> {
public:
    typedef unsigned int size_type;
    typedef unsigned long long* pointer;
    static pointer allocate(size_type _Count);
};
}
// FUNCTION: 0x0086BCE0 std::allocator<unsigned __int64>::allocate
std::allocator<unsigned long long>::pointer std::allocator<unsigned long long>::allocate(size_type _Count) {
    if (_Count <= 0)
        _Count = 0;
    else if (((size_type)(-1) / _Count) < sizeof (unsigned long long))
        throw std::bad_alloc(NULL);
    pointer _Ptr = (pointer)::operator new(_Count * sizeof (unsigned long long));
    _ReadWriteBarrier();
    return _Ptr;
}
