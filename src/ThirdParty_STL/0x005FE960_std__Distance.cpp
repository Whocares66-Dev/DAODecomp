#include <map>
#include <xutility>

namespace std {
// FUNCTION: 0x005FE960 std::_Distance<std::_Tree<std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<int const ,int> >,0> >::const_iterator,unsigned int>
template<> void _Distance<std::map<int, int>::const_iterator, unsigned int>(std::map<int, int>::const_iterator _First, std::map<int, int>::const_iterator _Last, unsigned int& _Off)
{
	for (; _First != _Last; ++_First)
		++_Off;
}
}
