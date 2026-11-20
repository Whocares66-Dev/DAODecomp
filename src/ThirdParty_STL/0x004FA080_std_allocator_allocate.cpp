#include <memory>
#include <new>
#include <intrin.h>
namespace Graphics { struct MaterialStateEntry { int data[17]; }; }
namespace std {
template<> class allocator<Graphics::MaterialStateEntry> {
public:
    typedef unsigned int size_type;
    typedef Graphics::MaterialStateEntry* pointer;
    static pointer allocate(size_type count);
};
}
// FUNCTION: 0x004FA080 std::allocator<Graphics::MaterialStateEntry>::allocate
std::allocator<Graphics::MaterialStateEntry>::pointer std::allocator<Graphics::MaterialStateEntry>::allocate(size_type count) {
    if (count <= 0)
        count = 0;
    else if (((size_type)(-1) / count) < sizeof(Graphics::MaterialStateEntry))
        throw std::bad_alloc(NULL);
    pointer ptr = (pointer)::operator new(count * sizeof(Graphics::MaterialStateEntry));
    _ReadWriteBarrier();
    return ptr;
}
