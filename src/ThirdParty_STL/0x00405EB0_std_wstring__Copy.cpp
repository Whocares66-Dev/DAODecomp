#include <string>
namespace ECMemory { void* __cdecl AllocateInPool(unsigned int, int, void*, int); }
template<> inline wchar_t* std::allocator<wchar_t>::allocate(size_type n) { return static_cast<wchar_t*>(ECMemory::AllocateInPool(n * sizeof(wchar_t), 1, (void*)L"ECSTRINGALLOC", -1)); }
// FUNCTION: 0x00405EB0 std::basic_string<wchar_t>::_Copy
template class std::basic_string<wchar_t>;
