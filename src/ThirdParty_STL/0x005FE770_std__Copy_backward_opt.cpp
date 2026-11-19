#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct Elem16 { int d[4];   bool operator==(const Elem16& o) const { return d[0] == o.d[0]; } bool operator<(const Elem16& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005FE770 std::_Copy_backward_opt<Elem16*>
void* g_0_0 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16* >;
void* g_0_1 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::forward_iterator_tag >;
