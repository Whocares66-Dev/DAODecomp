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

struct Elem24 { int d[6];   bool operator==(const Elem24& o) const { return d[0] == o.d[0]; } bool operator<(const Elem24& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x008479A0 std::_Copy_backward_opt<Elem24*>
void* g_0_0 = (void*)(Elem24*(*)(Elem24*,Elem24*,Elem24*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem24*,Elem24* >;
void* g_0_1 = (void*)(Elem24*(*)(Elem24*,Elem24*,Elem24*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem24*,Elem24*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(Elem24*(*)(Elem24*,Elem24*,Elem24*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem24*,Elem24*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(Elem24*(*)(Elem24*,Elem24*,Elem24*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem24*,Elem24*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(Elem24*(*)(Elem24*,Elem24*,Elem24*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem24*,Elem24*,std::forward_iterator_tag >;
