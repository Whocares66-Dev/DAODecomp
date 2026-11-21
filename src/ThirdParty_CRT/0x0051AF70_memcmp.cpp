#include <string.h>
__forceinline int compare_memory(const void* a, const void* b, size_t count) { return memcmp(a, b, count); }
#pragma function(memcmp)
// FUNCTION: 0x0051AF70
extern "C" int __cdecl memcmp(const void* a, const void* b, size_t count) { return compare_memory(a, b, count); }
