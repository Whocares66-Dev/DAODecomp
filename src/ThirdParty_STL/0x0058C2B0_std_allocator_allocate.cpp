#include <memory>
#include <new>
#include <intrin.h>
namespace GraphicsStructures { struct ModelNodeRecord { int data[14]; }; }
namespace std {
template<> class allocator<GraphicsStructures::ModelNodeRecord> {
public:
    typedef unsigned int size_type;
    typedef GraphicsStructures::ModelNodeRecord* pointer;
    static pointer allocate(size_type count);
};
}
// FUNCTION: 0x0058C2B0 std::allocator<GraphicsStructures::ModelNodeRecord>::allocate
std::allocator<GraphicsStructures::ModelNodeRecord>::pointer std::allocator<GraphicsStructures::ModelNodeRecord>::allocate(size_type count) {
    if (count <= 0)
        count = 0;
    else if (((size_type)(-1) / count) < sizeof(GraphicsStructures::ModelNodeRecord))
        throw std::bad_alloc(NULL);
    pointer ptr = (pointer)::operator new(count * sizeof(GraphicsStructures::ModelNodeRecord));
    _ReadWriteBarrier();
    return ptr;
}
