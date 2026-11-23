#include <string>

namespace ECMemory {
    void* __cdecl AllocateInPool(unsigned int size, int poolId, void* file, int line);
}

template<> inline char* std::allocator<char>::allocate(size_type count)
{
    return static_cast<char*>(ECMemory::AllocateInPool(count, 1, (void*)L"ECSTRINGALLOC", -1));
}

// FUNCTION: 0x004C0C40 std::basic_string<char>::_Copy
template class std::basic_string<char>;
