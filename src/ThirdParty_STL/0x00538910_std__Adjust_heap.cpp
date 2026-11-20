#include <algorithm>
typedef bool (__cdecl *Predicate)(void*, void*);
// FUNCTION: 0x00538910 std::_Adjust_heap
template void std::_Adjust_heap(void**, int, int, void*, Predicate);
