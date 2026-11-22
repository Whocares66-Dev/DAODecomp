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
#include "Elem16.h"  // verified class header (tools/adopt.py)

namespace std {
template<> vector<Elem16>::vector(const vector<Elem16>&);
template<> vector<Elem16>::~vector();
}
// FUNCTION: 0x0053B0C0 std::_Uninit_copy<std::vector<Elem16>*>
void* g_0_0 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>* >;
void* g_0_1 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> > >;
void* g_0_2 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>* >;
void* g_0_3 = (void*)(std::vector<Elem16>*(*)(std::vector<Elem16>*,std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<std::vector<Elem16>*,std::vector<Elem16>*,std::allocator<std::vector<Elem16> > >;
