#include <memory>
namespace ECMemory { void* __cdecl AllocateInPool(unsigned int size, int poolId, void* file, int line); }
namespace std {
template<> class allocator<wchar_t> {
public:
    typedef unsigned int size_type;
    wchar_t* __thiscall allocate(size_type count);
};
wchar_t* __thiscall allocator<wchar_t>::allocate(size_type count) {
    return (wchar_t*)ECMemory::AllocateInPool(count * 2, 1, (void*)L"ECSTRINGALLOC", -1);
}
}
// FUNCTION: 0x00403240 std::allocator<wchar_t>::allocate
