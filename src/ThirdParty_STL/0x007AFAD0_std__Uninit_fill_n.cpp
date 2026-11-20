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

struct Elem12 { virtual void vf() {} int d[2];  ~Elem12() {} bool operator==(const Elem12& o) const { return d[0] == o.d[0]; } bool operator<(const Elem12& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007AFAD0 std::_Uninit_fill_n<std::vector<Elem12>*>
void* g_0_0 = (void*)(void(*)(std::vector<Elem12>*,unsigned int,const std::vector<Elem12>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<std::vector<Elem12>*,unsigned int,std::vector<Elem12> >;
void* g_0_1 = (void*)(void(*)(std::vector<Elem12>*,unsigned int,const std::vector<Elem12>&,std::allocator<std::vector<Elem12> >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<std::vector<Elem12>*,unsigned int,std::vector<Elem12>,std::allocator<std::vector<Elem12> > >;
void* g_0_2 = (void*)(void(*)(std::vector<Elem12>*,unsigned int,const std::vector<Elem12>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<std::vector<Elem12>*,unsigned int,std::vector<Elem12> >;
void* g_0_3 = (void*)(void(*)(std::vector<Elem12>*,unsigned int,const std::vector<Elem12>&,std::allocator<std::vector<Elem12> >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<std::vector<Elem12>*,unsigned int,std::vector<Elem12>,std::allocator<std::vector<Elem12> > >;
