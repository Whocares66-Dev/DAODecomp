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

struct Elem16 { virtual void vf() {} int d[3];  ~Elem16() {} bool operator==(const Elem16& o) const { return d[0] == o.d[0]; } bool operator<(const Elem16& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007AFA30 std::_Uninit_copy<std::vector<Elem16>*>
void* g_0_0 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>* >;
void* g_0_1 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> > >;
void* g_0_2 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>* >;
void* g_0_3 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> > >;
