#include <algorithm>
typedef bool (__cdecl *Pred)(int, int);
// FUNCTION: 0x005B7910 std::_Insertion_sort
void (*force_it)(int*, int*, Pred) = &std::_Insertion_sort<int*, Pred>;
