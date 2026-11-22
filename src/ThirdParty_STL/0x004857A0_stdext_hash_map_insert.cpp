#include <stdlib.h>
#define ldiv_t div_t
#define ldiv(a,b) div((int)(a),(int)(b))
#include <hash_map>
#undef ldiv
struct Value24 { int a[6]; };
// FUNCTION: 0x004857A0 stdext::_Hash<stdext::_Hmap_traits<unsigned int,Value24,stdext::hash_compare<unsigned int,std::less<unsigned int> >,std::allocator<std::pair<unsigned int const ,Value24> >,0> >::insert
template class stdext::hash_map<unsigned int,Value24>;


