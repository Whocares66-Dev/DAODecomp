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

struct Elem20 { int d[5];   bool operator==(const Elem20& o) const { return d[0] == o.d[0]; } bool operator<(const Elem20& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004E82F0 std::_Copy_backward_opt<Elem20*>
void* g_0_0 = (void*)(Elem20*(*)(Elem20*,Elem20*,Elem20*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem20*,Elem20* >;
void* g_0_1 = (void*)(Elem20*(*)(Elem20*,Elem20*,Elem20*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem20*,Elem20*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(Elem20*(*)(Elem20*,Elem20*,Elem20*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem20*,Elem20*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(Elem20*(*)(Elem20*,Elem20*,Elem20*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem20*,Elem20*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(Elem20*(*)(Elem20*,Elem20*,Elem20*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem20*,Elem20*,std::forward_iterator_tag >;
