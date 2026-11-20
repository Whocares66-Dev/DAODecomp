#include <algorithm>
// FUNCTION: 0x005B79C0 std::_Sort_heap
namespace Tmp { bool pred(int a, int b) { return a < b; } }
template void std::_Sort_heap<int*, bool(*)(int,int)>(int*, int*, bool (*)(int,int));
