// Candidate for 0x005646B0 std::_Make_heap<std::pair<unsigned int,unsigned int>*>. Check: python tools/daocheck.py <this file>
#include <algorithm>
#include <functional>
#include <utility>

// FUNCTION: 0x005646B0 std::_Make_heap<std::pair<unsigned int,unsigned int>*>
template void std::_Make_heap(std::pair<unsigned int, unsigned int>*, std::pair<unsigned int, unsigned int>*, std::less<std::pair<unsigned int, unsigned int>>, int*, std::pair<unsigned int, unsigned int>*);
