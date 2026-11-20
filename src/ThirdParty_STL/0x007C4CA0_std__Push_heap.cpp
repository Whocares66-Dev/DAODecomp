#include <algorithm>
typedef bool (__cdecl *Predicate)(void *, void *);
// FUNCTION: 0x007C4CA0 std::_Push_heap
template void std::_Push_heap(void**, int, int, void*, Predicate);
