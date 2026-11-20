#include <memory>
#include <new>
#include <intrin.h>
struct Elem24 { int a, b, c, d, e, f; };
namespace std {
template<> class allocator<Elem24> {
public:
    typedef unsigned int size_type;
    typedef Elem24* pointer;
    static pointer allocate(size_type _Count);
};
}
// FUNCTION: 0x007CD8D0 std::allocator<Elem24>::allocate
std::allocator<Elem24>::pointer std::allocator<Elem24>::allocate(size_type _Count) {
    if (_Count <= 0)
        _Count = 0;
    else if (((size_type)(-1) / _Count) < sizeof (Elem24))
        throw std::bad_alloc(NULL);
    pointer _Ptr = (pointer)::operator new(_Count * sizeof (Elem24));
    _ReadWriteBarrier();
    return _Ptr;
}
