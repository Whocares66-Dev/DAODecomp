#include <algorithm>
#include <functional>
// FUNCTION: 0x005DE110 std::_Adjust_heap<int*>
void* force_it = (void*)(void(*)(int*,int,int,int,std::less<int>))&std::_Adjust_heap<int*,int,int,std::less<int> >;
