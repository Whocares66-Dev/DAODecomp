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

namespace Animation { namespace ModelAnimationTree {
struct Entry { int data[13]; Entry(const Entry& other); ~Entry(); };
}}
using Animation::ModelAnimationTree::Entry;
// FUNCTION: 0x00812210 std::_Uninit_fill_n<Animation::ModelAnimationTree::Entry *,unsigned int,Animation::ModelAnimationTree::Entry,std::allocator<Animation::ModelAnimationTree::Entry>>
void* g_0_0 = (void*)(void(*)(Entry*,unsigned int,const Entry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Entry*,unsigned int,Entry>;
void* g_0_1 = (void*)(void(*)(Entry*,unsigned int,const Entry&,std::allocator<Entry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Entry*,unsigned int,Entry,std::allocator<Entry> >;
void* g_0_2 = (void*)(void(*)(Entry*,unsigned int,const Entry&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Entry*,unsigned int,Entry>;
void* g_0_3 = (void*)(void(*)(Entry*,unsigned int,const Entry&,std::allocator<Entry>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Entry*,unsigned int,Entry,std::allocator<Entry> >;
