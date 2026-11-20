#include <memory>
#include <new>
#include <intrin.h>
namespace SaveLoadProxy { struct SaveEntry { int data[20]; }; }
namespace std {
template<> class allocator<SaveLoadProxy::SaveEntry> {
public:
    typedef unsigned int size_type;
    typedef SaveLoadProxy::SaveEntry* pointer;
    static pointer allocate(size_type _Count);
};
}
// FUNCTION: 0x006CB570 std::allocator<SaveLoadProxy::SaveEntry>::allocate
std::allocator<SaveLoadProxy::SaveEntry>::pointer std::allocator<SaveLoadProxy::SaveEntry>::allocate(size_type _Count) {
    if (_Count <= 0)
        _Count = 0;
    else if (((size_type)(-1) / _Count) < sizeof (SaveLoadProxy::SaveEntry))
        throw std::bad_alloc(NULL);
    pointer _Ptr = (pointer)::operator new(_Count * sizeof (SaveLoadProxy::SaveEntry));
    _ReadWriteBarrier();
    return _Ptr;
}
