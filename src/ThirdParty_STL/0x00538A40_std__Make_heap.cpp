#include <algorithm>
typedef bool (__cdecl *Predicate)(void*, void*);
// FUNCTION: 0x00538A40 std::_Make_heap
template void std::_Make_heap(void**, void**, Predicate, int*, void**);
