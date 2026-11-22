#include <crtdefs.h>
#undef _CRT_PACKING
#define _CRT_PACKING 4
#include <map>
#include <vector>
// FUNCTION: 0x0087CC80 std::_Tree<std::_Tmap_traits<unsigned __int64,std::vector<unsigned int>>>::_Insert
template class std::map<unsigned __int64, std::vector<unsigned int> >;
template class std::_Tree<std::_Tmap_traits<unsigned __int64, std::vector<unsigned int>, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, std::vector<unsigned int> > >, false> >;


